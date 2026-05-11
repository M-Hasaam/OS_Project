                                                               
                                                    
                                   
  
                                                        
                                                               
                                                                  

#include <stdio.h>
#include <unistd.h>
#include <string.h>

#include "ipc.h"
#include "common.h"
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

                                                                     
int pipe_f10_to_f11[2];
int pipe_f11_to_f10[2];

                                                                 
                    
                                                            
                                                                    
void send_pipe_message(int fd, PipeMessage msg)
{
    debug_log("%s -> other | %s | vehicle: Vehicle %d", msg.from, msg.type, msg.vehicle_id);

    ssize_t n = write(fd, &msg, sizeof(PipeMessage));
    if (n == -1) {
        perror("  write() failed");
    }
}

                                                                 
                       
                                                             
                                          
                                                                    
int receive_pipe_message(int fd, PipeMessage *msg)
{
    ssize_t n = read(fd, msg, sizeof(PipeMessage));

    if (n <= 0) {
        return -1;                     
    }

    debug_log("[IPC RECV] fd=%d type=%s from=%s vehicle=%d bytes=%d", fd, msg->type, msg->from, msg->vehicle_id, (int)n);
    return (int)n;
}
