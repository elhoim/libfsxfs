/*
 * Library inode_btree type test program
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
#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_inode_btree.h"
#include "../libfsxfs/libfsxfs_inode_information.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_inode_btree_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_btree_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libfsxfs_inode_btree_t *inode_btree = NULL;
	int result                          = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 1;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	/* Test regular cases
	 */
	result = libfsxfs_inode_btree_initialize(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "inode_btree",
	 inode_btree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_inode_btree_free(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "inode_btree",
	 inode_btree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_inode_btree_initialize(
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

	inode_btree = (libfsxfs_inode_btree_t *) 0x12345678UL;

	result = libfsxfs_inode_btree_initialize(
	          &inode_btree,
	          &error );

	inode_btree = NULL;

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
		/* Test libfsxfs_inode_btree_initialize with malloc failing
		 */
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_inode_btree_initialize(
		          &inode_btree,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( inode_btree != NULL )
			{
				libfsxfs_inode_btree_free(
				 &inode_btree,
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
			 "inode_btree",
			 inode_btree );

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
		/* Test libfsxfs_inode_btree_initialize with memset failing
		 */
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = libfsxfs_inode_btree_initialize(
		          &inode_btree,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( inode_btree != NULL )
			{
				libfsxfs_inode_btree_free(
				 &inode_btree,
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
			 "inode_btree",
			 inode_btree );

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
	if( inode_btree != NULL )
	{
		libfsxfs_inode_btree_free(
		 &inode_btree,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_inode_btree_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_btree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_inode_btree_free(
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

/* Tests libfsxfs_inode_btree_get_inode_by_number and integer safety
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_btree_get_inode_by_number(
     void )
{
	uint8_t block_data[ 512 ];

	libbfio_handle_t *file_io_handle                = NULL;
	libcerror_error_t *error                        = NULL;
	libfsxfs_inode_btree_t *inode_btree             = NULL;
	libfsxfs_inode_information_t *inode_information = NULL;
	libfsxfs_io_handle_t *io_handle                 = NULL;
	off64_t file_offset                             = 0;
	int entry_index                                 = 0;
	int result                                      = 0;

	/* Build a 512-byte IABT leaf node at block 0 with 1 record covering inodes 64..127
	 */
	if( memory_set(
	     block_data,
	     0,
	     sizeof( block_data ) ) == NULL )
	{
		goto on_error;
	}

	block_data[ 0 ] = 'I';
	block_data[ 1 ] = 'A';
	block_data[ 2 ] = 'B';
	block_data[ 3 ] = 'T';
	/* level = 0, number_of_records = 1
	 */
	block_data[ 6 ] = 0x00;
	block_data[ 7 ] = 0x01;
	/* prev/next = 0xffffffff
	 */
	if( memory_set(
	     &( block_data[ 8 ] ),
	     0xff,
	     8 ) == NULL )
	{
		goto on_error;
	}
	/* Record 0 at offset 16 (16 bytes): inode_number = 64
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( block_data[ 16 ] ),
	 64 );

	result = libfsxfs_inode_btree_initialize(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_information_initialize(
	          &inode_information,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode_information->inode_btree_root_block_number = 0;

	result = libcdata_array_append_entry(
	          inode_btree->inode_information_array,
	          &entry_index,
	          (intptr_t *) inode_information,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode_information = NULL;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 4096;
	io_handle->inode_size                           = 256;
	io_handle->number_of_relative_inode_number_bits = 31;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          sizeof( block_data ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Valid lookup with number_of_relative_inode_number_bits == 31
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          66,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "file_offset",
	 (int64_t) file_offset,
	 (int64_t) ( 66 * 256 ) );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Lookup for non-existent inode returns 0
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          200,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test large absolute_inode_number whose AG index has bit 31 set (negative if int)
	 */
	io_handle->number_of_relative_inode_number_bits = 15;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          (uint64_t) 0x80000000ULL << 15,
	          &file_offset,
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

	/* Test AG index exceeding UINT32_MAX (would truncate to 0 if cast to int!)
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          ( (uint64_t) 0x100000000ULL << 15 ) | 66,
	          &file_offset,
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

	/* Test invalid number_of_relative_inode_number_bits > 31
	 */
	io_handle->number_of_relative_inode_number_bits = 32;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          66,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_io_handle_free(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_btree_free(
	          &inode_btree,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( inode_information != NULL )
	{
		libfsxfs_inode_information_free(
		 &inode_information,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsxfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( inode_btree != NULL )
	{
		libfsxfs_inode_btree_free(
		 &inode_btree,
		 NULL );
	}
	return( 0 );
}

/* Tests 2-level IABT branch node traversal and error cases
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_btree_branch_node(
     void )
{
	uint8_t blocks[ 1536 ];

	libbfio_handle_t *file_io_handle                = NULL;
	libcerror_error_t *error                        = NULL;
	libfsxfs_inode_btree_t *inode_btree             = NULL;
	libfsxfs_inode_information_t *inode_information = NULL;
	libfsxfs_io_handle_t *io_handle                 = NULL;
	void *memset_result                             = NULL;
	off64_t file_offset                             = 0;
	int entry_index                                 = 0;
	int result                                      = 0;

	/* Block 0 (offset 0, 512 bytes): IABT branch node (level = 1, num_records = 2)
	 *   Max key/value pairs in (512 - 16) = 496 bytes => 496 / 8 = 62 pairs.
	 *   Keys at offset 16 (4 bytes each): key[0] = 64, key[1] = 192
	 *   Pointers at offset 16 + 62*4 = 264 (4 bytes each): ptr[0] = 1, ptr[1] = 2
	 * Block 1 (offset 512): IABT leaf node (level = 0, num_records = 1, startino = 64)
	 * Block 2 (offset 1024): IABT leaf node (level = 0, num_records = 1, startino = 192)
	 */
	memset_result = memory_set(
	                 blocks,
	                 0,
	                 sizeof( blocks ) );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Branch node at block 0
	 */
	blocks[ 0 ] = 'I';
	blocks[ 1 ] = 'A';
	blocks[ 2 ] = 'B';
	blocks[ 3 ] = 'T';
	byte_stream_copy_from_uint16_big_endian(
	 &( blocks[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint16_big_endian(
	 &( blocks[ 6 ] ),
	 2 );
	memset_result = memory_set(
	                 &( blocks[ 8 ] ),
	                 0xff,
	                 8 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_big_endian(
	 &( blocks[ 16 ] ),
	 64 );
	byte_stream_copy_from_uint32_big_endian(
	 &( blocks[ 20 ] ),
	 192 );
	byte_stream_copy_from_uint32_big_endian(
	 &( blocks[ 16 + 62 * 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_big_endian(
	 &( blocks[ 16 + 62 * 4 + 4 ] ),
	 2 );

	/* Leaf node 1 at block 1 (offset 512): startino = 64
	 */
	blocks[ 512 + 0 ] = 'I';
	blocks[ 512 + 1 ] = 'A';
	blocks[ 512 + 2 ] = 'B';
	blocks[ 512 + 3 ] = 'T';
	byte_stream_copy_from_uint16_big_endian(
	 &( blocks[ 512 + 6 ] ),
	 1 );
	memset_result = memory_set(
	                 &( blocks[ 512 + 8 ] ),
	                 0xff,
	                 8 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );
	byte_stream_copy_from_uint32_big_endian(
	 &( blocks[ 512 + 16 ] ),
	 64 );

	/* Leaf node 2 at block 2 (offset 1024): startino = 192
	 */
	blocks[ 1024 + 0 ] = 'I';
	blocks[ 1024 + 1 ] = 'A';
	blocks[ 1024 + 2 ] = 'B';
	blocks[ 1024 + 3 ] = 'T';
	byte_stream_copy_from_uint16_big_endian(
	 &( blocks[ 1024 + 6 ] ),
	 1 );
	memset_result = memory_set(
	                 &( blocks[ 1024 + 8 ] ),
	                 0xff,
	                 8 );
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );
	byte_stream_copy_from_uint32_big_endian(
	 &( blocks[ 1024 + 16 ] ),
	 192 );

	result = libfsxfs_inode_btree_initialize(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_information_initialize(
	          &inode_information,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode_information->inode_btree_root_block_number = 0;

	result = libcdata_array_append_entry(
	          inode_btree->inode_information_array,
	          &entry_index,
	          (intptr_t *) inode_information,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inode_information = NULL;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->allocation_group_size                = 4096;
	io_handle->inode_size                           = 256;
	io_handle->number_of_relative_inode_number_bits = 15;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          blocks,
	          sizeof( blocks ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Lookup inode in first leaf (65)
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          65,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "file_offset",
	 (int64_t) file_offset,
	 (int64_t) ( 65 * 256 ) );

	/* Lookup inode in second leaf (195)
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          195,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "file_offset",
	 (int64_t) file_offset,
	 (int64_t) ( 195 * 256 ) );

	/* Lookup inode below first key (10 -> returns 0)
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          10,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Lookup inode between leaves (150 -> returns 0)
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          150,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          NULL,
	          io_handle,
	          file_io_handle,
	          65,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          NULL,
	          file_io_handle,
	          65,
	          &file_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          65,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_btree_read_inode_information(
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_btree_get_inode_from_branch_node(
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          1,
	          blocks,
	          496,
	          65,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_btree_get_inode_from_branch_node(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          0,
	          1,
	          NULL,
	          496,
	          65,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_btree_get_inode_from_branch_node(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          0,
	          1,
	          blocks,
	          496,
	          65,
	          LIBFSXFS_MAXIMUM_RECURSION_DEPTH + 1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = fsxfs_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_io_handle_free(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_btree_free(
	          &inode_btree,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( inode_information != NULL )
	{
		libfsxfs_inode_information_free(
		 &inode_information,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsxfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( inode_btree != NULL )
	{
		libfsxfs_inode_btree_free(
		 &inode_btree,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_inode_btree get functions with values that are out of bounds
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_btree_out_of_bounds(
     void )
{
	uint8_t data[ 64 ];

	libcerror_error_t *error            = NULL;
	libfsxfs_inode_btree_t *inode_btree = NULL;
	libfsxfs_io_handle_t *io_handle     = NULL;
	off64_t file_offset                 = 0;
	int result                          = 0;

	memory_set(
	 data,
	 0,
	 64 );

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_btree_initialize(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size                           = 4096;
	io_handle->inode_size                           = 512;
	io_handle->allocation_group_size                = 16;
	io_handle->number_of_relative_inode_number_bits = 7;

	result = libfsxfs_inode_btree_get_inode_from_leaf_node(
	          NULL,
	          1,
	          data,
	          64,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_leaf_node(
	          inode_btree,
	          1,
	          NULL,
	          64,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_leaf_node(
	          inode_btree,
	          1,
	          data,
	          0,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_leaf_node(
	          inode_btree,
	          1,
	          data,
	          (size_t) SSIZE_MAX + 1,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_leaf_node(
	          inode_btree,
	          5,
	          data,
	          64,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_node(
	          NULL,
	          io_handle,
	          NULL,
	          0,
	          2,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_node(
	          inode_btree,
	          NULL,
	          NULL,
	          0,
	          2,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_node(
	          inode_btree,
	          io_handle,
	          NULL,
	          0,
	          2,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_node(
	          inode_btree,
	          io_handle,
	          NULL,
	          0,
	          2,
	          64,
	          LIBFSXFS_MAXIMUM_RECURSION_DEPTH + 1,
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

	result = libfsxfs_inode_btree_get_inode_from_node(
	          inode_btree,
	          io_handle,
	          NULL,
	          (uint64_t) INT64_MAX,
	          2,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_node(
	          inode_btree,
	          io_handle,
	          NULL,
	          0,
	          (uint64_t) INT64_MAX,
	          64,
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

	io_handle->block_size = 0;

	result = libfsxfs_inode_btree_get_inode_from_node(
	          inode_btree,
	          io_handle,
	          NULL,
	          0,
	          2,
	          64,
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

	io_handle->block_size = 4096;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          NULL,
	          io_handle,
	          NULL,
	          64,
	          &file_offset,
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

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          NULL,
	          NULL,
	          64,
	          &file_offset,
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

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          NULL,
	          64,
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

	io_handle->allocation_group_size = 0;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          NULL,
	          64,
	          &file_offset,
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

	io_handle->allocation_group_size = 16;

	io_handle->block_size = 0;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          NULL,
	          64,
	          &file_offset,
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

	io_handle->block_size = 4096;

	io_handle->inode_size = 0;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          NULL,
	          64,
	          &file_offset,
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

	io_handle->inode_size = 512;

	io_handle->number_of_relative_inode_number_bits = 32;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          NULL,
	          64,
	          &file_offset,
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

	io_handle->number_of_relative_inode_number_bits = 7;

	/* There is no inode information of the allocation group
	 */
	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          NULL,
	          64,
	          &file_offset,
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

	result = libfsxfs_inode_btree_free(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_io_handle_free(
	          &io_handle,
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
	if( inode_btree != NULL )
	{
		libfsxfs_inode_btree_free(
		 &inode_btree,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsxfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_inode_btree get functions with damaged nodes and missing values
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_btree_damaged(
     void )
{
	uint8_t data[ 1024 ];

	libbfio_handle_t *file_io_handle                = NULL;
	libcerror_error_t *error                        = NULL;
	libfsxfs_inode_btree_t *inode_btree             = NULL;
	libfsxfs_inode_information_t *inode_information = NULL;
	libfsxfs_io_handle_t *io_handle                 = NULL;
	off64_t file_offset                             = 0;
	int array_index                                 = 0;
	int entry_index                                 = 0;
	int result                                      = 0;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_btree_initialize(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->inode_size                           = 512;
	io_handle->allocation_group_size                = 16;
	io_handle->number_of_relative_inode_number_bits = 7;

	memory_set(
	 data,
	 0,
	 1024 );

	/* Branch node: signature, level = 1, number of records = 1, sub block number = 1
	 */
	data[ 0 ] = 'I';
	data[ 1 ] = 'A';
	data[ 2 ] = 'B';
	data[ 3 ] = 'T';
	data[ 5 ] = 1;
	data[ 7 ] = 1;

	data[ 16 + ( 62 * 4 ) + 3 ] = 1;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The sub node block has an unsupported signature
	 */
	result = libfsxfs_inode_btree_get_inode_from_node(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          0,
	          0,
	          64,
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

	/* The records data size or number of records is out of bounds
	 */
	result = libfsxfs_inode_btree_get_inode_from_branch_node(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          0,
	          1,
	          data,
	          0,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_branch_node(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          0,
	          1,
	          data,
	          (size_t) SSIZE_MAX + 1,
	          64,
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

	result = libfsxfs_inode_btree_get_inode_from_branch_node(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          0,
	          100,
	          data,
	          64,
	          64,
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

	/* The allocation group index is out of bounds
	 */
	for( entry_index = 0;
	     entry_index < 3;
	     entry_index++ )
	{
		result = libfsxfs_inode_information_initialize(
		          &inode_information,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_append_entry(
		          inode_btree->inode_information_array,
		          &array_index,
		          (intptr_t *) inode_information,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		inode_information = NULL;
	}
	io_handle->block_size            = 0x80000000UL;
	io_handle->allocation_group_size = 0x80000000UL;

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          (uint64_t) 2 << 7,
	          &file_offset,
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

	io_handle->block_size            = 512;
	io_handle->allocation_group_size = 16;

	result = libcdata_array_empty(
	          inode_btree->inode_information_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_inode_information_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The inode information array contains an entry without a value
	 */
	result = libcdata_array_resize(
	          inode_btree->inode_information_array,
	          1,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          64,
	          &file_offset,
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

	/* The inode information array is missing
	 */
	result = libcdata_array_free(
	          &( inode_btree->inode_information_array ),
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_btree_get_inode_by_number(
	          inode_btree,
	          io_handle,
	          file_io_handle,
	          64,
	          &file_offset,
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

	result = libcdata_array_initialize(
	          &( inode_btree->inode_information_array ),
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_btree_free(
	          &inode_btree,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_io_handle_free(
	          &io_handle,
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
	if( inode_information != NULL )
	{
		libfsxfs_inode_information_free(
		 &inode_information,
		 NULL );
	}
	if( inode_btree != NULL )
	{
		libfsxfs_inode_btree_free(
		 &inode_btree,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsxfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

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

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_btree_initialize",
	 fsxfs_test_inode_btree_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_btree_free",
	 fsxfs_test_inode_btree_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_btree_get_inode_by_number",
	 fsxfs_test_inode_btree_get_inode_by_number );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_btree_branch_node",
	 fsxfs_test_inode_btree_branch_node );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_btree_out_of_bounds",
	 fsxfs_test_inode_btree_out_of_bounds );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_btree_damaged",
	 fsxfs_test_inode_btree_damaged );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
