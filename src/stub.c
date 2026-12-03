#include "libTeer.h"
#include "compress.h"
#include "private.h"

#ifndef ENABLE_GZIP
int libTeer_gzip_decompress_file(const char *infile, const char *outfile) {
    return -2;
}
int libTeer_gzip_compress_file(const char *infile, const char *outfile) {
    return -2;
}
#endif

#ifndef ENABLE_XZ
int libTeer_xz_decompress_file(const char *infile, const char *outfile) {
    return -2;
}
int libTeer_xz_compress_file(const char *infile, const char *outfile, int compression_level) {
    return -2;
}
#endif

#ifndef ENABLE_ZSTD
int libTeer_zstd_decompress_file(const char *infile, const char *outfile) {
    return -2;
}
int libTeer_zstd_compress_file(const char *infile, const char *outfile, int compression_level) {
    return -2;
}
#endif

#ifndef ENABLE_BZIP2
int libTeer_bzip2_decompress_file(const char *infile, const char *outfile) {
    return -2;
}
int libTeer_bzip2_compress_file(const char *infile, const char *outfile, int compression_level, int work_factor) {
    return -2;
}
LibTeer_Generic_Data_Buffer *libTeer_bzip2_decompress_buffer(const char *filename) {
    return NULL;
}
#endif
