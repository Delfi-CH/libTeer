#include "../include/libTeer.h"
#include "../include/libTeer/compress.h"
#include "../include/libTeer/private.h"
#include <stdio.h>

int main() {
    printf("Reading foo.tar.bz2 into memory...\n");
    LibTeer_Generic_Data_Buffer *buf = libTeer_bzip2_decompress_buffer("foo.tar.bz2");
    if (buf == NULL) {
        eprintf("Failed to read from buffer!\n");
        return 1;
    }
    printf("\n");
    
    LibTeer_Archive *ar1 = libTeer_raw_data_to_archive_structure(buf, BZIP2);
    libTeer_print_archive_structure(ar1);
    libTeer_free_archive_structure(ar1);
    free_decompressed_buffer(buf);
    printf("Reading foo.tar into memory...\n");
    LibTeer_Generic_Data_Buffer *buf2 = load_normal_file_to_buffer("foo.tar");
    if (buf2 == NULL) {
        eprintf("Failed to read from buffer!\n");
        return 1;
    }
    LibTeer_Archive *ar2 =libTeer_raw_data_to_archive_structure(buf2, AUTO_COMPRESSION);
    libTeer_print_archive_structure(ar2);
    free_decompressed_buffer(buf2);
    libTeer_free_archive_structure(ar2);
    printf("done\n");
    return 0;
}