#include <stdio.h>

#define MAX 20

int main() {
    int n, burst[MAX], waiting[MAX], turnaround[MAX];
    int totalWaiting = 0, totalTurnaround = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter burst times:\n");
    for(int i = 0; i < n; i++) {
        printf("P%d: ", i);
        scanf("%d", &burst[i]);
    }

    // First process waiting time is 0
    waiting[0] = 0;

    // Calculate waiting times
    for(int i = 1; i < n; i++) {
        waiting[i] = waiting[i-1] + burst[i-1];
    }

    // Calculate turnaround times
    for(int i = 0; i < n; i++) {
        turnaround[i] = burst[i] + waiting[i];
    }

    // Display results
    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");

    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n",
               i,
               burst[i],
               waiting[i],
               turnaround[i]);

        totalWaiting += waiting[i];
        totalTurnaround += turnaround[i];
    }

    float avgWaiting = (float) totalWaiting / n;
    float avgTurnaround = (float) totalTurnaround / n;

    printf("\nAverage Waiting Time: %.2f\n", avgWaiting);
    printf("Average Turnaround Time: %.2f\n", avgTurnaround);

    return 0;
}