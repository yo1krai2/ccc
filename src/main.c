#include "parser.h"
#include "file.h"
#include "help.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  ProgramInfo program = {
    .authors = (const char *[]){"yok1rai", "\0"},
      .license = "MIT",
      .title = argv[0],
      .version = "v1.0.2"
  };
  
  ArgsResult args;
  parse_args(&args, argc, argv);
  if (args.status != ARGS_CONTINUE) {
    display_args_error(args.status);
  }
  if (args.help_mode) {
    help(&program);
    return EXIT_SUCCESS; 
  }
  for (size_t i = 0; i < args.file_count; i++) {
    FileResult file_result;
    get_stat_file(args.files[i], &file_result);
    if (file_result.status != FILE_SUCCESS) {
      if (!args.hide_errors)
	display_file_error(file_result.name, file_result.status);
      if (!args.ignore_errors)
        return EXIT_FAILURE;
      else
        continue;
    }

    if (i > 0) printf("\n");  
    
    printf("File: %s\n", file_result.name);

    if (args.lines) 
      printf("Total Lines: %zu\n", file_result.lines);
    if (args.words)
      printf("Total Words: %zu\n", file_result.words);
    if (args.bytes)
      printf("Total Bytes: %zu\n", file_result.bytes);
    
  }

 
  
  return EXIT_SUCCESS; 
} 
