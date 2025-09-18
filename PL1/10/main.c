#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <sys/wait.h>

#define ARRAY_SIZE 2000


int main (){
    int numbers[ARRAY_SIZE]; /* array to lookup */
    int n; /* the number to find */
    time_t t; /* needed to init. the random number generator (RNG)*/

    int i;

    /* intializes RNG (srand():stdlib.h; time(): time.h) */
    srand ((unsigned) time (&t));

    /* initialize array with random numbers (rand(): stdlib.h) */
    for (i = 0; i < ARRAY_SIZE; i++){
        numbers[i] = rand () % 100;
	}

	
	n = rand () % 100;

     //creates 10 forks that each check their own partition
    for(int i = 0; i < 10; i++){
		if(fork() == 0){
			for(int j = 200 * i; j < 200 *(i+ 1)-1; j++){
				if(numbers[j] == n){
					exit(j - 200*i);
				}	
			}
			exit(255);
		}
	}
	
	int status;
	for(int i = 0; i < 10; i++){
		wait(&status);
		if(WIFEXITED(status))
			printf("Number found in index %d\n", WEXITSTATUS(status));
	}
	
	return 0;
}





