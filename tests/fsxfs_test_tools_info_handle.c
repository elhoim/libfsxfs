/*
 * Tools info_handle type test program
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
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_rwlock.h"
#include "fsxfs_test_unused.h"

#include "../fsxfstools/digest_hash.h"
#include "../fsxfstools/info_handle.h"

#if !defined( LIBFSXFS_HAVE_BFIO )

LIBFSXFS_EXTERN \
int libfsxfs_volume_open_file_io_handle(
     libfsxfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsxfs_error_t **error );

#endif /* !defined( LIBFSXFS_HAVE_BFIO ) */

/* Tests the digest_hash_copy_to_string function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_digest_hash_copy_to_string(
     void )
{
	uint8_t digest_hash[ 16 ] = {
		0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
		0xfe, 0xdc, 0xba, 0x98, 0x76, 0x54, 0x32, 0x10 };
	char string[ 33 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular case
	 */
	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          string,
	          33,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          string,
	          "0123456789abcdeffedcba9876543210",
	          33 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = digest_hash_copy_to_string(
	          NULL,
	          16,
	          string,
	          33,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = digest_hash_copy_to_string(
	          digest_hash,
	          (size_t) SSIZE_MAX + 1,
	          string,
	          33,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          NULL,
	          33,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          string,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          string,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the info_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "98765" ),
	          6,
	          &value_64bit,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 98765 );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+12" ),
	          4,
	          &value_64bit,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12 );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-5" ),
	          3,
	          &value_64bit,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -5 );

	/* Test error cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          5,
	          &value_64bit,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345678901234567890123" ),
	          24,
	          &value_64bit,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12x4" ),
	          5,
	          &value_64bit,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests formatting helpers: name, timestamps, and feature flags
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_formatting(
     void )
{
	system_character_t control_string[ 6 ] = { 'a', 0x01, 'b', 0x7f, 'c', 0 };
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t invalid_string[ 3 ] = { 0xd800, 'a', 0 };
#else
	system_character_t invalid_string[ 3 ] = { (char) 0xff, (char) 0xfe, 0 };
#endif

	FILE *notify_stream      = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int test_number          = 0;
#endif

	notify_stream = file_stream_open(
	                 "tmp_fsxfs_test_tools_info_handle_fmt.log",
	                 FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test feature flags printers with all bits set
	 */
	info_handle_compatible_features_flags_fprint(
	 0xffffffffUL,
	 notify_stream );

	info_handle_read_only_compatible_features_flags_fprint(
	 0xffffffffUL,
	 notify_stream );

	info_handle_incompatible_features_flags_fprint(
	 0xffffffffUL,
	 notify_stream );

	info_handle_journal_incompatible_features_flags_fprint(
	 0xffffffffUL,
	 notify_stream );

	/* Test name_value_fprint with control chars, invalid encoding, and error cases
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          control_string,
	          5,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_name_value_fprint(
	          info_handle,
	          invalid_string,
	          2,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          NULL,
	          control_string,
	          5,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          5,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_name_value_fprint(
	          info_handle,
	          control_string,
	          (size_t) SSIZE_MAX,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	fsxfs_test_malloc_attempts_before_fail = 0;

	result = info_handle_name_value_fprint(
	          info_handle,
	          control_string,
	          5,
	          &error );

	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;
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

	/* Test posix_time_in_nanoseconds_value_fprint (0, non-zero, NULL handle, malloc fail)
	 */
	result = info_handle_posix_time_in_nanoseconds_value_fprint(
	          info_handle,
	          "Test time",
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_nanoseconds_value_fprint(
	          info_handle,
	          "Test time",
	          (int64_t) 1700000000000000000LL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_posix_time_in_nanoseconds_value_fprint(
	          NULL,
	          "Test time",
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_posix_time_in_nanoseconds_value_fprint(
		          info_handle,
		          "Test time",
		          (int64_t) 1700000000000000000LL,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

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

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "tmp_fsxfs_test_tools_info_handle_fmt.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "tmp_fsxfs_test_tools_info_handle_fmt.log" );

	return( 0 );
}

/* Tests info_handle open, volume/hierarchy/entry printing, bodyfile, MD5, and errors
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_volume_and_entries(
     void )
{
	char md5_string[ 33 ];

	FILE *notify_stream               = NULL;
	info_handle_t *info_handle        = NULL;
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	int result                        = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int test_number                   = 0;
#endif

	result = fsxfs_test_data_write_volume_image(
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_info_handle.xfs" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "tmp_fsxfs_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	/* Phase 1: normal mode (notify_stream)
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test signal_abort before open and error cases
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_volume_offset
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "bad" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_input error cases and regular open
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_info_handle.xfs" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_info_image_xyz.xfs" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_info_handle.xfs" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort after open
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->abort = 0;

	/* Test volume_fprint
	 */
	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_system_hierarchy_fprint
	 */
	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_system_hierarchy_fprint(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entries_fprint
	 */
	result = info_handle_file_entries_fprint(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test file_entry_fprint_by_identifier (file with xattrs, symlink, chardev, blkdev, missing)
	 */
	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          65,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          68,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          69,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          70,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          9999,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_file_entry_fprint_by_identifier(
	          NULL,
	          65,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entry_fprint_by_path
	 */
	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/file.txt" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/symlink" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "/missing.txt" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_fprint_by_path(
	          NULL,
	          _SYSTEM_STRING( "/file.txt" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test info_handle_file_entry_value_with_name_fprint with NULL handle and with name
	 */
	result = libfsxfs_volume_get_file_entry_by_inode(
	          info_handle->input_volume,
	          65,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "file.txt" ),
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_value_with_name_fprint(
	          NULL,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          _SYSTEM_STRING( "file.txt" ),
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_entry_calculate_md5 directly
	 */
	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          NULL,
	          file_entry,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          NULL,
	          md5_string,
	          sizeof( md5_string ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test file_system_hierarchy_fprint_file_entry error cases
	 */
	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          NULL,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          file_entry,
	          NULL,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "/" ),
	          (size_t) SSIZE_MAX,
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

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			break;
		}
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 15;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			break;
		}
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 15;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "/file.txt" ),
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			break;
		}
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 15;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "/symlink" ),
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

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

	/* Test close_input error and regular case
	 */
	result = info_handle_close_input(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Phase 2: bodyfile mode with calculate_md5 = 0 and calculate_md5 = 1
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_set_bodyfile(
	          NULL,
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_bodyfile.txt" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "/nonexistent_dir_xyz/bodyfile.txt" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_bodyfile.txt" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Setting bodyfile a second time must fail
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_bodyfile.txt" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_info_handle.xfs" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Hierarchy to bodyfile with MD5 enabled
	 */
	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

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

	/* Hierarchy to bodyfile with MD5 disabled
	 */
	info_handle->calculate_md5 = 0;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "tmp_fsxfs_test_tools_info_handle.log" );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 _SYSTEM_STRING( "tmp_fsxfs_test_tools_bodyfile.txt" ) );
	_wremove(
	 _SYSTEM_STRING( "tmp_fsxfs_test_tools_info_handle.xfs" ) );
#else
	remove(
	 "tmp_fsxfs_test_tools_bodyfile.txt" );
	remove(
	 "tmp_fsxfs_test_tools_info_handle.xfs" );
#endif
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "tmp_fsxfs_test_tools_info_handle.log" );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 _SYSTEM_STRING( "tmp_fsxfs_test_tools_bodyfile.txt" ) );
	_wremove(
	 _SYSTEM_STRING( "tmp_fsxfs_test_tools_info_handle.xfs" ) );
#else
	remove(
	 "tmp_fsxfs_test_tools_bodyfile.txt" );
	remove(
	 "tmp_fsxfs_test_tools_info_handle.xfs" );
#endif
	return( 0 );
}

#if defined( HAVE_FSXFS_TEST_MEMORY )

/* Calls an info handle function
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_tools_info_handle_call_function(
     info_handle_t *info_handle,
     int function_index,
     libcerror_error_t **error )
{
	int result = -1;

	switch( function_index )
	{
		case 0:
			result = info_handle_volume_fprint(
			          info_handle,
			          error );
			break;

		case 1:
			result = info_handle_file_system_hierarchy_fprint(
			          info_handle,
			          error );
			break;

		case 2:
			result = info_handle_file_entries_fprint(
			          info_handle,
			          error );
			break;

		case 3:
			result = info_handle_file_entry_fprint_by_identifier(
			          info_handle,
			          65,
			          error );
			break;

		case 4:
			result = info_handle_file_entry_fprint_by_identifier(
			          info_handle,
			          68,
			          error );
			break;

		case 5:
			result = info_handle_file_entry_fprint_by_path(
			          info_handle,
			          _SYSTEM_STRING( "/file.txt" ),
			          error );
			break;

		case 6:
			result = info_handle_file_entry_fprint_by_path(
			          info_handle,
			          _SYSTEM_STRING( "/symlink" ),
			          error );
			break;

		default:
			break;
	}
	return( result );
}

/* Calls an info handle function on a file entry
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_tools_info_handle_call_file_entry_function(
     info_handle_t *info_handle,
     libfsxfs_file_entry_t *file_entry,
     int function_index,
     libcerror_error_t **error )
{
	char md5_string[ 33 ];

	int result = -1;

	switch( function_index )
	{
		case 0:
			result = info_handle_file_entry_value_with_name_fprint(
			          info_handle,
			          file_entry,
			          _SYSTEM_STRING( "/" ),
			          1,
			          _SYSTEM_STRING( "symlink" ),
			          7,
			          error );
			break;

		case 1:
			result = info_handle_file_entry_value_with_name_fprint(
			          info_handle,
			          file_entry,
			          _SYSTEM_STRING( "/" ),
			          1,
			          _SYSTEM_STRING( "file.txt" ),
			          8,
			          error );
			break;

		case 2:
			result = info_handle_file_entry_calculate_md5(
			          info_handle,
			          file_entry,
			          md5_string,
			          33,
			          error );
			break;

		case 3:
			result = info_handle_file_system_hierarchy_fprint_file_entry(
			          info_handle,
			          file_entry,
			          _SYSTEM_STRING( "/" ),
			          2,
			          error );
			break;

		case 4:
			result = info_handle_file_system_hierarchy_fprint_file_entry(
			          info_handle,
			          file_entry,
			          _SYSTEM_STRING( "/subdir/" ),
			          9,
			          error );
			break;

		case 5:
			result = info_handle_posix_time_in_nanoseconds_value_fprint(
			          info_handle,
			          "time",
			          1700000000000000000,
			          error );
			break;

		case 6:
			info_handle->bodyfile_stream = info_handle->notify_stream;
			info_handle->calculate_md5   = 0;

			result = info_handle_file_entry_value_with_name_fprint(
			          info_handle,
			          file_entry,
			          _SYSTEM_STRING( "/" ),
			          1,
			          _SYSTEM_STRING( "file.txt" ),
			          8,
			          error );

			info_handle->bodyfile_stream = NULL;
			info_handle->calculate_md5   = 1;
			break;

		default:
			break;
	}
	return( result );
}

/* Tests the info handle functions with failing memory functions and read/write locks
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_function_failures(
     void )
{
	const char *file_entry_paths[ 7 ] = {
		"/symlink", "/file.txt", "/file.txt", "/file.txt", "/subdir", "/file.txt", "/file.txt" };

	FILE *notify_stream               = NULL;
	info_handle_t *info_handle        = NULL;
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	uint8_t *image_data               = NULL;
	int *attempts_before_fail         = NULL;
	size_t image_size                 = 0;
	int failure_type                  = 0;
	int number_of_failure_tests       = 0;
	int function_index                = 0;
	int result                        = 0;
	int test_number                   = 0;

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	/* The file mode of nested.txt = named pipe (0x11a4)
	 */
	image_data[ 34304 + 2 ] = 0x11;

	notify_stream = file_stream_open(
	                 "tmp_fsxfs_test_tools_info_handle_failures.log",
	                 FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	/* The stream buffer is allocated on the first write, which must not be
	 * done while the memory functions are made to fail
	 */
	fprintf(
	 notify_stream,
	 "\n" );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          image_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = libfsxfs_volume_initialize(
	          &( info_handle->input_volume ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_open_file_io_handle(
	          info_handle->input_volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < 7;
	     function_index++ )
	{
		for( failure_type = 0;
		     failure_type < FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS;
		     failure_type++ )
		{
			attempts_before_fail = fsxfs_test_memory_get_attempts_before_fail(
			                        failure_type );

			number_of_failure_tests = 128;

			/* The hash library can tolerate some of its own allocation failures
			 * and relies on memcpy and memset, therefore only the first
			 * allocation failure is tested for the MD5 calculation
			 */
			if( function_index == 2 )
			{
				if( failure_type != 0 )
				{
					continue;
				}
				number_of_failure_tests = 1;
			}
			/* Only the allocations of the path and name are tested for the
			 * bodyfile, printing the line can tolerate failing allocations
			 */
			if( function_index == 6 )
			{
				if( failure_type != 0 )
				{
					continue;
				}
				number_of_failure_tests = 2;
			}
			for( test_number = 0;
			     test_number < number_of_failure_tests;
			     test_number++ )
			{
				result = libfsxfs_volume_get_file_entry_by_utf8_path(
				          info_handle->input_volume,
				          (const uint8_t *) file_entry_paths[ function_index ],
				          narrow_string_length(
				           file_entry_paths[ function_index ] ),
				          &file_entry,
				          &error );

				FSXFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*attempts_before_fail = test_number;

				result = fsxfs_test_tools_info_handle_call_file_entry_function(
				          info_handle,
				          file_entry,
				          function_index,
				          &error );

				if( *attempts_before_fail != -1 )
				{
					*attempts_before_fail = -1;

					FSXFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					test_number = number_of_failure_tests;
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
#if defined( HAVE_FSXFS_TEST_RWLOCK )

	for( function_index = 0;
	     function_index < 7;
	     function_index++ )
	{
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
			for( test_number = 0;
			     test_number < 1024;
			     test_number++ )
			{
				*attempts_before_fail = test_number;

				result = fsxfs_test_tools_info_handle_call_function(
				          info_handle,
				          function_index,
				          &error );

				if( *attempts_before_fail != -1 )
				{
					*attempts_before_fail = -1;

					FSXFS_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					test_number = 1024;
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
			}
		}
	}
	/* The MD5 of a directory cannot be calculated, since it has no data stream
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          info_handle->input_volume,
	          (const uint8_t *) "/subdir",
	          7,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_tools_info_handle_call_file_entry_function(
	          info_handle,
	          file_entry,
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

	/* The destruction of the lock of the volume fails
	 */
	fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
	          &error );

	fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	libcerror_error_free(
	 &error );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

	result = info_handle_free(
	          &info_handle,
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

	file_stream_close(
	 notify_stream );

	remove(
	 "tmp_fsxfs_test_tools_info_handle_failures.log" );

	memory_free(
	 image_data );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	remove(
	 "tmp_fsxfs_test_tools_info_handle_failures.log" );

	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

/* Tests the file mode string in the bodyfile, a failing read of the file data
 * and closing a volume that is not open
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_file_types(
     void )
{
	char line[ 256 ];

	/* The upper byte of the file mode and the expected mode string
	 */
	uint8_t file_modes[ 3 ]              = { 0x11, 0xc1, 0x01 };
	const char *mode_strings[ 3 ]        = { "|prw-r--r--|", "|srw-r--r--|", "|-rw-r--r--|" };

	FILE *output_stream                  = NULL;
	info_handle_t *info_handle           = NULL;
	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	uint8_t *image_data                  = NULL;
	char *line_result                    = NULL;
	size_t image_size                    = 0;
	int result                           = 0;
	int test_number                      = 0;

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		/* The file mode of file.txt
		 */
		image_data[ 33280 + 2 ] = file_modes[ test_number ];

		result = fsxfs_test_open_file_io_handle(
		          &file_io_handle,
		          image_data,
		          image_size,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsxfs_volume_initialize(
		          &( info_handle->input_volume ),
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsxfs_volume_open_file_io_handle(
		          info_handle->input_volume,
		          file_io_handle,
		          LIBFSXFS_OPEN_READ,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		output_stream = file_stream_open(
		                 "tmp_fsxfs_test_tools_info_handle_types.log",
		                 FILE_STREAM_OPEN_WRITE );

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "output_stream",
		 output_stream );

		info_handle->notify_stream   = output_stream;
		info_handle->bodyfile_stream = output_stream;

		result = info_handle_file_entry_fprint_by_identifier(
		          info_handle,
		          65,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		info_handle->bodyfile_stream = NULL;

		file_stream_close(
		 output_stream );

		output_stream = file_stream_open(
		                 "tmp_fsxfs_test_tools_info_handle_types.log",
		                 FILE_STREAM_OPEN_READ );

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "output_stream",
		 output_stream );

		/* The bodyfile line is preceded by the header of the file entry
		 */
		do
		{
			line_result = file_stream_get_string(
			               output_stream,
			               line,
			               256 );
		}
		while( ( line_result != NULL )
		    && ( strchr(
		          line,
		          '|' ) == NULL ) );

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "line_result",
		 line_result );

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "mode_string",
		 strstr(
		  line,
		  mode_strings[ test_number ] ) );

		file_stream_close(
		 output_stream );

		output_stream = NULL;

		result = info_handle_free(
		          &info_handle,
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
	}
	/* The data of file.txt is stored in block 100, which is outside of the image
	 */
	image_data[ 33280 + 2 ]   = 0x81;
	image_data[ 33280 + 188 ] = 0x0c;
	image_data[ 33280 + 189 ] = 0x80;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          image_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_initialize(
	          &( info_handle->input_volume ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_open_file_io_handle(
	          info_handle->input_volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "tmp_fsxfs_test_tools_info_handle_types.log",
	                 FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	info_handle->notify_stream   = output_stream;
	info_handle->bodyfile_stream = output_stream;

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          65,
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

	info_handle->bodyfile_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 output_stream );

	output_stream = NULL;

	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Closing a volume that was not opened fails
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_initialize(
	          &( info_handle->input_volume ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "tmp_fsxfs_test_tools_info_handle_types.log" );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->bodyfile_stream = NULL;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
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
	remove(
	 "tmp_fsxfs_test_tools_info_handle_types.log" );

	return( 0 );
}

/* Tests the info_handle_open_input function with an invalid volume offset
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_volume_offset(
     void )
{
	libcerror_error_t *error = NULL;
	info_handle_t *handle = NULL;
	int result               = 0;

	result = info_handle_initialize(
	          &handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A negative volume offset cannot be set on the file range
	 */
	handle->volume_offset = -1;

	result = info_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "tmp_fsxfs_test_missing.xfs" ),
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

	result = info_handle_free(
	          &handle,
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
	if( handle != NULL )
	{
		info_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_FSXFS_TEST_MEMORY )

/* Tests the info_handle_open_input function with a file that does not exist
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_open_missing_file(
     void )
{
	libcerror_error_t *error = NULL;
	info_handle_t *handle    = NULL;
	int result               = 0;
	int test_number          = 0;

	/* Let the allocations done while opening a file that does not exist fail
	 */
	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		result = info_handle_initialize(
		          &handle,
		          0,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open_input(
		          handle,
		          _SYSTEM_STRING( "tmp_fsxfs_test_missing.xfs" ),
		          &error );

		fsxfs_test_malloc_attempts_before_fail = -1;

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = info_handle_free(
		          &handle,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &handle,
		          0,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			info_handle_free(
			 &handle,
			 NULL );
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "handle",
			 handle );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		info_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#if defined( HAVE_FSXFS_TEST_MEMORY )

/* Tests the info_handle_file_entry_fprint_by_path function with failing allocations
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_info_handle_path_failures(
     void )
{
	FILE *output_stream              = NULL;
	info_handle_t *info_handle       = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int result                       = 0;

	int test_number                  = 0;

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

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_initialize(
	          &( info_handle->input_volume ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_open_file_io_handle(
	          info_handle->input_volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "tmp_fsxfs_test_tools_info_handle_path.log",
	                 FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	info_handle->notify_stream = output_stream;

	/* The stream buffer is allocated on the first write
	 */
	fprintf(
	 output_stream,
	 "\n" );

	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "/subdir" ),
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			break;
		}
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 output_stream );

	output_stream = NULL;

	remove(
	 "tmp_fsxfs_test_tools_info_handle_path.log" );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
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
	remove(
	 "tmp_fsxfs_test_tools_info_handle_path.log" );

	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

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
	 "digest_hash_copy_to_string",
	 fsxfs_test_tools_digest_hash_copy_to_string );

	FSXFS_TEST_RUN(
	 "info_handle_system_string_copy_from_64_bit_in_decimal",
	 fsxfs_test_tools_info_handle_copy_from_64_bit_in_decimal );

	FSXFS_TEST_RUN(
	 "info_handle_initialize",
	 fsxfs_test_tools_info_handle_initialize );

	FSXFS_TEST_RUN(
	 "info_handle_free",
	 fsxfs_test_tools_info_handle_free );

	FSXFS_TEST_RUN(
	 "info_handle_formatting",
	 fsxfs_test_tools_info_handle_formatting );

	FSXFS_TEST_RUN(
	 "info_handle_volume_and_entries",
	 fsxfs_test_tools_info_handle_volume_and_entries );

	FSXFS_TEST_RUN(
	 "info_handle_file_types",
	 fsxfs_test_tools_info_handle_file_types );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN(
	 "info_handle_function_failures",
	 fsxfs_test_tools_info_handle_function_failures );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	FSXFS_TEST_RUN(
	 "info_handle_volume_offset",
	 fsxfs_test_tools_info_handle_volume_offset );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN(
	 "info_handle_open_missing_file",
	 fsxfs_test_tools_info_handle_open_missing_file );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN(
	 "info_handle_path_failures",
	 fsxfs_test_tools_info_handle_path_failures );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
