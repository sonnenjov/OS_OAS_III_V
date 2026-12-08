#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(int argc, char* argv[]) {
    pid_t pid;  // storing process identifier 
                pid = fork();     // fork child process

                if (pid < 0) { // error occurred
                        fprintf(stderr, "Fork failed");
                        return 1;

                }
                else if (pid == 0) { // child process
                    execlp("/bin/ls", "ls","-l","-a", NULL);     // execlp(file_name, arg1,arg2,null)
                } else { //parent process
                    wait(NULL);
                    printf("Child Complete");
                }

                return 0;

        
}
