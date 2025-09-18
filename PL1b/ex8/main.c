#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>


volatile sig_atomic_t n_proc = 5;

void handle_USR1(int signo){
	n_proc--;
}

int main() {
	
	struct sigaction act;
	
	memset(&act, 0, sizeof(struct sigaction));
	sigemptyset(&act.sa_mask); /* No signals blocked */
	
	act.sa_handler = handle_USR1;
	act.sa_flags = 1;
	sigaction(SIGUSR1, &act, NULL);
	
	
	for(int i = 0;i < 5;i++){
		pid_t pid = fork();
		if(pid == 0){
			for (int j = i*200; j <= (i+5)*200; j++)
			{
				printf("%d\n", j);
			}
			kill(getppid(), SIGUSR1);
			exit(0);
		}
	}
	
	while(n_proc != 0){
		printf("%d childs are still alive\n", n_proc);
		pause();
	}
	
	printf("No child survived\n");
	return 0;
}

