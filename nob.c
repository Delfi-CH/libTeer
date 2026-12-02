#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define NOB_IMPLEMENTATION
#include "include/thirdparty/nob.h"
#define FLAG_IMPLEMENTATION
#include "include/thirdparty/flag.h"

#define SRCDIR "src/"
#define TESTDIR "test/"
#define BUILDDIR "build/"

#ifdef _WIN32
#define DYNAMIC_OUTPUT_EXTENSION ".dll"
#elifdef TARGET_MINGW
#define DYNAMIC_OUTPUT_EXTENSION ".dll"
#else
#define DYNAMIC_OUTPUT_EXTENSION ".so"
#endif

#ifndef DYNAMIC_OUTPUT_EXTENSION
#define DYNAMIC_OUTPUT_EXTENSION ".so"
#endif

#ifdef TARGET_MINGW
#define DEFAULT_CC "x86_64-w64-mingw32-gcc"
#define DEFAULT_AR "x86_64-w64-mingw32-ar"
#else
#define DEFAULT_CC "cc"
#define DEFAULT_AR "ar"
#endif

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
    "test_version",
};
size_t count = 0;

int build_static_zlib(char *ar_command, const char *initial_working_directory)
{
    const char *url = "https://github.com/madler/zlib/releases/download/v1.3.2/zlib-1.3.2.tar.gz";
    const char *archive = "zlib-1.3.2.tar.gz";
    const char *srcdir = "zlib-1.3.2";
    const char *output_archive = "thirdparty/libz.a";
    const char *output_dir = "thirdparty/libz";
#ifdef _WIN32
    nob_log(NOB_ERROR, "Not yet implemented");
    return 1;
#else
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return 1;
        cmd_append(&cmd, "./configure");
        if (!cmd_run(&cmd))
            return 1;

#ifdef TARGET_MINGW
        cmd_append(&cmd, "make", "-s", "-f", "win32/Makefile.gcc", "PREFIX=x86_64-w64-mingw32-");
        if (!cmd_run(&cmd))
            return 1;
#else
        cmd_append(&cmd, "make");
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "make", "check", "-s");
        if (!cmd_run(&cmd))
            return 1;
#endif

        if (!set_current_dir(initial_working_directory))
            return 1;
        if (!mkdir_if_not_exists("thirdparty"))
            return 1;
        if (!copy_file(temp_sprintf("%s/libz.a", srcdir), output_archive))
            return 1;
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return 1;
        cmd_append(&cmd, ar_command, "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    return 0;
#endif
}

int build_static_bzip2(char *ar_command, const char *initial_working_directory)
{
    const char *url = "https://sourceware.org/pub/bzip2/bzip2-1.0.8.tar.gz";
    const char *archive = "bzip2-1.0.8.tar.gz";
    const char *srcdir = "bzip2-1.0.8";
    const char *output_archive = "thirdparty/libbz2.a";
    const char *output_dir = "thirdparty/libbz2";
#ifdef _WIN32
    nob_log(NOB_ERROR, "Not yet implemented");
    return 1;
#else
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return 1;
#ifdef TARGET_MINGW
        cmd_append(&cmd, "make", "CC=x86_64-w64-mingw32-gcc", "AR=x86_64-w64-mingw32-ar", "RANLIB=x86_64-w64-mingw32-ranlib", "libbz2.a");
        if (!cmd_run(&cmd))
            return 1;
#else
        cmd_append(&cmd, "make");
        if (!cmd_run(&cmd))
            return 1;
#endif

        if (!set_current_dir(initial_working_directory))
            return 1;
        if (!mkdir_if_not_exists("thirdparty"))
            return 1;
        if (!copy_file(temp_sprintf("%s/libbz2.a", srcdir), output_archive))
            return 1;
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return 1;
        cmd_append(&cmd, ar_command, "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    return 0;
#endif
}

int build_static_xz(char *ar_command, const char *initial_working_directory)
{
    const char *url = "https://github.com/tukaani-project/xz/releases/download/v5.8.4/xz-5.8.4.tar.gz";
    const char *archive = "xz-5.8.4.tar.gz";
    const char *srcdir = "xz-5.8.4";
    const char *output_archive = "thirdparty/liblzma.a";
    const char *output_dir = "thirdparty/liblzma";
#ifdef _WIN32
    nob_log(NOB_ERROR, "Not yet implemented");
    return 1;
#else
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return 1;
#ifdef TARGET_MINGW
        cmd_append(&cmd, "cmake", "-S", ".", "-B", "build-win64", "-G", "Ninja", "-DCMAKE_SYSTEM_NAME=Windows", "-DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc", "-DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres", "-DBUILD_SHARED_LIBS=OFF", "-DBUILD_TESTING=OFF", "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_INSTALL_PREFIX=/opt/mingw-liblzma");
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "cmake", "--build", "build-win64", "--parallel");
        if (!cmd_run(&cmd))
            return 1;
#else
        cmd_append(&cmd, "cmake", "-S", ".", "-B", "build", "-G", "Ninja", "-DBUILD_SHARED_LIBS=OFF", "-DBUILD_TESTING=OFF", "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_INSTALL_PREFIX=/opt/mingw-liblzma");
        if (!cmd_run(&cmd))
            return 1;
        cmd_append(&cmd, "cmake", "--build", "build", "--parallel");
        if (!cmd_run(&cmd))
            return 1;
#endif

        if (!set_current_dir(initial_working_directory))
            return 1;
        if (!mkdir_if_not_exists("thirdparty"))
            return 1;
#ifdef TARGET_MINGW
        if (!copy_file(temp_sprintf("%s/build-win64/liblzma.a", srcdir), output_archive))
            return 1;
#else
        if (!copy_file(temp_sprintf("%s/build/liblzma.a", srcdir), output_archive))
            return 1;
#endif
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return 1;
        cmd_append(&cmd, ar_command, "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    return 0;
#endif
}

int build_static_zstd(char *ar_command, const char *initial_working_directory)
{
    const char *url = "https://github.com/facebook/zstd/releases/download/v1.5.7/zstd-1.5.7.tar.gz";
    const char *archive = "zstd-1.5.7.tar.gz";
    const char *srcdir = "zstd-1.5.7";
    const char *output_archive = "thirdparty/libzstd.a";
    const char *output_dir = "thirdparty/libzstd";
#ifdef _WIN32
    nob_log(NOB_ERROR, "Not yet implemented");
    return 1;
#else
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return 1;
#ifdef TARGET_MINGW
        cmd_append(&cmd, "make", "TARGET_SYSTEM=Windows", "CC=x86_64-w64-mingw32-gcc", "HAVE_ZLIB=0", "HAVE_LZMA=0", "HAVE_LZ4=0", "lib-release");
        if (!cmd_run(&cmd))
            return 1;
#else
        cmd_append(&cmd, "make", "HAVE_ZLIB=0", "HAVE_LZMA=0", "HAVE_LZ4=0");
        if (!cmd_run(&cmd))
            return 1;
#endif

        if (!set_current_dir(initial_working_directory))
            return 1;
        if (!mkdir_if_not_exists("thirdparty"))
            return 1;
        if (!copy_file(temp_sprintf("%s/lib/libzstd.a", srcdir), output_archive))
            return 1;
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return 1;
        cmd_append(&cmd, ar_command, "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd))
            return 1;
    }

    return 0;
#endif
}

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

int build_core_files(char *cc_command, Flag_List *cflags)
{
    char core_files[12][64] = {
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
    };
    for (int i = 0; i < ARRAY_LEN(core_files); ++i)
    {
        if (build_file(cc_command, cflags, temp_sprintf(SRCDIR "%s.c", core_files[i]), temp_sprintf(BUILDDIR "%s.o", core_files[i])) != 0)
            return 1;
    }
    return 0;
}

int build_compression_files(char *cc_command, Flag_List *cflags)
{
    char compression_files[4][64] = {
        "bzip2",
        "gzip",
        "xz",
        "zstd"};
    for (int i = 0; i < ARRAY_LEN(compression_files); ++i)
    {
        if (build_file(cc_command, cflags, temp_sprintf(SRCDIR "compress/%s.c", compression_files[i]), temp_sprintf(BUILDDIR "%s.o", compression_files[i])) != 0)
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

int link_static(char *ar_command, bool do_compression)
{
    Cmd cmd = {0};
    cmd_append(&cmd, ar_command, "rcs", "libTeer.a");
    if (do_compression) {
        if (!nob_walk_dir("thirdparty/libz", count_files, .data = &count))
        return 1;
    }
    if (do_compression) {
        if (!nob_walk_dir("thirdparty/liblzma", count_files, .data = &count))
        return 1;
    }
    if (do_compression) {
        if (!nob_walk_dir("thirdparty/libbz2", count_files, .data = &count))
        return 1;
    }
    if (do_compression) {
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
#ifdef TARGET_MINGW
    cmd_append(&cmd, "gendef", "libTeer" DYNAMIC_OUTPUT_EXTENSION);
    if (!cmd_run(&cmd))
        return 1;
    cmd_append(&cmd, "x86_64-w64-mingw32-dlltool", "-d", "libTeer.def", "-D", "libTeer" DYNAMIC_OUTPUT_EXTENSION, "-l", "libTeer" DYNAMIC_OUTPUT_EXTENSION ".a");
    if (!cmd_run(&cmd))
        return 1;
#endif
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
    #if !defined _WIN32 && !defined TARGET_MINGW
        flag_list_append(const char *, &cflags, "-fsanitize=address");
    #endif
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
        if (!cmd_run(&cmd))
            return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    const char *initial_working_directory = nob_get_current_dir_temp();

    bool *help = flag_bool("-help", false, "Print this message and exit.");
    bool *clean = flag_bool("-clean", false, "Clean the source tree.");
    bool *test = flag_bool("-test", false, "Build and run tests.");
    bool *install = flag_bool("-install", false, "Install the library.");
    bool *enable_compression = flag_bool("-enable-compression", true, "Build the library with compression.");
    bool *disable_compression = flag_bool("-disable-compression", false, "Build the library without compression.");
    bool *enable_shared = flag_bool("-enable-shared", true, "Build a shared library.");
    bool *disable_shared = flag_bool("-disable-shared", false, "Dont build a shared library.");
    bool *enable_static = flag_bool("-enable-static", false, "Build a static library.");
    bool *disable_static = flag_bool("-disable-static", true, "Dont build a static library.");

    char **version = flag_str("-version", "git", "Set the version string");

    char **cc_command = flag_str("-cc", DEFAULT_CC, "What C Compiler to use.");
    char **ar_command = flag_str("-ar", DEFAULT_AR, "What archiver to use.");
    char **destdir = flag_str("-destdir", "/", "Where to install the library.");
    char **prefix = flag_str("-prefix", "usr/", "Prefix for the system library directory.");
    char **libdir = flag_str("-libdir", "lib/", "System library directory.");
    Flag_List cflags = {0};
    flag_list_append(const char *, &cflags, "-Wall");
    flag_list_append(const char *, &cflags, "-Werror");
    flag_list_append(const char *, &cflags, "-pedantic");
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

    flag_list_append(const char *, &cflags, temp_sprintf("-DLIBTEER_VERSION_STRING=\"%s\"", *version));

    if (*clean)
    {
        Cmd cmd = {0};
#ifdef _WIN32
        nob_log(NOB_ERROR, "Not yet implemented");
#else
        cmd_append(&cmd, "rm", "-rf", "nob.old", "build", "libTeer.dll", "libTeer.so", "libTeer.def", "libTeer.dll.a", "zlib-1.3.2", "zlib-1.3.2.tar.gz", "thirdparty", "libTeer.a", "xz-5.8.4", "xz-5.8.4.tar.gz", "zstd-1.5.7", "zstd-1.5.7.tar.gz", "bzip2-1.0.8", "bzip2-1.0.8.tar.gz");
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

    bool do_compression = false;
    if (*disable_compression)
    {
        do_compression = false;
    }
    else if (*enable_compression)
    {
        do_compression = true;
    }
    bool do_shared = false;
    if (*disable_shared)
    {
        do_shared = false;
    }
    else if (*enable_shared)
    {
        do_shared = true;
    }
    bool do_static = false;
    if (*disable_static)
    {
        do_static = false;
    }
    else if (*enable_static)
    {
        do_static = true;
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

    if (*install)
    {
        Cmd cmd = {0};
        if (nob_file_exists("libTeer" DYNAMIC_OUTPUT_EXTENSION) == 0)
        {
            nob_log(NOB_ERROR, "Build the library before installing it!");
            exit(1);
        }
#ifdef _WIN32
        nob_log(NOB_ERROR, "Not yet implemented");
#elifdef TARGET_MINGW
        nob_log(NOB_ERROR, "Not yet implemented");
#else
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

#endif
        exit(0);
    }

    if (!do_shared && !do_static) {
        nob_log(NOB_ERROR, "Cant build nothing! Build either a static library, shared library or both!");
        exit(2);
    }

    #if !defined _WIN32 && !defined TARGET_MINGW
    if (do_shared && !do_static) {
        flag_list_append(const char *, &cflags, "-fsanitize=address");
    }
    #endif

    Flag_List ldflags = {0};
    if (do_shared && do_compression)
    {
        flag_list_append(const char *, &ldflags, "-lz");
        flag_list_append(const char *, &ldflags, "-lzstd");
        flag_list_append(const char *, &ldflags, "-lbz2");
        flag_list_append(const char *, &ldflags, "-llzma");
    }
#ifdef _WIN32
    if (do_shared)
    {
        flag_list_append(const char *, &ldflags, "-ladvapi32");
    }
#elifdef TARGET_MINGW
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
    if (build_core_files(*cc_command, &cflags) != 0)
        return 1;

    if (!do_compression)
    {
        if (build_file(*cc_command, &cflags, SRCDIR "stub.c", BUILDDIR "stub.o") != 0)
            return 1;
    }
    else
    {
        if (build_compression_files(*cc_command, &cflags) != 0)
            return 1;
    }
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
        if (do_compression)
        {
            if (build_static_zlib(*ar_command, initial_working_directory) != 0)
                return 1;
            if (build_static_bzip2(*ar_command, initial_working_directory) != 0)
                return 1;
            if (build_static_xz(*ar_command, initial_working_directory) != 0)
                return 1;
            if (build_static_zstd(*ar_command, initial_working_directory) != 0)
                return 1;
        }

        if (link_static(*ar_command, do_compression) != 0)
            return 1;
    }

    return 0;
}