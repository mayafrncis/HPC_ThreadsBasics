#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>

#define THREAD_COUNT 4

void* worker(void *args) {
	int thread_id = *(int*)args;
	int cpu = sched_getcpu();
	for (int i = 0; i < 10000; i++);
	printf("Thread %d is running on CPU %d\n", thread_id, cpu);
	return NULL;
}

int main() {
	pthread_t threads[THREAD_COUNT];
	int thread_ids[THREAD_COUNT];

	for (int i = 0; i < THREAD_COUNT; i++) {
		thread_ids[i] = i + 1;
		if (pthread_create(&threads[i], NULL, worker, &thread_ids[i]) != 0) {
			perror("Thread creation\n");
			for (int j = 0; j < i; j++) pthread_join(threads[j], NULL);
			return 1;
		}
	}
	for (int i = 0; i < THREAD_COUNT; i++) {
		pthread_join(threads[i], NULL);
	}
	printf("All threads joined\n");

	return 0;
}
