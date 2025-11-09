#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to sort requests in ascending order
void sort(int arr[], int n)
{
    for(int i = 0; i < n - 1; i++)
        for(int j = i + 1; j < n; j++)
            if(arr[i] > arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
}

// ------------------- SSTF -------------------
void SSTF(int requests[], int n, int head)
{
    int done[n], seek = 0;
    for(int i = 0; i < n; i++) done[i] = 0;

    printf("\nSSTF Order: %d", head);

    for(int count = 0; count < n; count++)
    {
        int min = 9999, index = -1;
        for(int i = 0; i < n; i++)
        {
            if(!done[i] && abs(requests[i] - head) < min)
            {
                min = abs(requests[i] - head);
                index = i;
            }
        }
        seek += abs(requests[index] - head);
        head = requests[index];
        done[index] = 1;
        printf(" -> %d", head);
    }
    printf("\nTotal Seek Time = %d\n", seek);
}

// ------------------- SCAN -------------------
void SCAN(int requests[], int n, int head)
{
    int seek = 0;
    int temp[n + 1];
    for(int i = 0; i < n; i++)
        temp[i] = requests[i];
    temp[n] = head;
    n++;

    sort(temp, n);

    int pos;
    for(int i = 0; i < n; i++)
        if(temp[i] == head) { pos = i; break; }

    printf("\nSCAN Order: ");
    // Move up first (away from spindle)
    for(int i = pos; i < n; i++)
        printf("%d ", temp[i]);
    // Then back down
    for(int i = pos - 1; i >= 0; i--)
        printf("%d ", temp[i]);

    // Calculate seek time
    for(int i = pos; i < n - 1; i++)
        seek += abs(temp[i + 1] - temp[i]);
    seek += abs(temp[n - 1] - temp[pos - 1]);
    for(int i = pos - 1; i > 0; i--)
        seek += abs(temp[i] - temp[i - 1]);

    printf("\nTotal Seek Time = %d\n", seek);
}

// ------------------- C-LOOK -------------------
void CLOOK(int requests[], int n, int head)
{
    int seek = 0;
    int temp[n + 1];
    for(int i = 0; i < n; i++)
        temp[i] = requests[i];
    temp[n] = head;
    n++;

    sort(temp, n);

    int pos;
    for(int i = 0; i < n; i++)
        if(temp[i] == head) { pos = i; break; }

    printf("\nC-LOOK Order: ");
    // Move up first (away from spindle)
    for(int i = pos; i < n; i++)
        printf("%d ", temp[i]);
    // Jump back to the lowest and continue
    for(int i = 0; i < pos; i++)
        printf("%d ", temp[i]);

    // Calculate seek time
    for(int i = pos; i < n - 1; i++)
        seek += abs(temp[i + 1] - temp[i]);
    seek += abs(temp[n - 1] - temp[0]);
    for(int i = 0; i < pos - 1; i++)
        seek += abs(temp[i + 1] - temp[i]);

    printf("\nTotal Seek Time = %d\n", seek);
}

// ------------------- MAIN -------------------
int main()
{
    int n, head;

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    int requests[n];
    printf("Enter disk request sequence: ");
    for(int i = 0; i < n; i++)
        scanf("%d", &requests[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("\n---- Disk Scheduling Algorithms ----\n");

    SSTF(requests, n, head);
    SCAN(requests, n, head);
    CLOOK(requests, n, head);

    return 0;
}

