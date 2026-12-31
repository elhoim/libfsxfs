/*
 * Tools mount file system test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsxfs_test_data.h"
#include "fsxfs_test_functions.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libcpath.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../fsxfstools/mount_file_system.h"

#if !defined( LIBFSXFS_HAVE_BFIO )

LIBFSXFS_EXTERN \
int libfsxfs_volume_open_file_io_handle(
     libfsxfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsxfs_error_t **error );

#endif /* !defined( LIBFSXFS_HAVE_BFIO ) */

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_file_system_initialize(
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

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
				 NULL );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "file_system",
			 file_system );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
				 NULL );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "file_system",
			 file_system );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_file_system_free(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_free(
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

	/* Test free without an initialized file system
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_file_system_signal_abort, volume and timestamp functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_file_system_getters(
     void )
{
	libcerror_error_t *error         = NULL;
	libfsxfs_volume_t *volume        = NULL;
	libfsxfs_volume_t *got_volume    = NULL;
	mount_file_system_t *file_system = NULL;
	uint64_t mounted_timestamp       = 0;
	int result                       = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_signal_abort(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_volume and get_volume
	 */
	volume = (libfsxfs_volume_t *) 0x12345678UL;

	result = mount_file_system_set_volume(
	          file_system,
	          volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_volume(
	          file_system,
	          &got_volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "got_volume",
	 got_volume );

	result = mount_file_system_set_volume(
	          NULL,
	          volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_volume(
	          NULL,
	          &got_volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_volume(
	          file_system,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_mounted_timestamp
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "mounted_timestamp",
	 mounted_timestamp,
	 (uint64_t) 0 );

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_file_system_get_file_entry_by_path and mount_file_system_get_filename_from_file_entry
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_mount_file_system_file_entry(
     void )
{
	system_character_t file_path[ 10 ]      = { LIBCPATH_SEPARATOR, 'f', 'i', 'l', 'e', '.', 't', 'x', 't', 0 };
	system_character_t missing_path[ 13 ]   = { LIBCPATH_SEPARATOR, 'm', 'i', 's', 's', 'i', 'n', 'g', '.', 't', 'x', 't', 0 };
	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libfsxfs_file_entry_t *fsxfs_file_entry = NULL;
	libfsxfs_volume_t *volume               = NULL;
	mount_file_system_t *file_system        = NULL;
	system_character_t *filename            = NULL;
	uint8_t *image_data                     = NULL;
	size_t filename_size                    = 0;
	size_t image_size                       = 0;
	int result                              = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int test_number                         = 0;
#endif

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          image_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_volume(
	          file_system,
	          volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular path lookup
	 */
	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          file_path,
	          9,
	          &fsxfs_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "fsxfs_file_entry",
	 fsxfs_file_entry );

	/* Test get_filename_from_file_entry
	 */
	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          fsxfs_file_entry,
	          &filename,
	          &filename_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "filename",
	 filename );

	result = system_string_compare(
	          filename,
	          _SYSTEM_STRING( "file.txt" ),
	          8 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 filename );

	filename = NULL;

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_get_filename_from_file_entry(
		          file_system,
		          fsxfs_file_entry,
		          &filename,
		          &filename_size,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( filename != NULL )
			{
				memory_free(
				 filename );

				filename = NULL;
			}
			break;
		}
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	/* Test get_filename_from_file_entry error cases
	 */
	result = mount_file_system_get_filename_from_file_entry(
	          NULL,
	          fsxfs_file_entry,
	          &filename,
	          &filename_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          fsxfs_file_entry,
	          NULL,
	          &filename_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_free(
	          &fsxfs_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test missing path -> returns 0
	 */
	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          missing_path,
	          12,
	          &fsxfs_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "fsxfs_file_entry",
	 fsxfs_file_entry );

	/* Test get_file_entry_by_path error cases
	 */
	result = mount_file_system_get_file_entry_by_path(
	          NULL,
	          file_path,
	          9,
	          &fsxfs_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          NULL,
	          9,
	          &fsxfs_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          file_path,
	          9,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	fsxfs_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          file_path,
	          9,
	          &fsxfs_file_entry,
	          &error );

	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;

		if( fsxfs_file_entry != NULL )
		{
			libfsxfs_file_entry_free(
			 &fsxfs_file_entry,
			 NULL );
		}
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
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_close(
	          volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	if( fsxfs_file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &fsxfs_file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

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

	FSXFS_TEST_RUN(
	 "mount_file_system_initialize",
	 fsxfs_test_tools_mount_file_system_initialize );

	FSXFS_TEST_RUN(
	 "mount_file_system_free",
	 fsxfs_test_tools_mount_file_system_free );

	FSXFS_TEST_RUN(
	 "mount_file_system_getters",
	 fsxfs_test_tools_mount_file_system_getters );

	FSXFS_TEST_RUN(
	 "mount_file_system_file_entry",
	 fsxfs_test_tools_mount_file_system_file_entry );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
