#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>
#include<sys/wait.h>
//execvp runs ytdlp within the child created by fork
int main (){
  pid_t process_id = fork();

  if(process_id == -1){
    perror("Process failed");
    return 1;
  }
  else if(process_id == 0){
    char *argument[] = {"yt-dlp","--version",NULL};
    //execvp() needs a null cuz it needs to know where the argument needs
    int result;
    result = execvp(argument[0],argument);
    if(result == -1){
      perror("Child process failed");
    }
    return 1;
  }
  else{
    printf("Parent process executed\n");
    int status,resultw;
    resultw = waitpid(process_id,&status,0);
    if(resultw == -1){
      perror("Parent process failed");
      return 1;
    }
    if(WIFEXITED(status)){
      int ans;
      ans = WEXITSTATUS(status);
      if(ans == 0){
        printf("Success");
        return 0;
      }
      else{
        fprintf(stderr,"yt-dlp reported an error");
        return 1;
      }
      return 1;
    }
    else{
      fprintf(stderr,"Terminated abnormally");
      return 1;
    }
    return 0;
  }

}
