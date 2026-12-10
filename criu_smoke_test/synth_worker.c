#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MEM_BYTES (64ULL * 1024ULL * 1024ULL)
#define NUM_THREADS 2

typedef struct {
    int tid;
    int total_steps;
    int pause_step;
    const char *ready_file;
    const char *resume_file;
    uint64_t *buf;
    size_t buf_len;
    uint64_t thread_acc;
} worker_arg_t;

static pthread_barrier_t g_barrier;
static volatile uint64_t g_step_mix[NUM_THREADS];
static int g_out_fd = -1;

static uint64_t xorshift64(uint64_t x) {
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    return x;
}

static void *worker_fn(void *arg) {
    worker_arg_t *w = (worker_arg_t *)arg;
    uint64_t state = 0x9e3779b97f4a7c15ULL ^ (uint64_t)(w->tid + 1);
    size_t half = w->buf_len / NUM_THREADS;
    size_t start = (size_t)w->tid * half;
    size_t end = start + half;

    for (int step = 0; step < w->total_steps; ++step) {
        for (size_t i = start + (size_t)(step % 97); i < end; i += 4093) {
            state = xorshift64(state ^ w->buf[i] ^ (uint64_t)step);
            w->buf[i] = state;
        }
        g_step_mix[w->tid] = state;
        pthread_barrier_wait(&g_barrier);

        if (w->tid == 0) {
            uint64_t step_val = g_step_mix[0] ^ g_step_mix[1] ^ (uint64_t)step;
            if (write(g_out_fd, &step_val, sizeof(step_val)) != sizeof(step_val)) {
                perror("step write");
            }
            if (step == w->pause_step && w->ready_file && w->resume_file) {
                fsync(g_out_fd);
                int rfd = open(w->ready_file, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (rfd >= 0) close(rfd);
                while (access(w->resume_file, F_OK) != 0) {
                    usleep(50000);
                }
            }
        }
        pthread_barrier_wait(&g_barrier);
    }
    w->thread_acc = state;
    return NULL;
}

int main(int argc, char **argv) {
    int total_steps = 1000;
    int pause_step = -1;
    const char *out_path = "output.bin";
    const char *ready_file = NULL;
    const char *resume_file = NULL;
    const char *done_file = NULL;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--steps") == 0 && i + 1 < argc) total_steps = atoi(argv[++i]);
        else if (strcmp(argv[i], "--pause-step") == 0 && i + 1 < argc) pause_step = atoi(argv[++i]);
        else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc) out_path = argv[++i];
        else if (strcmp(argv[i], "--ready-file") == 0 && i + 1 < argc) ready_file = argv[++i];
        else if (strcmp(argv[i], "--resume-file") == 0 && i + 1 < argc) resume_file = argv[++i];
        else if (strcmp(argv[i], "--done-file") == 0 && i + 1 < argc) done_file = argv[++i];
    }

    size_t buf_len = MEM_BYTES / sizeof(uint64_t);
    uint64_t *buf = (uint64_t *)malloc(MEM_BYTES);
    if (!buf) { perror("malloc"); return 1; }
    for (size_t i = 0; i < buf_len; ++i) {
        buf[i] = (uint64_t)i * 6364136223846793005ULL + 1ULL;
    }

    int fd = open(out_path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) { perror("open out"); free(buf); return 1; }
    g_out_fd = fd;

    pthread_barrier_init(&g_barrier, NULL, NUM_THREADS);
    pthread_t th[NUM_THREADS];
    worker_arg_t args[NUM_THREADS];

    /* Run step-by-step on main thread? No, workers run steps and tid 0 writes open fd?
       Let's keep fd open in main and pass nothing: workers run all steps, OR tid 0 writes fd!
       Even cleaner: tid 0 writes g_step_mix[0]^g_step_mix[1] at each step so open fd offset advances before AND after checkpoint! */
    for (int t = 0; t < NUM_THREADS; ++t) {
        args[t].tid = t;
        args[t].total_steps = total_steps;
        args[t].pause_step = pause_step;
        args[t].ready_file = ready_file;
        args[t].resume_file = resume_file;
        args[t].buf = buf;
        args[t].buf_len = buf_len;
        args[t].thread_acc = 0;
    }

    /* To advance the open fd deterministically every step, wrap write in tid 0 before pause */
    /* Actually let's use a 1-thread-write helper in tid 0? Even simpler: let main NOT open fd twice; pass fd via static global! */
    for (int t = 0; t < NUM_THREADS; ++t) {
        if (pthread_create(&th[t], NULL, worker_fn, &args[t]) != 0) {
            perror("pthread_create");
            return 1;
        }
    }
    for (int t = 0; t < NUM_THREADS; ++t) pthread_join(th[t], NULL);

    uint64_t final_val = args[0].thread_acc ^ args[1].thread_acc;
    if (write(fd, &final_val, sizeof(final_val)) != sizeof(final_val)) {
        perror("write");
        close(fd);
        free(buf);
        return 1;
    }
    fsync(fd);
    close(fd);
    pthread_barrier_destroy(&g_barrier);
    free(buf);

    if (done_file) {
        int dfd = open(done_file, O_CREAT | O_WRONLY | O_TRUNC, 0644);
        if (dfd >= 0) close(dfd);
    }
    return 0;
}
