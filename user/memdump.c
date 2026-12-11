#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data, int len)
{
  // 记录目前已经遍历了多少内存，用来避免超过len
  int UsedMem = 0;
  char *currentFmt = fmt;

  // 遍历要打印的格式
  while(*currentFmt != '\0')
  {
    switch(*currentFmt)
    {
      case 'i':
        // 需要 4 字节：data[UsedMem..UsedMem+3] 当 int 读
        if(UsedMem + 4 > len) { printf("memdump: not enough data for '%c'\n", *currentFmt); return; }
        printf("%d\n", *(int *)(data + UsedMem));
        UsedMem += 4;
        break;
      case 'p':
        // 需要 8 字节：当 64 位整数读，按 16 进制打印
        if(UsedMem + 8 > len) { printf("memdump: not enough data for '%c'\n", *currentFmt); return; }
        printf("%lx\n", *(uint64 *)(data + UsedMem));
        UsedMem += 8;
        break;
      case 'h':
        // 需要 2 字节：当 short 读
        if(UsedMem + 2 > len) { printf("memdump: not enough data for '%c'\n", *currentFmt); return; }
        printf("%d\n", *(short *)(data + UsedMem));
        UsedMem += 2;
        break;
      case 'c':
        // 需要 1 字节：直接就是字符
        if(UsedMem + 1 > len) { printf("memdump: not enough data for '%c'\n", *currentFmt); return; }
        printf("%c\n", data[UsedMem]);
        UsedMem += 1;
        break;
      case 's':
        // 需要 8 字节：里面是一个指向 C 字符串的指针，解引用后再打印
        if(UsedMem + 8 > len) { printf("memdump: not enough data for '%c'\n", *currentFmt); return; }
        printf("%s\n", *(char **)(data + UsedMem));
        UsedMem += 8;
        break;
      case 'S':
        // 变长：剩下的字节就是字符串，打到 '\0' 或有效数据末尾，谁先到算谁
        while(data[UsedMem] != '\0' && UsedMem <= len)
        {
          printf("%c", data[UsedMem]);
          UsedMem++;
        }
        break;
      default:
        break;
    }

    currentFmt++;
  }
}

int
main(int argc, char *argv[])
{
  if (argc == 1) {
    printf("Example 1:\n");
    int a[2] = {61810, 2026};
    memdump("ii", (char *)a, sizeof(a));

    printf("Example 2:\n");
    memdump("S", "a string", sizeof("a string"));

    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *)&s, sizeof(s));

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;

    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");

    printf("Example 4:\n");
    memdump("pihcS", (char *)&example, sizeof(example));

    printf("Example 5:\n");
    memdump("sccccc", (char *)&example, sizeof(example));
  } else if (argc == 2) {
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while (n < sizeof(data)) {
      int nn = read(0, data + n, sizeof(data) - n);
      if (nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data, n);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}
