#include "executor/loader.h"
#include "shared/common.h"

static int read_all_bytes(const char *path, unsigned char **buffer, long *size) {
  FILE *f = fopen(path, "rb");
  if (!f) {
    perror("Failed to open .mem file");
    return 0;
  }

  if (fseek(f, 0, SEEK_END) != 0) {
    fclose(f);
    return 0;
  }
  *size = ftell(f);
  if (*size < 0) {
    fclose(f);
    return 0;
  }
  if (fseek(f, 0, SEEK_SET) != 0) {
    fclose(f);
    return 0;
  }

  *buffer = (unsigned char *)malloc((size_t)*size);
  if (!*buffer) {
    fclose(f);
    perror("Failed to allocate loader buffer");
    return 0;
  }

  if (fread(*buffer, 1, (size_t)*size, f) != (size_t)*size) {
    free(*buffer);
    *buffer = NULL;
    fclose(f);
    return 0;
  }

  fclose(f);
  return 1;
}

int load_mem_file(const char *path, struct MemoryImage *mem) {
  unsigned char *data = NULL;
  long size = 0;

  memory_init(mem);

  if (!read_all_bytes(path, &data, &size)) {
    return 0;
  }

  if (size == 256) {
    for (int i = 0; i < 256; i++) {
      mem->bytes[i] = data[i];
    }
    free(data);
    return 1;
  }

  if (size < 4 + (256 * 2)) {
    fprintf(stderr, "Invalid .mem file: size too small (%ld bytes).\n", size);
    free(data);
    return 0;
  }

  if (!(data[0] == 0x03 && data[1] == 'N' && data[2] == 'D' && data[3] == 'R')) {
    fprintf(stderr, "Invalid .mem header: expected 03 4E 44 52.\n");
    free(data);
    return 0;
  }

  for (int i = 0; i < 256; i++) {
    mem->bytes[i] = data[4 + (i * 2)];
  }

  free(data);
  return 1;
}
