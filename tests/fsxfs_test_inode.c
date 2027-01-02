/*
 * Library inode type test program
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

#include "../libfsxfs/libfsxfs_definitions.h"
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Helper to build a valid 256-byte v2 regular file inode with 1 extent
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_build_v2_data(
     uint8_t *inode_data,
     size_t inode_data_size )
{
	if( inode_data_size < 256 )
	{
		return( 0 );
	}
	if( memory_set(
	     inode_data,
	     0,
	     inode_data_size ) == NULL )
	{
		return( 0 );
	}
	/* Signature "IN"
	 */
	inode_data[ 0 ] = 'I';
	inode_data[ 1 ] = 'N';
	/* File mode: regular file 0100644 (0x81a4)
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 2 ] ),
	 0x81a4 );
	/* Format version = 2, fork_type = EXTENTS (2)
	 */
	inode_data[ 4 ] = 2;
	inode_data[ 5 ] = LIBFSXFS_FORK_TYPE_EXTENTS;
	/* Owner = 1000, group = 1001, links = 3
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 8 ] ),
	 1000 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 12 ] ),
	 1001 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 16 ] ),
	 3 );
	/* Access time (offset 32), modification time (40), change time (48)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 32 ] ),
	 1700000000 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 36 ] ),
	 123 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 40 ] ),
	 1700000010 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 44 ] ),
	 456 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 48 ] ),
	 1700000020 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 52 ] ),
	 789 );
	/* Data size = 1024 (offset 56), number_of_blocks = 2 (offset 64)
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 56 ] ),
	 (uint64_t) 1024 );
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 64 ] ),
	 (uint64_t) 2 );
	/* Number of data extents = 1 (offset 76)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 76 ] ),
	 1 );
	/* Number of attributes extents = 1 (offset 80), fork offset = 4 (32 bytes -> offset 132), fork type = EXTENTS
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 80 ] ),
	 1 );
	inode_data[ 82 ] = 4;
	inode_data[ 83 ] = LIBFSXFS_FORK_TYPE_EXTENTS;
	/* Data extent 0 at offset 100 (sizeof(fsxfs_inode_v2_t) = 100):
	 * logical=0, physical=4, blocks=2
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 100 + 8 ] ),
	 (uint64_t) ( ( (uint64_t) 4 << 21 ) | 2 ) );
	/* Attributes extent 0 at offset 132: logical=0, physical=8, blocks=1
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 132 + 8 ] ),
	 (uint64_t) ( ( (uint64_t) 8 << 21 ) | 1 ) );

	return( 1 );
}

/* Tests the libfsxfs_inode_initialize and libfsxfs_inode_free functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsxfs_inode_t *inode         = NULL;
	int result                      = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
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

	/* Test error cases
	 */
	result = libfsxfs_inode_initialize(
	          NULL,
	          256,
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

	result = libfsxfs_inode_initialize(
	          &inode,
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

	inode = (libfsxfs_inode_t *) 0x12345678UL;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	inode = NULL;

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

		result = libfsxfs_inode_initialize(
		          &inode,
		          256,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( inode != NULL )
			{
				libfsxfs_inode_free(
				 &inode,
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
			 "inode",
			 inode );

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

		result = libfsxfs_inode_initialize(
		          &inode,
		          256,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( inode != NULL )
			{
				libfsxfs_inode_free(
				 &inode,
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
			 "inode",
			 inode );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	result = libfsxfs_inode_free(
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
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
		 NULL );
	}
	return( 0 );
}

/* Tests libfsxfs_inode_read_data, read_file_io_handle, and all getters
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_read_and_getters(
     void )
{
	uint8_t inode_data[ 512 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_extent_t *extent        = NULL;
	libfsxfs_inode_t *inode          = NULL;
	libfsxfs_io_handle_t *io_handle  = NULL;
	uint64_t data_size               = 0;
	int64_t posix_time               = 0;
	uint32_t group_identifier        = 0;
	uint32_t major_device_number     = 0;
	uint32_t minor_device_number     = 0;
	uint32_t number_of_links         = 0;
	uint32_t owner_identifier        = 0;
	uint32_t device_identifier       = 0;
	uint16_t file_mode               = 0;
	int number_of_extents            = 0;
	int result                       = 0;

	result = fsxfs_test_inode_build_v2_data(
	          inode_data,
	          256 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version = 4;
	io_handle->block_size     = 512;
	io_handle->inode_size     = 256;

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          inode_data,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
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

	/* Test getters on v2 inode
	 */
	result = libfsxfs_inode_get_file_mode(
	          inode,
	          &file_mode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) 0x81a4 );

	result = libfsxfs_inode_get_owner_identifier(
	          inode,
	          &owner_identifier,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "owner_identifier",
	 owner_identifier,
	 (uint32_t) 1000 );

	result = libfsxfs_inode_get_group_identifier(
	          inode,
	          &group_identifier,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "group_identifier",
	 group_identifier,
	 (uint32_t) 1001 );

	result = libfsxfs_inode_get_number_of_links(
	          inode,
	          &number_of_links,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_links",
	 number_of_links,
	 (uint32_t) 3 );

	result = libfsxfs_inode_get_data_size(
	          inode,
	          &data_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 1024 );

	result = libfsxfs_inode_get_access_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "access_time",
	 posix_time,
	 (int64_t) 1700000000000000123LL );

	result = libfsxfs_inode_get_modification_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "modification_time",
	 posix_time,
	 (int64_t) 1700000010000000456LL );

	result = libfsxfs_inode_get_inode_change_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "inode_change_time",
	 posix_time,
	 (int64_t) 1700000020000000789LL );

	result = libfsxfs_inode_get_creation_time(
	          inode,
	          &posix_time,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_inode_get_device_identifier(
	          inode,
	          &device_identifier,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_inode_get_device_number(
	          inode,
	          &major_device_number,
	          &minor_device_number,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_inode_get_number_of_data_extents(
	          inode,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libfsxfs_inode_get_data_extent_by_index(
	          inode,
	          0,
	          &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	result = libfsxfs_inode_get_number_of_attributes_extents(
	          inode,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	extent = NULL;

	result = libfsxfs_inode_get_attributes_extent_by_index(
	          inode,
	          0,
	          &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extent",
	 extent );

	/* Test invalid signature error case
	 */
	inode_data[ 0 ] = 'X';

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          256,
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

	/* Test NULL argument error cases
	 */
	result = libfsxfs_inode_read_data(
	          NULL,
	          io_handle,
	          inode_data,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_file_mode(
	          NULL,
	          &file_mode,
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

	result = libfsxfs_inode_free(
	          &inode,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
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

/* Tests v1, v3 bigtime/nrext64 inodes and getter error paths
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_variants_and_errors(
     void )
{
	uint8_t inode_data[ 512 ];

	libcerror_error_t *error        = NULL;
	libfsxfs_extent_t *extent       = NULL;
	libfsxfs_inode_t *inode         = NULL;
	libfsxfs_io_handle_t *io_handle = NULL;
	void *memset_result             = NULL;
	size64_t data_size              = 0;
	int64_t posix_time              = 0;
	uint32_t value_32bit            = 0;
	uint32_t value_32bit_2          = 0;
	uint16_t value_16bit            = 0;
	int number_of_extents           = 0;
	int result                      = 0;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version = 5;
	io_handle->block_size     = 4096;
	io_handle->inode_size     = 512;

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test v1 inode with negative timestamps
	 */
	memset_result = memory_set(
	                 inode_data,
	                 0,
	                 sizeof( inode_data ) );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	inode_data[ 0 ] = 'I';
	inode_data[ 1 ] = 'N';
	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 2 ] ),
	 0x81a4 );
	inode_data[ 4 ] = 1;
	inode_data[ 5 ] = LIBFSXFS_FORK_TYPE_EXTENTS;
	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 6 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 32 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 40 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 48 ] ),
	 0xffffffffUL );

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test v3 inode with BIGTIME + HAS_64BIT_EXTENT_COUNTERS
	 */
	io_handle->incompatible_features_flags = LIBFSXFS_INCOMPATIBLE_FEATURES_FLAG_HAS_BIGTIME
	                                       | LIBFSXFS_INCOMPATIBLE_FEATURES_FLAG_HAS_64BIT_EXTENT_COUNTERS;

	memset_result = memory_set(
	                 inode_data,
	                 0,
	                 sizeof( inode_data ) );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	inode_data[ 0 ] = 'I';
	inode_data[ 1 ] = 'N';
	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 2 ] ),
	 0x81a4 );
	inode_data[ 4 ] = 3;
	inode_data[ 5 ] = LIBFSXFS_FORK_TYPE_EXTENTS;

	/* Bigtime timestamps: (1700000000 + 2147483648) * 1000000000
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 32 ] ),
	 3847483648000000000ULL );
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 40 ] ),
	 3847483648000000100ULL );
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 48 ] ),
	 3847483648000000200ULL );
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 144 ] ),
	 3847483648000000300ULL );

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test v3 inode data_size too small (< sizeof(fsxfs_inode_v3_t))
	 */
	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          120,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported format_version = 4
	 */
	inode_data[ 4 ] = 4;

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test invalid attributes_fork_offset out of bounds
	 */
	inode_data[ 4 ]  = 3;
	inode_data[ 82 ] = 200;

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test invalid inline data size out of bounds
	 */
	inode_data[ 82 ] = 0;
	inode_data[ 5 ]  = LIBFSXFS_FORK_TYPE_INLINE_DATA;
	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 56 ] ),
	 1000ULL );

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          inode_data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test NULL-argument error paths across all inode getters
	 */
	result = libfsxfs_inode_free(
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_modification_time(
	          NULL,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_modification_time(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_access_time(
	          NULL,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_access_time(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_inode_change_time(
	          NULL,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_inode_change_time(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_creation_time(
	          NULL,
	          &posix_time,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_creation_time(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_file_mode(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_number_of_links(
	          NULL,
	          &value_32bit,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_number_of_links(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_owner_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_owner_identifier(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_group_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_group_identifier(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_device_identifier(
	          NULL,
	          &value_32bit,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_device_identifier(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_device_number(
	          NULL,
	          &value_32bit,
	          &value_32bit_2,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_device_number(
	          inode,
	          NULL,
	          &value_32bit_2,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_device_number(
	          inode,
	          &value_32bit,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_data_size(
	          NULL,
	          &data_size,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_data_size(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_number_of_data_extents(
	          NULL,
	          &number_of_extents,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_number_of_data_extents(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_data_extent_by_index(
	          NULL,
	          0,
	          &extent,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_number_of_attributes_extents(
	          NULL,
	          &number_of_extents,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_number_of_attributes_extents(
	          inode,
	          NULL,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_inode_get_attributes_extent_by_index(
	          NULL,
	          0,
	          &extent,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	(void) value_16bit;

	result = libfsxfs_inode_free(
	          &inode,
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
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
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

/* Creates the data of a v2 inode with its data and attributes forks stored in B+ trees
 * and the leaf node block of the B+ trees
 */
void fsxfs_test_inode_build_btree_data(
      uint8_t *data )
{
	memory_set(
	 data,
	 0,
	 1024 );

	/* Inode: signature, file mode, format version, fork type = B+ tree
	 */
	data[ 0 ] = 'I';
	data[ 1 ] = 'N';
	data[ 2 ] = 0x81;
	data[ 3 ] = 0xa4;
	data[ 4 ] = 2;
	data[ 5 ] = LIBFSXFS_FORK_TYPE_BTREE;

	/* Data size = 1024, number of data extents = 1, number of attributes extents = 1,
	 * attributes fork offset = 25 x 8, attributes fork type = B+ tree
	 */
	data[ 62 ] = 0x04;
	data[ 79 ] = 1;
	data[ 81 ] = 1;
	data[ 82 ] = 25;
	data[ 83 ] = LIBFSXFS_FORK_TYPE_BTREE;

	/* Data fork root node: level = 1, number of records = 1, sub block number = 1
	 * The values are stored after space for 12 keys
	 */
	data[ 101 ] = 1;
	data[ 103 ] = 1;
	data[ 100 + 4 + ( 12 * 8 ) + 7 ] = 1;

	/* Attributes fork root node with space for 13 keys
	 */
	data[ 301 ] = 1;
	data[ 303 ] = 1;
	data[ 300 + 4 + ( 13 * 8 ) + 7 ] = 1;

	/* Leaf node at block 1: signature, level = 0, number of records = 1
	 */
	data[ 512 ] = 'B';
	data[ 513 ] = 'M';
	data[ 514 ] = 'A';
	data[ 515 ] = 'P';
	data[ 519 ] = 1;

	/* Extent: physical block number = 2, number of blocks = 2
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( data[ 512 + 24 + 8 ] ),
	 ( (uint64_t) 2 << 21 ) | 2 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests reading an inode with data and attributes forks stored in B+ trees
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_btree_forks(
     void )
{
	uint8_t data[ 1024 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_inode_t *inode          = NULL;
	libfsxfs_io_handle_t *io_handle  = NULL;
	int number_of_extents            = 0;
	int result                       = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int *attempts_before_fail        = NULL;
	int failure_type                 = 0;
	int test_number                  = 0;
#endif

	fsxfs_test_inode_build_btree_data(
	 data );

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->inode_size                           = 512;
	io_handle->allocation_group_size                = 4096;
	io_handle->number_of_relative_block_number_bits = 31;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsxfs_inode_read_file_io_handle(
	          NULL,
	          io_handle,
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

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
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

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
	          file_io_handle,
	          1024,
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

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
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

	io_handle->block_size = 512;

	/* The inode signature is not supported
	 */
	data[ 0 ] = 'X';

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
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

	data[ 0 ] = 'I';

	/* Test regular case
	 */
	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_get_number_of_data_extents(
	          inode,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libfsxfs_inode_get_number_of_attributes_extents(
	          inode,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 1 );

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The leaf node signature of the attributes fork B+ tree is not supported
	 */
	data[ 300 + 4 + ( 13 * 8 ) + 7 ] = 0;

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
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

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data[ 300 + 4 + ( 13 * 8 ) + 7 ] = 1;

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( failure_type = 0;
	     failure_type < FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS;
	     failure_type++ )
	{
		attempts_before_fail = fsxfs_test_memory_get_attempts_before_fail(
		                        failure_type );

		for( test_number = 0;
		     test_number < 128;
		     test_number++ )
		{
			result = libfsxfs_inode_initialize(
			          &inode,
			          512,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*attempts_before_fail = test_number;

			result = libfsxfs_inode_read_file_io_handle(
			          inode,
			          io_handle,
			          file_io_handle,
			          0,
			          &error );

			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;

				test_number = 128;

				FSXFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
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
			result = libfsxfs_inode_free(
			          &inode,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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

/* Tests the libfsxfs_inode_read_data function with big time values and invalid arguments
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_time_values(
     void )
{
	uint8_t data[ 512 ];

	int time_offsets[ 4 ]           = { 32, 40, 48, 144 };

	libcerror_error_t *error        = NULL;
	libfsxfs_inode_t *inode         = NULL;
	libfsxfs_io_handle_t *io_handle = NULL;
	int result                      = 0;
	int time_index                  = 0;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version              = 5;
	io_handle->incompatible_features_flags = LIBFSXFS_INCOMPATIBLE_FEATURES_FLAG_HAS_BIGTIME;

	memory_set(
	 data,
	 0,
	 512 );

	data[ 0 ] = 'I';
	data[ 1 ] = 'N';
	data[ 2 ] = 0x81;
	data[ 3 ] = 0xa4;
	data[ 4 ] = 3;
	data[ 5 ] = LIBFSXFS_FORK_TYPE_EXTENTS;

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A big time value of 0 is 2147483648 seconds before the POSIX epoch
	 */
	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "inode->access_time",
	 inode->access_time,
	 (int64_t) -2147483648LL * 1000000000 );

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test the access, modification, inode change and creation time values
	 * that do not fit in a number of nanoseconds
	 */
	for( time_index = 0;
	     time_index < 4;
	     time_index++ )
	{
		memory_set(
		 &( data[ time_offsets[ time_index ] ] ),
		 0xff,
		 8 );

		result = libfsxfs_inode_initialize(
		          &inode,
		          512,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsxfs_inode_read_data(
		          inode,
		          io_handle,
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

		result = libfsxfs_inode_free(
		          &inode,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_set(
		 &( data[ time_offsets[ time_index ] ] ),
		 0,
		 8 );
	}

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libfsxfs_inode_read_data(
	          inode,
	          NULL,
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

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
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

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          data,
	          8,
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

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          data,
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

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          data,
	          100,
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

	result = libfsxfs_inode_read_data(
	          NULL,
	          io_handle,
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

	result = libfsxfs_inode_free(
	          &inode,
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
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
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

/* Tests the libfsxfs_inode read functions with values at their limits
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_inode_limits(
     void )
{
	uint8_t data[ 1024 ];

	int time_offsets[ 4 ]            = { 32, 40, 48, 144 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_inode_t *inode          = NULL;
	libfsxfs_io_handle_t *io_handle  = NULL;
	int result                       = 0;
	int time_index                   = 0;

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version              = 5;
	io_handle->incompatible_features_flags = LIBFSXFS_INCOMPATIBLE_FEATURES_FLAG_HAS_BIGTIME;

	memory_set(
	 data,
	 0,
	 512 );

	data[ 0 ] = 'I';
	data[ 1 ] = 'N';
	data[ 2 ] = 0x81;
	data[ 3 ] = 0xa4;
	data[ 4 ] = 3;
	data[ 5 ] = LIBFSXFS_FORK_TYPE_EXTENTS;

	/* The number of seconds fits in a number of nanoseconds but not with the
	 * fraction added
	 */
	for( time_index = 0;
	     time_index < 4;
	     time_index++ )
	{
		byte_stream_copy_from_uint64_big_endian(
		 &( data[ time_offsets[ time_index ] ] ),
		 ( (uint64_t) ( 9223372036ULL + 2147483648ULL ) * 1000000000 ) + 999999999 );

		result = libfsxfs_inode_initialize(
		          &inode,
		          512,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsxfs_inode_read_data(
		          inode,
		          io_handle,
		          data,
		          512,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libfsxfs_inode_free(
		          &inode,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_set(
		 &( data[ time_offsets[ time_index ] ] ),
		 0,
		 8 );
	}
	/* A creation time before the POSIX epoch: -2 seconds
	 */
	io_handle->incompatible_features_flags = 0;

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 144 ] ),
	 0xfffffffeUL );

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_read_data(
	          inode,
	          io_handle,
	          data,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "inode->creation_time",
	 inode->creation_time,
	 (int64_t) -2000000000 );

	result = libfsxfs_inode_free(
	          &inode,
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

	/* The attributes fork is too small for the number of attributes extents
	 */

	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version                       = 4;
	io_handle->block_size                           = 512;
	io_handle->inode_size                           = 512;
	io_handle->allocation_group_size                = 4096;
	io_handle->number_of_relative_block_number_bits = 31;

	fsxfs_test_inode_build_btree_data(
	 data );

	data[ 81 ] = 100;
	data[ 83 ] = LIBFSXFS_FORK_TYPE_EXTENTS;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_initialize(
	          &inode,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_read_file_io_handle(
	          inode,
	          io_handle,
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

	result = libfsxfs_inode_free(
	          &inode,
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
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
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
	 "libfsxfs_inode_initialize",
	 fsxfs_test_inode_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_read_and_getters",
	 fsxfs_test_inode_read_and_getters );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_variants_and_errors",
	 fsxfs_test_inode_variants_and_errors );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_btree_forks",
	 fsxfs_test_inode_btree_forks );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_time_values",
	 fsxfs_test_inode_time_values );

	FSXFS_TEST_RUN(
	 "libfsxfs_inode_limits",
	 fsxfs_test_inode_limits );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
