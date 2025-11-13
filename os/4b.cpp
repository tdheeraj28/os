#include <iostream>
#include <thread>
#include <semaphore.h>
#include <mutex>
#include <unistd.h>
using namespace std;

sem_t wrt;              // Semaphore for writers
mutex mtx;              // Mutex for reader count
int cnt = 1;            // Shared data
int numreader = 0;      // Number of active readers

void writer(int wno) {
    sem_wait(&wrt);  // Writer wants exclusive access
    cnt = cnt * 2;
    cout << "Writer " << wno << " modified count to " << cnt << endl;
    sem_post(&wrt);  // Writer releases lock
}

void reader(int rno) {
    mtx.lock();
    numreader++;
    if (numreader == 1)
        sem_wait(&wrt);  // First reader locks writers
    mtx.unlock();

    cout << "Reader " << rno << ": read count as " << cnt << endl;
    sleep(1);

    mtx.lock();
    numreader--;
    if (numreader == 0)
        sem_post(&wrt);  // Last reader unlocks writers
    mtx.unlock();
}

int main() {
    sem_init(&wrt, 0, 1);
    
    thread readers[10];
    thread writers[5];

    // Reader numbers
    int rno[10] = {1,2,3,4,5,6,7,8,9,10};
    int wno[5]  = {1,2,3,4,5};

    // Create reader threads
    for (int i = 0; i < 10; i++)
        readers[i] = thread(reader, rno[i]);

    // Create writer threads
    for (int i = 0; i < 5; i++)
        writers[i] = thread(writer, wno[i]);

    // Join all reader threads
    for (int i = 0; i < 10; i++)
        readers[i].join();

    // Join all writer threads
    for (int i = 0; i < 5; i++)
        writers[i].join();

    sem_destroy(&wrt);
    return 0;
}

