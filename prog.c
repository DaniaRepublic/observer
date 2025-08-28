#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/ptrace.h>

int main(void)
{
  printf("hi\n");

  // TODO: insert breakpoint here
  // __asm__("brk #0\n");
  __builtin_trap();

  printf("bye\n");

  return EXIT_SUCCESS;
}
