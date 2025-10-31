#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>
int abs(int x) {
    return (x < 0) ? -x : x;
}

void fcfs(int requests[], int n, int head) {
    printf("\nFCFS:\n");
    printf("%d", head);
    int total_movement = 0;
    int current = head;
    for (int i = 0; i < n; i++) {
        printf(" -> %d", requests[i]);
        total_movement += abs(requests[i] - current);
        current = requests[i];
    }
    printf("\nTotal head movement: %d\n", total_movement);
}

void sstf(int requests[], int n, int head) {
    printf("\nSSTF:\n");
    printf("%d", head);
    int visited[100] = {0};
    int total_movement = 0;
    int current = head;
    int completed = 0;
    while (completed < n) {
        int min_distance = INT_MAX;
        int next_index = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int distance = abs(requests[i] - current);
                if (distance < min_distance) {
                    min_distance = distance;
                    next_index = i;
                }
            }
        }
        if (next_index != -1) {
            printf(" -> %d", requests[next_index]);
            total_movement += min_distance;
            current = requests[next_index];
            visited[next_index] = 1;
            completed++;
        }
    }
    printf("\nTotal head movement: %d\n", total_movement);
}

void scan(int requests[], int n, int head, int disk_size) {
    // Step 1: Sort requests
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (requests[j] > requests[j + 1]) {
                int temp = requests[j];
                requests[j] = requests[j + 1];
                requests[j + 1] = temp;
            }
        }
    }

    // Step 2: Find starting position
    int pos = 0;
    while (pos < n && requests[pos] < head) pos++;

    printf("%d", head);
    int total_movement = 0;
    int current = head;

    // Step 3: Move towards higher tracks first
    for (int i = pos; i < n; i++) {
        printf(" -> %d", requests[i]);
        total_movement += abs(requests[i] - current);
        current = requests[i];
    }

    // Step 4: Move to the disk end if needed
    if (current != disk_size - 1) {
        printf(" -> %d", disk_size - 1);
        total_movement += abs(disk_size - 1 - current);
        current = disk_size - 1;
    }

    // Step 5: Move towards lower tracks
    for (int i = pos - 1; i >= 0; i--) {
        printf(" -> %d", requests[i]);
        total_movement += abs(requests[i] - current);
        current = requests[i];
    }

    printf("\nTotal head movement: %d\n", total_movement);
}

int main() {
    int n, head, disk_size;
    int requests[100];
    printf("Enter number of disk requests: ");
    scanf("%d", &n);
    printf("Enter the requests: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter disk size: ");
    scanf("%d", &disk_size);
    int req_fcfs[100], req_sstf[100], req_scan[100];
    for (int i = 0; i < n; i++) {
        req_fcfs[i] = requests[i];
        req_sstf[i] = requests[i];
        req_scan[i] = requests[i];
    }
    fcfs(req_fcfs, n, head);
    sstf(req_sstf, n, head);
    scan(req_scan, n, head, disk_size);
    return 0;
}