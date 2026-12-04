#include "../include/libTeer.h"
#include "../include/libTeer/compress.h"
#include "../include/libTeer/private.h"
#include <stdio.h>

int main() {
    printf("Reading foo.tar into memory...\n");
    LibTeer_Generic_Data_Buffer *buf2 = load_normal_file_to_buffer("foo.tar");
    if (buf2 == NULL) {
        eprintf("Failed to read from buffer!\n");
        return 1;
    }
    LibTeer_Archive *ar2 =libTeer_raw_data_to_archive_structure(buf2, AUTO_COMPRESSION);
    printf("Listing files from foo.tar...\n");
    LibTeer_Filelist *list = libTeer_list_files_from_archive(ar2);
    if (list == NULL) {
        printf("failed to get filellist\n");
        return 1;
    }
    for (int i = 0; i < list->length; i++) {
        printf("%s\n", list->data[i]);
    }
    libTeer_free_directory_list(list);
    free_decompressed_buffer(buf2);
    libTeer_free_archive_structure(ar2);

    printf("Reading foo.tar.bz2 into memory...\n");
    LibTeer_Generic_Data_Buffer *buf = libTeer_bzip2_decompress_buffer("foo.tar.bz2");
    if (buf == NULL) {
        eprintf("Failed to read from buffer!\n");
        return 1;
    }
    printf("Listing files from foo.tar.bz2...\n");
    LibTeer_Archive *ar1 = libTeer_raw_data_to_archive_structure(buf, BZIP2);
    LibTeer_Filelist *list2 = libTeer_list_files_from_archive(ar1);
    if (list2 == NULL) {
        printf("failed to get filellist\n");
        return 1;
    }
    for (int i = 0; i < list2->length; i++) {
        printf("%s\n", list2->data[i]);
    }
    libTeer_free_directory_list(list2);
    libTeer_free_archive_structure(ar1);
    free_decompressed_buffer(buf);
    printf("done\n");
    return 0;
}