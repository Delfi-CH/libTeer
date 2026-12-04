// API-Design for version 1.0.0

#include "config.h"

#define LIBTEER_RECORD_LENGTH 512
#define LIBTEER_DEFAULT_UID 1000
#define LIBTEER_DEFAULT_GID 1000

#ifndef LIBTEER_VERSION_STRING
#define LIBTEER_VERSION_STRING "unknown"
#endif

#ifndef LIBTEER_H
#define LIBTEER_H

/*
    --------------------------------------------------------------------------------
    Includes
    --------------------------------------------------------------------------------
*/

#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>

/*
    --------------------------------------------------------------------------------
    Enums
    --------------------------------------------------------------------------------
*/

typedef enum mode
{
    AUTO_COMPRESSION = 0,
    NOCOMPRESS = 1,
    GZIP = 2,
    ZLIB = 2,
    XZ = 3,
    LZMA = 3,
    BZIP2 = 4,
    ZSTD = 5,
    COMPRESSION_MODE_SIZE
} LibTeer_CompressionMode;

typedef enum format
{
    AUTO_FORMAT = 0,
    POSIX = 1, // Not yet implemented
    USTAR = 2,
    PAX = 3, // Not yet implemented
    GNU = 4, // Not yet implemented
    OLDGNU = 5, // Not yet implemented
    FORMAT_SIZE
} LibTeer_FileFormat;

/*
    --------------------------------------------------------------------------------
    Structures
    --------------------------------------------------------------------------------
*/

typedef struct
{
    char data[LIBTEER_RECORD_LENGTH];
} LibTeer_Record;

/*
    Data structures taken from
    https://github.com/tsoding/tarballs/
    which is MIT-licensed
*/
typedef struct __attribute__((packed))
{
    char file_path[100];
    char file_mode[8];
    char owner_id[8];
    char group_id[8];
    char file_size[12];
    char modif_time[12];
    char checksum[8];
    char link;
    char name_linked_file[100];
    char padding[255];
} LibTeer_StandardHeader;

typedef struct __attribute__((packed))
{
    char file_path[100];
    char file_mode[8];
    char owner_id[8];
    char group_id[8];
    char file_size[12];
    char modif_time[12];
    char checksum[8];
    char link;
    char name_linked_file[100];
    char indicator[6];
    char version[2];
    char username[32];
    char groupname[32];
    char device_major_number[8];
    char device_minor_number[8];
    char filename_prefix[155];
    char padding[12];
} LibTeer_UStarHeader;

typedef union header
{
    LibTeer_StandardHeader *posix;
    LibTeer_UStarHeader *ustar;
} LibTeer_HeaderUnion;


typedef struct generic_header {
    LibTeer_FileFormat format;
    LibTeer_HeaderUnion as;
} LibTeer_Header;

typedef struct filellist
{
    char **data;
    size_t length;
} LibTeer_Filelist;

typedef struct file {
    LibTeer_Header header;
    LibTeer_Record *data_records;
    size_t data_record_count;
} LibTeer_FileData;

typedef struct archive {
    LibTeer_FileFormat format;
    LibTeer_CompressionMode compression_mode;
    LibTeer_FileData *files;
    size_t file_count;
} LibTeer_Archive;

/*
    Wrapper around char* with additional size argument.
*/
typedef struct data_buffer {
    char *data;
    size_t length;
} LibTeer_GenericDataBuffer;

/*
    --------------------------------------------------------------------------------
    Functions
    --------------------------------------------------------------------------------
*/

/*
    --------------------------------------------------------------------------------
    Miscelanious.
    --------------------------------------------------------------------------------
*/

//

/*
    Get the current version string, returns a semver-like format for releases eg. (0.1.1) or the string "git" for git builds.
*/
char *libTeer_get_version();

/*
    Converts a format enum to a string.
*/
char *libTeer_file_format_enum_to_string(LibTeer_FileFormat format);

/*
    Converts a compression mode enum to a string.
*/
char *libTeer_compression_mode_enum_to_string(LibTeer_CompressionMode compression_mode);

/*
    Print the contens of an archive data structure.
*/
void libTeer_print_archive_structure(LibTeer_Archive *archive);

/*
    Check if the library was compiled with support for this compression algorithm.
    Returns true if the compression algorithm is supported, false if not. AUTO_COMRPRESSION always returns false.
*/
bool libTeer_has_compression_mode(LibTeer_CompressionMode compression_mode);

/*
    Check if the library was compiled with support for this format.
    Returns true if the format is supported, false if not. AUTO_FORMAT always returns false.
*/
bool libTeer_has_format(LibTeer_FileFormat format);

/*
    --------------------------------------------------------------------------------
    Memory freeing
    --------------------------------------------------------------------------------
*/

//

/*
    Free a filelist datastructure.
*/
void libTeer_free_filelist(LibTeer_Filelist *list);

/*
    Free a archive datastructure.
*/
void libTeer_free_archive_structure(LibTeer_Archive *archive);

/*
    --------------------------------------------------------------------------------
    File I/O
    --------------------------------------------------------------------------------
*/

//

/*
    Read existing file contents into an archive structure.
    The resulting archive has to be freed with libTeer_free_archive_structure().
    If compression_mode is AUTO_COMPRESSION (0), the compression mode will be determined by the file extension.
    Returns pointer to the structure or NULL on error.
*/
LibTeer_Archive *libTeer_file_to_archive(const char *filename, LibTeer_CompressionMode compression_mode);

/*
    Read file contents from a file pointer into an archive structure.
    The file had to be opened with the "rb" or "rb+" mode.
    The resulting archive has to be freed with libTeer_free_archive_structure().
    Note, this function doesnt decompress the data from the file.
    Returns pointer to the structure or NULL on error.
*/
LibTeer_Archive *libTeer_fileptr_to_archive(FILE *file);

/*
    Write an archive data structure to a file.
    If compression_mode is AUTO_COMPRESSION (0), it will use the compression_mode in the archive structure.
    Returns true if the file was written, false on errors.
*/
bool libTeer_archive_to_file(LibTeer_Archive *archive, const char *filename, LibTeer_CompressionMode compression_mode);

/*
    Write an archive data structure to a file pointer.
    The file had to be opened with the "wb" or "wb+" mode.
    Note, this function doesnt compress the data written to the file.
    Returns true if the file was written, false on errors.
*/
bool libTeer_archive_to_fileptr(LibTeer_Archive *archive, FILE *file);

/*
    --------------------------------------------------------------------------------
    Archives and buffers.
    --------------------------------------------------------------------------------
*/

//

/*
    Parses a data buffer into an archive structure.
    The resulting archive has to be freed with libTeer_free_archive_structure().
    Returns pointer to the structure or NULL on error.
*/
LibTeer_Archive *libTeer_buffer_to_archive(LibTeer_GenericDataBuffer *data);

/*
    Parses an archive structure into a data buffer.
    Returns pointer to the structure or NULL on error.
*/
LibTeer_GenericDataBuffer *libTeer_archive_to_buffer(LibTeer_Archive *archive);

/*
    --------------------------------------------------------------------------------
    Operations
    --------------------------------------------------------------------------------
*/

//

/*
    Get the names of files in an archive.
    The resulting structure has to be freed with libTeer_free_filelist()
    This does not modify the contents of the archive.
    Returns a pointer to a structure on success and NULL on failiure.
*/
LibTeer_Filelist *libTeer_list_files(LibTeer_Archive *archive);

/*
    Get the contents of a particular file by the filename from an archive.
    This does not modify the contents of the archive.
    Returns a pointer to a structure on success and NULL on failiure.
*/
LibTeer_GenericDataBuffer *libTeer_extract_file(LibTeer_Archive *archive, const char *filename);

/*
    Append a file to an archive.
    Returns true on success and false on failiure. 
*/
bool libTeer_append(LibTeer_Archive *archive, const char *filename);

/*
    Delete a file from an archive.
    Returns true on success and false on failiure. 
*/
bool libTeer_delete(LibTeer_Archive *archive, const char *filename);

/*
    Merge the contents of archive2 into archive 1.
    Returns true on success and false on failiure. 
*/
bool libTeer_merge(LibTeer_Archive *archive1, LibTeer_Archive *archive2);

#endif