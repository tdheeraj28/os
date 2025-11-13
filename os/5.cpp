#include <stdio.h>
int main() {
    int n, m;
    printf("Enter number of processes and resources: ");
    scanf("%d %d", &n, &m);
    int alloc[n][m], max[n][m], avail[m];
    int need[n][m], finish[n];
    vector<int> safeSeq;
    printf("\nEnter Allocation Matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);
    printf("\nEnter Max Matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);
    printf("\nEnter Available Resources (%d values):\n", m);
    for (int j = 0; j < m; j++)
        scanf("%d", &avail[j]);
    for (int i = 0; i < n; i++) {
        finish[i] = 0;
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
    }
    printf("\n--- Allocation Matrix ---\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++)
            printf("%d ", alloc[i][j]);
        printf("\n");
    }
    printf("\n--- Max Matrix ---\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++)
            printf("%d ", max[i][j]);
        printf("\n");
    }
    printf("\n--- Need Matrix ---\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }
    printf("\n--- Available Resources ---\n");
    for (int j = 0; j < m; j++)
        printf("%d ", avail[j]);
    printf("\n");
    
    int count = 0;
    while (count < n) {
        int found = 0;
        for (int p = 0; p < n; p++) {
            if (!finish[p]) {
                int canAllocate = 1;
                for (int j = 0; j < m; j++) {
                    if (need[p][j] > avail[j]) {
                        canAllocate = 0;
                        break;
                    }
                }
                if (canAllocate) {
                    for (int j = 0; j < m; j++)
                        avail[j] += alloc[p][j];
                    safeSeq.push_back(p);
                    count++;
                    finish[p] = 1;
                    found = 1;
                }
            }
        }
        if (!found) {
            printf("\nSystem is Unsafe\n");
            return 0;
        }
    }
    printf("\nsequence: ");
    for (int i = 0; i < n; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");
}

