#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <time.h>

void handle_USR1(int signo){
	char receive[30];
	sigset_t mask;
	sigprocmask(SIG_BLOCK, NULL, &mask);
	sprintf(receive, "Blocked :\n");
    write(STDOUT_FILENO, receive, strlen(receive));
    
    //The only signals unblocked should be kill(9) and stop(19)
    for (int i = 1; i <= 64; i++){
        if(!sigismember(&mask, i) && (i != 33 && i != 32)){
            sprintf(receive, "Unblocked signal %d\n", i);
            write(STDOUT_FILENO, receive, strlen(receive));
        }
    }
}

int main() {
    struct sigaction act;
    memset(&act, 0, sizeof(struct sigaction));
    sigfillset(&act.sa_mask); /* All signals blocked */
    
    act.sa_handler = handle_USR1;
    act.sa_flags = 1;
    sigaction(SIGUSR1, &act, NULL);

    for(;;){
        printf("I Like Signal\n");
        sleep(1);
    }
}
