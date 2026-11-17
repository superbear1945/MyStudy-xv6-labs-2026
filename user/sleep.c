#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{  
    // 没有参数需要提示用户
    if(argc != 2)
    {
        printf("need argument\n");
        exit(1);
    }
    else
    {
        int tick = atoi(argv[1]);
        pause(tick);
        exit(0);
    }
}
