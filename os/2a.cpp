#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1])
                swap(a[j], a[j + 1]);
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Fork failed.\n";
        return 1;
    }

    if (pid == 0) {
        // Child process
        cout << "\nChild Process (PID: " << getpid() << ") using Selection Sort...\n";
        selectionSort(arr, n);
        cout << "Child sorted array: ";
        for (int x : arr) cout << x << " ";
        cout << "\n";
        sleep(5); // Child waits to show orphan behavior if parent exits
        _exit(0);
    } 
    else {
        // Parent process
        cout << "\nParent Process (PID: " << getpid() << ") using Bubble Sort...\n";
        bubbleSort(arr, n);
        cout << "Parent sorted array: ";
        for (int x : arr) cout << x << " ";
        cout << "\n";

        sleep(5); // Child finishes before parent waits → zombie temporarily
        wait(nullptr); 
        cout << "Parent: Child completed.\n";
    }
}

