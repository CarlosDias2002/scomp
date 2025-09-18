#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <time.h>

volatile sig_atomic_t USR1_COUNTER = 0;

void handle_signal(int signo){
	sleep(1);
	char msg[80];
	USR1_COUNTER++;
	sprintf(msg, "USR1_COUNTER = %d\n", USR1_COUNTER);
	
	write(STDOUT_FILENO, msg, strlen(msg));
	
	//for(;;){
		//printf("I'm Working\n");
		//sleep(1);
	//}	
}

int main() {
	
	struct sigaction act;
	
	memset(&act, 0, sizeof(struct sigaction));
	//sigfillset(&act.sa_mask); 
	sigemptyset(&act.sa_mask)/* No signals blocked */;
	
	act.sa_handler = handle_signal;
	sigaction(SIGUSR1, &act, NULL);
	
	
	if(fork() == 0){
		for(int i = 0; i < 12; i++){
			struct timespec tim, tim2;
			tim.tv_sec = 0;
			tim.tv_nsec = 10000000;
			nanosleep(&tim , &tim2);
			if(i%2 == 1)
				kill(getppid(), SIGINT);
			else
				kill(getppid(), SIGUSR1);
		}
		
		exit(0);
	}
		
	
	for(;;){
		printf("I Like Signal\n");
		sleep(1);
	}
}


//d) since the program does not acept any other command for 1 sec it will block further sgnal waiting for the first one to finish before handling them
//once the first one end the next one up is sigint which exits the program

//e) in this case one the sigint signal is sent it is handles at the same time as the sigusr1 and end the program before it can do it's instructions
