#include <stdio.h>

struct process {
    int pid, at, bt, ct, wt, tat;
} p[10];

void sort(int n) {
    for (int i=0; i<n; i++) {
    	for (int j=0; j<n-1-i; j++) {
            if (p[j].at > p[j+1].at) {
                struct process temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
            }
	    }
    }
}

void fcfs(int n) {
    sort(n);
    
    int time=0;
    
    for (int i=0; i<n; i++) {
    	if (time < p[i].at) {
	    time = p[i].at;
	}

        p[i].ct = time + p[i].bt;
        printf(" P%d (%d - %d)|", p[i].pid, time, p[i].ct);
        time = p[i].ct;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }
}

void display(int n) {
   float tatAvg = 0, wtAvg = 0;
   
   printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
   for (int i=0; i<n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
        tatAvg += p[i].tat;
        wtAvg += p[i].wt;
   }

  printf("Average turn around time: %f", tatAvg/n);
  printf("Average waiting time: %f", wtAvg/n);
}

int main() {
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time and burst time for process %d: ", p[i].pid);
        scanf("%d %d", &p[i].at, &p[i].bt);
    }

    fcfs(n);
    display(n);

    return 0;
}
