CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -pthread

all: synth_worker

synth_worker: synth_worker.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f synth_worker
