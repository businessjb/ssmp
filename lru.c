#include <stdio.h>

// Function to find the least recently used page
int findLRU(int time[], int n) {
    int min = time[0], pos = 0;
    for (int i = 1; i < n; i++) {
        if (time[i] < min) {
            min = time[i];
            pos = i;
        }
    }
    return pos;
}

// Function to simulate the LRU page replacement algorithm
void lruPageReplacement(int pages[], int n, int capacity) {
    int frame[capacity], time[capacity], pageFaults = 0, counter = 0, filled = 0;

    // Initialize frames and times
    for (int i = 0; i < capacity; i++) {
        frame[i] = -1;
        time[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        int found = 0;
        // Check for a hit
        for (int j = 0; j < capacity; j++) {
            if (frame[j] == pages[i]) {
                found = 1;
                time[j] = counter++; // Update last used time
                break;
            }
        }

        if (!found) { // Page fault
            int replacePos;
            if (filled < capacity) {
                replacePos = filled++;
            } else {
                replacePos = findLRU(time, capacity);
            }
            frame[replacePos] = pages[i];
            time[replacePos] = counter++;
            pageFaults++;

            // Print state after fault
            printf("Step %d: ", i + 1);
            for (int j = 0; j < capacity; j++) {
                if (frame[j] != -1) printf("%d ", frame[j]);
                else printf("-- ");
            }
            printf("\n");
        }
    }
    printf("\nTotal Page Faults: %d\n", pageFaults);
}

int main() {
    int n, capacity;
    printf("Enter the number of pages: ");
    scanf("%d", &n);

    int pages[n];
    printf("Enter the page sequence: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter the frame capacity: ");
    scanf("%d", &capacity);

    lruPageReplacement(pages, n, capacity);
    return 0;
}
