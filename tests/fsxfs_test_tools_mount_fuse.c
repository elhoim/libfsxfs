/*
 * Tools mount_fuse functions test program
 *
 * Copyright (C) 2020-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsxfs_test_data.h"
#include "fsxfs_test_functions.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_rwlock.h"
#include "fsxfs_test_unused.h"

#include "../fsxfstools/mount_file_entry.h"
#include "../fsxfstools/mount_file_system.h"
#include "../fsxfstools/mount_fuse.h"
#include "../fsxfstools/mount_handle.h"

#if !defined( LIBFSXFS_HAVE_BFIO )

LIBFSXFS_EXTERN \
int libfsxfs_volume_open_file_io_handle(
     libfsxfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsxfs_error_t **error );

#endif /* !defined( LIBFSXFS_HAVE_BFIO ) */

mount_handle_t *fsxfsmount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

#if !defined( ENODATA )
#define ENODATA ENOATTR
#endif

/* The separator of the paths passed to the mount functions, which is the same as LIBCPATH_SEPARATOR
 */
#if defined( WINAPI ) || defined( __MINGW32__ )
#define FSXFS_TEST_PATH_SEPARATOR "\\"
#else
#define FSXFS_TEST_PATH_SEPARATOR "/"
#endif

/* The names that were passed to the directory filler function
 */
char fsxfs_test_tools_mount_fuse_names[ 16 ][ 32 ];

/* The number of times the directory filler function was called
 */
int fsxfs_test_tools_mount_fuse_number_of_names = 0;

/* The index of the call for which the directory filler function should fail
 */
int fsxfs_test_tools_mount_fuse_filler_fail_index = -1;

/* Directory filler function
 * Returns 0 if successful or 1 on error
 */
#if defined( HAVE_LIBFUSE3 )
int fsxfs_test_tools_mount_fuse_filler(
     void *buffer FSXFS_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info FSXFS_TEST_ATTRIBUTE_UNUSED,
     off_t offset FSXFS_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags FSXFS_TEST_ATTRIBUTE_UNUSED )
#else
int fsxfs_test_tools_mount_fuse_filler(
     void *buffer FSXFS_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info FSXFS_TEST_ATTRIBUTE_UNUSED,
     off_t offset FSXFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	size_t name_length = 0;
	int name_index     = 0;

	FSXFS_TEST_UNREFERENCED_PARAMETER( buffer )
	FSXFS_TEST_UNREFERENCED_PARAMETER( stat_info )
	FSXFS_TEST_UNREFERENCED_PARAMETER( offset )

#if defined( HAVE_LIBFUSE3 )
	FSXFS_TEST_UNREFERENCED_PARAMETER( flags )
#endif
	name_index  = fsxfs_test_tools_mount_fuse_number_of_names++;
	name_length = narrow_string_length(
	               name );

	if( ( name_index < 16 )
	 && ( name_length < 32 ) )
	{
		narrow_string_copy(
		 fsxfs_test_tools_mount_fuse_names[ name_index ],
		 name,
		 name_length + 1 );
	}
	if( name_index == fsxfs_test_tools_mount_fuse_filler_fail_index )
	{
		return( 1 );
	}
	return( 0 );
}

/* The functions of which the arguments depend on the version of libfuse
 */
#if defined( HAVE_LIBFUSE3 )
#define FSXFS_TEST_GETATTR( path, stat_info ) mount_fuse_getattr( path, stat_info, NULL )
#else
#define FSXFS_TEST_GETATTR( path, stat_info ) mount_fuse_getattr( path, stat_info )
#endif

#if defined( __APPLE__ )
#define FSXFS_TEST_GETXATTR( path, name, value, size ) mount_fuse_getxattr( path, name, value, size, 0 )
#else
#define FSXFS_TEST_GETXATTR( path, name, value, size ) mount_fuse_getxattr( path, name, value, size )
#endif

#if defined( HAVE_LIBFUSE3 )
#define FSXFS_TEST_READDIR( path, file_info ) mount_fuse_readdir( path, NULL, &fsxfs_test_tools_mount_fuse_filler, 0, file_info, 0 )
#else
#define FSXFS_TEST_READDIR( path, file_info ) mount_fuse_readdir( path, NULL, &fsxfs_test_tools_mount_fuse_filler, 0, file_info )
#endif

/* Creates the global mount handle for the volume image in memory
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_open_mount_handle(
     uint8_t **image_data,
     libcerror_error_t **error )
{
	libfsxfs_volume_t *volume = NULL;
	size_t image_size         = 0;
	int result                = 0;

	*image_data = fsxfs_test_data_generate_volume_image(
	               &image_size,
	               error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 *image_data );

	result = mount_handle_initialize(
	          &fsxfsmount_mount_handle,
	          error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_open_file_io_handle(
	          &( fsxfsmount_mount_handle->file_io_handle ),
	          *image_data,
	          image_size,
	          error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_initialize(
	          &volume,
	          error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          fsxfsmount_mount_handle->file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_volume(
	          fsxfsmount_mount_handle->file_system,
	          volume,
	          error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Closes and frees the global mount handle
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_close_mount_handle(
     uint8_t **image_data,
     libcerror_error_t **error )
{
	int result = 0;

	result = mount_handle_close(
	          fsxfsmount_mount_handle,
	          error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &fsxfsmount_mount_handle,
	          error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 *image_data );

	*image_data = NULL;

	return( 1 );

on_error:
	return( 0 );
}

/* Frees the global mount handle and the volume image after a failure
 */
void fsxfs_test_tools_mount_fuse_clean_up(
      uint8_t *image_data )
{
	if( fsxfsmount_mount_handle != NULL )
	{
		mount_handle_close(
		 fsxfsmount_mount_handle,
		 NULL );

		mount_handle_free(
		 &fsxfsmount_mount_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	memory_set(
	 &stat_info,
	 0,
	 sizeof( mount_fuse_stat_t ) );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x81a4,
	          1700000000000000100LL,
	          1700000200000000300LL,
	          1700000100000000200LL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( __APPLE__ )
	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1234 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x81a4 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1700000000 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 1700000200 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 1700000100 );

#if defined( HAVE_GETEUID )
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_uid",
	 (int) stat_info.st_uid,
	 (int) geteuid() );
#endif
#if defined( HAVE_GETEGID )
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_gid",
	 (int) stat_info.st_gid,
	 (int) getegid() );
#endif
#endif /* !defined( __APPLE__ ) */

	/* A directory has 2 links
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x41ed,
	          0,
	          0,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );
#endif

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0x81a4,
	          0,
	          0,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x81a4,
	          0,
	          0,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_filldir(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	uint8_t *image_data            = NULL;
	int result                     = 0;

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          fsxfsmount_mount_handle,
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsxfs_test_tools_mount_fuse_number_of_names   = 0;
	fsxfs_test_tools_mount_fuse_filler_fail_index = -1;

	/* Test regular cases
	 */
	result = mount_fuse_filldir(
	          NULL,
	          &fsxfs_test_tools_mount_fuse_filler,
	          "file.txt",
	          &stat_info,
	          file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 14 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x81a4 );

#if !defined( WINAPI )

	/* With WINAPI the mount file entry provides FILETIME timestamps
	 */
	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 1700000100 );
#endif
#endif

	/* Without a file entry the stat info is cleared
	 */
	result = mount_fuse_filldir(
	          NULL,
	          &fsxfs_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 0 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0 );
#endif

	/* Test error cases
	 */
	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The filler function fails
	 */
	fsxfs_test_tools_mount_fuse_number_of_names   = 0;
	fsxfs_test_tools_mount_fuse_filler_fail_index = 0;

	result = mount_fuse_filldir(
	          NULL,
	          &fsxfs_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	fsxfs_test_tools_mount_fuse_filler_fail_index = -1;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	fsxfs_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          NULL,
	          &fsxfs_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	if( fsxfs_test_memset_attempts_before_fail != -1 )
	{
		fsxfs_test_memset_attempts_before_fail = -1;
	}
	else
	{
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test with a file entry without a libfsxfs file entry
	 */
	result = libfsxfs_file_entry_free(
	          &( file_entry->fsxfs_file_entry ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_filldir(
	          NULL,
	          &fsxfs_test_tools_mount_fuse_filler,
	          "file.txt",
	          &stat_info,
	          file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_tools_mount_fuse_close_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

/* Tests the mount_fuse_open, mount_fuse_read and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_open_read_release(
     void )
{
	char buffer[ 32 ];

	struct fuse_file_info file_info;

	libcerror_error_t *error = NULL;
	uint8_t *image_data      = NULL;
	int result               = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                 = 0;
#endif

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_info.flags = O_RDONLY;

	/* Test open error cases
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          NULL );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          FSXFS_TEST_PATH_SEPARATOR "bogus",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = mount_fuse_open(
		          FSXFS_TEST_PATH_SEPARATOR "subdir",
		          &file_info );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( file_info.fh != 0 )
			{
				mount_fuse_release(
				 FSXFS_TEST_PATH_SEPARATOR "subdir",
				 &file_info );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -ENOENT );

			FSXFS_TEST_ASSERT_EQUAL_UINT64(
			 "file_info.fh",
			 (uint64_t) file_info.fh,
			 (uint64_t) 0 );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	/* Test open
	 */
	result = mount_fuse_open(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* The file handle is already set
	 */
	result = mount_fuse_open(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test read
	 */
	result = mount_fuse_read(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          buffer,
	          32,
	          0,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 14 );

	result = memory_compare(
	          buffer,
	          "Hello, world!\n",
	          14 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          buffer,
	          5,
	          7,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 5 );

	result = memory_compare(
	          buffer,
	          "world",
	          5 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test read error cases
	 */
	result = mount_fuse_read(
	          NULL,
	          buffer,
	          32,
	          0,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          buffer,
	          32,
	          0,
	          NULL );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          buffer,
	          32,
	          -1,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test release
	 */
	result = mount_fuse_release(
	          NULL,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          NULL );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Release and read without a file handle
	 */
	result = mount_fuse_release(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          buffer,
	          32,
	          0,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsxfs_test_tools_mount_fuse_close_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 FSXFS_TEST_PATH_SEPARATOR "file.txt",
		 &file_info );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	uint8_t *image_data          = NULL;
	int result                   = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                 = 0;
#endif

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = FSXFS_TEST_GETATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &stat_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 14 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x81a4 );

#if !defined( WINAPI )

	/* With WINAPI the mount file entry provides FILETIME timestamps
	 */
	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1700000000 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 1700000200 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 1700000100 );
#endif
#endif

	/* Test error cases
	 */
	result = FSXFS_TEST_GETATTR(
	          NULL,
	          &stat_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSXFS_TEST_GETATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          NULL );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSXFS_TEST_GETATTR(
	          FSXFS_TEST_PATH_SEPARATOR "bogus",
	          &stat_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	mount_handle            = fsxfsmount_mount_handle;
	fsxfsmount_mount_handle = NULL;

	result = FSXFS_TEST_GETATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &stat_info );

	fsxfsmount_mount_handle = mount_handle;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = FSXFS_TEST_GETATTR(
		          FSXFS_TEST_PATH_SEPARATOR "subdir",
		          &stat_info );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FSXFS_TEST_ASSERT_LESS_THAN_INT(
			 "result",
			 result,
			 0 );
		}
	}
#if defined( OPTIMIZATION_DISABLED )

	/* The result value of a failing memory set depends on errno therefore
	 * only check that the stat info was not filled
	 */
	memory_set(
	 &stat_info,
	 0,
	 sizeof( mount_fuse_stat_t ) );

	fsxfs_test_memset_attempts_before_fail = 0;

	result = FSXFS_TEST_GETATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          &stat_info );

	if( fsxfs_test_memset_attempts_before_fail != -1 )
	{
		fsxfs_test_memset_attempts_before_fail = -1;
	}
	else
	{
#if !defined( __APPLE__ )
		FSXFS_TEST_ASSERT_EQUAL_INT64(
		 "stat_info.st_size",
		 (int64_t) stat_info.st_size,
		 (int64_t) 0 );
#endif
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	result = fsxfs_test_tools_mount_fuse_close_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

/* Tests the mount_fuse_getxattr and mount_fuse_listxattr functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_extended_attributes(
     void )
{
	char value[ 32 ];
	char list[ 64 ];

	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	uint8_t *image_data          = NULL;
	int result                   = 0;

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A size of 0 retrieves the required size
	 */
	result = FSXFS_TEST_GETXATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          "user.test",
	          NULL,
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 5 );

	result = FSXFS_TEST_GETXATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          "user.test",
	          value,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 5 );

	result = memory_compare(
	          value,
	          "hello",
	          5 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = FSXFS_TEST_GETXATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          "user.bogus",
	          value,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENODATA );

	/* Test getxattr error cases
	 */
	result = FSXFS_TEST_GETXATTR(
	          NULL,
	          "user.test",
	          value,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSXFS_TEST_GETXATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          NULL,
	          value,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSXFS_TEST_GETXATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          "user.test",
	          value,
	          (size_t) INT_MAX + 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSXFS_TEST_GETXATTR(
	          FSXFS_TEST_PATH_SEPARATOR "bogus",
	          "user.test",
	          value,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* A size of 0 retrieves the required size of the list
	 */
	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          NULL,
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 25 );

	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          list,
	          64 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 25 );

	result = memory_compare(
	          list,
	          "user.test\0secure.selinux",
	          25 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "subdir",
	          list,
	          64 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test listxattr error cases
	 */
	result = mount_fuse_listxattr(
	          NULL,
	          list,
	          64 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          NULL,
	          64 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          list,
	          (size_t) INT_MAX + 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* The list is too small for the second name
	 */
	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          list,
	          20 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "bogus",
	          list,
	          64 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	mount_handle            = fsxfsmount_mount_handle;
	fsxfsmount_mount_handle = NULL;

	result = mount_fuse_listxattr(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          list,
	          64 );

	fsxfsmount_mount_handle = mount_handle;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	fsxfsmount_mount_handle = NULL;

	result = FSXFS_TEST_GETXATTR(
	          FSXFS_TEST_PATH_SEPARATOR "file.txt",
	          "user.test",
	          value,
	          32 );

	fsxfsmount_mount_handle = mount_handle;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fsxfs_test_tools_mount_fuse_close_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

/* Tests the mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_directory(
     void )
{
	const char *expected_names[ 10 ] = {
		".", "..", "file.txt", "subdir", "symlink", "chardev", "blkdev", "empty.txt", "extlink", "sparse.bin" };

	struct fuse_file_info file_info;

	libcerror_error_t *error = NULL;
	uint8_t *image_data      = NULL;
	size_t name_length       = 0;
	int name_index           = 0;
	int result               = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test opendir error cases
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          NULL );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          FSXFS_TEST_PATH_SEPARATOR "bogus",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test opendir
	 */
	result = mount_fuse_opendir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_opendir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test readdir
	 */
	fsxfs_test_tools_mount_fuse_number_of_names   = 0;
	fsxfs_test_tools_mount_fuse_filler_fail_index = -1;

	result = FSXFS_TEST_READDIR(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_names",
	 fsxfs_test_tools_mount_fuse_number_of_names,
	 10 );

	for( name_index = 0;
	     name_index < 10;
	     name_index++ )
	{
		name_length = narrow_string_length(
		               expected_names[ name_index ] );

		result = narrow_string_compare(
		          fsxfs_test_tools_mount_fuse_names[ name_index ],
		          expected_names[ name_index ],
		          name_length + 1 );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	/* The filler function fails for the self, parent and first sub entry
	 */
	for( name_index = 0;
	     name_index < 3;
	     name_index++ )
	{
		fsxfs_test_tools_mount_fuse_number_of_names   = 0;
		fsxfs_test_tools_mount_fuse_filler_fail_index = name_index;

		result = FSXFS_TEST_READDIR(
		          FSXFS_TEST_PATH_SEPARATOR,
		          &file_info );

		fsxfs_test_tools_mount_fuse_filler_fail_index = -1;

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "number_of_names",
		 fsxfs_test_tools_mount_fuse_number_of_names,
		 name_index + 1 );
	}
	/* Test readdir error cases
	 */
	result = FSXFS_TEST_READDIR(
	          NULL,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = FSXFS_TEST_READDIR(
	          FSXFS_TEST_PATH_SEPARATOR,
	          NULL );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	/* The first allocation is that of the stat info, its result value
	 * depends on errno therefore only check that no entry was filled
	 */
	fsxfs_test_tools_mount_fuse_number_of_names = 0;
	fsxfs_test_malloc_attempts_before_fail      = 0;

	result = FSXFS_TEST_READDIR(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &file_info );

	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "number_of_names",
		 fsxfs_test_tools_mount_fuse_number_of_names,
		 0 );
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	/* Test releasedir
	 */
	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          NULL );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_releasedir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = FSXFS_TEST_READDIR(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsxfs_test_tools_mount_fuse_close_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 FSXFS_TEST_PATH_SEPARATOR,
		 &file_info );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

/* Tests the mount_fuse_readlink and mount_fuse_destroy functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_readlink_destroy(
     void )
{
	char buffer[ 32 ];

	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	uint8_t *image_data          = NULL;
	int result                   = 0;

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test readlink
	 */
	result = mount_fuse_readlink(
	          FSXFS_TEST_PATH_SEPARATOR "symlink",
	          buffer,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "/file.txt",
	          10 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test readlink error cases
	 */
	result = mount_fuse_readlink(
	          NULL,
	          buffer,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_readlink(
	          FSXFS_TEST_PATH_SEPARATOR "bogus",
	          buffer,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_readlink(
	          FSXFS_TEST_PATH_SEPARATOR "symlink",
	          buffer,
	          4 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	mount_handle            = fsxfsmount_mount_handle;
	fsxfsmount_mount_handle = NULL;

	result = mount_fuse_readlink(
	          FSXFS_TEST_PATH_SEPARATOR "symlink",
	          buffer,
	          32 );

	/* Without a mount handle destroy does nothing
	 */
	mount_fuse_destroy(
	 NULL );

	fsxfsmount_mount_handle = mount_handle;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test destroy, which closes and frees the mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "fsxfsmount_mount_handle",
	 fsxfsmount_mount_handle );

	memory_free(
	 image_data );

	image_data = NULL;

	/* A mount handle that was not opened cannot be closed
	 */
	result = mount_handle_initialize(
	          &fsxfsmount_mount_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "fsxfsmount_mount_handle",
	 fsxfsmount_mount_handle );

	result = mount_handle_free(
	          &fsxfsmount_mount_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

#if defined( HAVE_FSXFS_TEST_RWLOCK )

/* Calls a mount_fuse function
 * Returns the result of the function
 */
int fsxfs_test_tools_mount_fuse_call_function(
     int function_index,
     struct fuse_file_info *directory_file_info )
{
	mount_fuse_stat_t stat_info;

	char buffer[ 64 ];

	struct fuse_file_info file_info;

	int result = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	switch( function_index )
	{
		case 0:
			result = FSXFS_TEST_GETATTR(
			          FSXFS_TEST_PATH_SEPARATOR "file.txt",
			          &stat_info );
			break;

		case 1:
			result = mount_fuse_open(
			          FSXFS_TEST_PATH_SEPARATOR "file.txt",
			          &file_info );
			break;

		case 2:
			result = mount_fuse_listxattr(
			          FSXFS_TEST_PATH_SEPARATOR "file.txt",
			          buffer,
			          64 );
			break;

		case 3:
			result = mount_fuse_readlink(
			          FSXFS_TEST_PATH_SEPARATOR "symlink",
			          buffer,
			          64 );
			break;

		default:
			result = FSXFS_TEST_READDIR(
			          FSXFS_TEST_PATH_SEPARATOR,
			          directory_file_info );
			break;
	}
	if( file_info.fh != 0 )
	{
		result = mount_fuse_release(
		          FSXFS_TEST_PATH_SEPARATOR "file.txt",
		          &file_info );
	}
	return( result );
}

/* Tests the mount_fuse functions with failing read/write locks
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_lock_failures(
     void )
{
	struct fuse_file_info directory_file_info;

	libcerror_error_t *error  = NULL;
	uint8_t *image_data       = NULL;
	int *attempts_before_fail = NULL;
	int failure_type          = 0;
	int function_index        = 0;
	int result                = 0;
	int test_number           = 0;

	memory_set(
	 &directory_file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_opendir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &directory_file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( failure_type = 0;
	     failure_type < 3;
	     failure_type++ )
	{
		if( failure_type == 0 )
		{
			attempts_before_fail = &fsxfs_test_pthread_rwlock_lock_attempts_before_fail;
		}
		else if( failure_type == 1 )
		{
			attempts_before_fail = &fsxfs_test_pthread_rwlock_unlock_attempts_before_fail;
		}
		else
		{
			attempts_before_fail = &fsxfs_test_pthread_rwlock_destroy_attempts_before_fail;
		}
		for( function_index = 0;
		     function_index < 5;
		     function_index++ )
		{
			/* Let every lock of the function fail once
			 */
			for( test_number = 0;
			     test_number < 256;
			     test_number++ )
			{
				*attempts_before_fail = test_number;

				result = fsxfs_test_tools_mount_fuse_call_function(
				          function_index,
				          &directory_file_info );

				if( *attempts_before_fail != -1 )
				{
					*attempts_before_fail = -1;

					FSXFS_TEST_ASSERT_GREATER_THAN_INT(
					 "result",
					 result,
					 -1 );

					test_number = 256;
				}
				else
				{
					FSXFS_TEST_ASSERT_LESS_THAN_INT(
					 "result",
					 result,
					 0 );
				}
			}
		}
	}
	fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = mount_fuse_releasedir(
	          FSXFS_TEST_PATH_SEPARATOR,
	          &directory_file_info );

	fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fsxfs_test_tools_mount_fuse_close_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 FSXFS_TEST_PATH_SEPARATOR,
		 &directory_file_info );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#if defined( HAVE_FSXFS_TEST_MEMORY )

/* Tests the mount_fuse_readdir function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_fuse_readdir_failures(
     void )
{
	struct fuse_file_info file_info;

	libcerror_error_t *error = NULL;
	uint8_t *image_data      = NULL;
	int result               = 0;
	int test_number          = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	result = fsxfs_test_tools_mount_fuse_open_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The file mode of nested.txt = named pipe (0x11a4)
	 */
	image_data[ 34304 + 2 ] = 0x11;

	result = mount_fuse_opendir(
	          FSXFS_TEST_PATH_SEPARATOR "subdir",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The first allocation is that of the stat info, of which the result
	 * depends on errno
	 */
	for( test_number = 1;
	     test_number < 64;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = FSXFS_TEST_READDIR(
		          FSXFS_TEST_PATH_SEPARATOR "subdir",
		          &file_info );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			break;
		}
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	result = mount_fuse_releasedir(
	          FSXFS_TEST_PATH_SEPARATOR "subdir",
	          &file_info );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fsxfs_test_tools_mount_fuse_close_mount_handle(
	          &image_data,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 FSXFS_TEST_PATH_SEPARATOR "subdir",
		 &file_info );
	}
	fsxfs_test_tools_mount_fuse_clean_up(
	 image_data );

	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSXFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSXFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSXFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSXFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSXFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	FSXFS_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 fsxfs_test_tools_mount_fuse_set_stat_info );

	FSXFS_TEST_RUN(
	 "mount_fuse_filldir",
	 fsxfs_test_tools_mount_fuse_filldir );

	FSXFS_TEST_RUN(
	 "mount_fuse_open_read_release",
	 fsxfs_test_tools_mount_fuse_open_read_release );

	FSXFS_TEST_RUN(
	 "mount_fuse_getattr",
	 fsxfs_test_tools_mount_fuse_getattr );

	FSXFS_TEST_RUN(
	 "mount_fuse_extended_attributes",
	 fsxfs_test_tools_mount_fuse_extended_attributes );

	FSXFS_TEST_RUN(
	 "mount_fuse_directory",
	 fsxfs_test_tools_mount_fuse_directory );

	FSXFS_TEST_RUN(
	 "mount_fuse_readlink_destroy",
	 fsxfs_test_tools_mount_fuse_readlink_destroy );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN(
	 "mount_fuse_readdir_failures",
	 fsxfs_test_tools_mount_fuse_readdir_failures );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#if defined( HAVE_FSXFS_TEST_RWLOCK )

	FSXFS_TEST_RUN(
	 "mount_fuse_lock_failures",
	 fsxfs_test_tools_mount_fuse_lock_failures );

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
on_error:
	return( EXIT_FAILURE );
#endif
}

