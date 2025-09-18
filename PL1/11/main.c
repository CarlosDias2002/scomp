#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define ARRAY_SIZE 1000
#define NR_CHILDREN 5


int main(){
	int numbers[ARRAY_SIZE];
	time_t t;
    srand ((unsigned) time (&t));

    for (int i = 0; i < ARRAY_SIZE; i++){
        numbers[i] = rand () % 256;
    }
    
    //obtains max value from array
    for(int i = 0; i < NR_CHILDREN; i++){
		if(fork() == 0){
			int max = 0;
			for(int j = ARRAY_SIZE/5 * i; j < (ARRAY_SIZE/5) * (i+ 1)-1; j++){
				 if(numbers[j] > max){
					 max = numbers[j];
				 }
			 }
			 exit(max);
		}
    }
    
    int status;
    int max_value = 0;
    for(int i = 0; i < NR_CHILDREN; i++){
        wait(&status);
        if(WIFEXITED(status) && WEXITSTATUS(status) > max_value)
            max_value = WEXITSTATUS(status);
    }
   
    int result[ARRAY_SIZE];

    if(fork() == 0){
		for(int i = 0; i < ARRAY_SIZE/2; i++){
			result[i] = ((int) numbers[i]/max_value)*100;
			exit(0);
		}
    }else{
        for(int i = ARRAY_SIZE/2; i < ARRAY_SIZE; i++){
            result[i] = ((int) numbers[i]/max_value)*100;
		}
    }

    wait(NULL);
    for(int i = 0; i < ARRAY_SIZE; i++){
        printf("%d\n", result[i]);
	}

    return 0;
}
