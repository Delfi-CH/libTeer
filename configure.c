#define NOB_IMPLEMENTATION
#include "include/thirdparty/nob.h"
#define FLAG_IMPLEMENTATION
#include "include/thirdparty/flag.h"

#include <strings.h>
#include <stdio.h>

#define print(...) nob_log(NOB_INFO, __VA_ARGS__)

enum compilers {
    GCC,
    CC,
    CLANG,
    MINGW_GCC,
    MSVC,
    OTHER
};

enum compilers strtocompiler(const char *str) {
    if (strcasecmp("gcc", str) == 0) {
        return GCC;
    } else if (strcasecmp("clang", str) == 0) {
        return CLANG;
    } else if (strcasecmp("mingw", str) == 0) {
        return MINGW_GCC;
    } else if (strcasecmp("mingw-gcc", str) == 0) {
        return MINGW_GCC;
    } else if (strcasecmp("msvc", str) == 0) {
        return MSVC;
    } else if (strcasecmp("cl", str) == 0) {
        return MSVC;
    } else if (strcasecmp("cc", str) == 0) {
        return CC;
    }
    return OTHER;
}

char *compilertostr(enum compilers c) {
    switch (c)
    {
    case CC:
        return "cc";
    case MINGW_GCC:
    case GCC:
        return "gcc";
    case CLANG:
        return "clang";
    case MSVC:
        return "cl";;
    default:
        return "unknown";
    }
}

struct build_config {
    bool do_compression;
    bool do_static;
    bool do_shared;  

    bool host_is_win32;
    bool host_is_posix;
    bool target_is_win32;
    bool target_is_posix;

    char *binary_path;
    char *version;
    enum compilers compiler;
    char *tool_prefix;
    char *dynamic_library_output_extension;

    char *build_dir;
    char *source_dir;
    char *test_dir;
    char *include_dir;

    bool enable_gzip;
    bool enable_bzip2;
    bool enable_lzma;
    bool enable_zstd;

    bool rebuild_static_libz;
    bool rebuild_static_libbz2;
    bool rebuild_static_liblzma;
    bool rebuild_static_libzstd;

    bool dont_use_system_zlib;
    bool dont_use_system_libbz2;
    bool dont_use_system_liblzma;
    bool dont_use_system_libzstd;

    char *libz_shared_lib_path;
    char *libbz2_shared_lib_path;
    char *liblzma_shared_lib_path;
    char *libzstd_shared_lib_path;
};

void usage(FILE *stream)
{
    fprintf(stream, "Usage: ./configure [OPTIONS] [--] [ARGS]\n");
    fprintf(stream, "OPTIONS:\n");
    flag_print_options(stream);
}

bool build_static_zlib(struct build_config *conf, const char *initial_working_directory)
{
    const char *url = "https://github.com/madler/zlib/releases/download/v1.3.2/zlib-1.3.2.tar.gz";
    const char *archive = "zlib-1.3.2.tar.gz";
    const char *srcdir = "zlib-1.3.2";
    const char *output_archive = "thirdparty/libz.a";
    const char *output_dir = "thirdparty/libz";
    if (conf->host_is_win32) {
        nob_log(NOB_ERROR, "Not yet implemented");
        return false;
    }  
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return false;
        cmd_append(&cmd, "./configure");
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
        
        if (conf->compiler == MINGW_GCC) {
            cmd_append(&cmd, "make", "-s", "-f", "win32/Makefile.gcc", "PREFIX=x86_64-w64-mingw32-");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        } else {
            cmd_append(&cmd, "make");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
            cmd_append(&cmd, "make", "check", "-s");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        }
        if (!set_current_dir(initial_working_directory))
            return false;
        if (!mkdir_if_not_exists("thirdparty"))
            return false;
        if (!copy_file(temp_sprintf("%s/libz.a", srcdir), output_archive))
            return false;
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return false;
        cmd_append(&cmd, temp_sprintf("%s%sar", conf->binary_path, conf->tool_prefix), "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    return true;
}

bool build_static_bzip2(struct build_config *conf, const char *initial_working_directory)
{
    const char *url = "https://sourceware.org/pub/bzip2/bzip2-1.0.8.tar.gz";
    const char *archive = "bzip2-1.0.8.tar.gz";
    const char *srcdir = "bzip2-1.0.8";
    const char *output_archive = "thirdparty/libbz2.a";
    const char *output_dir = "thirdparty/libbz2";
    if (conf->host_is_win32) {
        nob_log(NOB_ERROR, "Not yet implemented");
        return false;
    }  
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return false;
        if (conf->compiler == MINGW_GCC) {
            cmd_append(&cmd, "make", "CC=x86_64-w64-mingw32-gcc", "AR=x86_64-w64-mingw32-ar", "RANLIB=x86_64-w64-mingw32-ranlib", "libbz2.a");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        } else {
            cmd_append(&cmd, "make");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        }
    
        if (!set_current_dir(initial_working_directory))
            return false;
        if (!mkdir_if_not_exists("thirdparty"))
            return false;
        if (!copy_file(temp_sprintf("%s/libbz2.a", srcdir), output_archive))
            return false;
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return false;
        cmd_append(&cmd, temp_sprintf("%s%sar", conf->binary_path, conf->tool_prefix), "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    return true;
}

bool build_static_xz(struct build_config *conf, const char *initial_working_directory)
{
    const char *url = "https://github.com/tukaani-project/xz/releases/download/v5.8.4/xz-5.8.4.tar.gz";
    const char *archive = "xz-5.8.4.tar.gz";
    const char *srcdir = "xz-5.8.4";
    const char *output_archive = "thirdparty/liblzma.a";
    const char *output_dir = "thirdparty/liblzma";
    if (conf->host_is_win32) {
        nob_log(NOB_ERROR, "Not yet implemented");
        return false;
    }
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return false;
        
        if (conf->compiler == MINGW_GCC) {
            cmd_append(&cmd, "cmake", "-S", ".", "-B", "build", "-G", "Ninja", "-DCMAKE_SYSTEM_NAME=Windows", "-DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc", "-DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres", "-DBUILD_SHARED_LIBS=OFF", "-DBUILD_TESTING=OFF", "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_INSTALL_PREFIX=/opt/mingw-liblzma");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
            cmd_append(&cmd, "cmake", "--build", "build-win64", "--parallel");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        } else {
            cmd_append(&cmd, "cmake", "-S", ".", "-B", "build", "-G", "Ninja", "-DBUILD_SHARED_LIBS=OFF", "-DBUILD_TESTING=OFF", "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_INSTALL_PREFIX=/opt/liblzma");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
            cmd_append(&cmd, "cmake", "--build", "build", "--parallel");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        }

        if (!set_current_dir(initial_working_directory))
            return false;
        if (!mkdir_if_not_exists("thirdparty"))
            return false;
        if (!copy_file(temp_sprintf("%s/build/liblzma.a", srcdir), output_archive))
            return false;
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return false;
        cmd_append(&cmd, temp_sprintf("%s%sar", conf->binary_path, conf->tool_prefix), "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    return true;
}

bool build_static_zstd(struct build_config *conf, const char *initial_working_directory)
{
    const char *url = "https://github.com/facebook/zstd/releases/download/v1.5.7/zstd-1.5.7.tar.gz";
    const char *archive = "zstd-1.5.7.tar.gz";
    const char *srcdir = "zstd-1.5.7";
    const char *output_archive = "thirdparty/libzstd.a";
    const char *output_dir = "thirdparty/libzstd";
    if (conf->host_is_win32) {
        nob_log(NOB_ERROR, "Not yet implemented");
        return false;
    }
    Cmd cmd = {0};

    if (file_exists(archive) == 0 && file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "wget", url);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(srcdir) == 0 && file_exists(output_archive) == 0)
    {
        cmd_append(&cmd, "tar", "xzf", archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    if (file_exists(output_archive) == 0)
    {
        if (!set_current_dir(srcdir))
            return false;

        if (conf->compiler == MINGW_GCC) {
            cmd_append(&cmd, "make", "TARGET_SYSTEM=Windows", "CC=x86_64-w64-mingw32-gcc", "HAVE_ZLIB=0", "HAVE_LZMA=0", "HAVE_LZ4=0", "lib-release");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        } else {
            cmd_append(&cmd, "make", "HAVE_ZLIB=0", "HAVE_LZMA=0", "HAVE_LZ4=0");
            if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
                return false;
        }
        if (!set_current_dir(initial_working_directory))
            return false;
        if (!mkdir_if_not_exists("thirdparty"))
            return false;
        if (!copy_file(temp_sprintf("%s/lib/libzstd.a", srcdir), output_archive))
            return false;
    }

    if (file_exists(output_dir) == 0) {
        if (!mkdir_if_not_exists(output_dir))
            return false;
        cmd_append(&cmd, temp_sprintf("%s%sar", conf->binary_path, conf->tool_prefix), "x", temp_sprintf("--output=%s", output_dir), output_archive);
        if (!cmd_run(&cmd, .stdout_path = "/dev/null", .stderr_path = "/dev/null"))
            return false;
    }

    return true;
}

void print_config(struct build_config *conf) {
    print("Host enviroment: %s", conf->host_is_win32 ? "Windows NT  (win32)" : conf->host_is_posix ? "Unix-like (POSIX)": "unknown");
    print("Tool prefix: %s", conf->tool_prefix);
    switch (conf->compiler)
    {
    case CC:
        print("Target system: Unix-like (POSIX)");
        print("Target compiler: %s%scc", conf->binary_path, conf->tool_prefix);
        break;
    case GCC:
        print("Target system: Unix-like (POSIX)");
        print("Target compiler: %s%sgcc", conf->binary_path, conf->tool_prefix);
        break;
    case CLANG:
        print("Target system:  Unix-like (POSIX)");
        print("Target compiler: %sclang", conf->binary_path);
        break;
    case MSVC: 
        print("Target system: Windows NT (win32)");
        print("Target compiler: cl (MSVC)");
        break;
    case MINGW_GCC:
        print("Target system: Windows NT (win32)");
        print("Target compiler: %sgcc (mingw gcc)", conf->binary_path);
        break;
    default:
        print("Target system: unknown");
        print("Target compiler: unknown");
        break;
    }
    print("Building libTeer%s: %s", conf->dynamic_library_output_extension, conf->do_shared ? "\033[32mYes\033[0m": "\033[31mNo\033[0m");
    print("Building libTeer.a: %s", conf->do_static ? "\033[32mYes\033[0m": "\033[31mNo\033[0m");
    print("Source directory: %s", conf->source_dir);
    print("Include directory: %s", conf->include_dir);
    print("Build directory: %s", conf->build_dir);
    print("Test directory: %s", conf->test_dir);
    print("Library Version: %s", conf->version);
    if (conf->enable_gzip) {
        print("--------------------------------------------------------------------------------");
        print("Building with gzip compression: \033[32mYes\033[0m");
        print("Using system libz: %s", !conf->dont_use_system_zlib ? "\033[32mYes\033[0m": "\033[31mNo\033[0m");

        if (conf->do_shared) {
            print("Searching for libz shared library object in: %s", conf->libz_shared_lib_path);
            if (file_exists(temp_sprintf("%s/libz%s", conf->libz_shared_lib_path, conf->dynamic_library_output_extension)) == 1) {
                print("Found libz shared library object at %s/libz%s: \033[32mYes\033[0m", conf->libz_shared_lib_path, conf->dynamic_library_output_extension);
            } else {
                print("Found libz shared library object at %s/libz%s: \033[31mNo\033[0m", conf->libz_shared_lib_path, conf->dynamic_library_output_extension);
            }
        } else if (conf->do_static) {
            print("Searching for libz static library object in: thirdparty");
            if (file_exists(temp_sprintf("thirdparty/libz.a")) == 1) {
                print("Found libz static library object at thirdparty/libz.a: \033[32mYes\033[0m");
            } else {
                print("Found libz static library object at thirdparty/libz.a: \033[31mNo\033[0m");
                print("Prepareing to build thirdparty/libz.a");
                conf->rebuild_static_libz = true;
            }
        }
    } else {
        print("Building with gzip compression: \033[31mNo\033[0m");
    }

    if (conf->enable_lzma) {
        print("--------------------------------------------------------------------------------");
        print("Building with xz/lzma compression: \033[32mYes\033[0m");
        print("Using system liblzma: %s", !conf->dont_use_system_liblzma ? "\033[32mYes\033[0m": "\033[31mNo\033[0m");
        if (conf->do_shared) {
            print("Searching for liblzma shared library object in: %s", conf->liblzma_shared_lib_path);
            if (file_exists(temp_sprintf("%s/liblzma%s", conf->liblzma_shared_lib_path, conf->dynamic_library_output_extension)) == 1) {
                print("Found liblzma shared library object at %s/liblzma%s: \033[32mYes\033[0m", conf->liblzma_shared_lib_path, conf->dynamic_library_output_extension);
            } else {
                print("Found liblzma shared library object at %s/liblzma%s: \033[31mNo\033[0m", conf->liblzma_shared_lib_path, conf->dynamic_library_output_extension);
            }
        } else if (conf->do_static) {
            print("Searching for liblzma static library object in: thirdparty");
            if (file_exists(temp_sprintf("thirdparty/liblzma.a")) == 1) {
                print("Found liblzma static library object at thirdparty/liblzma.a: \033[32mYes\033[0m");
            } else {
                print("Found liblzma static library object at thirdparty/liblzma.a: \033[31mNo\033[0m");
                print("Prepareing to build thirdparty/liblzma.a");
                conf->rebuild_static_liblzma = true;
            }
        }
    } else {
        print("Building with xz/lzma compression: \033[31mNo\033[0m");
    }

    if (conf->enable_bzip2) {
        print("--------------------------------------------------------------------------------");
        print("Building with bzip2 compression: \033[32mYes\033[0m");
        print("Using system libbz2: %s", !conf->dont_use_system_libbz2 ? "\033[32mYes\033[0m": "\033[31mNo\033[0m");
        if (conf->do_shared) {
            print("Searching for libbz2 shared library object in: %s", conf->libbz2_shared_lib_path);
            if (file_exists(temp_sprintf("%s/libbz2%s", conf->libbz2_shared_lib_path, conf->dynamic_library_output_extension)) == 1) {
                print("Found libbz2 shared library object at %s/libbz2%s: \033[32mYes\033[0m", conf->libbz2_shared_lib_path, conf->dynamic_library_output_extension);
            } else {
                print("Found libbz2 shared library object at %s/libbz2%s: \033[31mNo\033[0m", conf->libbz2_shared_lib_path, conf->dynamic_library_output_extension);
            }
        } else if (conf->do_static) {            
            print("Searching for libbz2 static library object in: thirdparty");
            if (file_exists(temp_sprintf("thirdparty/libbz2.a")) == 1) {
                print("Found libbz2 static library object at thirdparty/libbz2.a: \033[32mYes\033[0m");
            } else {
                print("Found libbz2 static library object at thirdparty/libbz2.a: \033[31mNo\033[0m");
                print("Prepareing to build thirdparty/libbz2.a");
                conf->rebuild_static_libbz2 = true;
            }
        }
    } else {
        print("Building with bzip2 compression: \033[31mNo\033[0m");
    }

    if (conf->enable_zstd) {
        print("--------------------------------------------------------------------------------");
        print("Building with zstd compression: \033[32mYes\033[0m");
        print("Using system libzstd: %s", !conf->dont_use_system_libzstd ? "\033[32mYes\033[0m": "\033[31mNo\033[0m");
        if (conf->do_shared) {
            print("Searching for libzstd shared library object in: %s", conf->libzstd_shared_lib_path);
            if (file_exists(temp_sprintf("%s/libzstd%s", conf->libzstd_shared_lib_path, conf->dynamic_library_output_extension)) == 1) {
                print("Found libzstd shared library object at %s/libzstd%s: \033[32mYes\033[0m", conf->libzstd_shared_lib_path, conf->dynamic_library_output_extension);
            } else {
                print("Found libzstd shared library object at %s/libzstd%s: \033[31mNo\033[0m", conf->libzstd_shared_lib_path, conf->dynamic_library_output_extension);
            }
        } else if (conf->do_static) {
            print("Searching for libzstd static library object in: thirdparty");
            if (file_exists(temp_sprintf("thirdparty/libzstd.a")) == 1) {
                print("Found libz static library object at thirdparty/libzstd.a: \033[32mYes\033[0m");
            } else {
                print("Found libzstd static library object at thirdparty/libzstd.a: \033[31mNo\033[0m");
                print("Prepareing to build thirdparty/libzstd.a");
                conf->rebuild_static_libzstd = true;
            }
        }
    } else {
        print("Building with zstd compression: \033[31mNo\033[0m");
    }
    print("--------------------------------------------------------------------------------");
}

bool pre_write_config(struct build_config *conf, const char *initial_working_directory) {

    if (conf->rebuild_static_libz) {
        if (!build_static_zlib(conf, initial_working_directory)) {
            nob_log(NOB_ERROR, "Failed to build static libz.a!");
            return false;
        }
    }
    if (conf->rebuild_static_libbz2) {
        if (!build_static_bzip2(conf, initial_working_directory)) {
            nob_log(NOB_ERROR, "Failed to build static libbz2.a!");
            return false;
        }
    }   
    if (conf->rebuild_static_liblzma) {
        if (!build_static_xz(conf, initial_working_directory)) {
            nob_log(NOB_ERROR, "Failed to build static liblzma.a!");
            return false;
        }
    }
    if (conf->rebuild_static_libzstd) {
        if (!build_static_zstd(conf, initial_working_directory)) {
            nob_log(NOB_ERROR, "Failed to build static libzstd.a!");
            return false;
        }
    }   
    return true;
}

bool write_config(struct build_config *conf, const char *initial_working_directory, bool force) {
    if (!pre_write_config(conf, initial_working_directory)) return false;
    if (force) {
        delete_file(temp_sprintf("%s/config.h", conf->include_dir));
    }
    if (file_exists(temp_sprintf("%s/config.h", conf->include_dir)) == 1) {
        print("Config already exists at %s/config.h!", conf->include_dir);
        print("======================================================================");
        print("Edit %s/config.h to configure the build, then compile and run nob to build the project", conf->include_dir);
        print("'cc nob.c -o nob && ./nob'");
        print("======================================================================");
        return true;
    }
    String_Builder sb = {0};
    sb_append_cstr(&sb, "#ifndef LIBTEER_CONFIG_H\n");
    sb_append_cstr(&sb, "#define LIBTEER_CONFIG_H\n");
    sb_append_cstr(&sb, "\n");
    if (conf->do_static) {
        sb_append_cstr(&sb, "#define ENABLE_STATIC\n");
    }
    if (conf->do_shared) {
        sb_append_cstr(&sb, "#define ENABLE_SHARED\n");
    }
    sb_append_cstr(&sb, "#define DYNAMIC_OUTPUT_EXTENSION ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->dynamic_library_output_extension));
    sb_append_cstr(&sb, "\n");
    if (conf->enable_gzip) {
        sb_append_cstr(&sb, "#define ENABLE_GZIP\n");
        if (conf->do_shared) {
            sb_append_cstr(&sb, "#define GZIP_SHARED_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->libz_shared_lib_path));
            sb_append_cstr(&sb, "\n");
        }
        if (conf->do_static) {
            sb_append_cstr(&sb, "#define GZIP_STATIC_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"thirdparty\""));
            sb_append_cstr(&sb, "\n");
        }
        if (!conf->dont_use_system_zlib) {
            sb_append_cstr(&sb, "#define ZLIB_HEADER <zlib.h>\n");
        } else {
            sb_append_cstr(&sb, "#define ZLIB_HEADER \"zlib.h\"\n");
        }
        
    }
    if (conf->enable_bzip2) {
        sb_append_cstr(&sb, "#define ENABLE_BZIP2\n");
        if (conf->do_shared) {
            sb_append_cstr(&sb, "#define BZIP2_SHARED_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->libbz2_shared_lib_path));
            sb_append_cstr(&sb, "\n");
        }
        if (conf->do_static) {
            sb_append_cstr(&sb, "#define BZIP2_STATIC_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"thirdparty\""));
            sb_append_cstr(&sb, "\n");
        }
        if (!conf->dont_use_system_zlib) {
            sb_append_cstr(&sb, "#define BZIP2_HEADER <bzlib.h>\n");
        } else {
            sb_append_cstr(&sb, "#define BZIP2_HEADER \"bzlib.h\"\n");
        }
    }
    if (conf->enable_lzma) {
        sb_append_cstr(&sb, "#define ENABLE_XZ\n");
        if (conf->do_shared) {
            sb_append_cstr(&sb, "#define XZ_SHARED_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->liblzma_shared_lib_path));
            sb_append_cstr(&sb, "\n");
        }
        if (conf->do_static) {
            sb_append_cstr(&sb, "#define XZ_STATIC_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"thirdparty\""));
            sb_append_cstr(&sb, "\n");
        }
        if (!conf->dont_use_system_zlib) {
            sb_append_cstr(&sb, "#define XZ_HEADER <lzma.h>\n");
        } else {
            sb_append_cstr(&sb, "#define XZ_HEADER \"lzma.h\"\n");
        }
    }
    if (conf->enable_zstd) {
        sb_append_cstr(&sb, "#define ENABLE_ZSTD\n");
        if (conf->do_shared) {
            sb_append_cstr(&sb, "#define ZSTD_SHARED_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->libzstd_shared_lib_path));
            sb_append_cstr(&sb, "\n");
        }
        if (conf->do_static) {
            sb_append_cstr(&sb, "#define ZSTD_STATIC_PATH ");
            sb_append_cstr(&sb, temp_sprintf("\"thirdparty\""));
            sb_append_cstr(&sb, "\n");
        }
        if (!conf->dont_use_system_zlib) {
            sb_append_cstr(&sb, "#define ZSTD_HEADER <zstd.h>\n");
        } else {
            sb_append_cstr(&sb, "#define ZSTD_HEADER \"zstd.h\"\n");
        }
    }
    sb_append_cstr(&sb, "#define LIBTEER_VERSION_STRING ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->version));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define PREFIX ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->tool_prefix));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define TOOL_PATH ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->binary_path));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define CC ");
    char *cc = compilertostr(conf->compiler);
    sb_append_cstr(&sb, temp_sprintf("\"%s%s%s\"", conf->binary_path, conf->tool_prefix, cc));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define AR ");
    sb_append_cstr(&sb, temp_sprintf("\"%s%sar\"", conf->binary_path, conf->tool_prefix));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define TARGET ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->target_is_posix ? "posix" : conf->target_is_win32 ? "win32" : "unknown"));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define SRCDIR ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->source_dir));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define INCLUDEDIR ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->include_dir));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define BUILDDIR ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->build_dir));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "#define TESTDIR ");
    sb_append_cstr(&sb, temp_sprintf("\"%s\"", conf->test_dir));
    sb_append_cstr(&sb, "\n");

    sb_append_cstr(&sb, "\n");
    sb_append_cstr(&sb, "#endif\n");

    if (!nob_write_entire_file(temp_sprintf("%s/config.h", conf->include_dir), sb.items, sb.count)) return false;
    print("Wrote configuration to %s/config.h", conf->include_dir);
    print("======================================================================");
    print("Edit %s/config.h to configure the build, then compile and run nob to build the project", conf->include_dir);
    print("'cc nob.c -o nob && ./nob'");
    print("======================================================================");
    return true;
}

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    const char *initial_working_directory = nob_get_current_dir_temp();

    struct build_config conf = {0};
    conf.source_dir = "src/";
    conf.build_dir = "build/";
    conf.include_dir = "include";
    conf.test_dir = "test/";

    bool *help = flag_bool("-help", false, "Print this message and exit.");
    bool *force = flag_bool("-force", false, "Forcefully overwrite configuration.");
    bool *enable_compression = flag_bool("-enable-compression", false, "Build the library with all compression libraries. Overwrites all other compression flags.");
    bool *disable_compression = flag_bool("-disable-compression", false, "Build the library without any compression libraries. Overwrites all other compression flags.");
    bool *enable_shared = flag_bool("-enable-shared", true, "Build a shared library.");
    bool *disable_shared = flag_bool("-disable-shared", false, "Dont build a shared library.");
    bool *enable_static = flag_bool("-enable-static", true, "Build a static library.");
    bool *disable_static = flag_bool("-disable-static", false, "Dont build a static library.");

    flag_str_var(&conf.version, "-version", "git", "Set the library version.");
    char **compiler = flag_str("-compiler-family", "cc", "Set the compiler family (available values: cc, gcc, clang, mingw-gcc, msvc, cl).");
    flag_str_var(&conf.binary_path, "-path", "", "Path to the tool binaries. Leave empty to use $PATH.");
    flag_str_var(&conf.tool_prefix, "-prefix", "", "Prefix for the tools (e.g. x86_64-w64-mingw32-).");

    bool *enable_gzip = flag_bool("-enable-gzip", true, "Build the library with gzip compression.");
    bool *disable_gzip = flag_bool("-disable-gzip", false, "Build the library without gzip compression.");
    bool *enable_bzip2 = flag_bool("-enable-bzip2", true, "Build the library with bzip2 compression.");
    bool *disable_bzip2 = flag_bool("-disable-bzip2", false, "Build the library without bzip2 compression.");;
    bool *enable_xz = flag_bool("-enable-xz", true, "Build the library with xz/lzma compression.");
    bool *disable_xz = flag_bool("-disable-xz", false, "Build the library without xz/lzma compression.");;
    bool *enable_zstd = flag_bool("-enable-zstd", true, "Build the library with zstd compression.");
    bool *disable_zstd = flag_bool("-disable-zstd", false, "Build the library without zstd compression.");;

    flag_bool_var(&conf.dont_use_system_zlib, "-dont-use-system-zlib", false, "Do not use the system zlib header / shared library.");
    flag_bool_var(&conf.dont_use_system_liblzma, "-dont-use-system-lzma", false, "Do not use the system lzma header / shared library.");
    flag_bool_var(&conf.dont_use_system_libbz2, "-dont-use-system-bz2", false, "Do not use the system bz2 header / shared library.");
    flag_bool_var(&conf.dont_use_system_libzstd, "-dont-use-system-zstd", false, "Do not use the system zstd header / shared library.");

    flag_str_var(&conf.libz_shared_lib_path, "-libz-shared-library-path", "", "Path to search for the libz shared library object.");
    flag_str_var(&conf.libbz2_shared_lib_path, "-libbz2-shared-library-path", "", "Path to search for the libbz shared library object.");
    flag_str_var(&conf.liblzma_shared_lib_path, "-liblzma-shared-library-path", "", "Path to search for the liblzma shared library object.");
    flag_str_var(&conf.libzstd_shared_lib_path, "-libzstd-shared-library-path", "", "Path to search for the libzstd shared library object.");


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

    if (*disable_gzip) {
        conf.enable_gzip = false;
    } else if (*enable_gzip) {
        conf.enable_gzip = true;
    }
    if (*disable_bzip2) {
        conf.enable_bzip2 = false;
    } else if (*enable_bzip2) {
        conf.enable_bzip2 = true;
    }
    if (*disable_xz) {
        conf.enable_lzma = false;
    } else if (*enable_xz) {
        conf.enable_lzma = true;
    }
    if (*disable_zstd) {
        conf.enable_zstd = false;
    } else if (*enable_zstd) {
        conf.enable_zstd = true;
    }

    if (*disable_compression)
    {
        conf.do_compression = false;
        conf.enable_gzip = false;
        conf.enable_bzip2 = false;
        conf.enable_lzma = false;
        conf.enable_zstd = false;
    }
    else if (*enable_compression)
    {
        conf.do_compression = true;
        conf.enable_gzip = true;
        conf.enable_bzip2 = true;
        conf.enable_lzma = true;
        conf.enable_zstd = true;
    }
    
    if (*disable_shared)
    {
        conf.do_shared = false;
    }
    else if (*enable_shared)
    {
        conf.do_shared = true;
    }
    if (*disable_static)
    {
        conf.do_static = false;
    }
    else if (*enable_static)
    {
        conf.do_static = true;
    }

    conf.compiler = strtocompiler(*compiler);

    #ifdef _WIN32
        conf.host_is_win32 = true;
        conf.host_is_posix = false;
    #else
        conf.host_is_win32 = false;
        conf.host_is_posix = true;
    #endif

    switch (conf.compiler) {
        case CC:
        case GCC:
        case CLANG:
            conf.dynamic_library_output_extension = ".so";
            conf.target_is_win32 = false;
            conf.target_is_posix = true;
            break;
        case MSVC:
            conf.dynamic_library_output_extension = ".dll";
            conf.target_is_win32 = true;
            conf.target_is_posix = false;
            break;
        case MINGW_GCC:
            conf.dynamic_library_output_extension = ".dll";
            conf.target_is_win32 = true;
            conf.target_is_posix = false;
            conf.tool_prefix = "x86_64-w64-mingw32-";
            break;
        default:
            conf.dynamic_library_output_extension = ".a";
            conf.target_is_win32 = false;
            conf.target_is_posix = true;
            break;
    }

    if (conf.host_is_posix) {
        if (!conf.dont_use_system_zlib) conf.libz_shared_lib_path = "/usr/lib";
        if (!conf.dont_use_system_liblzma) conf.liblzma_shared_lib_path = "/usr/lib";
        if (!conf.dont_use_system_libbz2) conf.libbz2_shared_lib_path = "/usr/lib";
        if (!conf.dont_use_system_libzstd) conf.libzstd_shared_lib_path = "/usr/lib";
    } else if (conf.host_is_win32) {
        if (!conf.dont_use_system_zlib) conf.libz_shared_lib_path = ".";
        if (!conf.dont_use_system_liblzma) conf.liblzma_shared_lib_path = ".";
        if (!conf.dont_use_system_libbz2) conf.libbz2_shared_lib_path = ".";
        if (!conf.dont_use_system_libzstd) conf.libzstd_shared_lib_path = ".";
    }

    print_config(&conf);
    if (!write_config(&conf, initial_working_directory, *force)) return 1;
    return 0;
}