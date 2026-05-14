CC = gcc
CFLAGS = -O3 -g3 -fno-optimize-sibling-calls

script: perf.data
	perf script -i $<

perf.data: segfault
	perf record -e cycles -c 150 --call-graph=dwarf -o $@ -- ./segfault || true

.PHONY:
clean:
	$(RM) perf.data segfault

