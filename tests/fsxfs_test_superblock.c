/*
 * Library superblock type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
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

#include "../libfsxfs/libfsxfs_superblock.h"

uint8_t fsxfs_test_superblock_data1[ 512 ] = {
	0x58, 0x46, 0x53, 0x42, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xaa, 0xf0, 0xa2, 0xfc, 0x3b, 0x18, 0x47, 0xa6, 0x8e, 0xce, 0x3d, 0x94, 0x3a, 0x9f, 0x12, 0x4d,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2b, 0x40,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2b, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2b, 0x42,
	0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x05, 0x58, 0xb4, 0xb5, 0x02, 0x00, 0x02, 0x00, 0x00, 0x08, 0x78, 0x66, 0x73, 0x5f,
	0x74, 0x65, 0x73, 0x74, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x09, 0x09, 0x03, 0x0c, 0x00, 0x00, 0x19,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x94, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x8a, 0x00, 0x00, 0x01, 0x8a,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00,
	0x26, 0xe1, 0xa5, 0xe0, 0x00, 0x00, 0x00, 0x04, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_superblock_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_superblock_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_superblock_t *superblock = NULL;
	int result                        = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libfsxfs_superblock_initialize(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "superblock",
	 superblock );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_superblock_free(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "superblock",
	 superblock );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_superblock_initialize(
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

	superblock = (libfsxfs_superblock_t *) 0x12345678UL;

	result = libfsxfs_superblock_initialize(
	          &superblock,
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

	superblock = NULL;

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsxfs_superblock_initialize with malloc failing
		 */
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_superblock_initialize(
		          &superblock,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( superblock != NULL )
			{
				libfsxfs_superblock_free(
				 &superblock,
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
			 "superblock",
			 superblock );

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
		/* Test libfsxfs_superblock_initialize with memset failing
		 */
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = libfsxfs_superblock_initialize(
		          &superblock,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( superblock != NULL )
			{
				libfsxfs_superblock_free(
				 &superblock,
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
			 "superblock",
			 superblock );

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
	if( superblock != NULL )
	{
		libfsxfs_superblock_free(
		 &superblock,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_superblock_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_superblock_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_superblock_free(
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

/* Tests the libfsxfs_superblock_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_superblock_read_data(
     void )
{
	uint8_t invalid_superblock_data[ 512 ];
	uint8_t utf8_label[ 16 ];
	uint16_t utf16_label[ 16 ];

	libcerror_error_t *error          = NULL;
	libfsxfs_superblock_t *superblock = NULL;
	size_t label_size                 = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfsxfs_superblock_initialize(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "superblock",
	 superblock );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsxfs_superblock_read_data(
	          superblock,
	          fsxfs_test_superblock_data1,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test UTF-8 and UTF-16 volume label getters on valid superblock
	 */
	result = libfsxfs_superblock_get_utf8_volume_label_size(
	          superblock,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_SIZE(
	 "label_size",
	 label_size,
	 (size_t) 9 );

	result = libfsxfs_superblock_get_utf8_volume_label(
	          superblock,
	          utf8_label,
	          16,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_superblock_get_utf16_volume_label_size(
	          superblock,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_SIZE(
	 "label_size",
	 label_size,
	 (size_t) 9 );

	result = libfsxfs_superblock_get_utf16_volume_label(
	          superblock,
	          utf16_label,
	          16,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test valid non-power-of-two allocation_group_size (5000) with agblklog == 13
	 */
	if( memory_copy(
	     invalid_superblock_data,
	     fsxfs_test_superblock_data1,
	     512 ) == NULL )
	{
		goto on_error;
	}

	byte_stream_copy_from_uint32_big_endian(
	 &( invalid_superblock_data[ 84 ] ),
	 5000 );

	invalid_superblock_data[ 124 ] = 13;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          invalid_superblock_data,
	          512,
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
	/* Test allocation_group_size_log2 too small for allocation_group_size (4096)
	 */
	if( memory_copy(
	     invalid_superblock_data,
	     fsxfs_test_superblock_data1,
	     512 ) == NULL )
	{
		goto on_error;
	}

	invalid_superblock_data[ 124 ] = 11;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          invalid_superblock_data,
	          512,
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

	/* Test allocation_group_size_log2 too large for allocation_group_size (4096)
	 */
	invalid_superblock_data[ 124 ] = 13;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          invalid_superblock_data,
	          512,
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

	/* Test allocation_group_size_log2 == 0 and == 32
	 */
	invalid_superblock_data[ 124 ] = 0;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          invalid_superblock_data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	invalid_superblock_data[ 124 ] = 32;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          invalid_superblock_data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_superblock_read_data(
	          NULL,
	          fsxfs_test_superblock_data1,
	          512,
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

	result = libfsxfs_superblock_read_data(
	          superblock,
	          NULL,
	          512,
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

	result = libfsxfs_superblock_read_data(
	          superblock,
	          fsxfs_test_superblock_data1,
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

	result = libfsxfs_superblock_read_data(
	          superblock,
	          fsxfs_test_superblock_data1,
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

	/* Clean up
	 */
	result = libfsxfs_superblock_free(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "superblock",
	 superblock );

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
	if( superblock != NULL )
	{
		libfsxfs_superblock_free(
		 &superblock,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_superblock_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_superblock_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsxfs_superblock_t *superblock = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfsxfs_superblock_initialize(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "superblock",
	 superblock );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize file IO handle
	 */
	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          fsxfs_test_superblock_data1,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsxfs_superblock_read_file_io_handle(
	          superblock,
	          file_io_handle,
	          0,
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
	result = libfsxfs_superblock_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libfsxfs_superblock_read_file_io_handle(
	          superblock,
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

	result = libfsxfs_superblock_read_file_io_handle(
	          superblock,
	          file_io_handle,
	          -1,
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

	/* Clean up file IO handle
	 */
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test data too small
	 */
	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          fsxfs_test_superblock_data1,
	          8,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_superblock_read_file_io_handle(
	          superblock,
	          file_io_handle,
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

	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsxfs_superblock_free(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "superblock",
	 superblock );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test clean up
	 */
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
	if( superblock != NULL )
	{
		libfsxfs_superblock_free(
		 &superblock,
		 NULL );
	}
	return( 0 );
}

/* Tests libfsxfs_superblock_read_data validation branches and label getters
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_superblock_read_data_variants(
     void )
{
	uint8_t data[ 512 ];
	uint8_t utf8_label[ 32 ];
	uint16_t utf16_label[ 32 ];

	libcerror_error_t *error          = NULL;
	libfsxfs_superblock_t *superblock = NULL;
	void *memcpy_result               = NULL;
	size_t label_size                 = 0;
	int result                        = 0;

	result = libfsxfs_superblock_initialize(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test versions 1, 2, 3, 4 (valid) and 6 (unsupported)
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Version 1 with feature_flags = 0
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 100 ] ),
	 0x0001 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Version 2 with feature_flags = 0x0010
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 100 ] ),
	 0x0012 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Version 3 with feature_flags = 0x0030
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 100 ] ),
	 0x0033 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Version 4
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 100 ] ),
	 0xb4b4 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Unsupported version 6
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 100 ] ),
	 0x0006 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported feature flag (0x0040) on v5
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 100 ] ),
	 0x0045 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported block_size = 256
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 4 ] ),
	 256 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported sector_size = 256
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 102 ] ),
	 256 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported inode_size = 128
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 104 ] ),
	 128 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Invalid directory_block_size_log2 = 32 and overflow = 25
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	data[ 192 ] = 32;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data[ 192 ] = 25;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Invalid allocation_group_size = 4
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 84 ] ),
	 4 );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Mismatch between allocation_group_size and log2
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	data[ 124 ] = 10;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Invalid number_of_inodes_per_block_log2 = 0 and mismatch
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	data[ 123 ] = 0;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data[ 123 ] = 4;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* v5 data_size too small (< sizeof(fsxfs_superblock_v5_t))
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          208,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported v5 incompatible_features_flags
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 216 ] ),
	 0x00000010UL );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported v5 journal_incompatible_features_flags
	 */
	memcpy_result = memory_copy(
	                 data,
	                 fsxfs_test_superblock_data1,
	                 512 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 220 ] ),
	 0x00000001UL );

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Valid v5 read followed by label getters + error cases
	 */
	result = libfsxfs_superblock_read_data(
	          superblock,
	          fsxfs_test_superblock_data1,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_superblock_get_utf8_volume_label_size(
	          superblock,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_superblock_get_utf8_volume_label(
	          superblock,
	          utf8_label,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_superblock_get_utf16_volume_label_size(
	          superblock,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_superblock_get_utf16_volume_label(
	          superblock,
	          utf16_label,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Label getter error cases
	 */
	result = libfsxfs_superblock_get_utf8_volume_label_size(
	          NULL,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_superblock_get_utf8_volume_label(
	          NULL,
	          utf8_label,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_superblock_get_utf16_volume_label_size(
	          NULL,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_superblock_get_utf16_volume_label(
	          NULL,
	          utf16_label,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_superblock_free(
	          &superblock,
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
	if( superblock != NULL )
	{
		libfsxfs_superblock_free(
		 &superblock,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_superblock_read_data function with too many relative inode number bits
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_superblock_relative_inode_bits(
     void )
{
	uint8_t data[ 512 ];

	libcerror_error_t *error          = NULL;
	libfsxfs_superblock_t *superblock = NULL;
	int result                        = 0;

	result = libfsxfs_superblock_initialize(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_copy(
	 data,
	 fsxfs_test_superblock_data1,
	 512 );

	/* The number of relative block number bits is 30 and the number of inodes
	 * per block log2 is 2, so that the number of relative inode number bits is 32
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 84 ] ),
	 0x40000000UL );

	data[ 124 ] = 30;

	/* inode size = 1024, number of inodes per block = 4 and its log2 = 2
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 104 ] ),
	 1024 );

	byte_stream_copy_from_uint16_big_endian(
	 &( data[ 106 ] ),
	 4 );

	data[ 122 ] = 10;
	data[ 123 ] = 2;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          data,
	          512,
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

	result = libfsxfs_superblock_free(
	          &superblock,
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
	if( superblock != NULL )
	{
		libfsxfs_superblock_free(
		 &superblock,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) && defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the libfsxfs_superblock_read_data function with a failing memory copy
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_superblock_copy_failure(
     void )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_superblock_t *superblock = NULL;
	int result                        = 0;

	result = libfsxfs_superblock_initialize(
	          &superblock,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsxfs_test_memcpy_attempts_before_fail = 0;

	result = libfsxfs_superblock_read_data(
	          superblock,
	          fsxfs_test_superblock_data1,
	          512,
	          &error );

	if( fsxfs_test_memcpy_attempts_before_fail != -1 )
	{
		fsxfs_test_memcpy_attempts_before_fail = -1;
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
	result = libfsxfs_superblock_free(
	          &superblock,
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
	if( superblock != NULL )
	{
		libfsxfs_superblock_free(
		 &superblock,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) && defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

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

	FSXFS_TEST_RUN(
	 "libfsxfs_superblock_initialize",
	 fsxfs_test_superblock_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_superblock_free",
	 fsxfs_test_superblock_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_superblock_read_data",
	 fsxfs_test_superblock_read_data );

	FSXFS_TEST_RUN(
	 "libfsxfs_superblock_read_file_io_handle",
	 fsxfs_test_superblock_read_file_io_handle );

	FSXFS_TEST_RUN(
	 "libfsxfs_superblock_read_data_variants",
	 fsxfs_test_superblock_read_data_variants );

	FSXFS_TEST_RUN(
	 "libfsxfs_superblock_relative_inode_bits",
	 fsxfs_test_superblock_relative_inode_bits );

#if defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	FSXFS_TEST_RUN(
	 "libfsxfs_superblock_copy_failure",
	 fsxfs_test_superblock_copy_failure );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

