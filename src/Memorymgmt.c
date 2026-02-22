#include <stdio.h>
#define MAX 20

int main() {

    int frames, pages, i, j, k, faults = 0;

    // Starship AURORA's reference sequence (navigation pages)
    int reference[MAX] = {7,0,1,2,0,3,0,4};
    pages = 8;

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    int fifo[frames], lru[frames], time[frames];

    // Initialize arrays
    for(i = 0; i < frames; i++) {
        fifo[i] = -1;
        lru[i] = -1;
        time[i] = -1;
    }

    // =========================
    // FIFO PAGE REPLACEMENT
    // =========================
    printf("\nFIFO Page Replacement\n");

    faults = 0;
    k = 0;

    for(i = 0; i < pages; i++) {

        int found = 0;

        // Check if page already exists
        for(j = 0; j < frames; j++) {

            if(fifo[j] == reference[i]) {
                found = 1;
                break;
            }
        }

        // If page not found, replace
        if(!found) {

            fifo[k] = reference[i];

            k = (k + 1) % frames;

            faults++;
        }
    }

    printf("Total FIFO Page Faults: %d\n", faults);


    // =========================
    // LRU PAGE REPLACEMENT
    // =========================
    printf("\nLRU Page Replacement\n");

    faults = 0;
    int counter = 0;

    for(i = 0; i < pages; i++) {

        int found = 0;

        // Check if page exists in LRU frames
        for(j = 0; j < frames; j++) {

            if(lru[j] == reference[i]) {

                found = 1;

                time[j] = ++counter;

                break;
            }
        }

        // If page not found
        if(!found) {

            // Find least recently used frame
            int pos = 0;
            int min = time[0];

            for(j = 1; j < frames; j++) {

                if(time[j] < min) {

                    min = time[j];

                    pos = j;
                }
            }

            // Replace page
            lru[pos] = reference[i];

            time[pos] = ++counter;

            faults++;
        }
    }

    printf("Total LRU Page Faults: %d\n", faults);

    return 0;
}