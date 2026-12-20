#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>
#include <stdbool.h>
#include <yyjson.h>


typedef struct {
  char **authors;
  size_t authors_count;

  char *license;
  char *title;
  char *version;
  bool under_development;
} Metadata;

void metadata_free(Metadata *metadata);

bool parse_metadata(Metadata *metadata);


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

void display_args_error(ArgsStatus status); 

void parse_args(ArgsResult *args, size_t argc, char **argv);

#endif // PARSER_H
