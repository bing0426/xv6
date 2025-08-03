#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        fprintf(2, "Usage: %s <command>", argv[0]);
        exit(-1);
    }
    //printf("%d \n", argc);
    char buf[256] = {0};
    int i = 0;
    while ((read(0, buf + i, 1)) != 0)
    {
        if (buf[i] == '\n')
        {
            buf[i] = '\0';
            if (fork() == 0)
            {
                char *args[argc+1];
                for (int i = 1; i < argc ; ++i)
                {
                    args[i-1] = argv[i];
                }
                args[argc - 1] = buf;
                args[argc] = 0;
                //for(int i = 0; i < argc; ++i){
                //    printf("%s \n", args[i]);
                //}
                exec(argv[1], args);
                exit(0);
            }
            else
            {
                wait(0);
                i = 0;
                continue;
            }
        }
        ++i;
    }
    /*buf[i] = '\0';
    printf("41: %s", buf);
    if (fork() == 0)
    {
        char *args[argc];
        for (int i = 0; i < argc - 2; ++i)
        {
            args[i] = argv[i + 2];
        }
        args[argc - 2] = buf;
        args[argc - 1] = 0;
        exec(argv[1], args);
        exit(0);
    }else{
        wait(0);
        exit(0);
    }*/
   exit(0);
}