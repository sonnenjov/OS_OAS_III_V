// #include <process.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {
    int id = fork();
    int n;
    if(id == 0) {
        n=1;

    } else {
        wait(NULL);
        n=6;
    }
    int i;
    for (i=n; i <n+5; i++) {
        printf("%d ", i);
        fflush(stdout);
    }

    // printf("\n");

    return 0;
}
