#include "compute.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/* Number of hits */
unsigned int hits;

/* Mutex Semaphore */
pthread_mutex_t mutex;

/* Thread function */
void *thread_function(void *data) {
  /* The input variable contains the number of points that the thread must
   * calculate */
  int points = *((int *)data);

  /* The local variable that shall be used to store the number of points within
   * the circular section */
  int count = 0;

  /* TODO: Implement the loop that obtains the random points and counts how
   * many of those lay within the circumference of radius 1 */

  for (int i = 0; i < points; i++) {

	double x = (double) rand() / RAND_MAX * 2.0 - 1.0;
	double y = (double) rand() / RAND_MAX * 2.0 - 1.0;

	if (x*x + y*y <= 1.0) {
	
		count++;

	}

  }
	

  /* TODO: Add the count to the global variable hits in mutual exclusion */
  pthread_mutex_lock(&mutex);
  hits = hits + count;
  pthread_mutex_unlock(&mutex);

  return NULL;
}

void compute(int npoints, int nthreads) {

  hits = 0;
  pthread_mutex_init(&mutex, NULL);

  pthread_t threads[nthreads];
  int points_per_thread[nthreads];

  for (int i=0; i<nthreads; i++){
  
    points_per_thread[i] = npoints / nthreads;

  }

  /* TODO: Launch the threads that will count the points */

  for (int i=0; i < nthreads; i++) {
  
    pthread_create(&threads[i], NULL, thread_function, &points_per_thread[i]);

  }

  /* TODO: Wait for all threads to finish */

  for (int i=0; i<nthreads; i++){
  
    pthread_join(threads[i], NULL);

  }

  /* TODO: print the ratio of points that meet the criteria */

  double pi_estimate = 4.0 * hits / npoints;
  printf("%.8f\n", pi_estimate);

  pthread_mutex_destroy(&mutex);

  /* The following print string can be used to print the calculated value:
   * printf("%.8f\n", VALUE_OF_PI);
   * where VALUE_OF_PI is the floating-point value to be printed.
   */
}
