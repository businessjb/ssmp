#include <stdio.h>

void printPages(int frames[], int f) {
    for (int i=0; i<f; i++) {
    	if (frames[i] == -1) {
	    	printf(" -\t");
		} else {
			printf("%d\t", frames[i]);
		}
    }

    printf("\n");
}

void fifo(int pages[], int n, int f) {
    int frames[f];
    
    int index=0, pageFaults=0;
    
    for (int i=0; i<f; i++) {
    	frames[i] = -1;	
    }

    for (int i=0; i<n; i++) {
		int hit=0;
    	for (int j=0; j<f; j++) {
			if (frames[j] == pages[i]) {
				hit = 1;
				break;
			}
		}

		if (!hit) {
			frames[index] = pages[i];
			pageFaults++;
			index = (index+1)%f;
		}

		printPages(frames, f);

    }
    printf("Page faults: %d\n", pageFaults);
}

void main() {
    int pages[]={7,0,1,2,0,3,0,4,2,3};
    fifo(pages,10,3);
}
