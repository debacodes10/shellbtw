#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <wait.h>

int main(int argc, char *argv[]){

  if (argc < 2){
    fprintf(stderr, "Usage : %s <command> [args...]\n", argv[0]);
    return 1;
  }

  pid_t pid = fork();

  if (pid == -1){
    perror("Fork failed\n");
    return 1;
  } else if (pid == 0) {
  
  printf("%s, %s", argv[1], argv[2]);
  if(execvp(argv[1], &argv[1]) == -1){
      perror("execvp failed");
      exit(EXIT_FAILURE);
    }
  } else {
    int status;
    waitpid(pid, &status, 0);
  }

  return 0;

}
