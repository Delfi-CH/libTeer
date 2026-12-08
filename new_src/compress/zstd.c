#include "libTeer.h"
#include "compress.h"
#include "private.h"

#ifdef ENABLE_ZSTD

#include ZSTD_HEADER
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>

LibTeer_Generic_Data_Buffer *zstd_decompress_file_to_buffer(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL)
    {
        eprintf("Failed to open file %s\n", filename);
        return NULL;
    }

    ZSTD_DStream *stream = ZSTD_createDStream();
    if (stream == NULL) {
        eprintf("Failed to create zdstream \n");
        fclose(f);
        return NULL;
    }

    size_t ret = ZSTD_initDStream(stream);
    if (ZSTD_isError(ret)) {
        eprintf("ZSTD_initDStream: %s\n", ZSTD_getErrorName(ret));
        ZSTD_freeDStream(stream);
        fclose(f);
        return NULL;
    }

    char in_buf[LIBTEER_COMPRESSION_BUFFER_SIZE];
    char out_buf[LIBTEER_COMPRESSION_BUFFER_SIZE];
    char *buf = NULL;
    size_t buf_size = 0;

    size_t remaining = 1;
    size_t read;
    while ((read = fread(in_buf, 1, sizeof(in_buf), f)) > 0) {
        ZSTD_inBuffer input = {in_buf, read, 0};
        while (input.pos < input.size) {
            ZSTD_outBuffer output = {out_buf, read, 0};

            remaining = ZSTD_decompressStream(stream, &output, &input);

            if (ZSTD_isError(remaining)) {
                eprintf("Decompression error: %s\n", ZSTD_getErrorName(remaining));
                free(buf);
                fclose(f);
                return NULL;
            }

            buf_size += output.pos;
            char *tmp = realloc(buf, sizeof(char) * buf_size);
            if (tmp == NULL) {
                free(buf);
                fclose(f);
                return NULL;
            }
            buf = tmp;
            memcpy(buf + buf_size - output.pos, out_buf, output.pos);

            if (output.pos == 0 &&
                input.pos == 0 &&
                input.size > 0) {
                eprintf("Decompression stalled\n");
                free(buf);
                fclose(f);
                return NULL;
            }
        }
    }

    fclose(f);
    LibTeer_Generic_Data_Buffer *dbuf = malloc(sizeof(LibTeer_Generic_Data_Buffer));
    if (dbuf == NULL) {
        free(buf);
        return NULL;
    }
    dbuf->data = buf;
    dbuf->length = buf_size;
    return dbuf;
}

bool zstd_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename, int compression_level) {
    if (compression_level < ZSTD_minCLevel() || compression_level > ZSTD_maxCLevel()) {
        eprintf("Compression level out of bounds! Use a value from %d to %d\n", ZSTD_minCLevel(), ZSTD_maxCLevel());
        return false;
    }

    FILE *f = fopen(filename, "wb");
    if (f == NULL)
    {
        eprintf("Failed to open file %s\n", filename);
        return false;
    }

    size_t output_size = ZSTD_getFrameContentSize(data->data, data->length);
    if (output_size == ZSTD_CONTENTSIZE_ERROR || output_size == ZSTD_CONTENTSIZE_UNKNOWN)
    {
        eprintf("Could not determine decompressed size!\n");
        fclose(f);
        return false;
    }

    uint8_t *output = malloc((size_t)output_size);
    if (output == NULL)
    {
        eprintf("Could not allocate memory!\n");
        fclose(f);
        return false;
    }

    size_t decompressed_size = ZSTD_decompress(
        output,
        output_size,
        data->data,
        data->length
    );

    if (ZSTD_isError(decompressed_size))
    {
        eprintf("Decompression failed: %s\n",
                ZSTD_getErrorName(decompressed_size));
        free(output);
        fclose(f);
        return false;
    }

    size_t written = fwrite(output, 1, decompressed_size, f);

    if (written != decompressed_size)
    {
        eprintf("Failed to write data! Expected %zu, got %zu!\n",
                decompressed_size, written);
        free(output);
        fclose(f);
        return false;
    }

    free(output);
    fclose(f);
    return true;
}
#endif