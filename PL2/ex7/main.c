#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>

//Reading = 0
//Writing = 1

int main(){
	const int size = 1000;
	int vec1[size];
	int vec2[size];
	
	for(int i=0; i<size; i++){
		vec1[i] = i+1;
		vec2[i] = i+1;
	}
	
	int fd[5][2];
	
	for(int i=0; i<size; i++){
		if(pipe(fd[i]) == -1){
			perror("Pipe failed");
			return 1;
		}
		if(fork() == 0){
			close(fd[i][0]);
			int tmp;
			for(int j = 200 * i; j < 200 * (i+1); j++){
				tmp= vec1[j] + vec2[j];
				write(fd[i][1], &tmp, sizeof(tmp));
			}
			close(fd[i][1]);
			exit(0);
		}
	}
    
    int result[size];
    int total = 0;
	for(int i = 0; i < 5; i++){
		close(fd[i][1]);
		for (int j = 200 * i; j < 200 * (i+1); j++){
			read(fd[i][0], &result[j], sizeof(result[j]));
			total += result[j];
			printf("Tmp = %d\n", result[j]);
		}
		close(fd[i][0]);
	}
	printf("Total = %d\n", total);
	
	return 0;
}
