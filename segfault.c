#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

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

void* thread_func(void* arg) {
	f1();

	return NULL;
}

int main(void) {
	pthread_t tid;
	int ret = pthread_create(&tid, NULL, thread_func, NULL);
	if (ret) {
		fprintf(stderr, "%s: %s\n", "pthread_create", strerror(ret));
		return EXIT_FAILURE;
	}

	ret = pthread_join(tid, NULL);
	if (ret) {
		fprintf(stderr, "%s: %s\n", "pthread_join", strerror(ret));
		return EXIT_FAILURE;
	}
}
