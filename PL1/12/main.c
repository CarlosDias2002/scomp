#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <sys/wait.h>

int spawn_childs(int n){
	
	//Creates child prosses and returns their number of creation
	
	for (int i = 0; i < n; i++)
	{
		if(fork() == 0){
			return i + 1;
		}
	}
	
	return 0;
	
}


int main (){
    int n_proc = spawn_childs(6);
    	//the variable stores the number of the created process
    
    if (n_proc != 0){
		exit(2 * n_proc);
	}
	
	int status;
	for(int i = 0; i < 6; i++){
		wait(&status);
		if(WIFEXITED(status))
			printf("Child exited with value %d\n", WEXITSTATUS(status));
	}
	return 0;
}





