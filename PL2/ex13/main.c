#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <time.h>

const int NUM_OF_PIECES = 1000;
const int M1_PIECES = 5;
const int M2_PIECES = 5;
const int M3_PIECES = 10;
const int M4_PIECES = 100;

void M1(int sender[2]){
	if(fork() == 0){
		close(sender[0]);
		for (int i = 1; i <= NUM_OF_PIECES; i++)
		{
			if(i % M1_PIECES == 0){
				write(sender[1], &M1_PIECES, sizeof(int));
				printf("M1 cut %d pieces and tranfered them to M2\n\n", M1_PIECES);
			}
		}
		close(sender[1]);
		exit(0);
	}
}

void M2(int reciever[2],int sender[2]){
	if(fork() == 0){
		close(reciever[1]);
		close(sender[0]);
		int pieces_total = 0;
		int pieces;
		while(read(reciever[0], &pieces, sizeof(int))){
			printf("M2 recieved %d pieces from M1\n", M1_PIECES);
			pieces_total += pieces;
			if(pieces_total % M2_PIECES == 0){
				write(sender[1], &pieces_total, sizeof(int));
				printf("M3 folded %d pieces and tranfered them to M3\n\n", M2_PIECES);
				pieces_total = 0;
			}
		}
		close(reciever[0]);
		close(sender[1]);
		exit(0);
	}
}

void M3(int reciever[2],int sender[2]){
	if(fork() == 0){
		close(reciever[1]);
		close(sender[0]);
		int pieces_total = 0;
		int pieces;
		while(read(reciever[0], &pieces, sizeof(int))){
			printf("M3 recieved %d pieces from M2\n", M2_PIECES);
			pieces_total += pieces;
			if(pieces_total % M3_PIECES == 0){
				write(sender[1], &pieces_total, sizeof(int));
				printf("M3 welded %d pieces and tranfered them to M4\n\n", M3_PIECES);
				pieces_total = 0;
			}
		}
		close(reciever[0]);
		close(sender[1]);
		exit(0);
	}
}

void M4(int reciever[2],int sender[2]){
	if(fork() == 0){
		close(reciever[1]);
		close(sender[0]);
		int pieces_total = 0;
		int pieces;
		while(read(reciever[0], &pieces, sizeof(int))){
			printf("M4 recieved %d pieces from M3\n", M3_PIECES);
			pieces_total += pieces;
			if(pieces_total % M4_PIECES == 0){
				write(sender[1], &pieces_total, sizeof(int));
				printf("M4 packed %d pieces and tranfered them to inventory\n\n", M4_PIECES);
				pieces_total = 0;
			}
		}
		close(reciever[0]);
		close(sender[1]);
		exit(0);
	}
	
}

int main() {
   int fd[4][2];
   
   for(int i = 0; i < 4; i++){
		if(pipe(fd[i]) == -1){
			perror("Pipe failed");
			return 1;
		}
	}
	
	M1(fd[0]);
	M2(fd[0], fd[1]);
	M3(fd[1], fd[2]);
	M4(fd[2], fd[3]);
	
	int inventory = 0;
	int pieces;
	close(fd[3][1]);
	while(inventory != NUM_OF_PIECES){
		read(fd[3][0], &pieces, sizeof(int));
		inventory += pieces;
	}
	close(fd[3][0]);
	printf("Inventory is full\n");
}
