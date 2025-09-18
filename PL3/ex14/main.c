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
    int number[10];
    int elements;
    int next_space;
    int next_read;
} Shared_data;

int main(){
	
	int data_size = sizeof(Shared_data);
	int fd = shm_open("/shared14", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR);
	
	ftruncate(fd, data_size);

	Shared_data *shared_data = (Shared_data *)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
	
	shared_data->elements = 0;
	shared_data->next_space = 0;
	shared_data->next_read = 0;
	
	
	pid_t pid = fork();
	
	if(pid > 0){
		
		int values = 0;
		
		while (values != 30){
			if(shared_data->elements != 10){
				
				shared_data->number[shared_data->next_space] = (values * 10) + 10;
				shared_data->next_space = (shared_data->next_space + 1) % 10;
				shared_data->elements++;
				values++;
			}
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
   
	
		
		
	
	int values = 0;
	while (values != 30){
		if(shared_data->elements != 0){
				printf("Value %d: %d\n", values+1, shared_data->number[shared_data->next_read]);
				shared_data->next_read = (shared_data->next_read + 1) % 10;
				shared_data->elements--;
				values++;
		}
	}
		
		
	if (munmap((void *)shared_data, data_size) < 0) {
		printf("Error at munmap()!\n");
		exit(EXIT_FAILURE);
	}
	
	if (close(fd) < 0) {
		printf("Error at close()!\n");
		exit(EXIT_FAILURE);
	}

	if (shm_unlink("/shared14") < 0) {
		printf("Error at shm_unlink()!\n");
		exit(EXIT_FAILURE);
	} 
 
	return 0;
	
}
