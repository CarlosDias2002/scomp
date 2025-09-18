#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

volatile sig_atomic_t successfull = 0;
volatile sig_atomic_t sig_num = 0;



int simula1(){
	srand(getpid());
	return rand() % 2;
}

void simula2(){
	srand(getpid());
	if(rand() % 2)
		kill(getppid(), SIGUSR1);
	else
		kill(getppid(), SIGUSR2);
	exit(0);
}

void handle_SIGUSR(int signo){
	switch(signo){
		case 10: 
			successfull++;
			sig_num++;
			break;
		case 11:
			simula2();
			break;
		case 12:
			sig_num++;
			break;
	}
	
}

int main() {
	struct sigaction act;
	
	memset(&act, 0, sizeof(struct sigaction));
	sigemptyset(&act.sa_mask); /* No signals blocked */
	
	act.sa_handler = handle_SIGUSR;
	act.sa_flags = 1;
	sigaction(SIGUSR1, &act, NULL);
	sigaction(SIGUSR2, &act, NULL);
	sigaction(SIGSEGV, &act, NULL);
	
	int pid[50];
	
	for (int i = 0; i < 50; i++)
	{
		pid[i] = fork();
		if(pid[i] == 0){
			if(simula1()){
				kill(getppid(), SIGUSR1);
			}else{
				kill(getppid(), SIGUSR2);
			}
			while(1);
		}
	}
	
	while(sig_num < 25)
		
	if(successfull != 0){
		for (int i = 0; i < 50; i++)
		{
			kill(pid[i], SIGSEGV);
			waitpid(pid[i], NULL, 0);
		} 
		printf("Every Process finished. Total num of simulations run %d; %d of those being successfull\n", sig_num, successfull);
	} else {
		for (int i = 0; i < 50; i++)
		{
			kill(pid[i], SIGKILL);
		}
		printf("Killed every process. Total num of simulations run %d\n", sig_num);
	}
}

