#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_NUMBER 20000000
#define THREAD_COUNT 10

typedef struct {
	int start;
	int end;
} thread_data;

void* worker(void *args) {
	thread_data *data = (thread_data *) args;
	int prime_count = 0;
	int prime;
	for (int i = data->start; i < data->end; i++) {
		prime = 1;
		if (i <= 1) continue;
		for (int j = 2; j * j <= i; j++) {
			if (i % j == 0) {
				prime = 0;
				break;
			}
		}
		if (prime == 1) prime_count++;
	}
	return (void *) prime_count;
}

int main() {
	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	int chunk = MAX_NUMBER / THREAD_COUNT;
	thread_data data[THREAD_COUNT];
	pthread_t threads[THREAD_COUNT];

	for (int i = 0; i < THREAD_COUNT; i++) {
		data[i].start = i * chunk;
		data[i].end = (i == THREAD_COUNT - 1)? MAX_NUMBER : i  * chunk + chunk;
		if (pthread_create(&threads[i], NULL, worker, (void*)&data[i]) != 0) {
			perror("Thread creation");
			return 1;
		}
	}

	int prime_count = 0;
	int prime_partial;
	for (int i = 0; i < THREAD_COUNT; i++) {
		pthread_join(threads[i], (void **)&prime_partial);
		prime_count += prime_partial;
	}
	clock_gettime(CLOCK_MONOTONIC, &end);
	double time_used = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
	printf("Number of primes calculated using threads: %ld\n", prime_count);
	printf("Time taken: %f\n\n", time_used);

	clock_gettime(CLOCK_MONOTONIC, &start);
	int prime;
	prime_count = 0;
	for (int i = 1; i < MAX_NUMBER; i++) {
		prime = 1;
		if (i == 1) continue;
		for (int j = 2; j * j <= i; j++) {
			if (i % j == 0) {
				prime = 0;
				break;
			}
		}
		if (prime == 1) prime_count++;
	}
	clock_gettime(CLOCK_MONOTONIC, &end);
	time_used = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
	printf("Number of primes calculated sequentially: %ld\n", prime_count);
	printf("Time taken: %f\n", time_used);
	return 0;
}
