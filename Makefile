CC ?= cc
CFLAGS ?= -O2 -std=c17 -Wall -Wextra

all: l1i_footprint_bench

l1i_footprint_bench: l1i_footprint_bench.c
	$(CC) $(CFLAGS) l1i_footprint_bench.c -o l1i_footprint_bench

test: l1i_footprint_bench
	./l1i_footprint_bench

clean:
	rm -f l1i_footprint_bench l1i_footprint_bench.exe l1i_footprint_bench.obj

.PHONY: all test clean
