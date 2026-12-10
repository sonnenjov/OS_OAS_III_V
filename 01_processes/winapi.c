#include <minwinbase.h>
#include <processthreadsapi.h>
#include <windows.h> 
#include <stdio.h>


int main(VOID) {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi,sizeof(pi));

    if(!CreateProcess(NULL, "C:\\WINDOWS\\system32\\mspaint.exe", NULL,NULL,FALSE,0,NULL,NULL,&si,&pi))
    {
        fprintf(stderr, "Create process failed");
        return -1;
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    printf("Child Complete");
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}
