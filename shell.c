#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

int main(){

  char line[MAX_LINE];
  char *args[MAX_ARGS];

  while (1){
    printf("shellbtw>$ ");
    fflush(stdout);

    if(fgets(line, sizeof(line), stdin) == NULL){
      printf("Exiting shellbtw.\n");
      break;
    }

    line[strcspn(line, "\n")] = '\0';

    int i = 0;
    char *token = strtok(line, " \t");
    
    while (token != NULL && i < MAX_ARGS - 1){
      args[i] = token;
      i++;
      token = strtok(NULL, " \t");
    }
    args[i] = NULL;

    if (args[0] == NULL){
      continue;
    }
    
    if (strcmp(args[0], "exit") == 0){
      printf("Exiting shellbtw.\n");
      break;
    }
    
    pid_t pid = fork();
    if (pid < 0){
      perror("Fork failed");
    } else if (pid == 0){
      if (execvp(args[0], args) == -1){
        perror("shellbtw");
      }
      exit(EXIT_FAILURE);
    } else {
      int status;
      waitpid(pid, &status, 0);
    }

  }

  return 0;
}
