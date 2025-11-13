#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
using namespace std;

void bubbleSort(int a[], int n) {
    for (int i=0; i<n-1; i++)
        for (int j=0; j<n-i-1; j++)
            if (a[j] > a[j+1]) swap(a[j], a[j+1]);
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements: ";
    for (int i=0; i<n; i++) cin >> arr[i];

    bubbleSort(arr, n);
    cout << "Parent sorted array: ";
    for (int x : arr) cout << x << " ";
    cout << endl;

    pid_t pid = fork();

    if (pid == 0) {
        char *args[n + 2];
        args[0] = (char *)"./child";

        for (int i = 0; i < n; i++) {
            char *num = new char[12];
            sprintf(num, "%d", arr[i]);
            args[i + 1] = num;
        }
        args[n + 1] = nullptr;

        execve("./child", args, nullptr);
        perror("execve failed");
        exit(1);
    } else if (pid > 0) {
        wait(nullptr);
    } else {
        perror("Fork failed");
        return 1;
    }
}




#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "No array received\n";
        return 1;
    }

    cout << "Child Process: Array in reverse order: ";
    for (int i = argc - 1; i > 0; i--)
        cout << argv[i] << " ";
    cout << endl;
}

