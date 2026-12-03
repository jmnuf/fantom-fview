#include "fantom-fview.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

#define arr_len(xs) (sizeof(xs)/sizeof(*(xs)))
#define shift(xs, len) ((len)--, *(xs)++)

const char *buf_find_buf(const char *haystack, size_t haystack_len, const char *needle, size_t needle_len) {
  if (haystack_len < needle_len || haystack_len == 0 || needle_len == 0) return NULL;
  for (size_t i = 0; i <= haystack_len - needle_len; ++i) {
    if (strncmp(haystack, needle, needle_len) == 0) return &haystack[i];
  }
  return NULL;
}
#define cstr_find_cstr(haystack, needle) buf_find_buf((haystack), strlen((haystack)), (needle), strlen((needle)))

typedef struct {
  const char *items;
  size_t count;
} String_View;
String_View sv_from_parts(const char *buffer, size_t length) {
  String_View sv = { .items = buffer, .count = length };
  return sv;
}
String_View sv_from_zstr(const char *zstr) { return sv_from_parts(zstr, !zstr ? 0 : strlen(zstr)); }

char *zstr_dup(const char *zstr) {
  size_t len = strlen(zstr);
  char *dup = malloc(len+1);
  memcpy(dup, zstr, len+1);
  return dup;
}

char *alloc_error_message(Ffv_Error error) {
  char message[1024*16];
#ifdef _WIN32
  FormatMessageA(
    FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
    NULL,
    error,
    LANG_USER_DEFAULT,
    message,
    sizeof(message),
    NULL
  );
#else
  const char *err = strerror(error);
  strncpy(message, err, sizeof(message));
#endif// _WIN32
  return zstr_dup(message);
}

void print_usage(const char *program_name) {
  printf("Usage: %s <file-path>\n", program_name);
}

typedef struct {
  const char *format;
  size_t len;
  unsigned char bytes[16];
} Magic;

Magic mfmts[] = {
  { .format = "png", .len = 7, .bytes = { 0x89, 0x50, 0x4E, 0x0D, 0x0A, 0x1A, 0x0A } },
  { .format = "elf", .len = 4, .bytes = { 0x7F, 0x45, 0x4C, 0x46 } },
  { .format = "jpg/jpeg", .len = 4, .bytes = { 0xFF, 0xD8, 0xFF, 0xE0 } },
  { .format = "jpg/jpeg", .len = 4, .bytes = { 0xFF, 0xD8, 0xFF, 0xE1 } },
  { .format = "Windows/DOS executable", .len = 2, .bytes = { 0x4D, 0x5A } },
};
size_t mfmts_count = arr_len(mfmts);

int main(int argc, const char **argv) {
  const char *program_name = shift(argv, argc);

  if (argc == 0) {
    fprintf(stderr, "[ERROR] Missing to provide file path to inspect\n");
    print_usage(program_name);
    return 1;
  }
  const char *file_path = shift(argv, argc);
  if (strcmp(file_path, "-h") == 0 || strcmp(file_path, "--help") == 0) {
    print_usage(program_name);
    return 0;
  }

  FFV_File file;
  Ffv_Error err = 0;
  if (!ffv_read_file(file_path, &file, &err)) {
    char *message = alloc_error_message(err);
    fprintf(stderr, "%s", message);
    free(message);
    return 1;
  }
  printf("file.path: %s\n", file.path);
  printf("file.len:  "FFV_Ui64Fmt"\n", file.len);

  bool found = false;
  for (size_t i = 0; i < mfmts_count; ++i) {
    Magic mfmt = mfmts[i];
    if (memcmp(file.data, mfmt.bytes, mfmt.len) != 0) continue;
    found = true;
    printf("file.type: %s\n", mfmt.format);
    break;
  }
  if (!found) printf("file.type: unknown\n");

  ffv_close_read(&file);
  return 0;
}


#define FANTOM_FVIEW_IMPLEMENTATION
#include "fantom-fview.h"
