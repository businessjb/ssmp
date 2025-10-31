#include <stdio.h>

#define MAX 100

int findLFU(int frequency[], int frames[], int n) {
    int min = frequency[0], pos = 0;
    for (int i = 1; i < n; i++) {
        if (frequency[i] < min) {
            min = frequency[i];
            pos = i;
        }
    }
    return pos;
}

int main() {
    int pages[MAX], frames[MAX], frequency[MAX];
    int n, f, i, j, k, pos, pageFaults = 0, found;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter the page reference string: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    for (i = 0; i < f; i++) {
        frames[i] = -1;
        frequency[i] = 0;
    }

    for (i = 0; i < n; i++) {
        found = 0;
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                frequency[j]++;
                found = 1;
                break;
            }
        }

        if (!found) {
            pos = -1;
            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    pos = j;
                    break;
                }
            }

            if (pos == -1) {
                pos = findLFU(frequency, frames, f);
            }

            frames[pos] = pages[i];
            frequency[pos] = 1;
            pageFaults++;
        }

        // Display current frame state
        printf("Frames: ");
        for (k = 0; k < f; k++) {
            if (frames[k] != -1)
                printf("%d ", frames[k]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("Total Page Faults: %d\n", pageFaults);

    return 0;
}