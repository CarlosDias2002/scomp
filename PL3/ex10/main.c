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
} Shared_data;

double processes(int num){
	
	int array[1000];
    srand(getppid());
    
    for(int i = 0; i < 1000; i++){
		array[i] = rand() % 1001;
	}
	
	int data_size = sizeof(Shared_data);
	int fd = shm_open("/shared10", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR);
	
	ftruncate(fd, data_size);

	Shared_data *shared_data = (Shared_data *)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
	
	clock_t t1;
	t1 = clock();
	
	for(int i = 0; i < num; i++){
		pid_t pid = fork();
	
		if(pid > 0){
			int max = 0;
			
			for (int j = i * (1000/num); j < (i+1) * (1000/num); j++){
				if(max < array[j])
					max = array[j];
			}
			
			shared_data->number[i] = max;
		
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
    
	} 
		
		
	
	for(int i = 0; i < num; i++){
		wait(NULL);
	} 
	
	int max = 0;
	for(int i = 0; i < num; i++){
		if(max < shared_data->number[i])
				max = shared_data->number[i];
	} 
	
	t1 = clock() - t1;
	double time_taken = ((double)t1)/CLOCKS_PER_SEC; // in seconds
		
	if (munmap((void *)shared_data, data_size) < 0) {
		printf("Error at munmap()!\n");
		exit(EXIT_FAILURE);
	}
	
	if (close(fd) < 0) {
		printf("Error at close()!\n");
		exit(EXIT_FAILURE);
	}

	if (shm_unlink("/shared10") < 0) {
		printf("Error at shm_unlink()!\n");
		exit(EXIT_FAILURE);
	} 
 
	return time_taken;
	
}


int main(){
	
	double minTime = 999999;
	int procNum = 0;
	
	for (int i = 1; i <= 20; i++)
	{
		
		double time_taken = processes(i);
		
		
		
		printf("%d processes take %f seconds\n", i, time_taken);
		
		if(minTime > time_taken){
			minTime = time_taken;
			procNum = i;
		}
	}
	
	printf("The best amount of precesses is %d\n", procNum);
	
}

