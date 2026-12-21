#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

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
  //debug
  printf("调用find\n");

  struct dirent de;
  struct stat st;
  // 剔除路径后的文件或目录的名字
  char *name = fmtname(path);
  // 用来拼路径
  char buf[512];
  if(strcmp(name, target) == 0)
  {
    printf("%s\n", path);
  }

  int fd = open(path, O_RDONLY);
  if(fd < 0)
  {
    fprintf(2, "find: open %s failed\n", path);
    close(fd);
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
      if(read(fd, &de, sizeof(de)) != sizeof(de))
        break;

      if(strcmp(de.name, name) == 0)
        printf("%s\n", buf);
      break;
    case T_DIR:
      //准备在buf内拼接路径，用来递归
      strcpy(buf, path);
      char *p = buf + strlen(path);
      *p++ = '/'; //分隔目录，实现./a/b/c这样的目录结构
                  
      // debug
      int count = 1;
      int readNum = 0;

      while((readNum = read(fd, &de, sizeof(de))) == sizeof(de))            
      {

        if(de.inum == 0)
          continue;

        // 去掉多余的.和..目录
        if(strcmp(p, ".") == 0 || strcmp(p, "..") == 0)
          continue;
        
        // 连接路径，现在buf里面的就是 `oldPath/newDir` 这样的路径
        memmove(p, de.name, strlen(de.name));
        p[sizeof(de.name)] = '\0';
        
        //debug
        printf("第%d次循环，当前目录: %s\n", count++, buf);
        printf("当前de.name: %s\n", de.name);
        printf("当前name: %s\n", name);
        printf("当前buf: %s\n", buf);
        printf("\n");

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
  if (argc != 3) {
    fprintf(2, "find: invalid argument. useage: find [path] target\n");
    exit(1);
  }

  find(argv[1], argv[2]);
  exit(0);

  fprintf(2, "find: something wrong\n");
  exit(1);
}
