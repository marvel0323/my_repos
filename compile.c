#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "extension_handler.h"
//#include "../error_handling/error_handler.h"

// TODO: error handle
int main(int argc, char** argv){
  if(argc<=1){
    // passed in no argument
    fprintf(stderr, "Input a file");
    return 1;
  }

  bool test_compilability=false;
  bool oup_extension=true;
  bool run_oup=false;
  int opt;
  while((opt=getopt(argc, argv, "ncr"))!=-1){
    switch (opt){
      case 'c': test_compilability=true; break;
      case 'n': oup_extension=false; break;
      case 'r': run_oup=true; break;
      default: break;
    }
  }

  char* inp_file=argv[optind];
  int inp_name_len=strlen(inp_file);

  if(access(inp_file, F_OK)!=0){
    // can't locate the file
    fprintf(stderr, "Cannot find the file: \"%s\"", inp_file);
    return 1;
  }

  // checks for extensions
  if(strchr(inp_file, '.')==NULL){
    // file does not have extension
    fprintf(stderr, "The file passed in does not have an extension");
    return 1;
  }

  // get the extension of the file
  char inp_extension[inp_name_len];
  memset(inp_extension, 0, sizeof(inp_extension));

  for(int i=inp_name_len-1;i>=0;i--){
    if(inp_file[i]=='.'){
      strncpy(inp_extension, inp_file+i, inp_name_len-i);
      //file_extension[file_name_len-i]='\0';
      break;
    }
  }

  // for speeing up finding process (length first then exact letter)
  int inp_extension_len=strlen(inp_extension);
  int extension_idx=-1;

  // get the extension's file type
  for(int i=0;i<file_type_list_count;i++){
    const FileType file_type_tmp=file_type_list[i];
    const char* extension_tmp=file_type_tmp.extension;

    if(inp_extension_len==strlen(extension_tmp) &&
       strncmp(inp_extension, extension_tmp, inp_extension_len)==0){
      extension_idx=i;
      break;
    }
  }

  if(extension_idx==-1){
    // unrecongised extension
    fprintf(stderr, "The extension of the file (%s) passed in is not recongised", inp_extension);
    return -1;
  }

  const FileType file_type=file_type_list[extension_idx];
  const char* extension=file_type.extension;

  printf("File extension: \"%s\" (%s file type)\n", extension, file_type.name);

  // checking if it's possible to output without extenstion
  if(!file_type.can_output_without_ext && !oup_extension){
    // TODO: error ?
    printf("Must output with extension\n");
    oup_extension=true;
  }


  // getting the input file name without extension (rawname)
  int inp_rawname_len=inp_name_len-inp_extension_len;
  char inp_rawname[inp_rawname_len+1];
  strncpy(inp_rawname, inp_file, inp_rawname_len);
  inp_rawname[inp_rawname_len]='\0';

  // consturcting output file name
  int oup_name_len=inp_rawname_len+(oup_extension ? strlen(file_type.ext_compiled) : 0 )+1;
  char oup_file[oup_name_len];
  strncpy(oup_file, inp_rawname, inp_rawname_len);
  if(oup_extension) strcpy(oup_file+inp_rawname_len, file_type.ext_compiled);
  oup_file[oup_name_len]='\0';

  if(test_compilability){
    // only testing for if it can compile
    return 0;
  }
  // constructing the command to run
  char command[32+inp_name_len+oup_name_len];
  memset(command, 0, sizeof(command));

  if(test_compilability){
    //snprintf(command, si
  }
  else{
    snprintf(command, sizeof(command), file_type.usage, inp_file, oup_file);
  }

  // excuting the command
  printf("Command exctued:\n%s\n", command);
  system(command);

  if(run_oup){
    // also run the excuted file after compiling
    // probably long enough (reuse same char)
    memset(command, 0, sizeof(command));
    snprintf(command, sizeof(command), "./%s", oup_file);
    printf("Command excured:\n%s\n", command);
    system(command);
  }
  return 0;
}
