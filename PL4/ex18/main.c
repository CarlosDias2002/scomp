/**
 * Este exercicio faz uso de exclusão mutua
 * 
 * Cria-se 3 processos cada um com um semaforo especifico
 * quando o processo 1 acaba liberta o semaforo do processo 3 que reve o maior elemento e depois enviao devolta para o processo 2
 * quando o processo 2 dois acaba abre o semaforo do processo 3 que volta a abrir o semaforo para o processo 1
 * quando todos os processos acabarem o array e o valor maximo sao escritos no ecra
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
    int numbers[10000];
    int final[5000];
    int elements;
    int biggest;
} shared_data_type;

int main()
{

   shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex1801", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    sem_t *sem_p1;
    sem_t *sem_p2;
    sem_t *sem_p3;

    if ((sem_p1 = sem_open("/ex1802", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED || (sem_p2 = sem_open("/ex1803", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED || (sem_p3 = sem_open("/ex1804", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED)
    {
        perror("Error in sem_open()");
        exit(1);
    }
    
    
    srand(getpid());
    shared_data->elements = 0;
    shared_data->biggest = 0;
    
   for (int i = 0; i < 10000; i++)
   { 
	   shared_data->numbers[i] = (rand() % 5000) + 1;
   }

	for (int i = 0; i < 3; i++)
	{
		if(fork() == 0){
			
			if (i == 0){
				while(1){
					sem_wait(sem_p1);
					
					shared_data->final[shared_data->elements] = shared_data->numbers[shared_data->elements * 2] * shared_data->numbers[shared_data->elements * 2 + 1];
					shared_data->elements++;
					
					sem_post(sem_p3);
					
					if(shared_data->elements == 4999)
						exit(0);
				}
			}
			
			
			if (i == 1){
				while(1){
					sem_wait(sem_p2);
					
					shared_data->final[shared_data->elements] = shared_data->numbers[shared_data->elements * 2] * shared_data->numbers[shared_data->elements * 2 + 1];
					shared_data->elements++;
					
					sem_post(sem_p3);
					
					if(shared_data->elements == 5000)
						exit(0);
				}
			}
			
			
			if (i == 2){
				while(1){
					sem_wait(sem_p3);
					
					if(shared_data->final[shared_data->elements - 1] > shared_data->biggest){
						printf("New biggest Number - %d\n", shared_data->final[shared_data->elements -1]);
						shared_data->biggest = shared_data->final[shared_data->elements-1];
					}
					
					if(shared_data->elements % 2)
						sem_post(sem_p2);
					else
						sem_post(sem_p1);
					
					if(shared_data->elements == 5000)
						exit(0);
				}
			}
		}
	}
	
	for (int i = 0; i < 3; i++){
		wait(NULL);
	}
    
    for(int i = 0; i < shared_data->elements; i++)
		printf("%d - ",shared_data->final[i]);
		
	printf("\n Maximum value = %d\n",shared_data->biggest);
    
    munmap(shared_data, size);
    close(fd);
    shm_unlink("/ex1801");
    
    sem_close(sem_p1);
    sem_unlink("/ex1802");
    sem_close(sem_p2);
    sem_unlink("/ex1803");
    sem_close(sem_p3);
    sem_unlink("/ex1804");

    return 0;
}
