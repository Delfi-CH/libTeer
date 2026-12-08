#include "libTeer.h"
#include "compress.h"
#include "private.h"

#ifdef ENABLE_BZIP2

#include BZIP2_HEADER
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

LibTeer_Generic_Data_Buffer *bzip2_decompress_file_to_buffer(const char *filename) {
    if (filename == NULL) {
        return NULL;
    }

    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        eprintf("Failed to open file %s!\n", filename);
        return NULL;
    }

    int bzerr = 0;
    BZFILE *bz = BZ2_bzReadOpen(&bzerr, f, 0, 0, NULL, 0);
    if (bzerr != BZ_OK)
    {
        eprintf("Error opening bzip file: %d\n", bzerr);
        fclose(f);
        return NULL;
    }

    size_t data_length = 0;
    char *data = NULL;
    char buf[LIBTEER_COMPRESSION_BUFFER_SIZE];
    size_t read;

    bool error = false;

    while ((read = BZ2_bzRead(&bzerr, bz, buf, sizeof(buf))) > 0) {
        if (bzerr == BZ_STREAM_END)
        {
            break;
        }
        if (bzerr != BZ_OK)
        {
            eprintf("Error reading from bzip file: %d\n", bzerr);
            error = true;
            break;
        }
        char *tmpbuf = realloc(data, data_length + read);
        if (tmpbuf == NULL) {
            eprintf("Failed to allocate memory!\n");
            error = true;
            break;
        }
        data = tmpbuf;
        memcpy(data + data_length, buf, read);
        data_length += read;
    }

    BZ2_bzReadClose(&bzerr, bz);
    if (bzerr != BZ_OK)
    {
        eprintf("Error closing bzip file: %d\n", bzerr);
        free(data);
        fclose(f);
        return NULL;
    }

    fclose(f);

    if (error) {
        free(data);
        return NULL;
    }
    LibTeer_Generic_Data_Buffer *dbuf = malloc(sizeof(LibTeer_Generic_Data_Buffer));
    if (dbuf == NULL) {
        eprintf("Failed to allocate memory!\n");
        free(data);
        return NULL;
    }
    dbuf->data = data;
    dbuf->length = data_length;
    return dbuf;
}

bool bzip2_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename, int compression_level, int work_factor) {
    if (data == NULL) return false;
    if (filename == NULL) return false;
    if (compression_level < 1 || compression_level > 9) {
        eprintf("Compression level out of range! Use a value from %d to %d\n", 1, 9);
        return false;
    }
    if (work_factor < 1 || work_factor > 250) {
        eprintf("Work factor out of range! Use a value from %d to %d\n", 1, 250);
        return false;
    }

    FILE *f = fopen(filename, "wb");
    if (f == NULL) {
        eprintf("Failed to open file %s!\n", filename);
        return NULL;
    }

    int bzerr = 0;
    BZFILE *bz = BZ2_bzWriteOpen(&bzerr, f, compression_level, 0, work_factor);
    if (bzerr != BZ_OK)
    {
        eprintf("Error opening bzip file: %d\n", bzerr);
        fclose(f);
        return false;
    }
    BZ2_bzWrite(&bzerr, bz, data->data, (int)data->length);
    if (bzerr != BZ_OK)
    {
        eprintf("Error writing to bzip file: %d\n", bzerr);
        BZ2_bzWriteClose(&bzerr, bz, 1, NULL, NULL);
        fclose(f);
        return false;
    }
    BZ2_bzWriteClose(&bzerr, bz, 0, NULL, NULL);
    if (bzerr != BZ_OK)
    {
        eprintf("Error closing bzip file: %d\n", bzerr);
        fclose(f);
        return false;
    }

    if (fclose(f) != 0)
    {
        eprintf("Failed to close output file %s\n", filename);
        return false;
    }
    
    return true;
}
#endif