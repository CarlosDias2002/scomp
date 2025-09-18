#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <time.h>

int main(){
	
    
	int up[2];
	int down[2];
	
	if(pipe(up) == -1 || pipe(down) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	if(fork() == 0){
		close(up[1]);
		close(down[0]);
		srand(getpid());
		int send;
		int round = 1;
		read(up[0], &send, sizeof(int));
		while(send == 1){
			int guess = rand() % 5 +1;
			write(down[1], &guess, sizeof(int));
			
			int carteira;
			read(up[0], &carteira, sizeof(int));
			
			printf("Round %d, credit value : %d\n", round++, carteira);
			read(up[0], &send, sizeof(int));
		}
		close(up[0]);
		close(down[1]);
	} else {
		
		int carteira = 20;
		int send = 1;
		srand(getpid());
		close(up[0]);
		close(down[1]);
		
		while(carteira > 0){
			write(up[1], &send, sizeof(int));
			
			int num = rand()%5 +1;
			int guess;
			read(down[0], &guess, sizeof(int));
			
			if(guess == num) 
				carteira +=10;
			else
				carteira -= 5;
			write(up[1], &carteira, sizeof(int));
		}
		
		send = 0;
		write(up[1], &send, sizeof(int));
		close(up[1]);
		close(down[0]);
	}
	return 0;
}
