#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <limits.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

void print_prompt(int last_status){
  char cwd[PATH_MAX];
  char *home = getenv("HOME");

  if (last_status == 0){
        printf("[\033[1;32m✔ 0\033[0m] ");
    } else {
        printf("[\033[1;31m✘ %d\033[0m] ", last_status);
    }

  if(getcwd(cwd, sizeof(cwd)) != NULL){
    if (home != NULL && strncmp(cwd, home, strlen(home)) == 0){
      printf("at \033[1;36m~%s\033[0m shellbtw>$ ", cwd + strlen(home));
    } else {
      printf("at \033[1;34m%s\033[0m shellbtw>$ ", cwd);
    }
  } else {
    printf("shellbtw>$ ");
  }
  fflush(stdout);
}

void handle_redirection(char **args){
  for (int i = 0;args[i] != NULL;i++){
    if (strcmp(args[i], ">") == 0){
      char *filename = args[i+1];
      if (filename == NULL){
        fprintf(stderr, "shellbtw: syntax error near unexpected token 'newline'\n");
        exit(EXIT_FAILURE);
      }
      int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
      if (fd < 0){
        perror("shellbtw: open error");
        exit(EXIT_FAILURE);
      }

      dup2(fd, STDOUT_FILENO);
      close(fd);

      args[i] = NULL;
      break;

    }

    if (strcmp(args[i], "<") == 0){
      char *filename = args[i+1];
      if (filename == NULL){
        fprintf(stderr, "shellbtw: syntax error near unexpected token 'newline'\n");
        exit(EXIT_FAILURE);
      }
      int fd = open(filename, O_RDONLY);
      if (fd<0){
        perror("shellbtw: open error");
        exit(EXIT_FAILURE);
      }
      dup2(fd, STDIN_FILENO);
      close(fd);

      args[i] = NULL;
      break;
    }
  }
}

int main(){

  char line[MAX_LINE];
  char *args[MAX_ARGS];
  int last_status = 0;

  while (1){
    print_prompt(last_status);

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

    if (strcmp(args[0], "cd") == 0){
      char *dir = args[1] ? args[1] : getenv("HOME");
      if (chdir(dir) != 0){
        perror("shellbtw: cd");
        last_status = 1;
      } else {
        last_status = 0;
      }
      continue;
    }
    
    pid_t pid = fork();
    if (pid < 0){
      perror("Fork failed");
    } else if (pid == 0){
      handle_redirection(args);
      if (execvp(args[0], args) == -1){
        perror("shellbtw");
      }
      exit(127);
    } else {
      int status;
      waitpid(pid, &status, 0);

      if(WIFEXITED(status)){
        last_status = WEXITSTATUS(status);
      } else if (WIFSIGNALED(status)){
        last_status = 128 + WTERMSIG(status);
      }
    }

  }

  return 0;
}
