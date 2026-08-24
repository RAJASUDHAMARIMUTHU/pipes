//shared memory read process

#include<stdio.h>
#include<sys/mman.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>

#define SHM_NAME "/my_shm"
#define SIZE 1024

int main(){
   int fd;
   char *ptr;
   
   //open existing shared memory process
   
   fd=shm_open(SHM_NAME,O_RDONLY,0666);
   if(fd==-1){
     perror("shm open");
    return 1; }
     
     //map shared memory
     ptr=mmap(NULL,SIZE,PROT_READ,MAP_SHARED,fd,0);
     if(ptr==MAP_FAILED){
     perror("mmap");
     return 1;
     }
     //READ DATA
     printf("consumer received");
     
     //cleanup
     munmap(ptr,SIZE);
     close(fd);
     return 0;
     }
   
