/*
 * Library debug functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsxfs_test_functions.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_debug.h"
#include "../libfsxfs/libfsxfs_libfdatetime.h"
#include "../libfsxfs/libfsxfs_libfguid.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libfsxfs_debug_print_file_mode function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_file_mode(
     void )
{
	libfsxfs_debug_print_file_mode(
	 0x0000 );
	libfsxfs_debug_print_file_mode(
	 0x1fff );
	libfsxfs_debug_print_file_mode(
	 0x2000 );
	libfsxfs_debug_print_file_mode(
	 0x4000 );
	libfsxfs_debug_print_file_mode(
	 0x6000 );
	libfsxfs_debug_print_file_mode(
	 0x8000 );
	libfsxfs_debug_print_file_mode(
	 0xa000 );
	libfsxfs_debug_print_file_mode(
	 0xc000 );

	return( 1 );
}

/* Tests the libfsxfs_debug_print_feature_flags function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_feature_flags(
     void )
{
	libfsxfs_debug_print_feature_flags(
	 0x0000 );
	libfsxfs_debug_print_feature_flags(
	 0xfff0 );

	return( 1 );
}

/* Tests the libfsxfs_debug_print_secondary_feature_flags function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_secondary_feature_flags(
     void )
{
	libfsxfs_debug_print_secondary_feature_flags(
	 0x00000000UL );
	libfsxfs_debug_print_secondary_feature_flags(
	 0xffffffffUL );

	return( 1 );
}

/* Tests the libfsxfs_debug_print_read_only_compatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_read_only_compatible_features_flags(
     void )
{
	libfsxfs_debug_print_read_only_compatible_features_flags(
	 0x00000000UL );
	libfsxfs_debug_print_read_only_compatible_features_flags(
	 0xffffffffUL );

	return( 1 );
}

/* Tests the libfsxfs_debug_print_incompatible_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_incompatible_features_flags(
     void )
{
	libfsxfs_debug_print_incompatible_features_flags(
	 0x00000000UL );
	libfsxfs_debug_print_incompatible_features_flags(
	 0xffffffffUL );

	return( 1 );
}

/* Tests the libfsxfs_debug_print_fork_type function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_fork_type(
     void )
{
	const char *description = NULL;
	uint8_t fork_type       = 0;

	for( fork_type = 0;
	     fork_type < 6;
	     fork_type++ )
	{
		description = libfsxfs_debug_print_fork_type(
		               fork_type );

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "description",
		 description );
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libfsxfs_debug_print_posix_time_value function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_posix_time_value(
     void )
{
	uint8_t byte_stream[ 4 ] = { 0x60, 0x00, 0x00, 0x00 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_debug_print_posix_time_value(
	          "fsxfs_test_debug_print_posix_time_value",
	          "timestamp",
	          byte_stream,
	          4,
	          LIBFDATETIME_ENDIAN_BIG,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_debug_print_posix_time_value(
	          "fsxfs_test_debug_print_posix_time_value",
	          "timestamp",
	          NULL,
	          4,
	          LIBFDATETIME_ENDIAN_BIG,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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

/* Tests the libfsxfs_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_guid_value(
     void )
{
	uint8_t byte_stream[ 16 ] = {
		0xaa, 0xf0, 0xa2, 0xfc, 0x3b, 0x18, 0x47, 0xa6,
		0x8e, 0xce, 0x3d, 0x94, 0x3a, 0x9f, 0x12, 0x4d };

	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libfsxfs_debug_print_guid_value(
	          "fsxfs_test_debug_print_guid_value",
	          "identifier",
	          byte_stream,
	          16,
	          LIBFGUID_ENDIAN_BIG,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_debug_print_guid_value(
	          "fsxfs_test_debug_print_guid_value",
	          "identifier",
	          NULL,
	          16,
	          LIBFGUID_ENDIAN_BIG,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

/* Tests the libfsxfs_debug_print_utf8_string_value function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_utf8_string_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 'x', 'f', 's', '_', 't', 'e', 's', 't' };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_debug_print_utf8_string_value(
	          "fsxfs_test_debug_print_utf8_string_value",
	          "name",
	          byte_stream,
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test NULL byte stream (prints empty string and returns 1)
	 */
	result = libfsxfs_debug_print_utf8_string_value(
	          "fsxfs_test_debug_print_utf8_string_value",
	          "name",
	          NULL,
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases (byte_stream_size > SSIZE_MAX)
	 */
	result = libfsxfs_debug_print_utf8_string_value(
	          "fsxfs_test_debug_print_utf8_string_value",
	          "name",
	          byte_stream,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test libfsxfs_debug_print_utf8_string_value with malloc failing
	 */
	fsxfs_test_malloc_attempts_before_fail = 0;

	result = libfsxfs_debug_print_utf8_string_value(
	          "fsxfs_test_debug_print_utf8_string_value",
	          "name",
	          byte_stream,
	          8,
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

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsxfs_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ]               = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
	uint8_t buffer[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	/* Test regular cases
	 */
	result = libfsxfs_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_debug_print_read_offsets(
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

	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_file_mode",
	 fsxfs_test_debug_print_file_mode );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_feature_flags",
	 fsxfs_test_debug_print_feature_flags );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_secondary_feature_flags",
	 fsxfs_test_debug_print_secondary_feature_flags );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_read_only_compatible_features_flags",
	 fsxfs_test_debug_print_read_only_compatible_features_flags );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_incompatible_features_flags",
	 fsxfs_test_debug_print_incompatible_features_flags );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_fork_type",
	 fsxfs_test_debug_print_fork_type );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_posix_time_value",
	 fsxfs_test_debug_print_posix_time_value );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_guid_value",
	 fsxfs_test_debug_print_guid_value );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_utf8_string_value",
	 fsxfs_test_debug_print_utf8_string_value );

	FSXFS_TEST_RUN(
	 "libfsxfs_debug_print_read_offsets",
	 fsxfs_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */
}
