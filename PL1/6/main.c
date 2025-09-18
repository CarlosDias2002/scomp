#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

int main() {
	pid_t pid[4];
	int status;
	pid_t parent = getpid();

	for (int i = 0; i < 4; i++) {
		pid[i] = fork();
		if (pid[i] == 0) {
			
			//Makes the processes sleep, for demonstration the odd processes sleep for longer
			if(getpid() %2 == 0)
				sleep(1);  //For demonstration proposes
			else
				sleep(10); //For demonstration proposes
				
			printf("%d\n", getpid());
				
			break;
		}
	}

	for (int i = 0; i < 4; i++){
		//If statements sees if the process is odd and if the process running it is the parent process
		if(parent == getpid() && pid[i] % 2 == 0){
			pid_t pid2 = waitpid(pid[i],&status,0);
			if(WIFEXITED(status))
				printf("The parent process waited for the child process %d with the pid %d\n", i,  pid2);
		} 
	}
	
	return 0;
}



