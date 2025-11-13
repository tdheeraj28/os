#include <bits/stdc++.h>
using namespace std;

void SSTF(int requests[], int n, int head)
{
    int done[n], count = 0, total = 0, pos = head;
    for (int i = 0; i < n; i++)
        done[i] = 0;

    printf("\nSSTF Sequence: %d", head);
    while (count < n)
    {
        int min = 9999, index = -1;
        for (int i = 0; i < n; i++)
        {
            if (done[i] == 0 && abs(requests[i] - pos) < min)
            {
                min = abs(requests[i] - pos);
                index = i;
            }
        }
        done[index] = 1;
        total += abs(requests[index] - pos);
        pos = requests[index];
        printf(" -> %d", pos);
        count++;
    }
    printf("\nTotal Head Movement (SSTF): %d\n", total);
}

void SCAN(int requests[], int n, int head, int disk_size)
{
    sort(requests, requests + n);
    int i, pos = n;

    for (i = 0; i < n; i++)
    {
        if (requests[i] > head)
        {
            pos = i;
            break;
        }
    }
    int total = (disk_size - 1) - head;
    total += disk_size - 1 - requests[0];
    printf("\nSCAN Sequence: %d", head);

    for (i = pos; i < n; i++)
    {
        head = requests[i];
        printf(" -> %d", head);
    }
    head = disk_size - 1;
    printf(" -> %d", head);

    for (i = pos - 1; i >= 0; i--)
    {
        head = requests[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Head Movement (SCAN): %d\n", total);
}

void CLOOK(int requests[], int n, int head)
{
    sort(requests, requests + n);
    int i, pos = n;

    for (i = 0; i < n; i++)
    {
        if (requests[i] > head)
        {
            pos = i;
            break;
        }
    }
    int total = (requests[n - 1]) - head;
    total += requests[n - 1] - requests[0];
    printf("\nSCAN Sequence: %d", head);

    for (i = pos; i < n; i++)
    {
        head = requests[i];
        printf(" -> %d", head);
    }
    head = requests[n - 1];
    printf(" -> %d", head);

    for (i = pos - 1; i >= 0; i--)
    {
        head = requests[i];
        printf(" -> %d", head);
    }
    printf("\nTotal Head Movement (C-LOOK): %d\n", total);
}

int main()
{
    int n, head, disk_size;
    printf("Enter number of requests: ");
    scanf("%d", &n);

    int requests[n];
    printf("Enter the request sequence: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &requests[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &disk_size);

    SSTF(requests, n, head);
    SCAN(requests, n, head, disk_size);
    CLOOK(requests, n, head);

    return 0;
}
