#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <semaphore.h>

#define CAPACITY 200

typedef struct
{
    int occupancy;
    int leaving;
    int entering;
} shared_data_type;

int main()
{

    shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex1100", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    shared_data->occupancy = 250;
    shared_data->leaving = 250;
    shared_data->entering = 250;
    
    sem_t *sem[3];
	char names[3][15];
	
	for (int i = 0; i < 3; i++)
	{
		sprintf(names[i], "/sem110%d",i);
		
		if ((sem[i] = sem_open(names[i], O_CREAT | O_EXCL, 0644,1)) == SEM_FAILED) {
			perror("Error in sem_open()");
			exit(1);
		}
	}

	for (int i = 0; i < 500; i++)
	{
		if(fork() == 0){
			if(i%2 == 0){
				int counter = 0;
				sem_wait(sem[i%3]);
				if(shared_data->occupancy >= CAPACITY && shared_data->leaving > 0)
					sem_post(sem[i%3]);
				else if(shared_data->occupancy >= CAPACITY && shared_data->leaving == 0){
					if(counter == 3)
						sem_post(sem[i%3]);
					else{ 
						sem_post(sem[i%3]);
						exit(0);
					}
				}else{
					usleep(20 * 1000);
					printf("Passenger %d has entered the train using door %d\n", i, i%3 + 1);
					shared_data->occupancy++;
					shared_data->entering--;
					sem_post(sem[i%3]);
				}
			}
			if(i%2 == 1){
				sem_wait(sem[i%3]);
				usleep(20 * 1000);
				printf("Passenger %d has left the train using door %d\n", i,  i%3 + 1);
				shared_data->occupancy--;
				shared_data->leaving--;
				sem_post(sem[i%3]);
			}
			exit(0);
		}
		
	}
    
    for (int i = 0; i < 500; i++){
        wait(NULL);
    }
    
    printf("There were %d people left waiting for a seat\n", shared_data->entering);
    
    munmap(shared_data, size);
    close(fd);
    shm_unlink("/ex1100");
    

    
    for (int i = 0; i < 3; i++)
	{
		sem_close(sem[i]);
		sem_unlink(names[i]);
	}

    return 0;
}
