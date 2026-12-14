// 3.19
//  Write a C program called time.c that determines the amount of time
// necessary to run a command from the command line. This program will
// be run as "./time <command>" and will report the amount of elapsed
// time to run the specified command. This will involve using fork() and
// exec() functions, as well as the gettimeofday() function to deter-
// mine the elapsed time. It will also require the use of two different IPC
// mechanisms.
// The general strategy is to fork a child process that will execute the
// specified command. However, before the child executes the command,
// it will record a timestamp of the current time (which we term “starting
// time”). The parent process will wait for the child process to terminate.
// Once the child terminates, the parent will record the current timestamp
// for the ending time. The difference between the starting and ending
// times represents the elapsed time to execute the command. The example
// output below reports the amount of time to run the command ls :
// ./timetime.c
// time
// ls
// Elapsed time: 0.25422
// As the parent and child are separate processes, they will need to
// arrange how the starting time will be shared between them. You will
// write two versions of this program, each representing a different method
// of IPC.
// P-9
//  Chapter 3 Processes
// The first version will have the child process write the starting time to
// a region of shared memory before it calls exec(). After the child process
// terminates, the parent will read the starting time from shared memory.
// Refer to Section 3.7.1 for details using POSIX shared memory. In that
// section, there are separate programs for the producer and consumer. As
// the solution to this problem requires only a single program, the region
// of shared memory can be established before the child process is forked,
// allowing both the parent and child processes access to the region of
// shared memory.
// The second version will use a pipe. The child will write the starting
// time to the pipe, and the parent will read from it following the termina-
// tion of the child process.
// You will use the gettimeofday() function to record the current
// timestamp. This function is passed a pointer to a struct timeval
// object, which contains two members: tv sec and t usec. These repre-
// sent the number of elapsved seconds and microseconds since January 1,
// 1970 (known as the UNIX EPOCH). The following code sample illustrates
// how this function can be used:
// struct timeval current;
// gettimeofday(&current,NULL);
// // current.tv sec represents seconds
// // current.tv usec represents microseconds
// 3.20
// For IPC between the child and parent processes, the contents of the
// shared memory pointer can be assigned the struct timeval repre-
// senting the starting time. When pipes are used, a pointer to a struct
// timeval can be written to—and read from—the pipe.

// #include <_timeval.h>
// #include <process.h>
//
//

     // void *mmap(void *addr, size_t len, int prot, int flags,
     //     int fildes, off_t off);
     //

// #include <process.h>
#include <sys/stat.h>        /* For mode constants */

#include <fcntl.h>           /* For O_* constants */
#include <sys/wait.h>
#include <time.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
struct timeval tv0;
struct timeval tv1;

int main(int argc, char* argv[]) { 
    // int child = fork();
    // if (child == 0) {
    //     gettimeofday(&tv0,NULL);
    //     execvp(argv[1],NULL);
    // } else  {
    //     gettimeofday(&tv1,NULL);
    //
    //     struct timeval tvf;
    //     tvf.tv_sec = tv1.tv_sec - tv0.tv_sec;
    //     tvf.tv_usec = tv1.tv_usec - tv0.tv_usec;
    //     printf("Elapsed time: %f s\n" ,(double)(tvf.tv_sec + tvf.tv_usec / 1000000.0));
    // }
    // return 0;

    const size_t file_size = sizeof(struct timeval);
    const char* name = "/TIMER";
    int shm_fd;
    struct timeval* ptr;

    shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, file_size);

    ptr =(struct timeval*)mmap(0,file_size, PROT_WRITE | PROT_READ, MAP_SHARED, shm_fd, 0);




    
    struct timeval tvP;
    struct timeval tvF;
    int child = fork();
    if(child == 0) {
        gettimeofday(ptr, NULL );
        execvp(argv[1], &argv[1]);
        perror("exit");

    } else {
        wait(NULL);
        gettimeofday(&tvP, NULL );
        tvF.tv_sec = tvP.tv_sec - ptr->tv_sec;
        tvF.tv_usec = tvP.tv_usec  - ptr->tv_usec;
        printf("Elapsed time: %f s\n" ,(double)(tvF.tv_sec + tvF.tv_usec / 1000000.0));

        
    } 

}
