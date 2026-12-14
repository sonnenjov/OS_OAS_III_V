
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// SYNTAX ->  int execv(const char *path, char *const argv[]);

int main() {

    char *args[] = {"./EXEC", NULL};
    execvp(args[0],args);



    printf("Ending-----");
    return 0;
}
