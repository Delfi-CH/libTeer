#define LIBTEER_COMPRESSION_BUFFER_SIZE 16384
#define LIBTEER_DEFAULT_BZIP2_COMPRESSION_LEVEL 9
#define LIBTEER_DEFAULT_BZIP2_WORK_FACTOR 30
#define LIBTEER_DEFAULT_XZ_COMPRESSION_LEVEL 6
#define LIBTEER_DEFAULT_ZSTD_COMPRESSION_LEVEL 3

#ifndef LIBTEER_COMPRESS_H
#define LIBTEER_COMPRESS_H

// Structs

struct decompressed_buffer {
    char *data;
    size_t lentgh;
};

// Functions

/*
decompresses infile to outfile.
*/
int libTeer_bzip2_decompress_file(const char *infile, const char *outfile);

/*
decompresses filename, returns decompressed buffer or NULL on error.
*/
LibTeer_Generic_Data_Buffer *bzip2_decompress_file_to_buffer(const char *filename);

bool bzip2_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename, int compression_level, int work_factor);

/*
compresses infile to outfile.
*/
int libTeer_bzip2_compress_file(const char *infile, const char *outfile, int compression_level, int work_factor);

/*
decompresses infile to outfile.
*/
int libTeer_gzip_decompress_file(const char *infile, const char *outfile);

/*
compresses infile to outfile.
*/
int libTeer_gzip_compress_file(const char *infile, const char *outfile);

LibTeer_Generic_Data_Buffer *gzip_decompress_file_to_buffer(const char *filename);
bool gzip_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename);

/*
decompresses infile to outfile.
*/
int libTeer_xz_decompress_file(const char *infile, const char *outfile);

/*
compresses infile to outfile.
*/
int libTeer_xz_compress_file(const char *infile, const char *outfile, int compression_level);

LibTeer_Generic_Data_Buffer *xz_decompress_file_to_buffer(const char *filename);
bool xz_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename, int compression_level);

/*
decompresses infile to outfile.
*/
int libTeer_zstd_decompress_file(const char *infile, const char *outfile);

/*
compresses infile to outfile.
*/
int libTeer_zstd_compress_file(const char *infile, const char *outfile, int compression_level);

LibTeer_Generic_Data_Buffer *zstd_decompress_file_to_buffer(const char *filename);
bool zstd_compress_buffer_to_file(LibTeer_Generic_Data_Buffer *data, const char *filename, int compression_level);

void free_decompressed_buffer(LibTeer_Generic_Data_Buffer *buffer);

#endif