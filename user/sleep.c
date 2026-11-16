#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{  
    // 没有参数需要提示用户
    if(argc != 2)
    {
        char *error = "need argument";
        write(1, error, 13); 
        write(1, "\n", 1);
        exit(0);
    }
    else
    {
        int tick = atoi(argv[1]);
        pause(tick);
        exit(0);
    }
}
