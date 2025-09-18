#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

int main() {
	printf("Slow program sleeping for 6 second.\n");
	sleep(6);
	printf("Slow finished\n");
}
