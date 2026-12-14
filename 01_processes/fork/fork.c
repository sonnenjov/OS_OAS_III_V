
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>


int main() {
    int x=1;
    pid_t pid;
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(-1);

    } else if (pid == 0) {
        printf("Hello from the child and x: %d ! %ld\n", ++x, (long)getpid());

    } else {
        printf("Hello from parent and x: %d ! %ld\n", --x,(long)getpid());
    }
    return 0;
}
