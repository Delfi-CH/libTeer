#include "../include/libTeer.h"
#include <stdio.h>

int main() {
    printf("libTeer version: %s\n", libTeer_get_version());
    printf("gzip support: %s\n", libTeer_has_compression_mode(GZIP) ? "yes" : "no");
    printf("xz support: %s\n", libTeer_has_compression_mode(XZ) ? "yes" : "no");
    printf("bzip2 support: %s\n", libTeer_has_compression_mode(BZIP2) ? "yes" : "no");
    printf("zstd support: %s\n", libTeer_has_compression_mode(ZSTD) ? "yes" : "no");
    return 0;
}