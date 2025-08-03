#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"


void find(char* path, char* fname){
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;
    if((fd = open(path, 0)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }
    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
        return;
    }
    switch(st.type){
        case T_FILE:
            fprintf(2, "find: %s is not path\n",path);
            break;
        case T_DIR:
            if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
                printf("ls: path too long\n");
                break;
            }
            strcpy(buf, path);
            p = buf+strlen(buf);
            *p++ = '/';
            while(read(fd, &de, sizeof(de)) == sizeof(de)){
                if(de.inum == 0)
                    continue;
                if(strcmp(de.name, ".")==0 || strcmp(de.name, "..")==0)
                    continue;
                memmove(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0;
                if(stat(buf, &st) < 0){
                    printf("ls: cannot stat %s\n", buf);
                    continue;
                }
                switch(st.type){
                    case T_FILE:
                        if(strcmp(de.name, fname)==0)
                            printf("%s\n",buf);
                        break;
                    case T_DIR:
                        find(buf, fname);
                        break;
                }
            }
            break;
    }
}

int main(int argc, char* argv[]){
    if(argc < 3){
        fprintf(2, "Usage: %s <path> <filename>\n",argv[0]);
        exit(-1);
    }
    find(argv[1], argv[2]);
    exit(0);
}