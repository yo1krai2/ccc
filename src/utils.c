#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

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

[[noreturn]] void prog_exit(int exit_code) {
  fprintf(stderr, "Usage: <command> [files...]\n");
  exit(exit_code); 
}

void read_stream(
    CallResult *result,
    FILE *stream,
    CallRequirements requirements
) {
    if (result == nullptr)
        return;

    result->args = nullptr;
    result->length = 0;
    result->status = CALL_SUCCESS;

    if (stream == nullptr) {
        result->status = CALL_IO_ERROR;
        return;
    }

    size_t capacity = 4096;
    size_t len = 0;

    result->args = malloc(sizeof(*result->args));

    if (result->args == nullptr) {
        result->status = CALL_MALLOC_FAILED;
        return;
    }

    result->args[0] = malloc(capacity);

    if (result->args[0] == nullptr) {
        result->status = CALL_MALLOC_FAILED;
        goto cleanup;
    }

    while (true) {
        if (len == capacity - 1) {
            if (capacity > SIZE_MAX / 2) {
                result->status = CALL_CAPACITY_EXCEEDED;
                goto cleanup;
            }

            capacity *= 2;

            char *tmp = realloc(result->args[0], capacity);

            if (tmp == nullptr) {
                result->status = CALL_MALLOC_FAILED;
                goto cleanup;
            }

            result->args[0] = tmp;
        }

        size_t n = fread(
            result->args[0] + len,
            1,
            capacity - len - 1,
            stream
        );

        len += n;

        if (n == 0) {
            if (ferror(stream)) {
                result->status = CALL_IO_ERROR;
                goto cleanup;
            }

            break;
        }
    }

    result->args[0][len] = '\0';
    result->length = len;

    if (requirements == REQUIREMENT_NOT_EMPTY && len == 0)
        result->status = CALL_NOT_SATISFIED;

    return;

cleanup:
    free(result->args[0]);
    free(result->args);
    result->args = nullptr;
    result->length = 0;
}

char *pad_start(char *line, size_t buffer, size_t padding) {
  if (line == nullptr) return nullptr; 
  
  size_t len = strlen(line);

  if (padding > buffer || len >= buffer - padding) return nullptr; 
  
  char *result = malloc(buffer);

  
  if (result == nullptr)
    return nullptr;
  size_t count = 0;
  for (size_t i = 0; i < padding; i++)
    result[count++] = ' ';
  for (size_t i = 0; i < len; i++)
    result[count++] = line[i];
  result[count] = '\0'; 
  return result;
}


char *pad_end(char *line, size_t buffer, size_t padding) {
  if (line == nullptr) return nullptr; 
  
  size_t len = strlen(line);

  if (padding > buffer || len >= buffer - padding) return nullptr; 
  
  char *result = malloc(buffer);

  
  if (result == nullptr)
    return nullptr;
  size_t count = 0;
  for (size_t i = 0; i < len; i++)
    result[count++] = line[i];
  for (size_t i = 0; i < padding; i++)
    result[count++] = ' ';
  result[count] = '\0'; 
  return result;
} 
