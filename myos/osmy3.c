#include <stdio.h>

// ---------------- SJF Preemptive ----------------
void sjf_preemptive() {
    int n;
    printf("\nEnter number of processes for SJF: ");
    scanf("%d", &n);

    int at[10], bt[10], rt[10], wt[10], tat[10], ct[10];
    int time = 0, count = 0, i, smallest;
    float avgwt = 0, avgtat = 0;
    int gantt[100], gi = 0;

    for (i = 0; i < n; i++) {
        printf("Enter Arrival Time and Burst Time for Process %d: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    printf("\n--- SJF (Preemptive) ---\n");

    while (count != n) {
        smallest = -1;
        int min = 9999;
        for (i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0 && rt[i] < min) {
                min = rt[i];
                smallest = i;
            }
        }

        if (smallest == -1) {  // No process yet
            time++;
            continue;
        }

        rt[smallest]--;
        gantt[gi++] = smallest + 1;
        time++;

        if (rt[smallest] == 0) {
            count++;
            ct[smallest] = time;
            tat[smallest] = ct[smallest] - at[smallest];
            wt[smallest] = tat[smallest] - bt[smallest];
            avgwt += wt[smallest];
            avgtat += tat[smallest];
        }
    }

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nGantt Chart:\n|");
    for (i = 0; i < gi; i++)
        printf(" P%d |", gantt[i]);
    printf("\n");
    //for (i = 1; i <= gi; i++)
     //   printf("  %d", i);
    //printf("\n");

    printf("\nAverage Waiting Time = %.2f", avgwt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgtat / n);
}

// ---------------- Round Robin ----------------
void round_robin() {
    int n, qt;
    printf("\nEnter number of processes for Round Robin: ");
    scanf("%d", &n);

    int at[10], bt[10], rt[10], wt[10], tat[10], ct[10];
    int time = 0, count = 0, i;
    float avgwt = 0, avgtat = 0;
    int gantt[100], gi = 0;

    for (i = 0; i < n; i++) {
        printf("Enter Arrival Time and Burst Time for Process %d: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &qt);

    printf("\n--- Round Robin ---\n");

    while (count != n) {
        int done = 0;
        for (i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0) {
                done = 1;
                if (rt[i] > qt) {
                    for (int k = 0; k < qt; k++) gantt[gi++] = i + 1;
                    time += qt;
                    rt[i] -= qt;
                } else {
                    for (int k = 0; k < rt[i]; k++) gantt[gi++] = i + 1;
                    time += rt[i];
                    rt[i] = 0;
                    count++;
                    ct[i] = time;
                    tat[i] = ct[i] - at[i];
                    wt[i] = tat[i] - bt[i];
                    avgwt += wt[i];
                    avgtat += tat[i];
                }
            }
        }
        if (!done) time++; // CPU idle
    }

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nGantt Chart:\n|");
    for (i = 0; i < gi; i++)
        printf(" P%d |", gantt[i]);
    printf("\n");
    //for (i = 1; i <= gi; i++)
     //   printf("  %d", i);
    //printf("\n");

    printf("\nAverage Waiting Time = %.2f", avgwt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgtat / n);
}

// ---------------- Main ----------------
int main() {
    sjf_preemptive();
    round_robin();
    return 0;
}

