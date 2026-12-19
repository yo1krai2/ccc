#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <string.h>
#include <sys/stat.h>
#include <stdio.h>
#include <errno.h>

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

FileStatus file_accessible(const char *file) {
  struct stat st;
  int result = stat(file, &st);
  if (result == -1) {
    switch (errno) {
    case ENOENT:
    case ENOTDIR:
      return FILE_NOT_FOUND;

    case EACCES:
      return FILE_UNSUFFICENT_PERMISSIONS;

    default:
      return FILE_UNKNOWN_ERROR; 
    }
  } else if (result == 0) {
    if (S_ISDIR(st.st_mode)) {
      return FILE_IS_DIRECTORY; 
    }
  }

  FILE *stream = fopen(file, "rb");

  if (stream == NULL) {
    if (errno == EACCES) {
      return FILE_UNSUFFICENT_PERMISSIONS;
    }
    return FILE_UNKNOWN_ERROR; 
  } 
  fclose(stream); 
  return FILE_SUCCESS;
}

char *read_file(const char *file_name, size_t *out_size) {
  FILE *file = fopen(file_name, "rb");

  if (file == NULL)
    return NULL;

  if (fseek(file, 0, SEEK_END) != 0) goto cleanup; 

  long file_size = ftell(file);

  if (file_size < 0) goto cleanup; 

  rewind(file);

  char *content = malloc((size_t)file_size + 1);

  if (content == NULL) goto cleanup;

  size_t bytes_read = fread(content, 1, (size_t)file_size, file);
  if (bytes_read != (size_t)file_size || ferror(file)) {
    free(content);
    goto cleanup;
  }

  content[bytes_read] = '\0';

  if (out_size != NULL)
    *out_size = bytes_read;

  fclose(file);
  return content; 
  
cleanup:
  fclose(file);
  return NULL; 
} 

size_t get_word_count(char* file_content) {
  size_t wc = 0;
  bool in_word = false; 
  for (size_t i = 0; file_content[i] != '\0'; i++) {
    if (isspace((unsigned char)file_content[i])) {
      in_word = false;
    } else if (!in_word) {
      wc++;
      in_word = true; 
    }
  }
  return wc;
}

size_t get_line_count(char *content) {
  size_t i = 0; 
  for (size_t j = 0; content[j] != '\0'; j++) {
    if (content[j] == '\n') i++;
  }
  return i; 
} 

void get_stat_file(const char *file, FileResult *result) {
  *result = (FileResult){0};
  result->name = file;

  size_t size = 0;
  result->status = file_accessible(file);

  if ( result->status != FILE_SUCCESS) {
    return;
  }

  
  char *content = read_file(file, &size);
  if (content == nullptr) 
    return;

  result->bytes = size;
  result->words = get_word_count(content);
  result->lines = get_line_count(content); 
  free(content); 
} 
