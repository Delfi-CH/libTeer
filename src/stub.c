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

bool libTeer_has_compression_mode(LibTeer_Compression_Mode compression_mode) {
    switch (compression_mode)
    {
    case AUTO_COMPRESSION:
        return false;
    case NOCOMPRESS:
        return true;
    case GZIP:
        #ifdef ENABLE_GZIP
            return true;
        #else
            return false;
        #endif
    case XZ:
        #ifdef ENABLE_XZ
            return true;
        #else
            return false;
        #endif
    case BZIP2:
        #ifdef ENABLE_BZIP2
            return true;
        #else
            return false;
        #endif
    case ZSTD:
        #ifdef ENABLE_ZSTD
            return true;
        #else
            return false;
        #endif
    default:
        return false;
    }
}

bool libTeer_has_format(LibTeer_File_Format format) {
    switch (format)
    {
    case AUTO_FORMAT:
        return false;
    case POSIX:
        return false;
    case USTAR:
        return true;
    case PAX:
        return false;
    case GNU:
        return false;
    case OLDGNU:
        return false;        
    default:
        return false;
    }
}