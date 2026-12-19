#include <stddef.h>
#include <string.h>
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

typedef enum {
  ARGS_UNSET,
  ARGS_NO_FILE,
  ARGS_INVALID_OPTIONS,
  ARGS_MALLOC_FAILED, 
  ARGS_CONTINUE
} ArgsStatus;

typedef struct {
  const char **files;
  size_t file_count; 
  bool lines;
  bool words;
  bool bytes;
  bool ignore_errors;
  bool hide_errors;
  bool help_mode; 
  ArgsStatus status; 
} ArgsResult;

void display_args_error(ArgsStatus status) {
  switch (status) {
  case ARGS_NO_FILE: 
    prog_exit(1); 
  case ARGS_INVALID_OPTIONS:
    prog_exit(1);
  case ARGS_MALLOC_FAILED:
    fprintf(stderr, "Allocation failed, unexpected error\n");
    exit(3); 
  default: 
  }
}

void parse_args(ArgsResult *args, size_t argc, char **argv) {
  *args = (ArgsResult){0};
  args->files = malloc(argc * sizeof(char*));

  if (args->files == nullptr) {
    args->status = ARGS_MALLOC_FAILED;
    return; 
  }
  
  bool stop_parsing_options = false; 
  for (size_t i = 1; i < argc; i++) {
   
    if (argv[i][0] != '-' || stop_parsing_options) {
      args->files[args->file_count++] = argv[i];
      continue;
    }

    if (strcmp(argv[i], "--") == 0) {
      stop_parsing_options = true;
      continue; 
    }
    
    size_t len = strlen(argv[i]);
    for (size_t j = 1; j < len; j++) {      
      switch (argv[i][j]) {
	      case 'l':
        args->lines = true;
        break;
      case 'w':
        args->words = true;
        break;
      case 'b':
        args->bytes = true;
        break;
      case 'h':
        args->help_mode = true;
        return;
      case 'f':
        args->ignore_errors = true; 
        args->hide_errors = true;
        break;
      case 'I':
        args->ignore_errors = true;
        break; 
      default:
        args->status = ARGS_INVALID_OPTIONS;
        return; 
      }
    }
  }
  if (!args->words && !args->lines && !args->bytes) {
    args->bytes = true;
    args->words = true; 
    args->lines = true;
  }
  if (args->file_count == 0) {
    args->status = ARGS_NO_FILE;
    CallResult result;

    read_stream(&result, stdin, REQUIREMENT_NOT_EMPTY);

    if (result.status != CALL_SUCCESS) {
      switch (result.status) {
      case CALL_NOT_SATISFIED:
        prog_exit(1); 
      default:
        prog_exit(3);
      }
      
    }
    char *token = strtok(result.args[0], " \t\n\r"); 
    while (token != NULL) {
      args->files[args->file_count++] = token;
      token = strtok(NULL, " \t\n\r"); 
    }
    if (args->file_count == 0)
      prog_exit(1);
    args->status = ARGS_CONTINUE; 
  }
  else if (args->status == ARGS_UNSET) args->status = ARGS_CONTINUE; 
}
