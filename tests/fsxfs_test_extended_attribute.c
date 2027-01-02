/*
 * Library extended_attribute type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsxfs_test_data.h"
#include "fsxfs_test_functions.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_rwlock.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_attribute_values.h"
#include "../libfsxfs/libfsxfs_extended_attribute.h"
#include "../libfsxfs/libfsxfs_extent.h"
#include "../libfsxfs/libfsxfs_file_system.h"
#include "../libfsxfs/libfsxfs_inode.h"
#include "../libfsxfs/libfsxfs_io_handle.h"

#if !defined( LIBFSXFS_HAVE_BFIO )

LIBFSXFS_EXTERN \
int libfsxfs_volume_open_file_io_handle(
     libfsxfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsxfs_error_t **error );

#endif /* !defined( LIBFSXFS_HAVE_BFIO ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests libfsxfs_extended_attribute functions on an inline attribute value
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_extended_attribute_inline(
     void )
{
	uint8_t dummy_image[ 512 ];
	uint8_t read_buffer[ 16 ];
	uint8_t utf8_name[ 32 ];
	uint16_t utf16_name[ 32 ];

	libbfio_handle_t *file_io_handle                  = NULL;
	libcerror_error_t *error                          = NULL;
	libfsxfs_attribute_values_t *attribute_values     = NULL;
	libfsxfs_extended_attribute_t *extended_attribute = NULL;
	libfsxfs_extent_t *extent                         = NULL;
	libfsxfs_file_system_t *file_system               = NULL;
	libfsxfs_inode_t *inode                           = NULL;
	libfsxfs_io_handle_t *io_handle                   = NULL;
	off64_t extent_offset                             = 0;
	off64_t offset                                    = 0;
	size64_t extent_size                              = 0;
	size64_t size                                     = 0;
	size_t name_size                                  = 0;
	ssize_t read_count                                = 0;
	uint32_t extent_flags                             = 0;
	int entry_index                                   = 0;
	int number_of_extents                             = 0;
	int result                                        = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	libfsxfs_extended_attribute_t *mem_attribute      = NULL;
	int test_number                                   = 0;
#endif

	if( memory_set(
	     dummy_image,
	     0,
	     sizeof( dummy_image ) ) == NULL )
	{
		goto on_error;
	}
	result = libfsxfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size            = 512;
	io_handle->allocation_group_size = 16;

	result = libfsxfs_file_system_initialize(
	          &file_system,
	          64,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_initialize(
	          &inode,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &( inode->attributes_extents_array ),
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extent_initialize(
	          &extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	extent->logical_block_number  = 0;
	extent->physical_block_number = 2;
	extent->number_of_blocks      = 1;

	result = libcdata_array_append_entry(
	          inode->attributes_extents_array,
	          &entry_index,
	          (intptr_t *) extent,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attribute_values_initialize(
	          &attribute_values,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attribute_values_set_name(
	          attribute_values,
	          (const uint8_t *) "testattr",
	          8,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attribute_values_set_value_data(
	          attribute_values,
	          (const uint8_t *) "hello_xattr",
	          11,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          dummy_image,
	          sizeof( dummy_image ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extended_attribute_initialize(
	          &extended_attribute,
	          io_handle,
	          file_io_handle,
	          file_system,
	          inode,
	          attribute_values,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attribute",
	 extended_attribute );

	/* Test name getters
	 */
	result = libfsxfs_extended_attribute_get_utf8_name_size(
	          extended_attribute,
	          &name_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 14 );

	result = libfsxfs_extended_attribute_get_utf8_name(
	          extended_attribute,
	          utf8_name,
	          sizeof( utf8_name ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extended_attribute_get_utf16_name_size(
	          extended_attribute,
	          &name_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extended_attribute_get_utf16_name(
	          extended_attribute,
	          utf16_name,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test size, offset, seek, read, and extents
	 */
	result = libfsxfs_extended_attribute_get_size(
	          extended_attribute,
	          &size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 11 );

	read_count = libfsxfs_extended_attribute_read_buffer(
	              extended_attribute,
	              read_buffer,
	              11,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 11 );

	result = memory_compare(
	          read_buffer,
	          "hello_xattr",
	          11 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_extended_attribute_get_offset(
	          extended_attribute,
	          &offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 11 );

	offset = libfsxfs_extended_attribute_seek_offset(
	          extended_attribute,
	          6,
	          SEEK_SET,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 6 );

	read_count = libfsxfs_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              read_buffer,
	              5,
	              6,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 5 );

	result = memory_compare(
	          read_buffer,
	          "xattr",
	          5 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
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

	result = libfsxfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "extent_size",
	 extent_size,
	 (size64_t) 512 );

	/* Test error cases
	 */
	result = libfsxfs_extended_attribute_initialize(
	          NULL,
	          io_handle,
	          file_io_handle,
	          file_system,
	          inode,
	          attribute_values,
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

		result = libfsxfs_extended_attribute_initialize(
		          &mem_attribute,
		          io_handle,
		          file_io_handle,
		          file_system,
		          inode,
		          attribute_values,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( mem_attribute != NULL )
			{
				libfsxfs_extended_attribute_free(
				 &mem_attribute,
				 NULL );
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
	fsxfs_test_memset_attempts_before_fail = 0;

	result = libfsxfs_extended_attribute_initialize(
	          &mem_attribute,
	          io_handle,
	          file_io_handle,
	          file_system,
	          inode,
	          attribute_values,
	          &error );

	if( fsxfs_test_memset_attempts_before_fail != -1 )
	{
		fsxfs_test_memset_attempts_before_fail = -1;

		if( mem_attribute != NULL )
		{
			libfsxfs_extended_attribute_free(
			 &mem_attribute,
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

	result = libfsxfs_extended_attribute_get_utf8_name_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_utf8_name(
	          extended_attribute,
	          NULL,
	          sizeof( utf8_name ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_utf16_name_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_utf16_name(
	          extended_attribute,
	          NULL,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_initialize(
	          &extended_attribute,
	          io_handle,
	          file_io_handle,
	          file_system,
	          inode,
	          attribute_values,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_free(
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_utf8_name_size(
	          NULL,
	          &name_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_utf8_name(
	          NULL,
	          utf8_name,
	          sizeof( utf8_name ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_utf16_name_size(
	          NULL,
	          &name_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_utf16_name(
	          NULL,
	          utf16_name,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsxfs_extended_attribute_read_buffer(
	              NULL,
	              read_buffer,
	              11,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsxfs_extended_attribute_read_buffer(
	              extended_attribute,
	              NULL,
	              11,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsxfs_extended_attribute_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              5,
	              0,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfsxfs_extended_attribute_read_buffer_at_offset(
	              extended_attribute,
	              read_buffer,
	              5,
	              -1,
	              &error );

	FSXFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsxfs_extended_attribute_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfsxfs_extended_attribute_seek_offset(
	          extended_attribute,
	          -1,
	          SEEK_SET,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_offset(
	          NULL,
	          &offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_offset(
	          extended_attribute,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_size(
	          NULL,
	          &size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_size(
	          extended_attribute,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_number_of_extents(
	          NULL,
	          &number_of_extents,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_number_of_extents(
	          extended_attribute,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_extent_by_index(
	          NULL,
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

	result = libfsxfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          -1,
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

	result = libfsxfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          NULL,
	          &extent_size,
	          &extent_flags,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          NULL,
	          &extent_flags,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_extent_by_index(
	          extended_attribute,
	          0,
	          &extent_offset,
	          &extent_size,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsxfs_extended_attribute_free(
	          &extended_attribute,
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

	result = libfsxfs_attribute_values_free(
	          &attribute_values,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_inode_free(
	          &inode,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_file_system_free(
	          &file_system,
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
	if( extended_attribute != NULL )
	{
		libfsxfs_extended_attribute_free(
		 &extended_attribute,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( attribute_values != NULL )
	{
		libfsxfs_attribute_values_free(
		 &attribute_values,
		 NULL );
	}
	if( inode != NULL )
	{
		libfsxfs_inode_free(
		 &inode,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsxfs_file_system_free(
		 &file_system,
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

#if defined( HAVE_FSXFS_TEST_RWLOCK )

/* Calls an extended attribute function
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_extended_attribute_call_function(
     libfsxfs_extended_attribute_t *extended_attribute,
     int function_index,
     libcerror_error_t **error )
{
	uint16_t utf16_string[ 32 ];
	uint8_t utf8_string[ 32 ];

	off64_t value_offset  = 0;
	size64_t value_size64 = 0;
	size_t value_size     = 0;
	int result            = -1;

	switch( function_index )
	{
		case 0:
			result = libfsxfs_extended_attribute_get_utf8_name_size(
			          extended_attribute,
			          &value_size,
			          error );
			break;

		case 1:
			result = libfsxfs_extended_attribute_get_utf8_name(
			          extended_attribute,
			          utf8_string,
			          32,
			          error );
			break;

		case 2:
			result = libfsxfs_extended_attribute_get_utf16_name_size(
			          extended_attribute,
			          &value_size,
			          error );
			break;

		case 3:
			result = libfsxfs_extended_attribute_get_utf16_name(
			          extended_attribute,
			          utf16_string,
			          32,
			          error );
			break;

		case 4:
			result = (int) libfsxfs_extended_attribute_read_buffer(
			          extended_attribute,
			          utf8_string,
			          4,
			          error );
			break;

		case 5:
			result = (int) libfsxfs_extended_attribute_read_buffer_at_offset(
			          extended_attribute,
			          utf8_string,
			          4,
			          0,
			          error );
			break;

		case 6:
			result = (int) libfsxfs_extended_attribute_seek_offset(
			          extended_attribute,
			          1,
			          SEEK_SET,
			          error );
			break;

		case 7:
			result = libfsxfs_extended_attribute_get_offset(
			          extended_attribute,
			          &value_offset,
			          error );
			break;

		case 8:
			result = libfsxfs_extended_attribute_get_size(
			          extended_attribute,
			          &value_size64,
			          error );
			break;

		default:
			break;
	}
	return( result );
}

/* Tests the libfsxfs_extended_attribute functions with failing read/write locks
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_extended_attribute_lock_failures(
     void )
{
	libbfio_handle_t *file_io_handle                  = NULL;
	libcerror_error_t *error                          = NULL;
	libfsxfs_extended_attribute_t *extended_attribute = NULL;
	libfsxfs_file_entry_t *file_entry                 = NULL;
	libfsxfs_volume_t *volume                         = NULL;
	uint8_t *image_data                               = NULL;
	int *attempts_before_fail                         = NULL;
	size_t image_size                                 = 0;
	int failure_type                                  = 0;
	int function_index                                = 0;
	int result                                        = 0;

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

	result = libfsxfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
		for( function_index = 0;
		     function_index < 9;
		     function_index++ )
		{
			/* Call the function first so that the data stream is already created
			 */
			result = fsxfs_test_extended_attribute_call_function(
			          extended_attribute,
			          function_index,
			          &error );

			FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			*attempts_before_fail = 0;

			result = fsxfs_test_extended_attribute_call_function(
			          extended_attribute,
			          function_index,
			          &error );

			*attempts_before_fail = -1;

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

	result = libfsxfs_extended_attribute_free(
	          &extended_attribute,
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

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_extended_attribute functions with a value that cannot be read
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_extended_attribute_data_stream_errors(
     void )
{
	uint8_t buffer[ 16 ];

	libbfio_handle_t *file_io_handle                                    = NULL;
	libcerror_error_t *error                                            = NULL;
	libfsxfs_attribute_values_t *attribute_values                       = NULL;
	libfsxfs_extended_attribute_t *extended_attribute                   = NULL;
	libfsxfs_file_entry_t *file_entry                                   = NULL;
	libfsxfs_internal_extended_attribute_t *internal_extended_attribute = NULL;
	libfsxfs_volume_t *volume                                           = NULL;
	uint8_t *image_data                                                 = NULL;
	uint8_t *value_data                                                 = NULL;
	off64_t offset                                                      = 0;
	size64_t size                                                       = 0;
	size_t image_size                                                   = 0;
	ssize_t read_count                                                  = 0;
	int result                                                          = 0;

#if defined( HAVE_FSXFS_TEST_RWLOCK )
	off64_t extent_offset                                               = 0;
	size64_t extent_size                                                = 0;
	uint32_t extent_flags                                               = 0;
	int *attempts_before_fail                                           = NULL;
	int failure_type                                                    = 0;
	int number_of_extents                                               = 0;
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

	/* The data stream is created by the first seek or get offset
	 */
	result = libfsxfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	offset = libfsxfs_extended_attribute_seek_offset(
	          extended_attribute,
	          1,
	          SEEK_SET,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 1 );

	result = libfsxfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_extended_attribute_get_offset(
	          extended_attribute,
	          &offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	result = libfsxfs_extended_attribute_free(
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A value that is neither stored inline nor in extents cannot be read
	 */

	result = libfsxfs_file_entry_get_extended_attribute_by_index(
	          file_entry,
	          0,
	          &extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_extended_attribute = (libfsxfs_internal_extended_attribute_t *) extended_attribute;

	value_data = internal_extended_attribute->attribute_values->value_data;

	internal_extended_attribute->attribute_values->value_data = NULL;

	read_count = libfsxfs_extended_attribute_read_buffer(
	          extended_attribute,
	          buffer,
	          16,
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

	read_count = libfsxfs_extended_attribute_read_buffer_at_offset(
	          extended_attribute,
	          buffer,
	          16,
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

	offset = libfsxfs_extended_attribute_seek_offset(
	          extended_attribute,
	          0,
	          SEEK_SET,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsxfs_extended_attribute_get_offset(
	          extended_attribute,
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

	internal_extended_attribute->attribute_values->value_data = value_data;

	value_data = NULL;

	/* Test the internal function with a missing value or a data stream that is already set
	 */
	result = libfsxfs_internal_extended_attribute_get_data_stream(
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

	result = libfsxfs_internal_extended_attribute_get_data_stream(
	          internal_extended_attribute,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_internal_extended_attribute_get_data_stream(
	          internal_extended_attribute,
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

	attribute_values = internal_extended_attribute->attribute_values;

	internal_extended_attribute->attribute_values = NULL;

	result = libfsxfs_extended_attribute_get_size(
	          extended_attribute,
	          &size,
	          &error );

	internal_extended_attribute->attribute_values = attribute_values;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_RWLOCK )

	/* The number of extents and the extents of an inline value are not available,
	 * the locks are grabbed and released nevertheless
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
		*attempts_before_fail = 0;

		result = libfsxfs_extended_attribute_get_number_of_extents(
		          extended_attribute,
		          &number_of_extents,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "attempts_before_fail",
		 *attempts_before_fail,
		 -1 );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		*attempts_before_fail = 0;

		result = libfsxfs_extended_attribute_get_extent_by_index(
		          extended_attribute,
		          0,
		          &extent_offset,
		          &extent_size,
		          &extent_flags,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "attempts_before_fail",
		 *attempts_before_fail,
		 -1 );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

	result = libfsxfs_extended_attribute_free(
	          &extended_attribute,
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
	if( value_data != NULL )
	{
		internal_extended_attribute->attribute_values->value_data = value_data;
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
	 "libfsxfs_extended_attribute_inline",
	 fsxfs_test_extended_attribute_inline );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( HAVE_FSXFS_TEST_RWLOCK )

	FSXFS_TEST_RUN(
	 "libfsxfs_extended_attribute_lock_failures",
	 fsxfs_test_extended_attribute_lock_failures );

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	FSXFS_TEST_RUN(
	 "libfsxfs_extended_attribute_data_stream_errors",
	 fsxfs_test_extended_attribute_data_stream_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if ( defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) ) || defined( HAVE_FSXFS_TEST_RWLOCK )

on_error:
	return( EXIT_FAILURE );

#endif
}
