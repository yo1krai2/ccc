#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stddef.h>

typedef enum {
    REQUIREMENT_NOT_EMPTY,
    REQUIREMENT_NONE
} CallRequirements;

typedef enum {
    CALL_SUCCESS,
    CALL_MALLOC_FAILED,
    CALL_IO_ERROR,
    CALL_CAPACITY_EXCEEDED,
    CALL_NOT_SATISFIED
} CallStatus;

typedef struct {
    char **args;
    size_t length;
    CallStatus status;
} CallResult;

[[noreturn]] void prog_exit(int exit_code); 

void read_stream(
    CallResult *result,
    FILE *stream,
    CallRequirements requirements
);

char *pad_start(char *line, size_t buffer, size_t padding);

char *pad_end(char *line, size_t buffer, size_t padding);



#endif
