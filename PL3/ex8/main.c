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
    int number;
} Shared_data;

int main(){
	
	int data_size = sizeof(Shared_data);
	int fd = shm_open("/shared8", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR);
	
	ftruncate(fd, data_size);

	Shared_data *shared_data = (Shared_data *)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
	
	shared_data->number = 100;
	
	pid_t pid = fork();
	
	
	
	if(pid > 0){
    
		
		
		for (int i = 0; i < 1000000; i++){
			shared_data->number++;
			shared_data->number--;
		}
		
		wait(NULL);
		printf("Number : %d\n", shared_data->number);
		
		if (munmap((void *)shared_data, data_size) < 0) {
			printf("Error at munmap()!\n");
			exit(EXIT_FAILURE);
		}
	
		if (close(fd) < 0) {
			printf("Error at close()!\n");
			exit(EXIT_FAILURE);
		}

		if (shm_unlink("/shared8") < 0) {
			printf("Error at shm_unlink()!\n");
			exit(EXIT_FAILURE);
		} 
	} else {
		
		
    
		for (int i = 0; i < 1000000; i++){
			shared_data->number++;
			shared_data->number--;
		}
		
		if (munmap((void *)shared_data, data_size) < 0) {
			printf("Error at munmap()!\n");
			exit(EXIT_FAILURE);
		}

		if (close(fd) < 0) {
			printf("Error at close()!\n");
			exit(EXIT_FAILURE);
		}
		
		exit(0);
	}		
 
	return 0;
	
}
