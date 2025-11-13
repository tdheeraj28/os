#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdlib.h>
int main(){
    key_t key=ftok("shmfile",65);
    if(key==-1){
        perror("ftok");
    }
    int shmid=shmget(key,1024,0666);
    char *str=(char*)shmat(shmid,NULL,0);
    printf(str);
    if(shmdt(str)==-1){
        perror("shmdt");
    }
}



#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/ipc.h>
#include<sys/shm.h>
int main(){
   FILE *fp=fopen("shmfile","a");
   if(!fp){
    perror("fopen");
    exit(1);
   }
   fclose(fp);
   key_t key=ftok("shmfile",65);
   if(key==-1){
    perror("ftok");
    exit(1);

   }
   int shmid=shmget(key,1024,0666|IPC_CREAT);
   if(shmid==-1){
    perror("shmget");
    exit(1);

   }
   char *str=(char*)shmat(shmid,NULL,0);
   if(str==(char*)-1){
    perror("shmat");
    exit(1);

   }
   printf("enter message");
   if(!fgets(str,1024,stdin)==-1){
    perror("fegts");
   }
   str[strcspn(str,"\n")]='\0';
   printf("data written to shared memory");
   if(shmdt(str)==-1){
    perror("shmdt");
   }
}
