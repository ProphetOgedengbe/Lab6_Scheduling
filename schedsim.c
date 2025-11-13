// C program for implementation of Simulation 
#include<stdio.h> 
#include<limits.h>
#include<stdlib.h>
#include "process.h"
#include "util.h"


// Function to find the waiting time for all  
// processes
void findWaitingTimeRR(ProcessType plist[], int n, int quantum) 
{ 
    // remaining burst times
    int rem_bt[n];
    for (int i = 0; i < n; i++) {
        rem_bt[i] = plist[i].bt;
        plist[i].wt = 0;        // init waiting times
    }

    int t = 0;                  // current time

    while (1) {
        int done = 1;           // assume all done

        for (int i = 0; i < n; i++) {
            if (rem_bt[i] > 0) {
                done = 0;       // there is at least one pending process

                if (rem_bt[i] > quantum) {
                    // process uses a full quantum
                    t += quantum;
                    rem_bt[i] -= quantum;
                } else {
                    // last cycle for this process
                    t += rem_bt[i];
                    plist[i].wt = t - plist[i].bt;  // arrival assumed 0
                    if (plist[i].wt < 0) {
                        plist[i].wt = 0;
                    }
                    rem_bt[i] = 0;
                }
            }
        }

        if (done)
            break;              // all processes finished
    }
} 

// Function to find the waiting time for all  
// processes 
void findWaitingTimeSJF(ProcessType plist[], int n)
{ 
    // remaining times
    int rt[n];
    for (int i = 0; i < n; i++) {
        rt[i] = plist[i].bt;
        plist[i].wt = 0;        // init waiting times
    }

    int complete = 0;
    int t = 0;                  // current time
    int minm = INT_MAX;
    int shortest = 0;
    int finish_time;
    int check = 0;

    while (complete != n) {
        minm = INT_MAX;
        check = 0;

        // pick process with minimum remaining time that has arrived
        for (int j = 0; j < n; j++) {
            if (plist[j].art <= t && rt[j] > 0 && rt[j] < minm) {
                minm = rt[j];
                shortest = j;
                check = 1;
            }
        }

        // if no process is ready, advance time
        if (check == 0) {
            t++;
            continue;
        }

        // execute this process for one unit
        rt[shortest]--;

        // if this process finishes now
        if (rt[shortest] == 0) {
            complete++;
            finish_time = t + 1;

            plist[shortest].wt = finish_time
                                  - plist[shortest].bt
                                  - plist[shortest].art;
            if (plist[shortest].wt < 0) {
                plist[shortest].wt = 0;
            }
        }

        // move time forward
        t++;
    }
} 

// Function to find the waiting time for all  
// processes 
void findWaitingTime(ProcessType plist[], int n)
{ 
    // waiting time for first process is 0, or the arrival time if not 
    plist[0].wt = 0 +  plist[0].art; 
  
    // calculating waiting time 
    for (int  i = 1; i < n ; i++ ) 
        plist[i].wt =  plist[i-1].bt + plist[i-1].wt; 
} 
  
// Function to calculate turn around time 
void findTurnAroundTime( ProcessType plist[], int n)
{ 
    // calculating turnaround time by adding bt[i] + wt[i] 
    for (int  i = 0; i < n ; i++) 
        plist[i].tat = plist[i].bt + plist[i].wt; 
} 
  
// Function to sort the Process acc. to priority
int my_comparer(const void *this, const void *that)
{ 
    const ProcessType *a = (const ProcessType *)this;
    const ProcessType *b = (const ProcessType *)that;

    // lower priority value = higher priority (run first)
    if (a->pri < b->pri)
        return -1;
    if (a->pri > b->pri)
        return 1;

    // tie-break by arrival time (or PID if you like)
    if (a->art < b->art)
        return -1;
    if (a->art > b->art)
        return 1;

    return 0;
}

//Function to calculate average time 
void findavgTimeFCFS( ProcessType plist[], int n) 
{ 
    //Function to find waiting time of all processes 
    findWaitingTime(plist, n); 
  
    //Function to find turn around time for all processes 
    findTurnAroundTime(plist, n); 
  
    //Display processes along with all details 
    printf("\n*********\nFCFS\n");
}

//Function to calculate average time 
void findavgTimeSJF( ProcessType plist[], int n) 
{ 
    //Function to find waiting time of all processes 
    findWaitingTimeSJF(plist, n); 
  
    //Function to find turn around time for all processes 
    findTurnAroundTime(plist, n); 
  
    //Display processes along with all details 
    printf("\n*********\nSJF\n");
}

//Function to calculate average time 
void findavgTimeRR( ProcessType plist[], int n, int quantum) 
{ 
    //Function to find waiting time of all processes 
    findWaitingTimeRR(plist, n, quantum); 
  
    //Function to find turn around time for all processes 
    findTurnAroundTime(plist, n); 
  
    //Display processes along with all details 
    printf("\n*********\nRR Quantum = %d\n", quantum);
}

//Function to calculate average time 
void findavgTimePriority( ProcessType plist[], int n) 
{ 
    // 1. Sort by priority (and tiebreaker defined in my_comparer)
    qsort(plist, n, sizeof(ProcessType), my_comparer);

    // 2. Apply FCFS waiting + turnaround on this sorted list
    findWaitingTime(plist, n);
    findTurnAroundTime(plist, n);

    // Header for this algorithm
    printf("\n*********\nPriority\n");
}

void printMetrics(ProcessType plist[], int n)
{
    int total_wt = 0, total_tat = 0; 
    float awt, att;
    
    printf("\tProcesses\tBurst time\tWaiting time\tTurn around time\n"); 
  
    // Calculate total waiting time and total turn  
    // around time 
    for (int  i=0; i<n; i++) 
    { 
        total_wt = total_wt + plist[i].wt; 
        total_tat = total_tat + plist[i].tat; 
        printf("\t%d\t\t%d\t\t%d\t\t%d\n", plist[i].pid, plist[i].bt, plist[i].wt, plist[i].tat); 
    } 
  
    awt = ((float)total_wt / (float)n);
    att = ((float)total_tat / (float)n);
    
    printf("\nAverage waiting time = %.2f", awt); 
    printf("\nAverage turn around time = %.2f\n", att); 
} 

ProcessType * initProc(char *filename, int *n) 
{
  	FILE *input_file = fopen(filename, "r");
	  if (!input_file) {
		    fprintf(stderr, "Error: Invalid filepath\n");
		    fflush(stdout);
		    exit(0);
	  }

    ProcessType *plist = parse_file(input_file, n);
  
    fclose(input_file);
  
    return plist;
}
  
// Driver code 
int main(int argc, char *argv[]) 
{ 
    int n; 
    int quantum = 2;

    ProcessType *proc_list;
  
    if (argc < 2) {
		   fprintf(stderr, "Usage: ./schedsim <input-file-path>\n");
		   fflush(stdout);
		   return 1;
	   }
    
  // FCFS
    n = 0;
    proc_list = initProc(argv[1], &n);
  
    findavgTimeFCFS(proc_list, n);
    
    printMetrics(proc_list, n);
  
  // SJF
    n = 0;
    proc_list = initProc(argv[1], &n);
   
    findavgTimeSJF(proc_list, n); 
   
    printMetrics(proc_list, n);
  
  // Priority
    n = 0; 
    proc_list = initProc(argv[1], &n);
    
    findavgTimePriority(proc_list, n); 
    
    printMetrics(proc_list, n);
    
  // RR
    n = 0;
    proc_list = initProc(argv[1], &n);
    
    findavgTimeRR(proc_list, n, quantum); 
    
    printMetrics(proc_list, n);
    
    return 0; 
} 