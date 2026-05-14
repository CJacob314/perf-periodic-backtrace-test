#include <stdint.h>

volatile char* null_ptr;

__attribute__((noipa)) static void f2(void) {
	// Spin to use up some cycles to get a perf event trigger
	volatile uint64_t i = 0;
	for (; i < 100000000; i += 2) {
		i--;
	}
	*null_ptr = '\0'; // Segfault
}

__attribute__((noipa)) static void f1(void) {
	f2();
}

int main(void) {
	f1();
}
