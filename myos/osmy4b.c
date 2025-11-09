#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
#include<semaphore.h>
#include<stdlib.h>
#include<stdint.h>

int readercount =0;
int shared_data=0;

sem_t wsem;
pthread_mutex_t mutex;

void READERUNIT (int reader_id)
{
   printf("The Read ID : %d And Reader Data : %d \n",reader_id,shared_data);
   sleep(1);
}

void WRITERUNIT (int writer_id )
{
    shared_data++;
   printf("The Read ID: %d And Written Data : %d \n", writer_id , shared_data);
   sleep(1);
   
}

void* reader(void* arg)
{ 
    int reader_id = (intptr_t)arg;
    
    while(1)
    {
       pthread_mutex_lock(&mutex);
       readercount++;
       if(readercount == 1)
       {
          sem_wait(&wsem);
       }
       pthread_mutex_unlock(&mutex);
       
       READERUNIT(reader_id);
       
       pthread_mutex_lock(&mutex);
       readercount--;
       if(readercount == 0)
       {
          sem_post(&wsem);
       }
       pthread_mutex_unlock(&mutex);
       
       sleep(1);
    }
}

void* writer(void* arg)
{
     int writer_id = (intptr_t)arg;
     
     while(1)
     {
     sem_wait(&wsem);
     WRITERUNIT(writer_id);
     sem_post(&wsem);
     sleep(1);
     }
}

int main()
{
    pthread_t rid[5] , wid[2];
    int  reader_ids[5] = {1,2,3,4,5};
    int  writer_ids[2]  = {1,2};
    int i , j ;
    
    sem_init(&wsem , 0 ,1);
    pthread_mutex_init(&mutex,NULL);
    
    for(i = 0; i <5 ; i++)
    {
      pthread_create(&rid[i],NULL,reader,(void*)(intptr_t)reader_ids[i]);
    }
    
    for(j = 0; j<2 ; j++)
    {
       pthread_create(&wid[i],NULL,writer,(void*)(intptr_t)writer_ids[j]);
       
    }
    
    for(i = 0; i <5 ; i++)
    {
       pthread_join(rid[i],NULL);
    }
    
    for(j = 0; j<2; j++)
    {
      pthread_join(wid[j],NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    sem_destroy(&wsem);
    return 0;
} 
