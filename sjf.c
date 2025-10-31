#include <stdio.h>

struct process {
    int  pid, at, bt, ct, wt, tat;
}p[10], temp;

void calc(int n) {
    int c = p[0].at;

    for (int i=0; i<n; i++) {
    	p[i].ct  = c + p[i].bt;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

	    c = p[i].ct;
    }
}
 
void gantt(int n) {
    printf("\nGantt Chart\n");
    for (int i=0; i<n; i++) {
    	printf("| P%d\t", p[i].pid);
    }

    printf("\n0\t");
    for (int i=0; i<n; i++) {
    	printf("%d\t", p[i].ct);
    }
}

void display(int n) {
    printf("\nPid\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i=0; i<n; i++) {
    	printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }
}

void main() {
    int n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter the arrival time and burst time of processes:\n");
    
   for (int i=0; i<n; i++) {
        printf("Process %d: ", i+1);
        scanf("%d%d", &p[i].at, &p[i].bt);
        p[i].pid = i+1;
   }

   for (int i=0; i<n; i++) {
        for (int j=0; j<n-i-1; j++) {
            if (p[j].bt > p[j+1].bt || (p[j].bt == p[j+1].bt && p[j].pid > p[j+1].pid)) {
                temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
	        }
   	    }
   }

   calc(n);
   gantt(n);
   display(n);
}