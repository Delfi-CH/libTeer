#include "libTeer.h"
#include "compress.h"
#include "private.h"

#ifdef ENABLE_XZ

#include XZ_HEADER
#include <stddef.h>
#include <stdbool.h>

LibTeer_Generic_Data_Buffer *xz_decompress_file_to_buffer(const char *filename) {
    if (filename == NULL) return NULL;

    FILE *f = fopen(filename, "rb");
    if (f == NULL)
    {
        eprintf("Failed to open file %s\n", filename);
        return NULL;
    }

    lzma_stream stream = LZMA_STREAM_INIT;

    lzma_ret ret = lzma_stream_decoder(
        &stream,
        UINT64_MAX,
        LZMA_CONCATENATED);

    if (ret != LZMA_OK)
    {
        eprintf("Failed to initialize LZMA decoder\n");
        fclose(f);
        return NULL;
    }

    uint8_t in_buf[LIBTEER_COMPRESSION_BUFFER_SIZE];
    uint8_t out_buf[LIBTEER_COMPRESSION_BUFFER_SIZE];
    char *buf = NULL;
    size_t buf_size = 0;

    stream.next_in = NULL;
    stream.avail_in = 0;

    bool eof = false;
    lzma_action action = LZMA_RUN;

    while (true)
    {
        if (stream.avail_in == 0 && !eof)
            {
                size_t read = fread(in_buf, 1, sizeof(in_buf), f);
                stream.next_in = in_buf;
                stream.avail_in = read;

                if (read < sizeof(in_buf))
                {
                    eof = true;
                }
            }

        action = !eof ? LZMA_RUN : LZMA_FINISH;  
        stream.next_out = out_buf;
        stream.avail_out = sizeof(out_buf);
        ret = lzma_code(&stream, action); 
        size_t written = sizeof(out_buf) - stream.avail_out;
        buf_size += written;
        char *tmpbuf = realloc(buf, sizeof(char) * buf_size);
        if (tmpbuf == NULL) {
            free(buf);
            return NULL;
        }
        buf = tmpbuf;
        memcpy(buf + buf_size - written, out_buf, written);
        if (ret == LZMA_STREAM_END) {
            break;
        }
        if (ret != LZMA_OK)
        {
            eprintf("LZMA compression failed: %d\n", ret);
            free(buf);
            return NULL;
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

bool xz_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename, int compression_level) {
    if (compression_level < 1 || compression_level > 9)
    {
        eprintf("Compression level out of range! Use a value from %d to %d\n", 1, 9);
        return false;
    }

    FILE *f = fopen(filename, "wb");
    if (f == NULL)
    {
        eprintf("Failed to open file %s\n", filename);
        return false;
    }  

    size_t output_size = lzma_stream_buffer_bound(data->length);
    uint8_t *output = malloc(output_size);
    if (output == NULL) {
        eprintf("Could not allocate memory!\n");
        fclose(f);
        return false;
    }

    size_t output_pos = 0;
    lzma_ret ret = lzma_easy_buffer_encode(
        compression_level,
        LZMA_CHECK_CRC64,
        NULL,
        (const uint8_t *)data->data,
        data->length,
        output,
        &output_pos,
        output_size
    );

    if (ret != LZMA_OK) {
        eprintf("Compression failed: %d\n", ret);
        free(output);
        fclose(f);
        return false;
    }

    size_t written = fwrite(output, output_size, 1, f);
    if (written != output_size) {
        eprintf("Failed to write data! Expected %zu, got %zu!\n", output_size, written);
        free(output);
        fclose(f);
        return false;
    }
    fclose(f);
    return true;
}
#endif