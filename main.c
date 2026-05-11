                                                               
                                                 
                                   
  
                                                             
                                                                 
                                                                  

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

#include "common.h"
#include "controller.h"
#include "output.h"

                                                                   
#define _RST   ""
#define _BOLD  ""
#define _DIM   ""
#define _BRED  ""
#define _BGRN  ""
#define _BYLW  ""
#define _BBLU  ""
#define _BCYN  ""
#define _BWHT  ""
#define _MAG   ""

                                                                    
volatile sig_atomic_t running = 1;

                                                                    
static void handle_sigint(int sig)
{
    (void)sig;
    running = 0;
    write(STDOUT_FILENO,
          _BRED "\n[SIG] SIGINT received. Stopping simulation...\n" _RST,
          strlen(_BRED "\n[SIG] SIGINT received. Stopping simulation...\n" _RST));
}

                                                                    
static void print_banner(void)
{
    printf("\n=== OS PROJECT - SPRING 2026 ===\n");
    printf("Two Intersections: F10 & F11\n\n");
}

                                                                    
static void print_shutdown(void)
{
    printf("\n=== SIMULATION ENDED CLEANLY ===\n");
    printf("[OK] Both intersection processes exited\n");
    printf("[OK] All pipes closed\n");
    printf("[OK] Parent process exiting\n\n");
}

                                                                 
          
                                                                    
int main(void)
{
    print_banner();

                                                                  
    signal(SIGINT, handle_sigint);

                                                                   
    int pipe_f10_to_f11[2];                                     
    int pipe_f11_to_f10[2];                                     

    if (pipe(pipe_f10_to_f11) == -1 || pipe(pipe_f11_to_f10) == -1) {
        perror("[MAIN] pipe() failed");
        return 1;
    }

    debug_log("[MAIN] Pipes created for F10 <-> F11 IPC.");

                                                                  
    pid_t pid_f10 = fork();
    if (pid_f10 == 0) {
                                                      
        close(pipe_f10_to_f11[0]);
        close(pipe_f11_to_f10[1]);
        run_controller("F10", pipe_f11_to_f10[0], pipe_f10_to_f11[1]);
        exit(0);
    }

                                                                  
    pid_t pid_f11 = fork();
    if (pid_f11 == 0) {
                                                      
        close(pipe_f11_to_f10[0]);
        close(pipe_f10_to_f11[1]);
        run_controller("F11", pipe_f10_to_f11[0], pipe_f11_to_f10[1]);
        exit(0);
    }

                                                                  
    close(pipe_f10_to_f11[0]);
    close(pipe_f10_to_f11[1]);
    close(pipe_f11_to_f10[0]);
    close(pipe_f11_to_f10[1]);

    debug_log("[MAIN] Parent closed all pipe fds.");
    debug_log("[MAIN] Waiting for child processes...");

                                                                  
    waitpid(pid_f10, NULL, 0);
    debug_log("[OK] [MAIN] F10 process exited.");

    waitpid(pid_f11, NULL, 0);
    debug_log("[OK] [MAIN] F11 process exited.");

    print_shutdown();
    return 0;
}
