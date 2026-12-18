#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

// 将路径的最后一个目录单独挑出来
// 比如/root/a/b输入后返回b
char *fmtname(char *path)
{
  static char buf[DIRSIZ + 1];
  char *p;

  // Find first character after last slash.
  for (p = path + strlen(path); p >= path && *p != '/'; p--);
  p++;

  // Return blank-padded name.
  if (strlen(p) >= DIRSIZ)
    return p;
  memmove(buf, p, strlen(p));
  memset(buf + strlen(p), ' ', DIRSIZ - strlen(p));
  buf[sizeof(buf) - 1] = '\0';
  return buf;
}

void find(char *path)
{

}

int main(int argc, char *argv[])
{
  int i;

  if (argc < 2) {
    find(".");
    exit(0);
  }
  for (i = 1; i < argc; i++)
    find(argv[i]);
  exit(0);
}
