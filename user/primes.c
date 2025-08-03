#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
atoi(const char *s);

void read_write(int fd1, int fd2, int dividend){
    char buf[3] = {0};
    int i = 0;
    int n;
    while(read(fd1, buf+i, 1) > 0){
        if(buf[i] == '\n'){
            n = atoi(buf);
            if((n%dividend) != 0 || n == dividend){
                if(dividend == 7)
                    printf("prime %d\n", n);    
                else
                    fprintf(fd2, "%d\n", n);
            }
                i = 0;
            continue;
        }
        ++i;
    }
}
int main(int argc, char ** argv){
    int pipe1[2];
    close(0);
    close(2);
    pipe(pipe1);    //parent to 2
    if(fork() == 0){
        //2
        close(pipe1[1]);
        int pipe2[2];
        pipe(pipe2);    //2 to 3
        if(fork() == 0){
            //3
            close(pipe1[0]);
            close(pipe2[1]);
            int pipe3[2];
            pipe(pipe3);
            if(fork() == 0){
                //5
                close(pipe2[0]);
                close(pipe3[1]);
                int pipe4[2];
                pipe(pipe4);
                if(fork()==0){
                    //7
                    close(pipe4[1]);
                    close(pipe3[0]);
                    read_write(pipe4[0], 1, 7);
                    close(pipe4[0]);
                    exit(0);
                }else{
                    //5
                    close(pipe4[0]);
                    int fd = dup(pipe4[1]);
                    read_write(pipe3[0], fd, 5);
                    close(fd);
                    close(pipe3[0]);
                    close(pipe4[1]);
                    wait(0);
                    exit(0);
                }
            }else{
                //3
                close(pipe3[0]);
                int fd = dup(pipe3[1]);
                read_write(pipe2[0], fd, 3);
                close(pipe2[0]);
                close(fd);
                close(pipe3[1]);
                wait(0);
                exit(0);
            }
        }else{
            //2
            close(pipe2[0]);
            int fd = dup(pipe2[1]);      
            read_write(pipe1[0], fd, 2);
            close(pipe1[0]);
            close(pipe2[1]);
            close(fd);
            wait(0);
            exit(0);
        }
    }else{
        //主进程
        close(pipe1[0]);
        int fd = dup(pipe1[1]);
        for(int i = 0; i < 34; ++i){
            fprintf(fd , "%d\n", i+2);
        }
        close(pipe1[1]);
        close(fd);
        wait(0);
        exit(0);
    } 
    
}