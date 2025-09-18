/**
 * è usado o padrao de exclusao mutua pois so pode haver um unico processo a escrever na consola a qualquer momento
 *
 * Cria-se uma shared mememory para guardar uma variavel que vai guardar uma variavel que sabe qual a diferença entre os S e os C escritos
 * Cria-se tambem dois semaforos reponsaveis por manter os o fluxo de ambos os processos
 * Cria-se um  um loop por processo que vai escrever a sua letra
 * Quando a variavel de diferença se tornar -2 ou 2 o processo passa e espera que o outro programa envie uma confirmação pelo semaforo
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
    int diff;
} shared_data_type;

int main()
{

	shm_unlink("/ex801");
	sem_unlink("/ex802");
    sem_unlink("/ex803");
    shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex801", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    shared_data->diff = 0;
    
    sem_t *sem_s;
    sem_t *sem_c;

    if ((sem_s = sem_open("/ex802", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED || (sem_c = sem_open("/ex803", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED)
    {
        perror("Error in sem_open()");
        exit(1);
    }

    if (fork() > 0){
		while(1){
			sem_wait(sem_s);
			while (shared_data->diff < 1){
				printf("S");
				fflush(stdout);
				shared_data->diff += 1;
				sem_post(sem_c);
			}	
		}
        
    } else {
		while(1){
			sem_wait(sem_c);
			while (shared_data->diff > -1){
				printf("C");
				fflush(stdout);
				shared_data->diff -= 1;
				sem_post(sem_s);
			}
		}
        exit(0);
	}
    return 0;
}
