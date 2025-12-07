#include "sched_min.h"

typedef enum { ALG_FCFS, ALG_SJF, ALG_PRIO, ALG_RR } Alg;

static void usage(const char* p){
    fprintf(stderr,"Usage: %s --file workload.txt --alg FCFS|SJF|PRIO|RR [--quantum N]\n", p);
}

static int parse_alg(const char* s, Alg* out){
    if(!s) return 0;
    if(!strcmp(s,"FCFS")){*out=ALG_FCFS;return 1;}
    if(!strcmp(s,"SJF")) {*out=ALG_SJF; return 1;}
    if(!strcmp(s,"PRIO")){*out=ALG_PRIO;return 1;}
    if(!strcmp(s,"RR"))  {*out=ALG_RR;  return 1;}
    return 0;
}

int main(int argc,char**argv){
    const char* file=NULL; 
    const char* algs=NULL; 
    int quantum=-1; 
    Alg alg;

    // Parse command-line arguments
    for(int i=1;i<argc;i++){
        if(!strcmp(argv[i],"--file")&&i+1<argc) file=argv[++i];
        else if(!strcmp(argv[i],"--alg")&&i+1<argc) algs=argv[++i];
        else if(!strcmp(argv[i],"--quantum")&&i+1<argc) quantum=atoi(argv[++i]);
        else { usage(argv[0]); return 1; }
    }

    if(!file || !algs || !parse_alg(algs,&alg)){ usage(argv[0]); return 1; }
    if(alg==ALG_RR && quantum<=0){ fprintf(stderr,"RR requires --quantum > 0\n"); return 1; }

    // Load process data from file
    Process* P=NULL; 
    int N=0;
    if(!load_workload(file,&P,&N)){ 
        fprintf(stderr,"Failed to load %s\n", file); 
        return 1; 
    }
    sort_by_arrival_pid(P,N);

    int time=0;

    switch(alg){
        case ALG_FCFS: {
            /*
                Add FCFS algorithm logic here
                for each process in order of arrival:
                    if (time < arrival) time = arrival;
                    start_time = time;
                    time += burst;
                    finish_time = time;
                    remaining = 0;
            */
            for (int i = 0; i < N; i++) {

                if (time < P[i].arrival)
                    time = P[i].arrival;
		
                P[i].start_time = time;
                time += P[i].burst;
                P[i].finish_time = time;
                P[i].remaining = 0;
            }
        } break;

        case ALG_SJF: {
            /*
                Add SJF (non-preemptive) logic here
                done = 0;
                while (done < N):
                    find ready process with smallest burst
                    if none ready: time++;
                    else:
                        start = time;
                        time += burst;
                        finish = time;
                        done++;
            */
            int done = 0;
            while (done < N) {
                int best = -1;
                for (int i = 0; i < N; i++) {
                    if (P[i].remaining > 0 && P[i].arrival <= time) {
                        if (best == -1 || P[i].burst < P[best].burst)
                            best = i;
                    }
                }
                if (best == -1) {
                    time++;
                } else {
                    if (P[best].remaining == P[best].burst)
                        P[best].start_time = time;
                    time += P[best].burst;
                    P[best].remaining = 0;
                    P[best].finish_time = time;
                    done++;
                }
            }
        } break;

        case ALG_PRIO: {
            /*
                Add Priority (non-preemptive) logic here
                done = 0;
                while (done < N):
                    find ready process with highest priority
                    if none ready: time++;
                    else:
                        start = time;
                        time += burst;
                        finish = time;
                        done++;
            */
            int done = 0;
            while (done < N) {
                int best = -1;
                for (int i = 0; i < N; i++) {
                    if (P[i].remaining > 0 && P[i].arrival <= time) {
                        if (best == -1 || P[i].priority < P[best].priority)
                            best = i;
                    }
                }
                if (best == -1) {
                    time++;
                } else {
                    if (P[best].remaining == P[best].burst)
                        P[best].start_time = time;
                    time += P[best].burst;
                    P[best].remaining = 0;
                    P[best].finish_time = time;
                    done++;
                }
            }
        } break;

        case ALG_RR: {
            /*
                Add Round Robin logic here
                while (any remaining):
                    progressed = false;
                    for each process:
                        if (remaining > 0 and arrival <= time):
                            if (!started) start_time = time;
                            run_for = min(quantum, remaining);
                            remaining -= run_for;
                            time += run_for;
                            if (remaining == 0) finish_time = time;
                            progressed = true;
                    if (!progressed) time++;
            */
            int any_remaining = 1;
            while (any_remaining) {
                any_remaining = 0;
                int progressed = 0;
                for (int i = 0; i < N; i++) {
                    if (P[i].remaining > 0 && P[i].arrival <= time) {
                        any_remaining = 1;
                        if (!P[i].started) {
                            P[i].start_time = time;
                            P[i].started = 1;
                        }
                        int run_for = quantum < P[i].remaining ? quantum : P[i].remaining;
                        P[i].remaining -= run_for;
                        time += run_for;
                        if (P[i].remaining == 0)
                            P[i].finish_time = time;
                        progressed = 1;
                    }
                }
                if (!progressed && any_remaining)
                    time++;
            }
        } break;
    }

    compute_metrics(P,N);
    print_results(P,N);
    free(P);
    return 0;
}

