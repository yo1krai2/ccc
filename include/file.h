#ifndef FILE_H
#define FILE_H

#include <stddef.h>

/* File status codes */
typedef enum {
    FILE_NOT_FOUND,
    FILE_IS_DIRECTORY,
    FILE_UNSUFFICENT_PERMISSIONS,
    FILE_UNKNOWN_ERROR,
    FILE_SUCCESS,
} FileStatus;

/* File statistics */
typedef struct {
    const char *name;
    size_t lines;
    size_t words;
    size_t bytes;
    FileStatus status;
} FileResult;

void display_file_error(const char* name, FileStatus status); 


/* Retrieve file statistics */
void get_stat_file(const char *file, FileResult *result);

#endif /* FILE_H */
