#include <pthread.h>
#include <stdio.h>
#define N 3

void* work(void* arg){
	int id = *((int *)arg);
	printf("Hello from thread %d\n", id);

	return NULL;
}

int main() {
	pthread_t threads[N];
	int ids[N];
	for (int i = 0; i < N; i++) {
		ids[i]= i + 1;
		if (pthread_create(&(threads[i]), NULL, work, (void *) &ids[i]) != 0) {
			perror("Thread creation");
			return 1;
		}
	}

	for (int i = 0; i < N; i++) {
		pthread_join(threads[i], NULL);
	}
	printf("All threads joined\n");

	return 0;
}
