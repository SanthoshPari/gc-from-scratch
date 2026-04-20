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
void scheduler_init(Scheduler *Scheduler){
    Scheduler->task_count = 0;
    Scheduler->current_task_index = -1;
    Scheduler->tick = 0;   
}
void scheduler_add_task(Scheduler *scheduler,TaskFunction func,const char *name){
    if(scheduler->task_count >= MAX_TASKS){
        printf("Max task limit reached!\n");
        return;
    }
    Task *task = &scheduler->tasks[scheduler->task_count];
    task->id = scheduler->task_count;
    task->function = func;
    task->name = name;
    task->counter = 0;
    task->sleep_until_tick = 0;
    task->state = TASK_READY;

    scheduler->task_count++;

}
void task_counter(Task *task){
    printf("Task %d (%s) counter = %d\n",task->id,task->name,task->counter);
    task->counter++;
    if(task->counter >= 5){
        task->state = TASK_FINSIHED;
        printf("Task %d finished\n",task->id);
    }
}
int scheduler_all_tasks_finished(Scheduler *scheduler){
for(int i=0;i<scheduler->task_count;i++){
    if(scheduler->tasks[i].state != TASK_FINSIHED){
        return 0;
    }
}
return 1;
}

int scheduler_get_next_ready_task(Scheduler *scheduler){
    int start_index = scheduler->current_task_index;
    for(int off_set=1;off_set<=scheduler->task_count;off_set++){
        int index = (off_set + start_index) % scheduler->task_count;
        if (scheduler->tasks[index].state == TASK_READY)
        {
            return index;
        }    
    }
    return -1;
}
void scheduler_run(Scheduler *scheduler)
{
    while(!scheduler_all_tasks_finished(scheduler))
    {
        int next_task_index = scheduler_get_next_ready_task(scheduler);
        if(next_task_index == -1){
            printf("No Ready task found at tick %d \n", scheduler->tick);
            scheduler->tick++;
            continue;
        }
        scheduler->current_task_index = next_task_index;
        Task *task = &scheduler->tasks[next_task_index];
        task->state =  TASK_RUNNING;
        printf("\n[Tick %d] running Task %d (%s)\n",scheduler->tick,
        task->id,task->name);

        task->function(task);

        if(task->state == TASK_RUNNING){
            task->state = TASK_READY;
        }
        scheduler->tick++;
    }
    printf("\n All task finished");
 }


int main(){
    Scheduler scheduler;
    scheduler_init(&scheduler);
    scheduler_add_task(&scheduler,task_counter,"Counter_Task_1");
    scheduler_add_task(&scheduler,task_counter,"Counter_Task_2");

    printf("Scheduler initialized with %d task\n",scheduler.task_count);
    scheduler_run(&scheduler);
    return 0;
}

