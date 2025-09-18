/**
 * è usado o padrao de exclusao mutua pois so pode haver um unico processo a escrever na shared memory a qualuer momento
 * 
 *	è criada uma shared memory responsavel por guardar as string que vao ser geradas
 *  é criado um semaforo com valor 1 para deixar passar o primeiro processo 
 * 	o primeiro processo decrementa o valor do semaforo parando todos os outros processos
 * 	este processo preenche a sua localização da memoria ou apaga a ultima mensagem guardada e depois incrementa o semaforo deixando outros processos progredirem
 *  Processos iram progredir enquanto 50 strings nao tiverem sido postas sendo possiveis diferentes processos do mesmo programa intervirem na introdução de strings
 * 	quando todos os fiilhos morrerem o pai printa todas as strings na estrutura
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
    char str[50][80];
    int written;
} shared_data_type;

int main()
{
    
    
    shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex401", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    sem_t *sem;

    if ((sem = sem_open("/ex402", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED)
    {
        perror("Error in sem_open()");
        exit(1);
    }

	while (shared_data->written!=50){
		struct timespec ts;
		clock_gettime(CLOCK_REALTIME, &ts);
		ts.tv_sec += 12;
		if(sem_timedwait(sem, &ts) == -1){
			printf("12 seconds have elapsed. Exiting");
			exit(1);
		}
			
		if (fork() == 0 && shared_data->written!=50){
			srand(getpid());
			if(rand() % 5 != 1){
				printf("Process nº %d Writing from parent %d\n", getpid(), getppid());
				sprintf(shared_data->str[shared_data->written], "I'm the Father - with PID %d", getpid());
				shared_data->written++;
			} else {
				printf("Process nº %d Deleting from parent %d\n", getpid(), getppid());
				strcpy(shared_data->str[shared_data->written - 1], "");
				shared_data->written--;
			}
				
			sleep(1);
					
			sem_post(sem);
				
				
			munmap(shared_data, size);
			close(fd);
			sem_close(sem);
			

			exit(EXIT_SUCCESS);
		}
    
	}
    
    for (int i = 0; i < 50; i++){
        printf("%s\n", shared_data->str[i]);
    }
    
    munmap(shared_data, size);
    close(fd);
    shm_unlink("/ex401");
    
    sem_close(sem);
    sem_unlink("/ex402");

    return 0;
}
