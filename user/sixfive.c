#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

static char separations[] = {'-', '\r', '\t', '\n', '.', '/', ' ', ',', '\0'};
static char buf;
// 用来标记目前遍历的内容内容是不是有一个分隔符再前方
static char bisToken = 1;
// 标记当前遍历的内容前是否包含未闭合数字
static int bhaveNum = 0;

int IsMutiple(int a)
{
  if(a % 5 == 0 || a % 6 == 0)
    return 1;
  else
    return 0;
}

void sixfive(int fd)
{
  // 要打印出来的数字
  int currentNum = 0;

  // debug用,标记现在在第几次循环
  // int debuglog = 0;

  while(1)
  {
    int n = read(fd, &buf, 1);

    //debug 
    //debuglog++;
    
    // 遇到文件EOF，结束
    if(n == 0) 
    {
      //debug
      //printf("遇到EOF，当前buf: %c\n", buf);

      if(IsMutiple(currentNum) && bhaveNum == 1)
        printf("%d\n", currentNum);

      return;
    }

    /**
    // debug
    if(buf == '\n')
      printf("第%d次循环, 当前buf: 换行符\n", debuglog);
    else
      printf("第%d次循环, 当前buf: %c\n", debuglog, buf);
    **/

    if(n < 0)
    {
      fprintf(2, "sixfive: read file error\n");
      exit(1);
    }
    
    // 遇到分隔符
    if(strchr(separations, buf) != 0) 
    {
      // debug
      //printf("遇到分隔符, bhavNum = %d, bisToken = %d\n", bhaveNum, bisToken);
      
      // 判断当前是否正在遍历的这个字符是否处于被包在分隔符中间的数字
      if(bhaveNum == 1 && bisToken == 1)
      {
        if(IsMutiple(currentNum))
          printf("%d\n", currentNum);

        currentNum = 0;

        bhaveNum = 0;
      }
      else
      {
        // 不符合上面的情况，说明现在遇到了连续的分隔符，标记一下，继续读下一个
        bisToken = 1;
        continue;
      }
    }
    else //遇到数字
    {
      //debug
      //printf("遇到数字, bhavNum = %d, bisToken = %d\n", bhaveNum, bisToken);

      currentNum = currentNum * 10 + (buf - '0');
      bhaveNum = 1;
    }
    
  }
}

int main(int argc, char *argv[])
{
  if(argc < 1)
  {
    fprintf(2, "not valid, usage: sixfive [path1] [path2]...\n");
    exit(1);
  }

  // 将fd = 0标准输入当作参数
  if(argc == 1)
  {
    sixfive(0);
    exit(0);
  }


  for(int i = 1; i < argc; i++)
  {
    int fd = open(argv[i], O_RDONLY);
    if(fd < 0)
    {
      fprintf(2, "sixfive: cannot open %s\n", argv[i]);
      exit(2);
    }

    sixfive(fd);
    close(fd);
  }

  exit(0);
}
