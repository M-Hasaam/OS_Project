                                                               
                                                        
                                   
  
                                                            
                                                              
                                                          
                                                                  

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <unistd.h>

#include "output.h"
#include "common.h"

                                                                    
GuiHooks g_gui_hooks = {0};

                                                                   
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

                                                                 
              
                                                              
                
                                                      
                                                                    
void print_light(const char *intersection, const char *direction,
                 const char *state)
{
    printf("Traffic Light: %s intersection, %s lane turned %s\n",
           intersection, direction, state);
}

                                                                 
                         
                                                     
                                                                    
void print_crossing_request(const Vehicle *v)
{
    printf("Vehicle %d (%s) is requesting to cross the intersection.\n",
           v->id, v->type);
}

                                                                 
                        
                                                            
                                                                    
void print_emergency_clear(void)
{
    printf("  [ALERT] EMERGENCY ALERT RECEIVED - CLEARING PATH\n");
}

                                                                 
                       
                                                                  
                                                  
                                                                    
void print_cleanup_banner(const char *intersection_name)
{
    printf("\n=== CLEANUP COMPLETE - %s ===\n", intersection_name);
    printf("[OK] Semaphores destroyed\n");
    printf("[OK] Mutex+condvar destroyed\n");
    printf("[OK] Pipe fds closed\n");
    printf("[OK] All resources freed\n\n");
}

                                                                 
                            
                                                            
          
                                                                         
                                                                    
void print_intersection_status(const char *name, int active,
                                int emergency, int bus_waiting)
{
    const char *label;

    if (emergency) {
        label = "EMERGENCY";
    } else if (active > 0) {
        label = "ACTIVE   ";
    } else {
        label = "FREE     ";
    }

    printf("Intersection %s status: %s | active: %d | buses waiting: %d\n",
           name, label, active, bus_waiting);
}

/* Debug logging implementation */
static int g_debug_log = 0;

void set_debug_log(int on)
{
       g_debug_log = on ? 1 : 0;
}

void debug_log(const char *fmt, ...)
{
       if (!g_debug_log) return;
       va_list ap;
       va_start(ap, fmt);
       vprintf(fmt, ap);
       printf("\n");
       va_end(ap);
}
