#include <stdio.h>

struct process {
    int pid, at, bt, rt, ct, tat, wt;
} p[10];

void rR(int n) {
    int quantum, time=0, completed=0;
    int gantt[10], ganttTime[10], ganttSize=0;
    printf("Enter the time quantum: ");
    scanf("%d", &quantum);

    while (completed<n){
        int done=0;
        for (int i=0; i<n; i++) {
            if (p[i].at<=time && p[i].rt>0) {
                int execTime = (quantum < p[i].rt) ? quantum : p[i].rt;

                if (ganttSize == 0 || gantt[ganttSize-1] != p[i].pid) {
                    gantt[ganttSize] = p[i].pid;
                    ganttTime[ganttSize] = time;
                    ganttSize++;
                }

                p[i].rt -= execTime;
                time += execTime;

                if (p[i].rt == 0) {
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                    completed++;
                    
                }
                done = 1;
            }
        }

        if (!done) {
            time++;
        }
    }
    
    for (int i=0; i<ganttSize; i++) {
        printf("| P%d ", gantt[i]);
    }
    printf("|\n");
    for (int i=0; i<ganttSize; i++) {
        printf("%d    ", ganttTime[i]);
    }
    printf("\n");

    printf("\nID\tAT\tBT\tCT\tWT\tTAT\n");
    float t_wt = 0, t_tat = 0;

    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].wt, p[i].tat);
        t_wt += p[i].wt;
        t_tat += p[i].tat;
    }

    printf("Average Waiting time: %.2f\n", t_wt / n);
    printf("Average Turnaround time: %.2f\n", t_tat / n);
}

void main() {
    int n;
    printf("Enter the no. of process: ");
    scanf("%d", &n);

    for (int i=0; i<n; i++) {
        printf("Enter the at and bt of process %d: ", i+1);
        scanf("%d%d", &p[i].at, &p[i].bt);
        p[i].pid = i+1;
        p[i].rt = p[i].bt;
    }

    rR(n);
}
