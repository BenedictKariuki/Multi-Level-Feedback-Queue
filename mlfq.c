#include <stdio.h>
#include "job.h"

int period = 10;

void draw_gantt(int timeline[PRIORITY_QUEUES][MAX_TIME]){
    // queues
    for(int q = PRIORITY_QUEUES - 1; q >= 0; q--){
        printf("Q%d ", q);
        // seconds
        for(int t = 0; t < MAX_TIME; t++){
            switch(timeline[q][t]){
                case SOLID:
                    printf("\u2588");
                    break;
                case DASHED:
                    printf("\u2592");
                    break;
                case DOTTED:
                    printf("\u2591");
                    break;
                default:
                    printf(" ");
                    break;
            }
        }
        printf("\n");
        printf("\n");
    }

    // x-axis
    printf("  \u251c");
    for(int t = 1; t <= MAX_TIME; t++) {
        if(t > 0 && t % 10 == 0 && t <= MAX_TIME)
            printf("\u253c");
        else 
            printf("\u2500");
    }
    printf("\n   0");
    for(int t = 10; t <= MAX_TIME; t += 10)   printf("%10d", t);
    printf(" (ms)\n");
   
}

JOB create_job(int arrival_time, int io_freq, int io_duration, TYPE type){
    JOB j = {
                .allotment = QUEUE_ALLOTMENT[2],
                .state = READY,
                .queue_level = 2,
                .arrival_time = arrival_time, 
                . io_freq = io_freq,
                .io_duration = io_duration,
                .type = type,
                .cpu_ticks = 0,
                .io_remaining = 0,
                .ready_since = arrival_time
            };
    return j;
}

void run_job(JOB *current_job, int current_time){
    timeline[current_job->queue_level][current_time] = current_job->type;
    current_job->allotment--;
    current_job->cpu_ticks++;

    if(current_job->io_freq > 0 && current_job->cpu_ticks >= current_job->io_freq){
        current_job->state = BLOCKED;
        current_job->io_remaining = current_job->io_duration;
        current_job->cpu_ticks = 0;
    }

    if(current_job->allotment <= 0){
        // see if we have reached the lowest priority queue
        if(current_job->queue_level > 0){
            current_job->queue_level--;
        }
        current_job->allotment = QUEUE_ALLOTMENT[current_job->queue_level];
        current_job->ready_since = current_time + 1;
    }
}

// JOB *schedule(JOB *jobs, int current_time){
//     // go through the queues from the highest priority and find the next ready job
//     for(int n = PRIORITY_QUEUES - 1; n >= 0; n--){
//         for(int j = 0; j < NUM_JOBS; j++){
//             if(n == jobs[j].queue_level && jobs[j].state == READY && current_time >= jobs[j].arrival_time) return &jobs[j];
//         }
//     }
//     return NULL;
// }
JOB *schedule(JOB *jobs, int current_time) {
    for (int n = PRIORITY_QUEUES - 1; n >= 0; n--) {
        JOB *best = NULL;
        for (int j = 0; j < NUM_JOBS; j++) {
            if (n == jobs[j].queue_level && jobs[j].state == READY && current_time >= jobs[j].arrival_time) {
                if (best == NULL || jobs[j].ready_since < best->ready_since) {
                    best = &jobs[j];
                }
            }
        }
        if (best != NULL) return best;
    }
    return NULL;
}

int main (int argc, char* argv[]){  
    int8 period = 80;

    JOB jobs[NUM_JOBS]; 

    jobs[0] = create_job(0, 0, 0, SOLID);
    jobs[1] = create_job(5, 9, 1, DASHED);
   
    int j = 0;
    JOB *current_job;
    // record what happends at each millisecond
   for(int t = 0; t < MAX_TIME; t++){
        if(period == 0){
            for(int j = 0; j < NUM_JOBS; j++){
                jobs[j].queue_level = 2;
                jobs[j].allotment = QUEUE_ALLOTMENT[2];
                jobs[j].ready_since = t;
            }
            period = 80;
        }
        current_job = schedule(jobs, t);
        // run the current job for 1ms
        if(current_job != NULL){
            run_job(current_job, t);
        }
        for(int j = 0; j < NUM_JOBS; j++){
            if(jobs[j].state == BLOCKED){
                if(jobs[j].io_remaining == 0){
                    jobs[j].state = READY;
                }else{
                    jobs[j].io_remaining--;
                }
            }
        }
        period--;
   }
   draw_gantt(timeline);

}