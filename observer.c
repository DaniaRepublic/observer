#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <sys/errno.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/ptrace.h>
    // process ID           see getpid(2)
    // parent process ID    see getppid(2)
    // process group ID     see getpgrp(2)
    // access groups        see getgroups(2)
    // working directory    see chdir(2)
    // root directory       see chroot(2)
    // control terminal     see termios(4)
    // resource usages      see getrusage(2)
    // interval timers      see getitimer(2)
    // resource limits      see getrlimit(2)
    // file mode mask       see umask(2)
    // signal mask          see sigaction(2), sigsetmask(2)
#include <sys/wait.h>

int main(int argc, char *argv[])
{
  printf("%d args:\n", argc);

  for (int i = 0; i < argc; i++) {
    char *arg = argv[i];
    printf("\targ %d: %s\n", i, arg);
  }

  // expect an executable filename as an argument
  assert(argc == 2);

  // check that executable exists
  char * filename = argv[1];
  FILE * file = fopen(filename, "r");
  assert(file != NULL);

  // forking creates a copy of the process with some distinctions (see man)
  pid_t pid = fork();
  if (pid == -1) {
    printf("error forking. errno = %d\n", errno);
    return EXIT_FAILURE;
  }

  //  struct timeval {
  //    time_t       tv_sec;   /* seconds since Jan. 1, 1970 */
  //    suseconds_t  tv_usec;  /* and microseconds */
  //  };

  // request time
  struct timeval tp;
  if (gettimeofday(&tp, NULL) == -1) {
    printf("error getting time of day. errno = %d\n", errno);
    return EXIT_FAILURE;
  }

  printf("----------------\n");
  if (pid == 0) { // means it's child process
    printf("user id in child: %d\n", getuid());
    printf("group pid of child: %d\n", getpgrp());
    printf("self pid from child: %d\n", getpid());
    printf("parent pid from child: %d\n", getppid());
    printf("time in child proc\nsec: %ld, usec: %d\n", tp.tv_sec, tp.tv_usec);

    errno = 0;
    ptrace(PT_TRACE_ME, 0, 0, 0);
    //PT_TRACE_ME
    switch (errno) {
      case ESRCH: {
        printf("No process having the specified process ID exists.\n");
        return EXIT_FAILURE;
      }
      case EINVAL: {
        printf("EINVAL\n");
        return EXIT_FAILURE;
      }
      case EBUSY: {
        printf("EBUSY\n");
        return EXIT_FAILURE;
      }
      case EPERM: {
        printf("EPERM\n");
        return EXIT_FAILURE;
      }
      default: {
        printf("child ptrace executed successfully\n");
      }
    }

    // switch process with an executable
    char *const argv_= NULL;
    printf("switching processes.\n");
    int res = execv(filename, &argv_);
    printf("execution result: %d\n", res);

  } else {
    printf("user id in parent: %d\n", getuid());
    printf("group pid of parent: %d\n", getpgrp());
    printf("self pid from parent: %d\n", getpid());
    printf("parent pid from parent: %d\n", getppid());
    printf("child pid from parent: %d\n", pid);
    printf("time in parent proc\nsec: %ld, usec: %d\n", tp.tv_sec, tp.tv_usec);

    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status)) {
      printf("Child exited early.\n");
    }

    int option;
    while (1) {
      printf(">");
      scanf("%d", &option);

      switch (option) {
        case 1: {
          break;
        }
        case 2: {
          goto end;
          break;
        }
        default: {
          printf("Unknown optoin, enter '1' to continue execution, '2' to quit.\n");
          continue;
        }
      }

      // trace child process
      errno = 0;
      ptrace(PT_CONTINUE, pid, (caddr_t)1, 0);
      switch (errno) {
        case ESRCH: {
          printf("No process having the specified process ID exists.\n");
          break;
        }
        case EINVAL: {
          printf("EINVAL\n");
          break;
        }
        case EBUSY: {
          printf("EBUSY\n");
          break;
        }
        case EPERM: {
          printf("EPERM\n");
          break;
        }
        default: {
          printf("parent ptrace executed successfully\n");
          break;
        }
      }

      waitpid(pid, &status, 0);
      if (WIFEXITED(status)) {
        printf("Child exited.\n");
        break;
      }
    }
  }

end:
  printf("----------------\n\n");

  return EXIT_SUCCESS;
}
