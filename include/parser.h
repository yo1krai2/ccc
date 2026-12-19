#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>
#include <stdbool.h>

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
