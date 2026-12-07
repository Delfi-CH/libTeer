#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "include/config.h"

#ifndef GZIP_SHARED_PATH
#define GZIP_SHARED_PATH "."
#endif

#ifndef XZ_SHARED_PATH
#define XZ_SHARED_PATH "."
#endif

#ifndef BZIP2_SHARED_PATH
#define BZIP2_SHARED_PATH "."
#endif

#ifndef ZSTD_SHARED_PATH
#define ZSTD_SHARED_PATH "."
#endif

#define NOB_IMPLEMENTATION
#include "include/thirdparty/nob.h"
#define FLAG_IMPLEMENTATION
#include "include/thirdparty/flag.h"

Procs procs = {0};
Flag_List output_objects = {0};
char test_files[9][64] = {
    "test_append",
    "test_create",
    "test_delete",
    "test_extract",
    "test_list",
    "test_mem",
    "test_merge",
    "test_unpack",
    "test_info",
};
size_t count = 0;

void usage(FILE *stream)
{
    fprintf(stream, "Usage: ./nob [OPTIONS] [--] [ARGS]\n");
    fprintf(stream, "OPTIONS:\n");
    flag_print_options(stream);
}

void cmd_append_cflags(Cmd *cmd, Flag_List *cflags)
{
    for (size_t i = 0; i < cflags->count; ++i)
    {
        cmd_append(cmd, cflags->items[i]);
    }
}

void prepare_build_cmd(Cmd *cmd, char *cc_command, Flag_List *cflags, char *infile, char *outfile)
{
    cmd_append(cmd, cc_command);
    cmd_append_cflags(cmd, cflags);
    cmd_append(cmd, infile);
    cmd_append(cmd, "-o");
    cmd_append(cmd, outfile);
}

int build_file(char *cc_command, Flag_List *cflags, char *infile, char *outfile)
{
    Cmd cmd = {0};
    prepare_build_cmd(&cmd, cc_command, cflags, infile, outfile);
    if (!cmd_run(&cmd, .async = &procs))
        return 1;
}

int build_files(char *cc_command, Flag_List *cflags)
{
    char core_files[13][64] = {
        "append",
        "create",
        "delete",
        "dirtraverse",
        "extract",
        "file",
        "list",
        "merge",
        "misc",
        "record",
        "unpack",
        "ustar",
        "stub"
    };
    char compress_files[4][64] = {
        "bzip2",
        "gzip",
        "xz",
        "zstd"
    };
    for (int i = 0; i < ARRAY_LEN(core_files); ++i)
    {
        if (build_file(cc_command, cflags, temp_sprintf(SRCDIR "%s.c", core_files[i]), temp_sprintf(BUILDDIR "%s.o", core_files[i])) != 0)
            return 1;
    }
    for (int i = 0; i < ARRAY_LEN(compress_files); ++i)
    {
        if (build_file(cc_command, cflags, temp_sprintf(SRCDIR "compress/%s.c", compress_files[i]), temp_sprintf(BUILDDIR "%s.o", compress_files[i])) != 0)
            return 1;
    }
    return 0;
}

bool count_files(Nob_Walk_Entry entry)
{
    size_t *count = (size_t *)entry.data;
    if (entry.type == FILE_REGULAR)
    {
        flag_list_append(const char *, &output_objects, temp_strdup(entry.path));
        *count += 1;
    }
    return true;
}

int link_static(char *ar_command, bool do_gzip, bool do_xz, bool do_bzip2, bool do_zstd)
{
    Cmd cmd = {0};
    cmd_append(&cmd, ar_command, "rcs", "libTeer.a");
    if (do_gzip) {
        if (!nob_walk_dir("thirdparty/libz", count_files, .data = &count))
        return 1;
    }
    if (do_xz) {
        if (!nob_walk_dir("thirdparty/liblzma", count_files, .data = &count))
        return 1;
    }
    if (do_bzip2) {
        if (!nob_walk_dir("thirdparty/libbz2", count_files, .data = &count))
        return 1;
    }
    if (do_zstd) {
        if (!nob_walk_dir("thirdparty/libzstd", count_files, .data = &count))
        return 1;
    }
    for (size_t j = 0; j < output_objects.count; ++j)
    {
        cmd_append(&cmd, output_objects.items[j]);
    }
    if (!cmd_run(&cmd))
        return 1;
    return 0;
}

int link_dynamic(char *cc_command, Flag_List *ldflags)
{
    Cmd cmd = {0};
    cmd_append(&cmd, cc_command, "-shared");

    for (size_t j = 0; j < output_objects.count; ++j)
    {
        cmd_append(&cmd, output_objects.items[j]);
    }

    for (size_t i = 0; i < ldflags->count; ++i)
    {
        cmd_append(&cmd, ldflags->items[i]);
    }

    cmd_append(&cmd, "-o", "libTeer" DYNAMIC_OUTPUT_EXTENSION);
    if (!cmd_run(&cmd))
        return 1;
    if (CC == "gcc" && TARGET == "win32") {
        cmd_append(&cmd, "gendef", "libTeer" DYNAMIC_OUTPUT_EXTENSION);
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "x86_64-w64-mingw32-dlltool", "-d", "libTeer.def", "-D", "libTeer" DYNAMIC_OUTPUT_EXTENSION, "-l", "libTeer" DYNAMIC_OUTPUT_EXTENSION ".a");
        if (!cmd_run(&cmd))
            return 1;
    }
    return 0;
}

int build_tests(char *cc_command)
{
    Flag_List cflags = {0};
    flag_list_append(const char *, &cflags, "-Wall");
    flag_list_append(const char *, &cflags, "-Werror");
    flag_list_append(const char *, &cflags, "-pedantic");
    flag_list_append(const char *, &cflags, "-L.");
    flag_list_append(const char *, &cflags, "-lTeer");
    if (CC == "gcc")
        flag_list_append(const char *, &cflags, "-fsanitize=address");
    flag_list_append(const char *, &cflags, "-ggdb");
    for (int i = 0; i < ARRAY_LEN(test_files); ++i)
    {
#ifdef _WIN32
        if (build_file(cc_command, &cflags, temp_sprintf(TESTDIR "%s.c", test_files[i]), temp_sprintf("%s.exe", test_files[i])) != 0)
            return 1;
#else
        if (build_file(cc_command, &cflags, temp_sprintf(TESTDIR "%s.c", test_files[i]), temp_sprintf("%s", test_files[i])) != 0)
            return 1;
#endif
    }
    return 0;
}

int prepare_tests(bool shared)
{
    if (nob_file_exists("libTeer" DYNAMIC_OUTPUT_EXTENSION) == 0)
    {
        nob_log(NOB_ERROR, "Build the library before testing it!");
        return 1;
    }
    Cmd cmd = {0};
    cmd_append(&cmd, "tar", "-cf", "foo.tar", "foo");
    if (!cmd_run(&cmd))
        return 1;
    cmd_append(&cmd, "tar", "-cf", "src.tar", "src");
    if (!cmd_run(&cmd))
        return 1;
    cmd_append(&cmd, "tar", "-cf", "src2.tar", "src");
    if (!cmd_run(&cmd))
        return 1;
    cmd_append(&cmd, "tar", "-czf", "foo.tar.gz", "foo");
    if (!cmd_run(&cmd))
        return 1;
    cmd_append(&cmd, "tar", "--zstd", "--create", "--file", "foo.tar.zstd", "foo");
    if (!cmd_run(&cmd))
        return 1;
    cmd_append(&cmd, "tar", "-cJf", "foo.tar.xz", "foo");
    if (!cmd_run(&cmd))
        return 1;
    cmd_append(&cmd, "tar", "-cjf", "foo.tar.bz2", "foo");
    if (!cmd_run(&cmd))
        return 1;
#ifdef TARGET_MINGW
    if (shared)
    {
        cmd_append(&cmd, "cp", "-f", "/usr/x86_64-w64-mingw32/bin/libssp-0.dll", ".");
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "cp", "-f", "/usr/x86_64-w64-mingw32/bin/libbz2-1.dll", ".");
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "cp", "-f", "/usr/x86_64-w64-mingw32/bin/zlib1.dll", ".");
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "cp", "-f", "/usr/x86_64-w64-mingw32/bin/liblzma-5.dll", ".");
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "cp", "-f", "/usr/x86_64-w64-mingw32/bin/libzstd.dll", ".");
        if (!cmd_run(&cmd))
            return 1;
    }
#endif
    return 0;
}

int run_tests(bool shared)
{
    Cmd cmd = {0};
    if (shared)
    {
        setenv("LD_LIBRARY_PATH", ".", 1);
    }
    for (int i = 0; i < ARRAY_LEN(test_files); ++i)
    {
#ifdef _WIN32
        cmd_append(&cmd, temp_sprintf("./%s.exe", test_files[i]));
#elifdef TARGET_MINGW
        cmd_append(&cmd, "wine", temp_sprintf("./%s.exe", test_files[i]));
#else
        cmd_append(&cmd, temp_sprintf("./%s", test_files[i]));
#endif
        cmd_run(&cmd);
    }
    return 0;
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    bool *help = flag_bool("-help", false, "Print this message and exit.");
    bool *clean = flag_bool("-clean", false, "Clean the source tree.");
    bool *test = flag_bool("-test", false, "Build and run tests.");
    bool *install = flag_bool("-install", false, "Install the library.");

    char **cc_command = flag_str("-cc", CC, "What C Compiler to use.");
    char **ar_command = flag_str("-ar", AR, "What archiver to use.");
    char **destdir = flag_str("-destdir", "/", "Where to install the library.");
    char **prefix = flag_str("-prefix", "usr/", "Prefix for the system library directory.");
    char **libdir = flag_str("-libdir", "lib/", "System library directory.");
    Flag_List cflags = {0};
    flag_list_append(const char *, &cflags, "-Wall");
    flag_list_append(const char *, &cflags, "-Werror");
    flag_list_append(const char *, &cflags, "-Wextra");
    flag_list_append(const char *, &cflags, "-pedantic");
    flag_list_append(const char *, &cflags, "-I./"INCLUDEDIR);
    flag_list_append(const char *, &cflags, "-I./"INCLUDEDIR"/thirdparty");
    flag_list_append(const char *, &cflags, "-I./"INCLUDEDIR"/libTeer");
    flag_list_append(const char *, &cflags, "-c");
    flag_list_var(&cflags, "-cflags", "Additional Flags passed to the C Compiler");

    if (!flag_parse(argc, argv))
    {
        usage(stderr);
        flag_print_error(stderr);
        exit(1);
    }

    if (*help)
    {
        usage(stdout);
        exit(0);
    }

    argc = flag_rest_argc();
    argv = flag_rest_argv();

    if (*cc_command == "cl") {
        nob_log(NOB_ERROR, "MSVC not yet implemented!");
        exit(2);
    }

    if (*clean)
    {
        Cmd cmd = {0};
#ifdef _WIN32
        nob_log(NOB_ERROR, "Not yet implemented");
#else
        cmd_append(&cmd, "rm", "-rf", "nob.old", "build", "libTeer.dll", "libTeer.so", "libTeer.def", "libTeer.dll.a", "zlib-1.3.2", "zlib-1.3.2.tar.gz", "libTeer.a", "thirdparty", "xz-5.8.4", "xz-5.8.4.tar.gz", "zstd-1.5.7", "zstd-1.5.7.tar.gz", "bzip2-1.0.8", "bzip2-1.0.8.tar.gz");
        if (!cmd_run(&cmd))
            exit(1);
#endif
        for (int i = 0; i < ARRAY_LEN(test_files); ++i)
        {
#ifdef _WIN32
            delete_file(temp_sprintf("%s.exe", test_files[i]));
#else
            delete_file(temp_sprintf("%s", test_files[i]));
#endif
        }
        delete_file("foo.tar");
        delete_file("foo.tar.gz");
        delete_file("foo.tar.xz");
        delete_file("foo.tar.bz2");
        delete_file("foo.tar.zstd");
        delete_file("src.tar");
        delete_file("src2.tar");
        delete_file("test.tar");
        delete_file("test.tar.gz");
        delete_file("test.tar.xz");
        delete_file("test.tar.bz2");
        delete_file("test.tar.zstd");
        delete_file("libssp-0.dll");
        delete_file("libbz2-1.dll");
        delete_file("zlib1.dll");
        delete_file("liblzma-5.dll");
        delete_file("libzstd.dll");
        exit(0);
    }

    bool do_shared = false;
    bool do_gzip, do_xz, do_bzip2, do_zstd;
#ifdef ENABLE_SHARED
    do_shared = true;
#endif
    bool do_static = false;
#ifdef ENABLE_STATIC
    do_static = true;
#endif

#ifdef ENABLE_GZIP
    do_gzip = true;
#endif

#ifdef ENABLE_XZ
    do_xz = true;
#endif

#ifdef ENABLE_BZIP2
    do_bzip2 = true;
#endif

#ifdef ENABLE_ZSTD
    do_zstd = true;
#endif

    if (*install)
    {
        Cmd cmd = {0};
        if (nob_file_exists("libTeer" DYNAMIC_OUTPUT_EXTENSION) == 0)
        {
            nob_log(NOB_ERROR, "Build the library before installing it!");
            exit(1);
        }

        if (TARGET == "posix") {
            cmd_append(&cmd, "install", "-d", temp_sprintf("%susr/include", *destdir));
            if (!cmd_run(&cmd))
                exit(1);
            cmd_append(&cmd, "install", "-d", temp_sprintf("%s%s%s", *destdir, *prefix, *libdir));
            if (!cmd_run(&cmd))
                exit(1);
            cmd_append(&cmd, "install", "-m", "644", "./include/libTeer.h", temp_sprintf("%susr/include/libTeer.h", *destdir));
            if (!cmd_run(&cmd))
                exit(1);
            cmd_append(&cmd, "install", "-m", "644", "./libTeer.so", temp_sprintf("%s%s%slibTeer.so", *destdir, *prefix, *libdir));
            if (!cmd_run(&cmd))
                exit(1);
        }

        exit(0);
    }

    if (!do_shared && !do_static) {
        nob_log(NOB_ERROR, "Cant build nothing! Build either a static library, shared library or both!");
        exit(2);
    }

    if (CC == "gcc") {
        if (do_shared && !do_static) {
            flag_list_append(const char *, &cflags, "-fsanitize=address");
        }
    }
    Flag_List ldflags = {0};
    if (do_shared && do_gzip) {
        flag_list_append(const char *, &cflags, temp_sprintf("-L%s", GZIP_SHARED_PATH));
        flag_list_append(const char *, &ldflags, "-lz");
    }

    if (do_shared && do_zstd) {
        flag_list_append(const char *, &cflags, temp_sprintf("-L%s", ZSTD_SHARED_PATH));
        flag_list_append(const char *, &ldflags, "-lzstd");
    }

    if (do_shared && do_bzip2) {
        flag_list_append(const char *, &cflags, temp_sprintf("-L%s", BZIP2_SHARED_PATH));
        flag_list_append(const char *, &ldflags, "-lbz2");
    }

    if (do_shared && do_xz) {
        flag_list_append(const char *, &cflags, temp_sprintf("-L%s", XZ_SHARED_PATH));
        flag_list_append(const char *, &ldflags, "-llzma");
    }

#ifdef _WIN32
    if (do_shared)
    {
        flag_list_append(const char *, &ldflags, "-ladvapi32");
    }
#endif

    if (do_shared)
    {
        flag_list_append(const char *, &cflags, "-fPIC");
    }

    Cmd cmd = {0};
#ifdef _WIN32
    cmd_append(&cmd, "rmdir", "/s", "/q", BUILDDIR);
#else
    cmd_append(&cmd, "rm", "-rf", BUILDDIR);
#endif
    cmd_run(&cmd);

    if (!nob_mkdir_if_not_exists(BUILDDIR))
        return 1;
    if (build_files(*cc_command, &cflags) != 0)
        return 1;

    if (!procs_flush(&procs))
        return 1;

    if (!nob_walk_dir("build", count_files, .data = &count))
        return 1;

    if (do_shared)
    {
        if (link_dynamic(*cc_command, &ldflags) != 0)
            return 1;
    }

    if (do_static)
    {
        if (link_static(*ar_command, do_gzip, do_xz, do_bzip2, do_zstd) != 0)
            return 1;
    }

    if (*test)
    {
        if (prepare_tests(do_shared) != 0)
            return 1;
        if (build_tests(*cc_command) != 0)
            return 1;
        if (!procs_flush(&procs))
            return 1;
        if (run_tests(do_shared) != 0)
            return 1;
        exit(0);
    }

    return 0;
}