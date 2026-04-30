#include <stdio.h>
#define MAX_TASKS 10
typedef enum {
    TASK_READY,
    TASK_RUNNING,
    TASK_SLEEPING,
    TASK_FINSIHED
} TaskState;
struct Task;
struct Scheduler;
typedef void (*TaskFunction)(struct Task *task);
typedef struct Task{
    int id;
    const char *name;
    TaskState state;
    TaskFunction function;
    struct Scheduler *scheduler; // each task must know what scheduler it belongs to
    int counter;
    int sleep_until_tick;
    int time_slice; // How much work a task is allowed to do before switch
} Task;
typedef struct Scheduler{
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
void scheduler_add_task(Scheduler *scheduler,TaskFunction func,const char *name,int time_slice){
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
    task->scheduler = scheduler; // this task belongs to scheduler
    task->time_slice = time_slice;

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
 void scheduler_wake_sleeping_tasks(Scheduler *scheduler){
    for (int i=0;i<scheduler->task_count;i++){
        Task *task = &scheduler->tasks[i];
        if (task->state == TASK_SLEEPING && scheduler->tick >= task->sleep_until_tick)
        {
            task->state = TASK_READY;
            printf(" Task %d (%s) woke up at tick %d\n",task->id,task->name,
            scheduler->tick);
        }
        
    }
 }
void scheduler_run(Scheduler *scheduler)
{
    while(!scheduler_all_tasks_finished(scheduler))
    {   
        scheduler_wake_sleeping_tasks(scheduler);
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

        for(int slice=0; slice < task->time_slice;slice++){
            if (task->state != TASK_RUNNING)
            {
                break;
            }
             task->function(task);
            
        }

        if(task->state == TASK_RUNNING){
            task->state = TASK_READY;
        }
        scheduler->tick++;
    }
    printf("\n All task finished");
 }
 void task_sleep(Task *task,int ticks){
    task->state = TASK_SLEEPING;
    task->sleep_until_tick = task->scheduler->tick + ticks;
 }

void task_sleepy_counter(Task *task){
    printf("Task %d (%s) counter = %d\n",task->id,task->name,task->counter);
    task->counter++;
    if(task->counter == 2){
        printf("Task %d is going to sleep for 3 ticks\n", task->id);
        task_sleep(task,3);
        return;
    }
    if(task->counter >=5){
        task->state = TASK_FINSIHED;
        printf("Task %d finished\n", task->id);
    }
}

void task_yield(Task *task){
    task->state = TASK_READY;
}
void task_yielding_counter(Task *task){
    printf("Task %d (%s) counter = %d\n", task->id, task->name, task->counter);
    task->counter++;

    if(task->counter >= 5){
        task->state = TASK_FINSIHED;
        printf("Task %d finished \n",task->id);
        return;

    }
    printf("task %d yielding...\n",task->id);
    task_yield(task);
    return;
}
void task_heavy(Task *task){
    printf("Task %d (%s) working step %d\n",task->id,task->name,task->counter);
    task->counter++;
    if(task->counter >= 10){
        task->state = TASK_FINSIHED;
        printf("Task %d finished heavy work\n ",task->id);
    }
}
int main(){
    Scheduler scheduler;
    scheduler_init(&scheduler);
    scheduler_add_task(&scheduler,task_counter,"Counter_Task_1",1);
    scheduler_add_task(&scheduler,task_sleepy_counter,"Sleepy_counter",1);
    scheduler_add_task(&scheduler,task_yielding_counter,"YieldTask",1);
    scheduler_add_task(&scheduler,task_heavy,"HeavyTask",3);
    

    printf("Scheduler initialized with %d task\n",scheduler.task_count);
    scheduler_run(&scheduler);
    return 0;
}

