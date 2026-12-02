#define _XOPEN_SOURCE 500

#include "../include/libTeer/private.h"
#include "../include/libTeer/compress.h"
#include "../include/libTeer.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef _WIN32
#include <windows.h>
#endif

char *get_tmpdir_path() {
    #ifdef _WIN32
        static char tmp_path[MAX_PATH + 1];
        DWORD result = GetTempPathA(sizeof(tmp_path), tmp_path);
        if (result == 0) return NULL;
        if (result > sizeof(tmp_path)) return NULL;
        return tmp_path;
    #else
        return "/tmp/";
    #endif
}

void rand_str(char *dest, size_t length)
{
    char charset[] = "0123456789"
                     "abcdefghijklmnopqrstuvwxyz"
                     "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    while (length-- > 0)
    {
        size_t index = (double)rand() / RAND_MAX * (sizeof charset - 1);
        *dest++ = charset[index];
    }
    *dest = '\0';
}

char *libTeer_get_version()
{
    return LIBTEER_VERSION_STRING;
}

void free_decompressed_buffer(LibTeer_Generic_Data_Buffer *buffer) {
    if (buffer == NULL) return;
    free(buffer->data);
    free(buffer);
    return;
}

void libTeer_free_archive_structure(LibTeer_Archive *archive) {
    if (archive == NULL) return;
    for (size_t i = 0; i < archive->file_count; i++) {
        switch (archive->files[i].header.format)
        {
        case USTAR:
            free(archive->files[i].header.as.ustar);
            break;
        default:
            break;
        }
        
        free(archive->files[i].data_records);
    }
    free(archive->files);
    free(archive);
}

void libTeer_print_archive_structure(LibTeer_Archive *archive) {
    if (archive == NULL) return;
    printf("Archive Format: %s\n", libTeer_file_format_enum_to_string(archive->format));
    printf("Compression: %s\n", libTeer_compression_mode_enum_to_string(archive->compression_mode));
    printf("File count: %ld\n", archive->file_count);
    for (size_t i = 0; i < archive->file_count; i++) {
        switch (archive->files[i].header.format)
        {
        case USTAR:
            char path[257] = {0};
            if (archive->files[i].header.as.ustar->filename_prefix[0] != '\0') {
                snprintf(path, sizeof(path), "%s/%s",archive->files[i].header.as.ustar->filename_prefix, archive->files[i].header.as.ustar->file_path);
            } else {
                snprintf(path, sizeof(path), "%s", archive->files[i].header.as.ustar->file_path);
            }
            printf("File: %s\n", path);
            break;
        default:
            printf("Header type unknwon!\n");   
            break;
        }
    }
}

size_t parse_octal(const char *s, size_t n) {
    size_t v = 0;
    for (size_t i = 0; i < n && s[i] >= '0' && s[i] <= '7'; i++)
        v = (v << 3) | (size_t)(s[i] - '0');
    return v;
}

char *libTeer_file_format_enum_to_string(LibTeer_File_Format format) {
    switch (format)
    {
    case POSIX: 
        return "Unix V7 TAR";
    case USTAR: 
        return "UStar (Unix Standard TAR)";
    case PAX: 
        return "PAX (POSIX.1-2001)";
    case GNU: 
        return "GNU TAR";
    case OLDGNU: 
        return "GNU TAR (old format)";
    case FORMAT_SIZE:
    case AUTO_FORMAT:    
    default:
        return "undefined";
    }
}

char *libTeer_compression_mode_enum_to_string(LibTeer_Compression_Mode compression_mode) {
    switch (compression_mode)
    {
    case NOCOMPRESS: 
        return "No compression";
    case GZIP: 
        return "gzip compressed";
    case LZMA: 
        return "xz (lzma) compressed";
    case BZIP2: 
        return "bzip 2 compressed";
    case ZSTD: 
        return "zstd compressed";
    case COMPRESSION_MODE_SIZE:
    case AUTO_COMPRESSION:    
    default:
        return "undefined";
    }
}