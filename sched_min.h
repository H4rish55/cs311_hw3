#ifndef SCHED_MIN_H
#define SCHED_MIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int pid;
    int arrival;
    int burst;
    int priority;
    int start_time;
    int finish_time;
    int remaining;
    int waiting;
    int turnaround;
    int response;
    int started;
} Process;

// -------------------------------------------------------
// Load processes from file: pid arrival burst priority
// -------------------------------------------------------
static int load_workload(const char* fname, Process** out, int* count){
    FILE* f = fopen(fname, "r");
    if(!f){ perror("open"); return 0; }

    int cap=16, n=0;
    Process* P = malloc(sizeof(Process)*cap);

    while(!feof(f)){
        Process t;
        if(fscanf(f,"%d %d %d %d",&t.pid,&t.arrival,&t.burst,&t.priority)!=4) break;
        t.remaining = t.burst;
        t.start_time = t.finish_time = t.waiting = t.turnaround = t.response = t.started = 0;
        if(n>=cap){ cap*=2; P=realloc(P,sizeof(Process)*cap); }
        P[n++] = t;
    }
    fclose(f);
    *out=P; *count=n;
    return 1;
}

// -------------------------------------------------------
// Sort by arrival, then PID
// -------------------------------------------------------
static void sort_by_arrival_pid(Process* P,int N){
    for(int i=0;i<N-1;i++){
        for(int j=i+1;j<N;j++){
            if(P[j].arrival < P[i].arrival ||
              (P[j].arrival==P[i].arrival && P[j].pid < P[i].pid)){
                Process tmp=P[i]; P[i]=P[j]; P[j]=tmp;
            }
        }
    }
}

// -------------------------------------------------------
// Compute waiting, turnaround, and response times
// -------------------------------------------------------
static void compute_metrics(Process* P,int N){
    for(int i=0;i<N;i++){
        P[i].turnaround = P[i].finish_time - P[i].arrival;
        P[i].waiting = P[i].turnaround - P[i].burst;
        P[i].response = P[i].start_time - P[i].arrival;
    }
}

// -------------------------------------------------------
// Print results table and averages
// -------------------------------------------------------
static void print_results(Process* P,int N){
    double tw=0,tt=0,tr=0;
    printf("PID\tAT\tBT\tPRI\tST\tFT\tWT\tTAT\tRT\n");
    for(int i=0;i<N;i++){
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               P[i].pid,P[i].arrival,P[i].burst,P[i].priority,
               P[i].start_time,P[i].finish_time,P[i].waiting,
               P[i].turnaround,P[i].response);
        tw+=P[i].waiting; tt+=P[i].turnaround; tr+=P[i].response;
    }
    printf("\nAverage Waiting Time: %.2f\n", tw/N);
    printf("Average Turnaround Time: %.2f\n", tt/N);
    printf("Average Response Time: %.2f\n", tr/N);
}

#endif

