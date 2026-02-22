#include <pthread.h>
#include <stdio.h>
#define n 3

void* work(void* arg){
	int id = *((int *)arg);
	printf("Hello from thread %d\n", id);

	return NULL;
}

int main() {
	pthread_t threads[n];
	int ids[n];
	for (int i = 0; i < n; i++) {
		ids[i]= i + 1;
		pthread_create(&(threads[i]), NULL, work, (void *) &ids[i]);
	}

	for (int i = 0; i < 3; i++) {
		pthread_join(threads[i], NULL);
	}
	printf("All threads joined\n");

	return 0;
}
