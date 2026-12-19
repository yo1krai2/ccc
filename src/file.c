#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <string.h>
#include <sys/stat.h>
#include <stdio.h>
#include <errno.h>

#define BUFFER_SIZE 4096

typedef enum {
  FILE_NOT_FOUND,
  FILE_IS_DIRECTORY,
  FILE_UNSUFFICENT_PERMISSIONS,
  FILE_UNKNOWN_ERROR,
  FILE_SUCCESS,
} FileStatus;

typedef struct {
  const char* name;
  size_t lines;
  size_t words;
  size_t bytes;
  FileStatus status; 
} FileResult;

void display_file_error(const char* name, FileStatus status) {
  switch (status) {
  case FILE_NOT_FOUND:
    fprintf(stderr, "File \"%s\" not found\n", name);
    break;
  case FILE_IS_DIRECTORY:
    fprintf(stderr, "File \"%s\" is a directory\n", name);
    break;
  case FILE_UNSUFFICENT_PERMISSIONS:
    fprintf(stderr, "You do not have permission to read \"%s\"\n", name);
    break;
  case FILE_UNKNOWN_ERROR:
    fprintf(stderr, "Unknown Error while reading \"%s\"\n", name);
    break; 
  default:  
  }
}

static FileStatus get_file_error(int error) { 
    switch (error) {
    case ENOENT:
    case ENOTDIR:
      return FILE_NOT_FOUND;
    case EACCES:
      return FILE_UNSUFFICENT_PERMISSIONS;
    default: return FILE_UNKNOWN_ERROR; 
    }
}

static FileStatus count_file(FILE *file, FileResult *result) {
  unsigned char buffer[BUFFER_SIZE];
  bool in_word = false;

  size_t bytes_read;

  while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
    result->bytes += bytes_read;

    for (size_t i = 0; i < bytes_read; i++) {
      unsigned char c = buffer[i];

      if (c == '\n')
        result->lines++;

      if (isspace(c))
        in_word = false;
      else if (!in_word) {
        result->words++;
        in_word = false; 
      }
    }
  }

  if (ferror(file))
    return FILE_UNKNOWN_ERROR;

  return FILE_SUCCESS;
}

void get_stat_file(const char *path, FileResult *result) {
  *result = (FileResult){.name = path, .status = FILE_SUCCESS};

  FILE *file = fopen(path, "rb");

  if (file == NULL) {
    result->status = get_file_error(errno);
    return;
  }

  struct stat st;

  if (fstat(fileno(file), &st) == -1) {
    result->status = FILE_UNKNOWN_ERROR;
    goto cleanup;
  }

  if (S_ISDIR(st.st_mode)) {
    result->status = FILE_IS_DIRECTORY;
    goto cleanup;
  }

  result->status = count_file(file, result);

cleanup:
  fclose(file); 
}
