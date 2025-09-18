#include <stdio.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

#define ARRAY_SIZE 1000
int main (){
    int numbers[ARRAY_SIZE];/* array to lookup */
    int n;/* the number to find */
    time_t t;/*  needed  to  init.  therandom  number  generator  (RNG) */
    
    int i;
    
    /* intializes RNG (srand():stdlib.h; time(): time.h) */
    srand ((unsigned) time (&t));
    
    /* initialize array with random numbers (rand(): stdlib.h) */
    for (i = 0; i < ARRAY_SIZE; i++){
        numbers[i] = rand () % 1000;
    }
    
    /* initialize n */  
    n = rand () % 1000;
    
    int conta = 0;
    pid_t pid = fork();
    
    if(pid == 0){
        for(i = 0; i< ARRAY_SIZE/2; i++){
            if(numbers[i] == n){
				conta++;
			}
		}
        exit(conta);
    }
    
    for(i=ARRAY_SIZE/2; i<ARRAY_SIZE;i++){
        if(numbers[i] == n){
			conta++;
		}
    }
    
    int status;
    waitpid(pid, &status, 0);
    
    if (WIFEXITED(status)){
		conta += WEXITSTATUS(status);
    }
    
    printf("Number %d appears %d times\n",n, conta); 
    return 0;
}
