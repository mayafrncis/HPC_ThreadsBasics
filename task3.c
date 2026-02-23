#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARR_SIZE 50000000
#define THREAD_COUNT 4

typedef struct {
	int start;
	int end;
	int *arr;
	int partial_max;
} thread_data;

void* worker(void *args) {
	thread_data *data = (thread_data *) args;
	int max = 0;
	for (int i = data->start; i < data->end; i++) {
		if (data->arr[i] > max) {
			max = data->arr[i];
		}
	}
	data->partial_max = max;
	return NULL;
}

int main() {
	int *arr = (int *) malloc(ARR_SIZE * sizeof(int));
	if (arr == NULL) {
		perror("Malloc failed");
		return 1;
	}
	for (int i = 0; i < ARR_SIZE; i++) {
		arr[i] = (rand() % 1000000) + 1;
	}

	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	int chunk = ARR_SIZE / THREAD_COUNT;
	thread_data data[THREAD_COUNT];
	pthread_t threads[THREAD_COUNT];

	for (int i = 0; i < THREAD_COUNT; i++) {
		data[i].arr = arr;
		data[i].start = i * chunk;
		data[i].end = (i == THREAD_COUNT - 1)? ARR_SIZE : i  * chunk + chunk;
		if (pthread_create(&threads[i], NULL, worker, (void*)&data[i]) != 0) {
			perror("Thread creation");
			for (int j = 0; j < i; j++) {
				pthread_join(threads[j], NULL);
			}
			free(arr);
			return 1;
		}
	}

	int max = 0;
	for (int i = 0; i < THREAD_COUNT; i++) {
		pthread_join(threads[i], NULL);
		if (data[i].partial_max > max) max = data[i].partial_max;
	}
	clock_gettime(CLOCK_MONOTONIC, &end);
	double time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
	printf("Max value found using threads: %d\n", max);
	printf("Time taken: %f\n\n", time);

	clock_gettime(CLOCK_MONOTONIC, &start);
	max = 0;
	for (int i = 0; i < ARR_SIZE; i++) {
		if (arr[i] > max) max = arr[i];
	}
	clock_gettime(CLOCK_MONOTONIC, &end);
	time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
	printf("Max value found sequentially: %d\n", max);
	printf("Time taken: %f\n", time);

	free(arr);
	return 0;
}
