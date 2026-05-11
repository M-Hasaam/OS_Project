                                                               
                                                        
                                   
  
                                                               
                                                            
                                                                  

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#include "signals.h"
#include "traffic.h"
#include "parking.h"
#include "output.h"
#include "common.h"

                                                                   
#define _RST   ""
#define _BOLD  ""
#define _DIM   ""
#define _BGRN  ""
#define _BRED  ""
#define _BWHT  ""

                                                                 
                   
                                                                
                                                              
                                                                    
int join_all_threads(const char *name, pthread_t threads[],
                     int created[], int count)
{
    int joined = 0;

    for (int i = 0; i < count; i++) {
        if (created[i]) {
            pthread_join(threads[i], NULL);
            joined++;
                 printf(_BGRN "  [%s] Vehicle %d joined  (%2d / %d)\n" _RST,
                   name, i + 1, joined, count);
        }
    }

    return joined;
}

                                                                 
                    
                                                              
                                                        
                                                                    
void cleanup_resources(const char *name, ParkingLot *lot,
                       int pipe_read_fd, int pipe_write_fd)
{
                               
    printf(_DIM "  [%s] Destroying parking semaphores...\n" _RST, name);
    destroy_parking(lot);

                                    
    printf(_DIM "  [%s] Destroying traffic mutex + condvar...\n" _RST, name);
    destroy_traffic(name);

                                  
    if (pipe_read_fd >= 0) {
        close(pipe_read_fd);
        printf(_BGRN "  [%s] pipe_read_fd  (%d) closed.\n" _RST,
               name, pipe_read_fd);
    }
    if (pipe_write_fd >= 0) {
        close(pipe_write_fd);
        printf(_BGRN "  [%s] pipe_write_fd (%d) closed.\n" _RST,
               name, pipe_write_fd);
    }

                           
    print_cleanup_banner(name);
}
