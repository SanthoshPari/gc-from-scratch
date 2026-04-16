#include <stdio.h>
#define MAX_TASKS 10
typedef enum {
    TASK_READY,
    TASK_RUNNING,
    TASK_SLEEPING,
    TASK_FINSIHED
} TaskState;
 struct Task;
typedef void (*TaskFunction)(struct Task *task);
typedef struct Task{
    int id;
    const char *name;
    TaskState state;
    TaskFunction function;
    int counter;
    int sleep_until_tick;
} Task;
typedef struct{
    Task tasks[MAX_TASKS];
    int task_count;
    int current_task_index;
    int tick;
} Scheduler;
int main(){
   
    return 0;
}
