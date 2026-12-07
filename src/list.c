#include "libTeer.h"
#include "compress.h"
#include "private.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

LibTeer_Filelist *libTeer_basic_list_files(const char *archive_name) {
    if (archive_name == NULL) return NULL;
    struct ustar_headerlist *list = get_ustar_headers_of_file(archive_name);
    if (list == NULL) {
        eprintf("Failed to get list of headers!\n");
        return NULL;
    }

    LibTeer_Filelist *filellist = malloc(sizeof(LibTeer_Filelist));
    if (filellist == NULL) {
        free_ustar_headerlist(list);
        return NULL;
    }

    filellist->length = list->length;
    filellist->data = calloc(list->length, sizeof(char *));

    if (filellist->data == NULL && list->length > 0) {
        free(filellist);
        free_ustar_headerlist(list);
        return NULL;
    }

    for (int i = 0; i < list->length; i++) {
        char path[257];

        if (list->headers[i]->filename_prefix[0] != '\0') {
            snprintf(path, sizeof(path), "%s/%s",
                     list->headers[i]->filename_prefix,
                     list->headers[i]->file_path);
        } else {
            snprintf(path, sizeof(path), "%s",
                     list->headers[i]->file_path);
        }

        filellist->data[i] = strdup(path);

        if (filellist->data[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(filellist->data[j]);
            }
            free(filellist->data);
            free(filellist);
            free_ustar_headerlist(list);
            return NULL;
        }
    }

    free_ustar_headerlist(list);
    return filellist;
}

LibTeer_Filelist *libTeer_list_files(const char *archive_name, LibTeer_Compression_Mode compression_mode) {
    if (archive_name == NULL) return NULL;
    
    LibTeer_Compression_Mode used_mode = AUTO_COMPRESSION;
    if (compression_mode < 0 || compression_mode > COMPRESSION_MODE_SIZE) {
        eprintf("Compression code not in range! Use a value from %d to %d!\n", 0, COMPRESSION_MODE_SIZE -1);
        return NULL;
    }

    if (compression_mode == 0) {
        used_mode = get_mode_from_filename(archive_name);
        if (used_mode == COMPRESSION_MODE_SIZE) {
            return NULL;
        }
    } else {
        used_mode = compression_mode;
    }

    char rand_filename[1024];
    char str[] = {[41] = '\1'};
    rand_str(str, sizeof str - 1);
    int rc = snprintf(rand_filename, 1024, "%s%s", get_tmpdir_path(), str);
    if (rc < 0)
    {
        eprintf("error: could not generate filename\n");
        return NULL;
    }

    bool error = false;

    switch (used_mode)
    {
    case NOCOMPRESS:
        return libTeer_basic_list_files(archive_name);
    case GZIP:
        rc = libTeer_gzip_decompress_file(archive_name, rand_filename);
        if (rc != 0) return NULL;
        break;
    case XZ:
        rc = libTeer_xz_decompress_file(archive_name, rand_filename);
        if (rc != 0) return NULL;
        break;
    case BZIP2:
        rc = libTeer_bzip2_decompress_file(archive_name, rand_filename);
        if (rc != 0) return NULL;
        break;
    case ZSTD:
        rc = libTeer_zstd_decompress_file(archive_name, rand_filename);
        if (rc != 0) return NULL;
        break;
    case AUTO_COMPRESSION:
        error = true;
        eprintf("An unexpected error occured!\n");
        break;
    case COMPRESSION_MODE_SIZE:
        error = true;
        eprintf("An unexpected error occured!\n");
        break;
    }

    if (error) return NULL;

    if (used_mode != NOCOMPRESS) {
        LibTeer_Filelist *list =  libTeer_basic_list_files(rand_filename);
        remove(rand_filename);
        return list;
    }

    return NULL;
}

LibTeer_Filelist *libTeer_list_files_from_archive(LibTeer_Archive *archive) {
    if (archive == NULL) return NULL;
    LibTeer_Filelist *filellist = malloc(sizeof(LibTeer_Filelist));
    if (filellist == NULL) {
        return NULL;
    }

    filellist->length = archive->file_count;
    filellist->data = calloc(filellist->length, sizeof(char *));
    if (filellist->data == NULL && filellist->length > 0) {
        free(filellist);
        return NULL;
    }

    for (size_t i = 0; i < archive->file_count; i++) {
        char path[257];

        switch (archive->format)
        {
        case USTAR: {
            if (archive->files[i].header.as.ustar ->filename_prefix[0] != '\0') {
            snprintf(path, sizeof(path), "%s/%s",
                     archive->files[i].header.as.ustar->filename_prefix,
                     archive->files[i].header.as.ustar->file_path);
            } else {
                snprintf(path, sizeof(path), "%s",
                    archive->files[i].header.as.ustar->file_path);
            }
            break;
        }
        default:
            break;
        }

        filellist->data[i] = strdup(path);

        if (filellist->data[i] == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(filellist->data[j]);
            }
            free(filellist->data);
            free(filellist);
            return NULL;
        }
    }
    return filellist;
}