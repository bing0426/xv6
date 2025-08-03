#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
atoi(const char *s);

int main(int argc, char* argv[]){
    if(argc <= 1){
        fprintf(2, "usage: %s <number>\n",argv[0]);
        exit(1);
    }
    int n;
    n = atoi(argv[1]);
    sleep(n+1);
    exit(0);
}