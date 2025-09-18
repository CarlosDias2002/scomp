/**
 * è usado o padrao de exclusao mutua pois so pode haver um unico processo a abrir um dado ficheira em qualquer altura
 * 
 *	8 semaforos sao criados cada um deles é especifico de um proceso e so o primeiro processo é iniciado com valor 1
 *  O primeiro processo lẽ o fivheiro e escreve noutro, e no fim muda o semaforo referente ao processo seguinte
 * 	Depois de todos os processos terminarem o processo pai printa todos os numeros no ficheiro criado e apaga-o.
 */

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
#include <semaphore.h>


int main(int argc, char* agrv[]) {
   
	sem_t *sem_input[8];
	char names[8][15];
	
	int value = 1;
	for (int i = 0; i < 8; i++)
	{
		sprintf(names[i], "/sem20%d",i);
		
		if ((sem_input[i] = sem_open(names[i], O_CREAT | O_EXCL, 0644,value)) == SEM_FAILED) {
			perror("Error in sem_open()");
			exit(1);
		}
		
		value = 0;
	}

	
	
	for (int i = 0; i < 8; i++)
	{
		if (fork() == 0)
		{
			
			sem_wait(sem_input[i]);
			int array[200];
			
			FILE *in_file;
			in_file = fopen("Numbers.txt", "r");
			
			
			int number1;
			int j = 0;
			while (fscanf(in_file, " %d", &number1) == 1) {
				array[j] = number1;
				j++;
			}
			
			FILE *out_file;
			out_file = fopen("Output.txt", "a");
				
			for (int j = 0; j < 200; j++)
			{
				fprintf(out_file,"%d ",array[j]);
			}
				
			fclose(in_file);
			fclose(out_file);
			if(i != 7)
				sem_post(sem_input[i+1]);
			
			exit(0);
		}
	}
	
	
	for (int i = 0; i < 8; i++)
	{
		wait(NULL);
	}
	
	FILE *out_file;
	out_file = fopen("Output.txt", "r");
	
	int number1;
	while (fscanf(out_file, " %d", &number1) == 1) {
		printf("%d ",number1);
	}
	
	fclose(out_file);
	remove("Output.txt");
	
	for (int i = 0; i < 8; i++)
	{
		sem_unlink(names[i]);
	}
	
 
	return 0;
	
   
}
