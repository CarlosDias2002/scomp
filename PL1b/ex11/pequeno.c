#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

int main() {
	printf("Quick program sleeping for 3 second.\n");
	sleep(3);
	printf("Quick finished\n");
}

