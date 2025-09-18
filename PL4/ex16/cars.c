/**
 * Este exercicio faz uso de uma barreira que é criada sempre que a direção muda
 * 
 * Cria-se 2 semaforos responsaveis por controlar o andamento do carro 
 * Quando um carro se encontra a correr por uma direção todos os outros carros na direção oposta ficam parados
 * Cria-se tambem uma shared memory que conta a quantidade de carros a passar para cada lado tal como a direção 
 * quando todos os carros passarem de um lado para o outro os carros da outra direção sao libertados
 * assim que todos acabarem um semaforo adicional desliga o programa
 * 
 */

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

typedef struct
{
    int direction;
    int going_east;
    int going_west;
} shared_data_type;

int main()
{
    
    
    shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex1601", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    sem_t *sem_right;
    sem_t *sem_left;
    sem_t *sem_finish;

    if ((sem_right = sem_open("/ex1602", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED || (sem_left = sem_open("/ex1603", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED || (sem_finish = sem_open("/ex1604", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED)
    {
        perror("Error in sem_open()");
        exit(1);
    }
    
    shared_data->direction = 2;
    
	for (int i = 0; i < 10; i++)
	{
		if(fork() == 0){
			srand(getpid());
			int direction = rand()%2;
			if(2 == shared_data->direction){
					shared_data->direction = direction;
			}
			if (direction){
				printf("Car going east created with pid = %d\n", getpid());
				
				shared_data->going_east++;
				
				if(direction != shared_data->direction){
					sem_wait(sem_right);
					sem_post(sem_right);
				}
					
				printf("Car with pid = %d started crossing east\n", getpid());
				sleep(10);
				printf("Car with pid = %d finished crossing east\n", getpid());
				
				shared_data->going_east--;
				if(shared_data->going_east == 0 && shared_data->going_west > 0){
					sem_post(sem_left);
					shared_data->direction = direction;
				} else if (shared_data->going_east + shared_data->going_west == 0) 
					sem_post(sem_finish);
			}else{
				printf("Car going west created with pid = %d\n", getpid());
				
				shared_data->going_west++;
				
				if(direction != shared_data->direction){
					sem_wait(sem_left);
					sem_post(sem_left);
				}
					
				printf("Car with pid = %d started crossing west\n", getpid());
				sleep(10);
				printf("Car with pid = %d finished crossing west\n", getpid());
				shared_data->going_west--;
				if(shared_data->going_east > 0 && shared_data->going_west == 0){
					sem_post(sem_right);
					shared_data->direction = direction;
				}
				else if (shared_data->going_east + shared_data->going_west == 0) 
					sem_post(sem_finish);
			}
			exit(0);
		}
		sleep(2);
	}

    return 0;
}
