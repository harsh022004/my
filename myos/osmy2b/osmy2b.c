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
	printf("\n MAIN program sorted array :");
	for(i = 0; i < size ; i++)
	{
		printf("%d ",arr[i]);
		
	}
	printf("\n");
}
 int main()
 {
 
    int n ;
    printf("Enter the number of elements: ");
    scanf("%d",&n);
    int arr[n];
    printf("Enter %d elements: \n",n);
    for(int i = 0; i < n ; i++)
    {
       scanf("%d",&arr[i]);
    }
    
    sort_array(arr,n);
    print_array(arr,n);
    
    pid_t pid = fork();
    
    if(pid < 0)
    {
      perror("fork failed");
      exit(1);
    }
    else if( pid == 0)
    {
          printf("\n child Excuting array in reverse order :");
          
          char *args[n + 2];
          args[0] ="./rev";
          
          for( int i =0; i< n ; i++)
          {
            char *num = malloc(10);
            sprintf(num, "%d ",arr[i]);
            args[i + 1] = num;
            
          }
          args[n + 1] = NULL;
          
          execve("./rev",args,NULL);
          perror("Execve Failed");
          exit(1);
    }
    else
    {
       printf("child Process is Finished \n");
    }
    return 0;
 }
