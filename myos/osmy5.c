#include<stdio.h>
#include<stdbool.h>

int main()
{
  int n, m, i, j;
  
  printf("Enter The Number Of Processes: ");
  scanf("%d",&n);
  
  printf("Enter The Number Of Resources: ");
  scanf("%d",&m);
  
  int alloc[n][m] , max[n][m] , avail[m];
  int need[n][m], safeseq[n];
  int finish[n];
  
   printf("Enter a Allocation Matrix: \n");
  
  for(i =0; i < n; i++)
  {
    for(j = 0; j<m; j++)
    {
      scanf("%d",&alloc[i][j]);
      
    }
  }
  
  printf("Enter a Maximum Matrix: \n");
  
  for(i =0; i < n; i++)
  {
    for(j = 0; j<m; j++)
    {
      scanf("%d",&max[i][j]);
      
    }
  }
  
  printf("Enter a Available Matrix: \n");
  
  for(i =0; i < m ; i++ )
  {
    scanf("%d",&avail[i]);
    
  }
  
  for(i = 0; i < n; i++)
  {
    for(j =0; j < n; j++ )
    {
       need[i][j] = max[i][j] - alloc[i][j];
    }
    finish[i] = false;
  }
  
  int count = 0;
  
  while(count < n )
  {
      bool found = false ;
   for(i =0; i < n ; i++)
   {
    
       bool canAllocate = true;
       if(!finish[i])
       {
          
          for(j = 0 ; j < m ; j++)
          {
              if(need[i][j] > avail[j])
              {
                canAllocate = false;
                break;
              }
          }
       }
       
       if(canAllocate)
       {
         for(j =0; j< m; j++)
         {
            avail[j] += alloc[i][j];
         }
         safeseq[count++] = i;
         finish[i] = true;
         found = true;
       }
   }
   
   if(!found)
   {
      printf("\n System is in Unsafe State (Deadlock may Occure) \n");
      return 0;
   }
  }
  
  printf("\n System is in Safe State .\n safe sequence : ");
   for(i =0; i< n; i++)
   {
    printf("P%d",safeseq[i]);
    
    if(i != n - 1 ) printf(" --> ");
   }
   printf("\n");
   return 0;
}
