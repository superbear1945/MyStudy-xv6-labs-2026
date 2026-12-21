#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"
#include "user/user.h"

// 记录当前是否有-exec指令
static int execFlag = 0;
// 记录-exec后的指令和数量，后续给exec()这个systemcall用
static char *execArgv[MAXARG];
static int execArgc = 0;

// 将路径的最后一个目录单独挑出来
// 比如/root/a/b输入后返回b
// 把ls.c里面的这个抄了过来，但是去掉了拼接空格的步骤
char *fmtname(char *path)
{
  char *p;

  // Find first character after last slash.
  for (p = path + strlen(path); p >= path && *p != '/'; p--);
  p++;

  return p;
}

void find(char *path, char *target)
{

  struct dirent de;
  struct stat st;
  // 剔除路径后的文件或目录的名字
  char *name = fmtname(path);
  // 用来拼路径
  char buf[512];
  
  // 匹配到完整路径
  if(strcmp(name, target) == 0)
  {
    if(execFlag == 0)
    {
      printf("%s\n", path);
    }
    else 
    {
      // 把path拼在exec要执行的参数后面，每次匹配到都改同一个位置
      execArgv[execArgc] = path;
      execArgv[execArgc + 1] = 0;
      int pid = fork();
      if(pid > 0) //父进程
      {
        wait(0);
      }
      else if(pid == 0) //子进程
      {
        exec(execArgv[0], execArgv);
        fprintf(2, "find: exec command %s failed\n", execArgv[0]);
        exit(1);
      }
      else
      {
        fprintf(2, "find: fork failed\n");
        return;
      }
    }
  }

  int fd = open(path, O_RDONLY);
  if(fd < 0)
  {
    fprintf(2, "find: open %s failed\n", path);
    return;
  }

  // 把fd指向的文件的inode信息提取出来并判断是否有效
  if(fstat(fd, &st) < 0) 
  {
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch(st.type)
  {
    case T_DEVICE:
      break;
    case T_FILE:
      break;
    case T_DIR:
      // 检查目录路径长度，避免buf越界
      // 第一个+1是路径中间的'/', 第二个+1是末尾的'\0',剩下的是纯字符串
      if((strlen(path) + 1 + DIRSIZ + 1) > sizeof(buf))
      {
        fprintf(2, "find: path too long\n");
        break;
      }

      //buf内拼接路径，用来递归
      strcpy(buf, path);


      char *p = buf + strlen(path);
      *p++ = '/'; //分隔目录，实现./a/b/c这样的目录结构
                  
      // debug
      // int count = 1;

      int readNum = 0;

      while((readNum = read(fd, &de, sizeof(de))) == sizeof(de))            
      {

        if(de.inum == 0)
          continue;
        
        // 连接路径，现在buf里面的就是 `oldPath/newDir` 这样的路径
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = '\0';
        
        // 去掉多余的.和..目录
        if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
          continue;

        //debug
        /*
        printf("第%d次调用find\n", ++findCount);
        printf("第%d次循环，当前正在看的目录: %s\n", count++, buf);
        printf("当前de.name(正在看的文件或子目录的名字): %s\n", de.name);
        printf("当前name(正在看的目录名): %s\n", name);
        printf("当前buf: %s\n", buf);
        printf("\n");
        */

        find(buf, target);
      }
      break;
    default:
      fprintf(2, "find: something wrong\n");
      exit(1);
  }

  close(fd);
}

int main(int argc, char *argv[])
{
  if (argc < 3) {
    fprintf(2, "find: invalid argument. usage: find [path] target [-exec] [file]\n");
    exit(1);
  }

  if(argc == 3)
  {
    find(argv[1], argv[2]);
    exit(0);
  }

  if(argc >= 5 && strcmp(argv[3], "-exec") == 0)
  {
    // 进入有exec的模式
    execFlag = 1;

    // 填充execArgv数组, 同时用execArgc记录当前有几个指令
    for(int i = 4; i < argc; i++)
    {
      if(execArgc >= MAXARG - 2)
      {
        fprintf(2, "find: too many argument after -exec, max are %d\n", MAXARG - 2);
        exit(1);
      }
      execArgv[execArgc++] = argv[i];
    }
    find(argv[1], argv[2]);
    exit(0);
  }
  else
  {
    fprintf(2, "find: invalid argument. usage: find [path] target [-exec] [file]\n");
    exit(1);
  }


  fprintf(2, "find: something wrong\n");
  exit(1);
}
