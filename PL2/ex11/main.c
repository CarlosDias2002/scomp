#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>

//Reading = 0
//Writing = 1

int main(){
	const int children = 5;
	const int pipes = 6;
	
	int fd[pipes][2];
	
	for(int i = 0; i < pipes; i++){
        if(pipe(fd[i]) == -1){
			perror("Pipe failed");
            return 1;
        }
    }

    int received;
    int generated;
    time_t t;
    for(int i = 0; i < children; i++){
		if(fork() == 0){
			close(fd[i][1]);
			srand((unsigned) time(&t) ^ getpid());
			generated = rand() % 501;
			read(fd[i][0], &received, sizeof(int));
            printf("Process: %d\n", getpid());
            printf("Generated Number: %d\n", generated);
            close(fd[i][0]);
			close(fd[i+1][0]);
            if(generated > received){
				write(fd[i+1][1], &generated, sizeof(int));  
			}else{
				write(fd[i+1][1], &received, sizeof(int));
			}	
			close(fd[i+1][1]);
			exit(0);
		}
	}
	
	close(fd[0][0]);
	srand((unsigned) time(&t) ^ getpid());
	generated = rand() % 501;
    printf("Process: %d", getpid());
    printf("Generated Number: %d\n", generated);
	write(fd[0][1], &generated, sizeof(int));
	close(fd[0][1]);
	close(fd[5][1]);
	read(fd[5][0], &generated, sizeof(int));
	close(fd[5][0]);
	printf("Greatest number is %d\n", generated);
	return 0;
}
