#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h> //https://man7.org/linux/man-pages/man3/clock_gettime.3.html

#define ARR_SIZE 50000000
#define THREAD_COUNT 10

typedef struct {
	int start;
	int end;
	int *arr;
} thread_data;


void* worker(void *args) {
	thread_data *data = (thread_data *) args;
	long count = 0;
	for (int i = data->start; i < data->end; i++) {
		count += data->arr[i];
	}
	return (void *) count;
}

int main() {
	int *arr = (int *) malloc(ARR_SIZE * sizeof(int));
	if (arr == NULL) {
		perror("Malloc failed");
		return 1;
	}

	for (int i = 0; i < ARR_SIZE; i++) {
		arr[i] = (rand() % 100) + 1;
	}

	struct timespec start_thread;
	clock_gettime(CLOCK_MONOTONIC, &start_thread);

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

	long total_sum = 0;
	long partial_sum;
	for (int i = 0; i < THREAD_COUNT; i++) {
		pthread_join(threads[i], (void **)&partial_sum);
		total_sum += partial_sum;
	}

	struct timespec end_thread;
	clock_gettime(CLOCK_MONOTONIC,&end_thread);
	double time_used = (end_thread.tv_sec - start_thread.tv_sec) + (end_thread.tv_nsec - start_thread.tv_nsec) / 1e9;
	printf("Total sum calculated in parts using threads: %ld\n", total_sum);
	printf("Time taken: %f\n\n", time_used);

	struct timespec start_seq;
	clock_gettime(CLOCK_MONOTONIC, &start_seq);

	long sum_seq = 0;
	for(int i = 0; i < ARR_SIZE; i++) {
		sum_seq += arr[i];
	}

	struct timespec end_seq;
	clock_gettime(CLOCK_MONOTONIC, &end_seq);
	time_used = (end_seq.tv_sec - start_seq.tv_sec) + (end_seq.tv_nsec - start_seq.tv_nsec) / 1e9;
	printf("Total sum calculated in one go: %ld\n", sum_seq);
	printf("Time taken %f\n", time_used);


	free(arr);
	return 0;
}
