

#include<stdio.h>
#include<sys/stat.h>
#include<sys/mman.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

#define SHM_NAME "/my_shm"
#define SIZE 1024

int main(){
    int fd;
    char *ptr;
    
    //create or open shared memory object
    fd = shm_open(SHM_NAME,O_CREAT | O_RDWR,0666);
    if(fd == -1){
       perror("shm_open");
       return 1;
      }
   
   //set size
   ftruncate(fd,SIZE);
   
   //map shared memory
   ptr = mmap(NULL,SIZE,PROT_READ | PROT_WRITE, MAP_SHARED,fd,0);
    if(ptr == MAP_FAILED){
       perror("mmap");
       return 1;
   }
   
   //write data
   strcpy(ptr,"hello from producer process!");
   printf("producer has written the message.\n");
   
   //cleanup
   munmap(ptr,SIZE);
   close(fd);
   return 0;
   }
