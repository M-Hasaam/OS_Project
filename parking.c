                                                               
                                                      
                                    
  
                    
                            
                                                                
                                                             
                                                                  
                                                     
                                          
                                                                  

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#include "parking.h"
#include "common.h"

                                                                   
#define _RST   ""
#define _BOLD  ""
#define _DIM   ""
#define _BGRN  ""
#define _BYLW  ""
#define _BRED  ""
#define _BCYN  ""
#define _BWHT  ""

                                                                 
               
                                                         
                           
                                                                    
void init_parking(ParkingLot *lot)
{
    lot->spot_count  = PARKING_SPOTS;
    lot->queue_limit = QUEUE_LIMIT;

                                                             
                                                
                                                                  
    if (sem_init(&lot->spots, 0, (unsigned int)PARKING_SPOTS) != 0) {
        perror("sem_init(spots) failed");
    }

                                                        
                                                          
                                                                    
    if (sem_init(&lot->wait_queue, 0, (unsigned int)QUEUE_LIMIT) != 0) {
        perror("sem_init(wait_queue) failed");
    }

    printf("Parking Lot at intersection ready. (Capacity: %d, Max Waiters: %d)\n",
           PARKING_SPOTS, QUEUE_LIMIT);
}

                                                                 
               
  
                                                              
                                                     
  
                                     
                                                               
                                                                
                                                
                                                                 
                                                           
                                   
  
                             
                                                             
                                                               
                                                                 
                         
  
                                  
                                                                 
                                                              
  
                                       
                                                           
                                                             
  
                                                  
                                                                    
int park_vehicle(Vehicle *v, ParkingLot *lot)
{
                                                                  
    if (sem_trywait(&lot->wait_queue) == -1) {
                                                                   
        if (errno == EAGAIN) {
                 printf("Parking queue is full. Vehicle %d (%s) is skipping parking.\n",
                   v->id, v->type);
            return 0;
        }
                                           
        perror("sem_trywait(wait_queue) error");
        return 0;
    }

    printf("Vehicle %d (%s) joined the parking queue.\n",
           v->id, v->type);

                                                                   
    if (sem_wait(&lot->spots) != 0) {
        perror("sem_wait(spots) error");
                                                                    
        sem_post(&lot->wait_queue);
        return 0;
    }

                                                                    
    sem_post(&lot->wait_queue);

                                                                     
    printf("Vehicle %d (%s) is now PARKED. Staying for %d seconds.\n",
           v->id, v->type, PARK_STAY_SECS);

    if (g_gui_hooks.on_park) {
        Intersection *isc = (Intersection *)v->intersection;
        g_gui_hooks.on_park(isc ? isc->name : "F10", v);
    }

    sleep(PARK_STAY_SECS);

    return 1;                            
}

                                                                 
                 
                                                             
                                                            
           
                                                                    
void unpark_vehicle(Vehicle *v, ParkingLot *lot)
{
                                                      
    if (sem_post(&lot->spots) != 0) {
        perror("sem_post(spots) error");
    }

    printf("Vehicle %d (%s) has left the parking lot.\n",
           v->id, v->type);
    if (g_gui_hooks.on_unpark) {
        Intersection *isc = (Intersection *)v->intersection;
        g_gui_hooks.on_unpark(isc ? isc->name : "F10", v);
    }
}

                                                                 
                  
                                                              
                                                               
                                                                    
void destroy_parking(ParkingLot *lot)
{
    if (sem_destroy(&lot->spots) != 0) {
        perror("sem_destroy(spots) failed");
    }
    if (sem_destroy(&lot->wait_queue) != 0) {
        perror("sem_destroy(wait_queue) failed");
    }

    printf(_BOLD _BGRN "  " _BWHT "sem_destroy() called on spots + wait_queue.  [OK]\n" _RST);
}
