#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h> 

#define SIZE 5

void sort_array(int *arr , int size)
{
  int temp , i ,j;
  for( i =0; i < size ; i++)
  {
  	for(j = i + 1; j < size ; j++ )
  	{
  		if(arr[i] > arr[j])
  		{
  			temp = arr[i];
  			arr[i]=arr[j];
  			arr[j]=temp;
		}
  		
    }
 }	
}

void print_array(int *arr , int size )
{
	int i ;
	for(i = 0; i < size ; i++)
	{
		printf("%d ",arr[i]);
		
	}
	printf("\n");
}

int main()
{
	int arr[SIZE] = {9,8,1,2,5};
	pid_t pid;
	int status;
	
	printf("UNSORTED ARRAY : ");
	print_array(arr,SIZE);
	
	pid = fork();
	
	if(pid < 0)
	{
		perror("Fork Failed");
		exit(EXIT_FAILURE);
	}
	
	if(pid == 0)
	{
		printf("\n --- CHILD PROCESS--- \n");
		printf("Child PID: %d , Parent PID: %d \n",getpid(),getppid());
		sort_array(arr,SIZE);
		printf("Sorted Array By Child : ");
		print_array(arr,SIZE);
		printf("Child Exiting Now ... \n ");
		printf("Child Becomes ZOMBIE until parent calls wait(). \n");
		exit(EXIT_SUCCESS);
	}
	else
	{
		printf("\n---PARENT PROCESS---\n");
		printf("Child PID : %d , Parent PID: %d ", getpid(),pid);
		printf("Parent Sleeping For 10 Second ...(Child will Finish and Become Zombie )\n");
		printf("check zombie Using : ps -l | grep %d \n",pid );
		sleep(10);
		
		waitpid(pid , &status, 0);
		printf("\n Parent Collected Zombie ..\n");
		
		pid_t pid2 = fork();
		
		if(pid2 == 0)
		{
			printf("\n ---NEW CHILD PROCESS(ORPHAN DEMO)\n");
			printf("\nParent PID : %d , Child PID : %d \n",getpid(),getppid());
			printf("sleeping 5 second so parent exits first .. \n");
			sleep(5);
			printf("Now My Parent PID Changed to %d \n ",getppid());
			printf("I am now an ORPHAN process .\n");
			exit(0);
		}
		else
		{
			printf("\n Parent Exiting Now ... \n");
		}
	}
	
	
	
	return 0;
}
