#define PRIORITY_QUEUES 3
#define MAX_TIME 100
#define NUM_JOBS 2

enum gantt_type { EMPTY = 0,SOLID, DASHED, DOTTED };

typedef unsigned char int8;
typedef enum gantt_type TYPE;

int timeline[PRIORITY_QUEUES][MAX_TIME] = {0};

enum e_state {
    READY, RUNNING, BLOCKED, DONE
};
typedef enum e_state STATE;

const int QUEUE_ALLOTMENT[3] = {10, 20, 10};

struct job {
    int allotment;
    int8 queue_level;
    TYPE type;
    int arrival_time;
    int io_freq;
    int io_duration;
    STATE state;
    int cpu_ticks;
    int io_remaining;
    int ready_since;
};
typedef struct job JOB;


// create a new job and add it to the list 
JOB create_job(int arrival_time,int io_freq, int io_duration, TYPE type);

// run a job
void run_job(JOB *current_job, int current_time);

// draw chart
void draw_gantt(int timeline[PRIORITY_QUEUES][MAX_TIME]);

