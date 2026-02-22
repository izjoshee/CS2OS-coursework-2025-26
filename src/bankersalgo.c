#include <stdio.h>

#define MAXP 10
#define MAXR 10

int main() {

    int processes, resources;
    int alloc[MAXP][MAXR], max[MAXP][MAXR], need[MAXP][MAXR];
    int available[MAXR], finished[MAXP] = {0}, safeSeq[MAXP];

    printf("Enter number of processes: ");
    scanf("%d", &processes);

    printf("Enter number of resources: ");
    scanf("%d", &resources);

    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < processes; i++)
        for (int j = 0; j < resources; j++)
            scanf("%d", &alloc[i][j]);

    printf("\nEnter Maximum Requirement Matrix:\n");
    for (int i = 0; i < processes; i++)
        for (int j = 0; j < resources; j++)
            scanf("%d", &max[i][j]);

    printf("\nEnter Available Resources:\n");
    for (int i = 0; i < resources; i++)
        scanf("%d", &available[i]);

    // ✅ TODO 1 FIX: Compute NEED matrix
    for (int i = 0; i < processes; i++) {
        for (int j = 0; j < resources; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    int count = 0;

    while (count < processes) {

        int found = 0;

        for (int i = 0; i < processes; i++) {

            if (!finished[i]) {

                // ✅ TODO 2 FIX: Check if process can run
                int j;
                for (j = 0; j < resources; j++) {
                    if (need[i][j] > available[j]) {
                        break;
                    }
                }

                // ✅ TODO 3 FIX: Process can run
                if (j == resources) {

                    // ✅ TODO 4 FIX: Release resources
                    for (int k = 0; k < resources; k++) {
                        available[k] += alloc[i][k];
                    }

                    safeSeq[count++] = i;
                    finished[i] = 1;
                    found = 1;
                }
            }
        }

        // ✅ TODO 5 FIX: Unsafe state check
        if (!found) {
            printf("\nSystem is in UNSAFE state\n");
            return 0;
        }
    }

    printf("\nSystem is in SAFE state\n");
    printf("Safe sequence: ");

    for (int i = 0; i < processes; i++) {
        printf("P%d ", safeSeq[i]);
    }

    printf("\n");

    return 0;
}