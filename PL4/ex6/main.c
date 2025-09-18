/**
 *  è usado o padrao de exclusao mutua pois so pode haver um unico processo a escrever para a consola de cada vez
 * 
 * é criado dois semaforo que é inicializados com o valor 0 e 1
 * o child não precisa de esperar pelo semaforo pelo que quando acaba abre o semaforo para o parent
 * Apos escrever na consola a sua mensagem o filho espera pela confirmação que o pai escreveu a sua parte
 * o parent escreve a sua parte na consola e manda  sinal para o child que ja acabou esperando outro sinal
 * isto é repetido 15 vezes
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

int main(){
    sem_t *sem_child;
    sem_t *sem_parent;

    if (((sem_child = sem_open("/ex601", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED) || ((sem_parent = sem_open("/ex602", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED))
    {
        perror("Error in sem_open()");
        exit(1);
    }

	
	if (fork() == 0){
			
		for (int i = 0; i < 15; i++){
			sem_wait(sem_child);
				
			puts("I'm the child");
				
			sem_post(sem_parent);
		}
			
		sem_close(sem_parent);
		sem_close(sem_child);

		exit(EXIT_SUCCESS);
			
	} 
	
	for (int i = 0; i < 15; i++){	
		sem_wait(sem_parent);
    
		puts("I'm the father");
			
		sem_post(sem_child);
	}
	
	
	sem_close(sem_parent);
	sem_close(sem_child);
    sem_unlink("/ex601");
    sem_unlink("/ex602");

    return 0;
}
