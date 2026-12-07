#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>

int main (){
  char url[2048];
  printf("Video convertor v1.0\n");
  printf("Enter your video URL: ");
  //Error handling if fgets returns NULL 
  if (fgets(url,sizeof(url),stdin) == NULL) {
    //EOF and NULL are two different errors so we handle them seperately
    if(ferror(stdin)){
      perror("Error reading URL");//it has default new line
    }
    else{
      fprintf(stderr,"Unexpected end of input\n");
    }
    return 1;
  }
  url[strcspn(url, "\n")] = '\0';

  //To check if url is empty string
  if(url[0] == '\0'){
    printf("URL cannot be empty\n");
    return 1;
  }


  char filename[256];
  printf("Enter the FILE NAME: ");
  if(fgets(filename,sizeof(filename),stdin) == NULL){
    if(ferror(stdin)){
      perror("Error reading filename");
    }
    else{
      fprintf(stderr,"Unexpected end of input\n");
    }
    return 1;
  }
  filename[strcspn(filename, "\n")] ='\0';

  //For empty string
  if(filename[0] == '\0'){
    printf("Filename cannot be empyt\n");
    return 1;
  }


  char format[20];
  printf("Enter the FORMAT of the file: ");
  if(fgets(format,sizeof(format),stdin) == NULL){
    if(ferror(stdin)){
      perror("Error reading the format!");
    }
    else{
      fprintf(stderr,"Unexpected end of input\n");
    }
    return 1;
  }
  format[strcspn(format,"\n")] = '\0';

  //For empty string
  if(format[0] == '\0'){
    printf("Format name cannot be empty\n");
    return 1;
  }

  //Checking formats 
  if (strcmp(format, "mp4") != 0 &&
    strcmp(format, "mkv") != 0 &&
    strcmp(format, "avi") != 0 &&
    strcmp(format, "mov") != 0 &&
    strcmp(format, "webm") != 0 &&
    strcmp(format, "mp3") != 0 &&
    strcmp(format, "wav") != 0 &&
    strcmp(format, "aac") != 0 &&
    strcmp(format, "flac") != 0 &&
    strcmp(format, "opus") != 0) {

    fprintf(stderr, "Error: Unsupported format!\n");
    return 1;
  }

  printf("\nYour URL: %s\n", url);
  printf("Your filename is: %s\n", filename);
  printf("Your format is: %s\n", format);

  char output_file[512];
  int result;
  result = snprintf(output_file, sizeof(output_file), "%s.%s", filename, format);
  //Handling output file errors
  if(result < 0 || result >= sizeof(output_file)/sizeof(output_file[0])){
    fprintf(stderr,"Error creating output filename!\n");
    return 1;
  }
  printf("Your output file name is %s\n",output_file);

  
  return 0;
}
