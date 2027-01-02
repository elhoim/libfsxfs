/*
 * Library file_entry type test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "../libfsxfs/libfsxfs_definitions.h"
#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_data.h"
#include "fsxfs_test_functions.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_rwlock.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_file_entry.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_volume.h"

#if !defined( LIBFSXFS_HAVE_BFIO )

LIBFSXFS_EXTERN \
int libfsxfs_volume_open_file_io_handle(
     libfsxfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsxfs_error_t **error );

#endif /* !defined( LIBFSXFS_HAVE_BFIO ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_file_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	libfsxfs_inode_t *inode           = NULL;
	int result                        = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 2;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Initialize test
	 */
	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "inode",
	 inode );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsxfs_file_entry_initialize(
	          &file_entry,
	          NULL,
	          NULL,
	          NULL,
	          FSXFS_TEST_DATA_ROOT_INODE_NUMBER,
	          inode,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	inode = NULL;

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Re-initialize inode for error and memory fault tests
	 */
	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "inode",
	 inode );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_file_entry_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          FSXFS_TEST_DATA_ROOT_INODE_NUMBER,
	          inode,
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

	file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_file_entry_initialize(
	          &file_entry,
	          NULL,
	          NULL,
	          NULL,
	          FSXFS_TEST_DATA_ROOT_INODE_NUMBER,
	          inode,
	          NULL,
	          &error );

	file_entry = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_initialize(
	          &file_entry,
	          NULL,
	          NULL,
	          NULL,
	          FSXFS_TEST_DATA_ROOT_INODE_NUMBER,
	          NULL,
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

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_file_entry_initialize(
		          &file_entry,
		          NULL,
		          NULL,
		          NULL,
		          FSXFS_TEST_DATA_ROOT_INODE_NUMBER,
		          inode,
		          NULL,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				inode = NULL;

				libfsxfs_file_entry_free(
				 &file_entry,
				 NULL );

				result = libfsxfs_inode_initialize(
				          &inode,
				          512,
				          &error );

				FSXFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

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

		result = libfsxfs_file_entry_initialize(
		          &file_entry,
		          NULL,
		          NULL,
		          NULL,
		          FSXFS_TEST_DATA_ROOT_INODE_NUMBER,
		          inode,
		          NULL,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				inode = NULL;

				libfsxfs_file_entry_free(
				 &file_entry,
				 NULL );

				result = libfsxfs_inode_initialize(
				          &inode,
				          512,
				          &error );

				FSXFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "inode",
	 inode );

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
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

/* Tests the libfsxfs_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_file_entry_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests metadata getters on file_entry (times, mode, links, uid/gid, inode, device)
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_metadata_getters(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	uint64_t inode_number             = 0;
	int64_t posix_time                = 0;
	uint32_t device_identifier        = 0;
	uint32_t group_identifier         = 0;
	uint32_t major_device_number      = 0;
	uint32_t minor_device_number      = 0;
	uint32_t number_of_links          = 0;
	uint32_t owner_identifier         = 0;
	uint16_t file_mode                = 0;
	int result                        = 0;

	/* Open regular file /file.txt
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/file.txt",
	          9,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Inode number
	 */
	result = libfsxfs_file_entry_get_inode_number(
	          file_entry,
	          &inode_number,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "inode_number",
	 inode_number,
	 (uint64_t) FSXFS_TEST_DATA_FILE_INODE_NUMBER );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_file_entry_get_inode_number(
	          NULL,
	          &inode_number,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL( "error", error );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_inode_number(
	          file_entry,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL( "error", error );
	libcerror_error_free( &error );

	/* Creation time
	 */
	result = libfsxfs_file_entry_get_creation_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_creation_time( NULL, &posix_time, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_creation_time( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Modification time
	 */
	result = libfsxfs_file_entry_get_modification_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_modification_time( NULL, &posix_time, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_modification_time( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Access time
	 */
	result = libfsxfs_file_entry_get_access_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_access_time( NULL, &posix_time, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_access_time( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Inode change time
	 */
	result = libfsxfs_file_entry_get_inode_change_time(
	          file_entry,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_inode_change_time( NULL, &posix_time, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_inode_change_time( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* File mode
	 */
	result = libfsxfs_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT16( "file_mode", file_mode, (uint16_t) 0x81a4 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_file_mode( NULL, &file_mode, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_file_mode( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Number of links
	 */
	result = libfsxfs_file_entry_get_number_of_links(
	          file_entry,
	          &number_of_links,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "number_of_links", number_of_links, (uint32_t) 1 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_number_of_links( NULL, &number_of_links, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_number_of_links( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Owner identifier
	 */
	result = libfsxfs_file_entry_get_owner_identifier(
	          file_entry,
	          &owner_identifier,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "owner_identifier", owner_identifier, (uint32_t) 1000 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_owner_identifier( NULL, &owner_identifier, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_owner_identifier( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Group identifier
	 */
	result = libfsxfs_file_entry_get_group_identifier(
	          file_entry,
	          &group_identifier,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "group_identifier", group_identifier, (uint32_t) 1000 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_group_identifier( NULL, &group_identifier, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_group_identifier( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Device identifier / number on non-device (returns 0)
	 */
	result = libfsxfs_file_entry_get_device_identifier(
	          file_entry,
	          &device_identifier,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	FSXFS_TEST_ASSERT_IS_NULL( "error", error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Device getters on character device /chardev
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/chardev",
	          8,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL( "file_entry", file_entry );

	result = libfsxfs_file_entry_get_device_identifier(
	          file_entry,
	          &device_identifier,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "device_identifier", device_identifier, (uint32_t) ( ( 1UL << 18 ) | 3UL ) );

	result = libfsxfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "major_device_number", major_device_number, (uint32_t) 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "minor_device_number", minor_device_number, (uint32_t) 3 );

	result = libfsxfs_file_entry_get_device_identifier( NULL, &device_identifier, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_device_identifier( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_device_number( NULL, &major_device_number, &minor_device_number, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_device_number( file_entry, NULL, &minor_device_number, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_device_number( file_entry, &major_device_number, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Device getters on block device /blkdev
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/blkdev",
	          7,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_device_number(
	          file_entry,
	          &major_device_number,
	          &minor_device_number,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "major_device_number", major_device_number, (uint32_t) 8 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "minor_device_number", minor_device_number, (uint32_t) 1 );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests name and symbolic link target getters on file_entry
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_name_and_symlink_getters(
     libfsxfs_volume_t *volume )
{
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	size_t string_size                = 0;
	int result                        = 0;

	/* Root directory has no name (returns 0)
	 */
	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_utf8_name_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf8_name( file_entry, utf8_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf16_name_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf16_name( file_entry, utf16_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target( file_entry, utf8_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target( file_entry, utf16_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_free( &file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Inline symlink /symlink -> /file.txt
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/symlink",
	          8,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_utf8_name_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_SIZE( "string_size", string_size, (size_t) 8 );

	result = libfsxfs_file_entry_get_utf8_name( file_entry, utf8_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_utf16_name_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_SIZE( "string_size", string_size, (size_t) 8 );

	result = libfsxfs_file_entry_get_utf16_name( file_entry, utf16_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_SIZE( "string_size", string_size, (size_t) 10 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target( file_entry, utf8_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = memory_compare(
	          utf8_string,
	          "/file.txt",
	          10 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_SIZE( "string_size", string_size, (size_t) 10 );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target( file_entry, utf16_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Error cases for name and symlink getters
	 */
	result = libfsxfs_file_entry_get_utf8_name_size( NULL, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf8_name( NULL, utf8_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf16_name_size( NULL, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf16_name( NULL, utf16_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target_size( NULL, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target_size( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target( NULL, utf8_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target( file_entry, NULL, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target_size( NULL, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target_size( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target( NULL, utf16_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target( file_entry, NULL, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_free( &file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Extent-based symlink /extlink -> /subdir/nested.txt
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/extlink",
	          8,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target_size( file_entry, &string_size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_SIZE( "string_size", string_size, (size_t) 19 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target( file_entry, utf8_string, 64, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = memory_compare(
	          utf8_string,
	          "/subdir/nested.txt",
	          19 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_free(
	          &file_entry,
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
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests extended attribute functions on file_entry
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_extended_attributes(
     libfsxfs_volume_t *volume )
{
	uint16_t utf16_attr_name[ 10 ]    = { 'u', 's', 'e', 'r', '.', 't', 'e', 's', 't', 0 };
	uint16_t utf16_missing_name[ 10 ] = { 'u', 's', 'e', 'r', '.', 'n', 'o', 'n', 'e', 0 };
	uint8_t value_buffer[ 16 ];

	libcerror_error_t *error                          = NULL;
	libfsxfs_extended_attribute_t *extended_attribute = NULL;
	libfsxfs_file_entry_t *file_entry                 = NULL;
	ssize_t read_count                                = 0;
	int number_of_attributes                          = 0;
	int result                                        = 0;

	/* Open /file.txt which has 2 inline xattrs: user.test and secure.selinux
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/file.txt",
	          9,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &number_of_attributes,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "number_of_attributes", number_of_attributes, 2 );

	result = libfsxfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL( "extended_attribute", extended_attribute );

	read_count = libfsxfs_extended_attribute_read_buffer(
	              extended_attribute,
	              value_buffer,
	              16,
	              &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 5 );

	result = libfsxfs_extended_attribute_free( &extended_attribute, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Lookup by UTF-8 name
	 */
	result = libfsxfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.test",
	          9,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.none",
	          9,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "secure.selinux",
	          14,
	          &extended_attribute,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL( "extended_attribute", extended_attribute );

	result = libfsxfs_extended_attribute_free( &extended_attribute, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.none",
	          9,
	          &extended_attribute,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	FSXFS_TEST_ASSERT_IS_NULL( "extended_attribute", extended_attribute );

	/* Lookup by UTF-16 name
	 */
	result = libfsxfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_attr_name,
	          9,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_missing_name,
	          9,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_attr_name,
	          9,
	          &extended_attribute,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL( "extended_attribute", extended_attribute );

	result = libfsxfs_extended_attribute_free( &extended_attribute, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_missing_name,
	          9,
	          &extended_attribute,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	FSXFS_TEST_ASSERT_IS_NULL( "extended_attribute", extended_attribute );

	/* Error cases
	 */
	result = libfsxfs_file_entry_get_number_of_extended_attributes( NULL, &number_of_attributes, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_number_of_extended_attributes( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extended_attribute_by_index( NULL, 0, &extended_attribute, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extended_attribute_by_index( file_entry, -1, &extended_attribute, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extended_attribute_by_index( file_entry, 0, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf8_name( NULL, (const uint8_t *) "user.test", 9, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf8_name( file_entry, NULL, 9, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf16_name( NULL, utf16_attr_name, 9, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf16_name( file_entry, NULL, 9, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf8_name( NULL, (const uint8_t *) "user.test", 9, &extended_attribute, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf8_name( file_entry, (const uint8_t *) "user.test", 9, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf16_name( NULL, utf16_attr_name, 9, &extended_attribute, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf16_name( file_entry, utf16_attr_name, 9, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_free( &file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( extended_attribute != NULL )
	{
		libfsxfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests sub-file-entry directory functions on file_entry
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_sub_file_entries(
     libfsxfs_volume_t *volume )
{
	uint16_t utf16_name[ 9 ]    = { 'f', 'i', 'l', 'e', '.', 't', 'x', 't', 0 };
	uint16_t utf16_missing[ 8 ] = { 'm', 'i', 's', 's', 'i', 'n', 'g', 0 };

	libcerror_error_t *error              = NULL;
	libfsxfs_file_entry_t *file_entry     = NULL;
	libfsxfs_file_entry_t *sub_file_entry = NULL;
	int number_of_sub_entries             = 0;
	int result                            = 0;

	/* Open root directory
	 */
	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_entries,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "number_of_sub_entries", number_of_sub_entries, 8 );

	result = libfsxfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL( "sub_file_entry", sub_file_entry );

	result = libfsxfs_file_entry_free( &sub_file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Lookup of existing name currently returns -1 (unimplemented TODO in library)
	 */
	result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "subdir",
	          6,
	          &sub_file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	FSXFS_TEST_ASSERT_IS_NULL( "sub_file_entry", sub_file_entry );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "missing",
	          7,
	          &sub_file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	FSXFS_TEST_ASSERT_IS_NULL( "sub_file_entry", sub_file_entry );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_name,
	          8,
	          &sub_file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	FSXFS_TEST_ASSERT_IS_NULL( "sub_file_entry", sub_file_entry );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_missing,
	          7,
	          &sub_file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	FSXFS_TEST_ASSERT_IS_NULL( "sub_file_entry", sub_file_entry );

	/* Error cases
	 */
	result = libfsxfs_file_entry_get_number_of_sub_file_entries( NULL, &number_of_sub_entries, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_number_of_sub_file_entries( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_index( NULL, 0, &sub_file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_index( file_entry, -1, &sub_file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_index( file_entry, 0, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name( NULL, (const uint8_t *) "subdir", 6, &sub_file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name( file_entry, NULL, 6, &sub_file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name( file_entry, (const uint8_t *) "subdir", 6, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name( NULL, utf16_name, 8, &sub_file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name( file_entry, NULL, 8, &sub_file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name( file_entry, utf16_name, 8, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_free( &file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests data reading, seeking, size, offset, and extents on file_entry
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_read_and_extents(
     libfsxfs_volume_t *volume )
{
	uint8_t buffer[ 32 ];

	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	off64_t extent_offset             = 0;
	off64_t offset                    = 0;
	size64_t extent_size              = 0;
	size64_t size                     = 0;
	ssize_t read_count                = 0;
	uint32_t extent_flags             = 0;
	int number_of_extents             = 0;
	int result                        = 0;

	/* Open /file.txt ("Hello, world!\n")
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/file.txt",
	          9,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_size( file_entry, &size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT64( "size", size, (uint64_t) 14 );

	result = libfsxfs_file_entry_get_offset( file_entry, &offset, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) 0 );

	read_count = libfsxfs_file_entry_read_buffer( file_entry, buffer, 5, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 5 );

	result = memory_compare( buffer, "Hello", 5 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_offset( file_entry, &offset, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) 5 );

	offset = libfsxfs_file_entry_seek_offset( file_entry, 7, SEEK_SET, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) 7 );

	offset = libfsxfs_file_entry_seek_offset( file_entry, 0, SEEK_CUR, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) 7 );

	offset = libfsxfs_file_entry_seek_offset( file_entry, 0, SEEK_END, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) 14 );

	read_count = libfsxfs_file_entry_read_buffer_at_offset( file_entry, buffer, 14, 0, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 14 );

	result = memory_compare( buffer, "Hello, world!\n", 14 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_number_of_extents( file_entry, &number_of_extents, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "number_of_extents", number_of_extents, 1 );

	result = libfsxfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "extent_offset", extent_offset, (int64_t) 40960 );
	FSXFS_TEST_ASSERT_EQUAL_UINT64( "extent_size", extent_size, (uint64_t) 4096 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "extent_flags", extent_flags, (uint32_t) 0 );

	/* Error cases
	 */
	read_count = libfsxfs_file_entry_read_buffer( NULL, buffer, 5, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	read_count = libfsxfs_file_entry_read_buffer( file_entry, NULL, 5, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	read_count = libfsxfs_file_entry_read_buffer_at_offset( NULL, buffer, 5, 0, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	read_count = libfsxfs_file_entry_read_buffer_at_offset( file_entry, buffer, 5, -1, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	offset = libfsxfs_file_entry_seek_offset( NULL, 0, SEEK_SET, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) -1 );
	libcerror_error_free( &error );

	offset = libfsxfs_file_entry_seek_offset( file_entry, -1, SEEK_SET, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_offset( NULL, &offset, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_offset( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_size( NULL, &size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_size( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_number_of_extents( NULL, &number_of_extents, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_number_of_extents( file_entry, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extent_by_index( NULL, 0, &extent_offset, &extent_size, &extent_flags, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extent_by_index( file_entry, -1, &extent_offset, &extent_size, &extent_flags, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extent_by_index( file_entry, 0, NULL, &extent_size, &extent_flags, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extent_by_index( file_entry, 0, &extent_offset, NULL, &extent_flags, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_get_extent_by_index( file_entry, 0, &extent_offset, &extent_size, NULL, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libfsxfs_file_entry_free( &file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Sparse file /sparse.bin (8192 bytes, sparse block 0 + data block 1)
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/sparse.bin",
	          11,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	read_count = libfsxfs_file_entry_read_buffer_at_offset( file_entry, buffer, 8, 0, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 8 );
	FSXFS_TEST_ASSERT_EQUAL_UINT8( "buffer[ 0 ]", buffer[ 0 ], (uint8_t) 0 );

	read_count = libfsxfs_file_entry_read_buffer_at_offset( file_entry, buffer, 14, 4096, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 14 );

	result = memory_compare( buffer, "Hello, world!\n", 14 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libfsxfs_file_entry_get_number_of_extents( file_entry, &number_of_extents, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "number_of_extents", number_of_extents, 2 );

	result = libfsxfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT32( "extent_flags", extent_flags, (uint32_t) LIBFSXFS_EXTENT_FLAG_IS_SPARSE );

	result = libfsxfs_file_entry_free( &file_entry, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Empty file /empty.txt
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/empty.txt",
	          10,
	          &file_entry,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfsxfs_file_entry_get_size( file_entry, &size, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_UINT64( "size", size, (uint64_t) 0 );

	read_count = libfsxfs_file_entry_read_buffer( file_entry, buffer, 8, &error );
	FSXFS_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 0 );

	result = libfsxfs_file_entry_get_number_of_extents( file_entry, &number_of_extents, &error );
	FSXFS_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	FSXFS_TEST_ASSERT_EQUAL_INT( "number_of_extents", number_of_extents, 0 );

	result = libfsxfs_file_entry_free(
	          &file_entry,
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
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests edge cases: data calls on directories, directory calls on files, xattr calls on files without xattrs
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_edge_cases(
     libfsxfs_volume_t *volume )
{
	uint8_t buffer[ 16 ];
	uint8_t small_utf8[ 2 ];
	uint16_t small_utf16[ 2 ];
	uint16_t utf16_name[ 5 ] = { 't', 'e', 's', 't', 0 };

	libcerror_error_t *error                          = NULL;
	libfsxfs_extended_attribute_t *extended_attribute = NULL;
	libfsxfs_file_entry_t *file_entry                 = NULL;
	libfsxfs_file_entry_t *sub_file_entry             = NULL;
	off64_t extent_offset                             = 0;
	off64_t offset                                    = 0;
	size64_t extent_size                              = 0;
	size64_t size                                     = 0;
	ssize_t read_count                                = 0;
	uint32_t extent_flags                             = 0;
	int count                                         = 0;
	int result                                        = 0;

	/* Data stream calls on root directory (data_stream == NULL)
	 */
	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libfsxfs_file_entry_read_buffer(
	              file_entry,
	              buffer,
	              16,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsxfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              16,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsxfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 0 );

	result = libfsxfs_file_entry_get_number_of_extents(
	          file_entry,
	          &count,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_get_extent_by_index(
	          file_entry,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Out-of-bounds sub_file_entry index on directory
	 */
	result = libfsxfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          999,
	          &sub_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Pre-set sub_file_entry pointer error
	 */
	sub_file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	sub_file_entry = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	sub_file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "subdir",
	          6,
	          &sub_file_entry,
	          &error );

	sub_file_entry = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	sub_file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_name,
	          4,
	          &sub_file_entry,
	          &error );

	sub_file_entry = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Sub-entry & xattr calls on empty regular file (/empty.txt)
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/empty.txt",
	          10,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &count,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 0 );

	result = libfsxfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_get_number_of_extended_attributes(
	          file_entry,
	          &count,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "count",
	 count,
	 0 );

	result = libfsxfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.test",
	          9,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_file_entry_has_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_name,
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "user.test",
	          9,
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_name,
	          4,
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Buffer too small for UTF-8 / UTF-16 name
	 */
	result = libfsxfs_file_entry_get_utf8_name(
	          file_entry,
	          small_utf8,
	          2,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_get_utf16_name(
	          file_entry,
	          small_utf16,
	          2,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Buffer too small for symbolic link target
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/symlink",
	          8,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          small_utf8,
	          2,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          small_utf16,
	          2,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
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
	if( extended_attribute != NULL )
	{
		libfsxfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( sub_file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_FSXFS_TEST_MEMORY )

#define FSXFS_TEST_FILE_ENTRY_NUMBER_OF_FUNCTIONS	34

/* The paths of the file entries used to test the functions
 */
const char *fsxfs_test_file_entry_function_paths[ FSXFS_TEST_FILE_ENTRY_NUMBER_OF_FUNCTIONS ] = {
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/chardev",
	"/chardev",
	"/file.txt",
	"/file.txt",
	"/symlink",
	"/symlink",
	"/file.txt",
	"/file.txt",
	"/symlink",
	"/symlink",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/",
	"/",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt",
	"/file.txt" };

/* Calls a file entry function and frees the object it returns
 * Returns 1 if successful, 0 if not available or -1 on error
 */
int fsxfs_test_file_entry_call_function(
     libfsxfs_file_entry_t *file_entry,
     int function_index,
     libcerror_error_t **error )
{
	uint16_t utf16_string[ 32 ];
	uint8_t utf8_string[ 32 ];

	uint16_t utf16_name[ 10 ]                         = { 'u', 's', 'e', 'r', '.', 't', 'e', 's', 't', 0 };
	const uint8_t *utf8_name                          = (const uint8_t *) "user.test";
	libfsxfs_extended_attribute_t *extended_attribute = NULL;
	libfsxfs_file_entry_t *sub_file_entry             = NULL;
	off64_t value_offset                              = 0;
	size64_t value_size64                             = 0;
	size_t value_size                                 = 0;
	uint64_t value_64bit                              = 0;
	int64_t value_time                                = 0;
	uint32_t value_32bit                              = 0;
	uint16_t value_16bit                              = 0;
	int result                                        = -1;
	int value_int                                     = 0;

	switch( function_index )
	{
		case 0:
			result = libfsxfs_file_entry_get_inode_number(
			          file_entry,
			          &value_64bit,
			          error );
			break;

		case 1:
			result = libfsxfs_file_entry_get_creation_time(
			          file_entry,
			          &value_time,
			          error );
			break;

		case 2:
			result = libfsxfs_file_entry_get_modification_time(
			          file_entry,
			          &value_time,
			          error );
			break;

		case 3:
			result = libfsxfs_file_entry_get_access_time(
			          file_entry,
			          &value_time,
			          error );
			break;

		case 4:
			result = libfsxfs_file_entry_get_inode_change_time(
			          file_entry,
			          &value_time,
			          error );
			break;

		case 5:
			result = libfsxfs_file_entry_get_file_mode(
			          file_entry,
			          &value_16bit,
			          error );
			break;

		case 6:
			result = libfsxfs_file_entry_get_number_of_links(
			          file_entry,
			          &value_32bit,
			          error );
			break;

		case 7:
			result = libfsxfs_file_entry_get_owner_identifier(
			          file_entry,
			          &value_32bit,
			          error );
			break;

		case 8:
			result = libfsxfs_file_entry_get_group_identifier(
			          file_entry,
			          &value_32bit,
			          error );
			break;

		case 9:
			result = libfsxfs_file_entry_get_device_identifier(
			          file_entry,
			          &value_32bit,
			          error );
			break;

		case 10:
			result = libfsxfs_file_entry_get_device_number(
			          file_entry,
			          &value_32bit,
			          &value_32bit,
			          error );
			break;

		case 11:
			result = libfsxfs_file_entry_get_utf8_name_size(
			          file_entry,
			          &value_size,
			          error );
			break;

		case 12:
			result = libfsxfs_file_entry_get_utf8_name(
			          file_entry,
			          utf8_string,
			          32,
			          error );
			break;

		case 13:
			result = libfsxfs_file_entry_get_utf8_symbolic_link_target_size(
			          file_entry,
			          &value_size,
			          error );
			break;

		case 14:
			result = libfsxfs_file_entry_get_utf8_symbolic_link_target(
			          file_entry,
			          utf8_string,
			          32,
			          error );
			break;

		case 15:
			result = libfsxfs_file_entry_get_utf16_name_size(
			          file_entry,
			          &value_size,
			          error );
			break;

		case 16:
			result = libfsxfs_file_entry_get_utf16_name(
			          file_entry,
			          utf16_string,
			          32,
			          error );
			break;

		case 17:
			result = libfsxfs_file_entry_get_utf16_symbolic_link_target_size(
			          file_entry,
			          &value_size,
			          error );
			break;

		case 18:
			result = libfsxfs_file_entry_get_utf16_symbolic_link_target(
			          file_entry,
			          utf16_string,
			          32,
			          error );
			break;

		case 19:
			result = libfsxfs_file_entry_get_number_of_extended_attributes(
			          file_entry,
			          &value_int,
			          error );
			break;

		case 20:
			result = libfsxfs_file_entry_get_extended_attribute_by_index(
			          file_entry,
			          0,
			          &extended_attribute,
			          error );
			break;

		case 21:
			result = libfsxfs_file_entry_has_extended_attribute_by_utf8_name(
			          file_entry,
			          utf8_name,
			          9,
			          error );
			break;

		case 22:
			result = libfsxfs_file_entry_get_extended_attribute_by_utf8_name(
			          file_entry,
			          utf8_name,
			          9,
			          &extended_attribute,
			          error );
			break;

		case 23:
			result = libfsxfs_file_entry_has_extended_attribute_by_utf16_name(
			          file_entry,
			          utf16_name,
			          9,
			          error );
			break;

		case 24:
			result = libfsxfs_file_entry_get_extended_attribute_by_utf16_name(
			          file_entry,
			          utf16_name,
			          9,
			          &extended_attribute,
			          error );
			break;

		case 25:
			result = libfsxfs_file_entry_get_number_of_sub_file_entries(
			          file_entry,
			          &value_int,
			          error );
			break;

		case 26:
			result = libfsxfs_file_entry_get_sub_file_entry_by_index(
			          file_entry,
			          1,
			          &sub_file_entry,
			          error );
			break;

		case 27:
			result = (int) libfsxfs_file_entry_read_buffer(
			          file_entry,
			          utf8_string,
			          4,
			          error );
			break;

		case 28:
			result = (int) libfsxfs_file_entry_read_buffer_at_offset(
			          file_entry,
			          utf8_string,
			          4,
			          0,
			          error );
			break;

		case 29:
			result = (int) libfsxfs_file_entry_seek_offset(
			          file_entry,
			          1,
			          SEEK_SET,
			          error );
			break;

		case 30:
			result = libfsxfs_file_entry_get_offset(
			          file_entry,
			          &value_offset,
			          error );
			break;

		case 31:
			result = libfsxfs_file_entry_get_size(
			          file_entry,
			          &value_size64,
			          error );
			break;

		case 32:
			result = libfsxfs_file_entry_get_number_of_extents(
			          file_entry,
			          &value_int,
			          error );
			break;

		case 33:
			result = libfsxfs_file_entry_get_extent_by_index(
			          file_entry,
			          0,
			          &value_offset,
			          &value_size64,
			          &value_32bit,
			          error );
			break;

		default:
			break;
	}
	if( extended_attribute != NULL )
	{
		libfsxfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( sub_file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	return( result );
}

/* Tests the libfsxfs_file_entry functions with failing memory functions and read/write locks
 * Every function is tested on a newly retrieved file entry so that the data
 * that is read on demand is read again
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_function_failures(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	int *attempts_before_fail         = NULL;
	int failure_type                  = 0;
	int function_index                = 0;
	int number_of_failure_types       = FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS;
	int result                        = 0;
	int test_number                   = 0;

#if defined( HAVE_FSXFS_TEST_RWLOCK )
	number_of_failure_types = FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS + 2;
#endif

	for( function_index = 0;
	     function_index < FSXFS_TEST_FILE_ENTRY_NUMBER_OF_FUNCTIONS;
	     function_index++ )
	{
		for( failure_type = 0;
		     failure_type < number_of_failure_types;
		     failure_type++ )
		{
			if( failure_type < FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS )
			{
				attempts_before_fail = fsxfs_test_memory_get_attempts_before_fail(
				                        failure_type );
			}
#if defined( HAVE_FSXFS_TEST_RWLOCK )
			else if( failure_type == FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS )
			{
				attempts_before_fail = &fsxfs_test_pthread_rwlock_lock_attempts_before_fail;
			}
			else
			{
				attempts_before_fail = &fsxfs_test_pthread_rwlock_unlock_attempts_before_fail;
			}
#endif

			/* Let every call of the memory or read/write lock function fail once
			 */
			for( test_number = 0;
			     test_number < 128;
			     test_number++ )
			{
				result = libfsxfs_volume_get_file_entry_by_utf8_path(
				          volume,
				          (const uint8_t *) fsxfs_test_file_entry_function_paths[ function_index ],
				          narrow_string_length(
				           fsxfs_test_file_entry_function_paths[ function_index ] ),
				          &file_entry,
				          &error );

				FSXFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*attempts_before_fail = test_number;

				result = fsxfs_test_file_entry_call_function(
				          file_entry,
				          function_index,
				          &error );

				if( *attempts_before_fail != -1 )
				{
					*attempts_before_fail = -1;

					FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					test_number = 128;
				}
				else
				{
					FSXFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					FSXFS_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				result = libfsxfs_file_entry_free(
				          &file_entry,
				          &error );

				FSXFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_file_entry functions with internal values that are missing or already set
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_missing_values(
     libfsxfs_volume_t *volume )
{
	libfsxfs_internal_file_entry_t internal_file_entry;
	libfsxfs_inode_t inode;

	uint8_t utf8_string[ 4 ];

	uint16_t utf16_name[ 10 ]                         = { 'u', 's', 'e', 'r', '.', 't', 'e', 's', 't', 0 };
	const uint8_t *utf8_name                          = (const uint8_t *) "user.test";
	libcerror_error_t *error                          = NULL;
	libfsxfs_attribute_values_t *attribute_values     = NULL;
	libfsxfs_extended_attribute_t *extended_attribute = NULL;
	libfsxfs_file_entry_t *file_entry                 = NULL;
	libfsxfs_inode_t *safe_inode                      = NULL;
	size_t name_size                                  = 0;
	off64_t offset                                    = 0;
	ssize_t read_count                                = 0;
	int result                                        = 0;

	/* Test the internal functions with a missing file entry or inode
	 */
	memory_set(
	 &internal_file_entry,
	 0,
	 sizeof( libfsxfs_internal_file_entry_t ) );

	result = libfsxfs_internal_file_entry_get_directory(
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

	result = libfsxfs_internal_file_entry_get_symbolic_link_data(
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

	result = libfsxfs_internal_file_entry_get_extended_attributes(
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

	result = libfsxfs_internal_file_entry_get_directory(
	          &internal_file_entry,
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

	result = libfsxfs_internal_file_entry_get_symbolic_link_data(
	          &internal_file_entry,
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

	result = libfsxfs_internal_file_entry_get_extended_attributes(
	          &internal_file_entry,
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

	result = libfsxfs_internal_file_entry_get_attribute_values_by_utf8_name(
	          NULL,
	          utf8_name,
	          9,
	          &attribute_values,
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

	result = libfsxfs_internal_file_entry_get_attribute_values_by_utf16_name(
	          NULL,
	          utf16_name,
	          9,
	          &attribute_values,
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

	/* The extended attributes array is missing
	 */
	internal_file_entry.inode = (libfsxfs_inode_t *) &inode;

	memory_set(
	 &inode,
	 0,
	 sizeof( libfsxfs_inode_t ) );

	result = libfsxfs_internal_file_entry_get_attribute_values_by_utf8_name(
	          &internal_file_entry,
	          utf8_name,
	          9,
	          &attribute_values,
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

	result = libfsxfs_internal_file_entry_get_attribute_values_by_utf16_name(
	          &internal_file_entry,
	          utf16_name,
	          9,
	          &attribute_values,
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

	/* The values that are read on demand are already set
	 */
	internal_file_entry.directory          = (libfsxfs_directory_t *) 0x12345678UL;
	internal_file_entry.symbolic_link_data = (uint8_t *) 0x12345678UL;

	result = libfsxfs_internal_file_entry_get_directory(
	          &internal_file_entry,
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

	result = libfsxfs_internal_file_entry_get_symbolic_link_data(
	          &internal_file_entry,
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

	/* Test with an extended attribute that is already set
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/file.txt",
	          9,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extended_attribute = (libfsxfs_extended_attribute_t *) 0x12345678UL;

	result = libfsxfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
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

	result = libfsxfs_file_entry_get_extended_attribute_by_utf8_name(
	          file_entry,
	          utf8_name,
	          9,
	          &extended_attribute,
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

	result = libfsxfs_file_entry_get_extended_attribute_by_utf16_name(
	          file_entry,
	          utf16_name,
	          9,
	          &extended_attribute,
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

	extended_attribute = NULL;

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a name that is not valid UTF-8
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/file.txt",
	          9,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libfsxfs_internal_file_entry_t *) file_entry )->directory_entry->name[ 0 ] = 0xff;

	result = libfsxfs_file_entry_get_utf8_name_size(
	          file_entry,
	          &name_size,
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

	result = libfsxfs_file_entry_get_utf16_name_size(
	          file_entry,
	          &name_size,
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

	/* Test the data functions with a missing inode
	 */
	safe_inode = ( (libfsxfs_internal_file_entry_t *) file_entry )->inode;

	( (libfsxfs_internal_file_entry_t *) file_entry )->inode = NULL;

	read_count = libfsxfs_file_entry_read_buffer(
	              file_entry,
	              utf8_string,
	              4,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfsxfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              utf8_string,
	              4,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfsxfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_get_offset(
	          file_entry,
	          &offset,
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

	( (libfsxfs_internal_file_entry_t *) file_entry )->inode = safe_inode;

	safe_inode = NULL;

	result = libfsxfs_file_entry_free(
	          &file_entry,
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
		if( safe_inode != NULL )
		{
			( (libfsxfs_internal_file_entry_t *) file_entry )->inode = safe_inode;
		}
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_file_entry functions with damaged values and failing functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_damaged_values(
     void )
{
	uint16_t utf16_name[ 10 ]                           = { 'u', 's', 'e', 'r', '.', 't', 'e', 's', 't', 0 };

	libbfio_handle_t *file_io_handle                    = NULL;
	libcdata_array_t *array                             = NULL;
	libcdata_array_t *empty_array                       = NULL;
	libcerror_error_t *error                            = NULL;
	libfsxfs_attribute_values_t *attribute_values       = NULL;
	libfsxfs_file_entry_t *file_entry                   = NULL;
	libfsxfs_internal_file_entry_t *internal_file_entry = NULL;
	libfsxfs_volume_t *volume                           = NULL;
	uint8_t *image_data                                 = NULL;
	size_t image_size                                   = 0;
	size_t value_size                                   = 0;
	int number_of_entries                               = 0;
	int result                                          = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	uint16_t utf16_bogus[ 6 ]                           = { 'b', 'o', 'g', 'u', 's', 0 };
	libfsxfs_file_entry_t *sub_file_entry               = NULL;
#endif
#if defined( HAVE_FSXFS_TEST_RWLOCK )
	int *attempts_before_fail                           = NULL;
	int failure_type                                    = 0;
#endif

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	/* The size of the target of the symbolic link is 0
	 */
	image_data[ 34816 + 56 + 7 ] = 0;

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

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/symlink",
	          8,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &value_size,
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

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The internal values are damaged
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/file.txt",
	          9,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file_entry = (libfsxfs_internal_file_entry_t *) file_entry;

	result = libfsxfs_internal_file_entry_get_extended_attributes(
	          internal_file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_internal_file_entry_get_extended_attributes(
	          internal_file_entry,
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

	array = internal_file_entry->extended_attributes_array;

	result = libcdata_array_initialize(
	          &empty_array,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The extended attributes array contains an entry without a value
	 */
	internal_file_entry->extended_attributes_array = empty_array;

	result = libfsxfs_internal_file_entry_get_attribute_values_by_utf8_name(
	          internal_file_entry,
	          (const uint8_t *) "user.test",
	          9,
	          &attribute_values,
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

	result = libfsxfs_internal_file_entry_get_attribute_values_by_utf16_name(
	          internal_file_entry,
	          utf16_name,
	          9,
	          &attribute_values,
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

	internal_file_entry->extended_attributes_array = array;

	result = libcdata_array_free(
	          &empty_array,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The directory entries array is missing
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/subdir",
	          7,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file_entry = (libfsxfs_internal_file_entry_t *) file_entry;
	array               = internal_file_entry->directory->entries_array;

	internal_file_entry->directory->entries_array = NULL;

	result = libfsxfs_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_entries,
	          &error );

	internal_file_entry->directory->entries_array = array;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSXFS_TEST_RWLOCK )

	/* Retrieving a sub file entry by name with failing read/write locks
	 */
	for( failure_type = 0;
	     failure_type < 2;
	     failure_type++ )
	{
		if( failure_type == 0 )
		{
			attempts_before_fail = &fsxfs_test_pthread_rwlock_lock_attempts_before_fail;
		}
		else
		{
			attempts_before_fail = &fsxfs_test_pthread_rwlock_unlock_attempts_before_fail;
		}

		result = libfsxfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          (const uint8_t *) "/",
		          1,
		          &file_entry,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsxfs_file_entry_get_number_of_sub_file_entries(
		          file_entry,
		          &number_of_entries,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		*attempts_before_fail = 0;

		result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name(
		          file_entry,
		          (const uint8_t *) "bogus",
		          5,
		          &sub_file_entry,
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

		result = libfsxfs_file_entry_get_number_of_sub_file_entries(
		          file_entry,
		          &number_of_entries,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		*attempts_before_fail = 0;

		result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name(
		          file_entry,
		          utf16_bogus,
		          5,
		          &sub_file_entry,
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

		result = libfsxfs_file_entry_free(
		          &file_entry,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* The destruction of the lock of the file entry fails
	 */

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/file.txt",
	          9,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfsxfs_file_entry_free(
	          &file_entry,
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

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#if defined( HAVE_FSXFS_TEST_MEMORY )

	/* The directory cannot be read when retrieving a sub file entry by name
	 */

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/",
	          1,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsxfs_test_malloc_attempts_before_fail = 0;

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (const uint8_t *) "bogus",
	          5,
	          &sub_file_entry,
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

	fsxfs_test_malloc_attempts_before_fail = -1;

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/",
	          1,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsxfs_test_malloc_attempts_before_fail = 0;

	result = libfsxfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_bogus,
	          5,
	          &sub_file_entry,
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

	fsxfs_test_malloc_attempts_before_fail = -1;

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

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
	if( empty_array != NULL )
	{
		internal_file_entry->extended_attributes_array = array;

		libcdata_array_free(
		 &empty_array,
		 NULL,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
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

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) && defined( HAVE_FSXFS_TEST_MEMORY )

/* Tests the libfsxfs_file_entry_initialize function with a failing allocation
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_file_entry_initialize_failure(
     void )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	libfsxfs_inode_t *inode           = NULL;
	int result                        = 0;

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode->file_mode = 0x81a4;
	inode->fork_type = LIBFSXFS_FORK_TYPE_INLINE_DATA;
	inode->size      = 4;

	fsxfs_test_malloc_attempts_before_fail = 1;

	result = libfsxfs_file_entry_initialize(
	          &file_entry,
	          NULL,
	          NULL,
	          NULL,
	          64,
	          inode,
	          NULL,
	          &error );

	fsxfs_test_malloc_attempts_before_fail = -1;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_free(
	          &inode,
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
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) && defined( HAVE_FSXFS_TEST_MEMORY ) */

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
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int result                       = 0;

	FSXFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSXFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	FSXFS_TEST_RUN(
	 "libfsxfs_file_entry_initialize",
	 fsxfs_test_file_entry_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	FSXFS_TEST_RUN(
	 "libfsxfs_file_entry_free",
	 fsxfs_test_file_entry_free );

	/* Generate synthetic XFS volume image for file_entry tests
	 */
	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          image_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_metadata_getters",
	 fsxfs_test_file_entry_metadata_getters,
	 volume );

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_name_and_symlink_getters",
	 fsxfs_test_file_entry_name_and_symlink_getters,
	 volume );

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_extended_attributes",
	 fsxfs_test_file_entry_extended_attributes,
	 volume );

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_sub_file_entries",
	 fsxfs_test_file_entry_sub_file_entries,
	 volume );

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_read_and_extents",
	 fsxfs_test_file_entry_read_and_extents,
	 volume );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_function_failures",
	 fsxfs_test_file_entry_function_failures,
	 volume );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_missing_values",
	 fsxfs_test_file_entry_missing_values,
	 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	FSXFS_TEST_RUN_WITH_ARGS(
	 "fsxfs_test_file_entry_edge_cases",
	 fsxfs_test_file_entry_edge_cases,
	 volume );

	/* Clean up
	 */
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

	image_data = NULL;

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	FSXFS_TEST_RUN(
	 "libfsxfs_file_entry_damaged_values",
	 fsxfs_test_file_entry_damaged_values );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN(
	 "libfsxfs_file_entry_initialize_failure",
	 fsxfs_test_file_entry_initialize_failure );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	return( EXIT_FAILURE );
}
