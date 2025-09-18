#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <fcntl.h>

typedef struct {
    int code;
} Shared_data;

typedef struct {
    int last_code;
} Shm_data;

void pipes(){
	
	clock_t t;
    t = clock();
    
    
    int fd[2];
	
	
	if(pipe(fd) == -1){
		perror("Pipe failed");
		exit(1);
	}
	
	pid_t pid = fork();
	Shared_data data[1000000];
	
	if(pid > 0){
		for (int i = 0; i < 1000000; i++){
			data[i].code = i;
		}
			
		close(fd[0]);
		for (int i = 0; i < 1000000; i++){
			write(fd[1], &data[i], sizeof(Shared_data));
		}
		close(fd[1]);
	} else {
		close(fd[1]);
		for (int i = 0; i < 1000000; i++){
			Shared_data disposable;
			read(fd[0], &disposable, sizeof(Shared_data));
			data[i] = disposable;
		}
		close(fd[0]);
		exit(0);
	}
    
    wait(NULL);
    t = clock() - t;
    double time_taken = ((double)t)/CLOCKS_PER_SEC; // in seconds
  
  
    printf("pipes() took %f seconds to execute \n", time_taken);
	
	
}

void memory(){
	
	clock_t t;
    t = clock();
    
    int data_size = sizeof(Shm_data);
	pid_t pid = fork();
	Shared_data data[1000000];
	
	if(pid > 0){
		int fd = shm_open("/shared6", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR);
    
		ftruncate(fd, data_size);

		Shm_data *shm_data = (Shm_data *)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
		
		for (int i = 0; i < 1000000; i++){
			while(shm_data->last_code < i);
		}
		
		wait(NULL);
		if (munmap((void *)shm_data, data_size) < 0) {
			printf("Error at munmap()!\n");
			exit(EXIT_FAILURE);
		}
	
		if (close(fd) < 0) {
			printf("Error at close()!\n");
			exit(EXIT_FAILURE);
		}

		if (shm_unlink("/shared6") < 0) {
			printf("Error at shm_unlink()!\n");
			exit(EXIT_FAILURE);
		} 
	} else {
		
		for (int i = 0; i < 1000000; i++){
			data[i].code = i;
		}
		
		int fd = shm_open("/shared6", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR);
    
		ftruncate(fd, data_size);

		Shm_data *shm_data = (Shm_data*)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);

		for (int i = 0; i < 1000000; i++)
		{
			shm_data->last_code = data[i].code;
		}
		
		if (munmap((void *)shm_data, data_size) < 0) {
			printf("Error at munmap()!\n");
			exit(EXIT_FAILURE);
		}

		if (close(fd) < 0) {
			printf("Error at close()!\n");
			exit(EXIT_FAILURE);
		}
		
		exit(0);
	}		
    
    
    t = clock() - t;
    double time_taken = ((double)t)/CLOCKS_PER_SEC; // in seconds
  
    printf("memory() took %f seconds to execute \n", time_taken);
	
}

int main(){
	
	pipes();
	memory();
	
}
