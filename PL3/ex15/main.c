#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <time.h>

typedef struct {
    int number[10];
    int elements;
    int next_space;
    int next_read;
} Shared_data;

int main(){		
	
	int fd[2][2];
	
	if(pipe(fd[0]) == -1 || pipe(fd[1]) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	pid_t pid = fork();
	
	if(pid > 0){
		
		int values = 0;
		
		Shared_data shared_data;
		shared_data.elements = 0;
		shared_data.next_space = 0;
		shared_data.next_read = 0;
		
		close(fd[0][0]);
		close(fd[1][1]);
		while (values != 30){
			if(shared_data.elements != 10){
				
				shared_data.number[shared_data.next_space] = (values * 10) + 10;
				shared_data.next_space = (shared_data.next_space + 1) % 10;
				shared_data.elements++;
				values++;
				
				write(fd[0][1], &shared_data, sizeof(Shared_data));
				
				read(fd[1][0], &shared_data, sizeof(Shared_data));
			}
		}
		
		close(fd[0][1]);
		close(fd[1][0]);
		exit(0);
	}
   
	
		
		
	
	int values = 0;
	
	Shared_data shared_data;
	
	close(fd[0][1]);
	close(fd[1][0]);
	
	while (values != 30){
		
		read(fd[0][0], &shared_data, sizeof(Shared_data));
		
		if(shared_data.elements != 0){
			printf("Value %d: %d\n", values+1, shared_data.number[shared_data.next_read]);
			shared_data.next_read = (shared_data.next_read + 1) % 10;
			shared_data.elements--;
			values++;
			
			write(fd[1][1], &shared_data, sizeof(Shared_data));
			
		}
	}		
 
	close(fd[0][0]);
	close(fd[1][1]);
	return 0;
	
}
