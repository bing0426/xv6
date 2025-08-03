#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define BUF_LEN		256

int mian(int argc, char** argv){
    int pipe_1[2]; //parent to child 
    int pipe_2[2]; //chila to parent
	char* parent = "ping";
	char* child = "pong";
    pipe(pipe_1);
    pipe(pipe_2);
    if(fork() == 0){
        /*child*/
		close(pipe_1[1]);
		close(pipe_2[0]);
		int ret = 0;
    	char buf[BUF_LEN];
        memset(buf, 0, (uint)BUF_LEN);
		/*
		ret = read(pipe_1[0], buf, 4);        
		if(ret < 0){
			fprintf(2, "read err\n");
			exit(-1);
		}
		*/
		while((read(pipe_1[0], buf+ret, 1)) > 0){
			++ret;
		}
		buf[ret] = '\0';
		fprintf(1,"%d: received %s\n", getpid(), buf);
		write(pipe_2[1], child, strlen(child));
		close(pipe_2[1]);
		exit(0);
    }
    else{
        /*parent*/
		close(pipe_2[1]);
		close(pipe_1[0]);
		int ret = 0;
    	char buf[BUF_LEN];
		write(pipe_1[1], parent, strlen(parent));
		close(pipe_1[1]);
        memset(buf, 0, (uint)BUF_LEN);
		/*
		ret = read(pipe_2[0], buf, 4);        
		if(ret < 0){
			fprintf(1, "read err\n");
			exit(-1);
		}
		*/
		while((read(pipe_2[0], buf+ret, 1)) > 0){
			++ret;
		}
		buf[ret] = '\0';
		fprintf(1,"%d: received %s\n", getpid(), buf);
		wait(0);
		exit(0);
    }
	exit(0);
}