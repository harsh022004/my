#include <stdio.h>

#define FRAME_SIZE 4

int inFrame(int frame[], int page)
{
    for (int i = 0; i < FRAME_SIZE; i++)
    {
        if (frame[i] == page)
            return 1;
    }
    return 0;
}

int lruIndex(int time[], int n)
{
    int min = time[0], index = 0;
    for (int i = 1; i < n; i++)
    {
        if (time[i] < min)
        {
            min = time[i];
            index = i;
        }
    }
    return index;
}

int optimalIndex(int frame[], int pages[], int n, int start)
{
    int farthest = start, index = -1;
    for (int i = 0; i < FRAME_SIZE; i++)
    {
        int j;
        for (j = start; j < n; j++)
        {
            if (frame[i] == pages[j])
                break;
        }
        if (j == n)
            return i; // This page will never be used again
        if (j > farthest)
        {
            farthest = j;
            index = i;
        }
    }
    return (index == -1) ? 0 : index;
}

int main()
{
    int n, pages[100], frame[FRAME_SIZE];
    int time[FRAME_SIZE];
    int page_faults_fcfs = 0, page_faults_lru = 0, page_faults_optimal = 0;

    printf("Enter Number of Pages: ");
    scanf("%d", &n);

    printf("Enter Page Reference String: \n");
    for (int i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    //------------------ FCFS ------------------

    for (int i = 0; i < FRAME_SIZE; i++)
        frame[i] = -1;

    int next_replace = 0;
    for (int i = 0; i < n; i++)
    {
        if (!inFrame(frame, pages[i]))
        {
            frame[next_replace] = pages[i];
            next_replace = (next_replace + 1) % FRAME_SIZE;
            page_faults_fcfs++;
        }
    }

    //------------------ LRU ------------------

    for (int i = 0; i < FRAME_SIZE; i++)
    {
        frame[i] = -1;
        time[i] = 0;
    }

    int timer = 0;

    for (int i = 0; i < n; i++)
    {
        timer++;
        if (inFrame(frame, pages[i]))
        {
            // Update time if page is already present
            for (int j = 0; j < FRAME_SIZE; j++)
            {
                if (frame[j] == pages[i])
                {
                    time[j] = timer;
                    break;
                }
            }
        }
        else
        {
            page_faults_lru++;
            int empty = -1;
            for (int j = 0; j < FRAME_SIZE; j++)
            {
                if (frame[j] == -1)
                {
                    empty = j;
                    break;
                }
            }

            if (empty != -1)
            {
                frame[empty] = pages[i];
                time[empty] = timer;
            }
            else
            {
                int idx = lruIndex(time, FRAME_SIZE);
                frame[idx] = pages[i];
                time[idx] = timer;
            }
        }
    }

    //------------------ OPTIMAL ------------------

    for (int i = 0; i < FRAME_SIZE; i++)
        frame[i] = -1;

    for (int i = 0; i < n; i++)
    {
        if (!inFrame(frame, pages[i]))
        {
            page_faults_optimal++;
            int empty = -1;
            for (int j = 0; j < FRAME_SIZE; j++)
            {
                if (frame[j] == -1)
                {
                    empty = j;
                    break;
                }
            }

            if (empty != -1)
            {
                frame[empty] = pages[i];
            }
            else
            {
                int idx = optimalIndex(frame, pages, n, i + 1);
                frame[idx] = pages[i];
            }
        }
    }

    //------------------ OUTPUT ------------------

    printf("\nPage Faults (FCFS): %d", page_faults_fcfs);
    printf("\nPage Faults (LRU): %d", page_faults_lru);
    printf("\nPage Faults (Optimal): %d\n", page_faults_optimal);

    return 0;
}

