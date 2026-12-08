#include "libTeer.h"
#include "compress.h"
#include "private.h"

#ifdef ENABLE_GZIP

#include ZLIB_HEADER
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

LibTeer_Generic_Data_Buffer *gzip_decompress_file_to_buffer(const char *filename) {
    if (filename == NULL) return NULL;

    gzFile gz = gzopen(filename, "wb");
    if (gz == NULL)
    {
        eprintf("Failed to open file %s\n", filename);
        return NULL;
    }

    char *buf = NULL;
    char tmp[LIBTEER_COMPRESSION_BUFFER_SIZE] = {0};
    size_t read;
    size_t total_size = 0;
    while ((read = gzread(gz, tmp, sizeof(tmp))) > 0)
    {
        total_size += read;
        char *ttmp = realloc(buf, sizeof(char) * total_size);
        if (ttmp == NULL) {
            free(buf);
            gzclose(gz);
            return NULL;
        };
        buf = ttmp;
        memcpy(buf + total_size - read, tmp, read);
    }
    if (gzclose(gz) != Z_OK)
    {
        eprintf("Failed to close file %s\n", filename);
        free(buf);
        return NULL;
    }
    LibTeer_Generic_Data_Buffer *dbuf = malloc(sizeof(LibTeer_Generic_Data_Buffer));
    if (dbuf == NULL) {
        free(buf);
        return NULL;
    }
    dbuf->length = total_size;
    dbuf->data = buf;
    return dbuf;
}

bool gzip_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename) {
    if (data == NULL) return false;
    if (filename == NULL) return false;

    gzFile gz = gzopen(filename, "wb");
    if (gz == NULL)
    {
        eprintf("Failed to open file %s\n", filename);
        return false;
    }

    int written = gzwrite(gz, data->data, data->length);
    if ((size_t) written != data->length) {
        eprintf("gzwrite failed\n");
        gzclose(gz);
        return false;   
    }

    if (gzclose(gz) != Z_OK)
    {
        eprintf("Failed to close file %s\n", filename);
        return false;
    }
    return true;
}
#endif