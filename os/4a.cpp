#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

int buf[5],in=0,out=0;
sem_t empty,full;
pthread_mutex_t m;
void *producer(void*){
    while(true){
        sem_wait(&empty);
        pthread_mutex_lock(&m);
        int n=rand()%10;
        buf[in]=n;
        in=(in+1)%5;
        pthread_mutex_unlock(&m);
        sem_post(&full);
        sleep(1);
    }
    return nullptr;
}  
void *consumer(void*){
    while(true){
        sem_wait(&full);
        pthread_mutex_lock(&m);
        
        int n=buf[out];
        out=(out+1)%5;
        pthread_mutex_unlock(&m);
        sem_post(&empty);
        sleep(1);
    }
    return nullptr;
}  
int main(){
    pthread_t prod,cons;
    pthread_mutex_init(&m,nullptr);
    sem_init(&empty,0,5);
    sem_init(&full,0,0);
    pthread_create(&prod,nullptr,producer,nullptr);
    pthread_create(&cons,nullptr,consumer,nullptr);
    pthread_join(prod,nullptr);
    pthread_join(cons,nullptr);
    pthread_mutex_destroy(&m);
    sem_destroy(&empty);
    sem_destroy(&full);
}

