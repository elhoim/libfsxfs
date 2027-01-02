/*
 * Library block_tree type test program
 *
 * Copyright (C) 2021-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "../libfsxfs/libfsxfs_block_tree_node.h"
#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_block_descriptor.h"
#include "../libfsxfs/libfsxfs_block_tree.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_block_tree_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_block_tree_t *block_tree = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfsxfs_block_tree_initialize(
	          &block_tree,
	          65536,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree",
	 block_tree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_block_tree_free(
	          &block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "block_tree",
	 block_tree );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_block_tree_initialize(
	          NULL,
	          65536,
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

	block_tree = (libfsxfs_block_tree_t *) 0x12345678UL;

	result = libfsxfs_block_tree_initialize(
	          &block_tree,
	          65536,
	          512,
	          &error );

	block_tree = NULL;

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
	if( block_tree != NULL )
	{
		libfsxfs_block_tree_free(
		 &block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_block_tree_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libfsxfs_block_tree_free(
	          NULL,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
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

/* Tests block descriptor insertion, lookup, and duplicate detection
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_check_if_block_first_read(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsxfs_block_descriptor_t *block_descriptor          = NULL;
	libfsxfs_block_descriptor_t *existing_block_descriptor = NULL;
	libfsxfs_block_tree_t *block_tree                      = NULL;
	libfsxfs_block_tree_t *error_block_tree                = NULL;
	libfsxfs_block_tree_node_t *leaf_block_tree_node       = NULL;
	off64_t block_offset                                   = 0;
	int leaf_value_index                                   = 0;
	int result                                             = 0;

	/* Use a multi-level tree (size > 256 * leaf_value_size)
	 */
	result = libfsxfs_block_tree_initialize(
	          &block_tree,
	          1024 * 1024,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Lookup before insert returns 0
	 */
	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* First read of block 2 at offset 1024 succeeds
	 */
	result = libfsxfs_block_tree_check_if_block_first_read(
	          block_tree,
	          2,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Lookup after insert returns 1
	 */
	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptor",
	 block_descriptor );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "block_descriptor->block_number",
	 block_descriptor->block_number,
	 (uint64_t) 2 );

	/* Second read at same offset fails (-1)
	 */
	result = libfsxfs_block_tree_check_if_block_first_read(
	          block_tree,
	          2,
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

	/* Error cases for get_block_descriptor_by_offset
	 */
	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          NULL,
	          1024,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          NULL,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Error cases
	 */
	result = libfsxfs_block_tree_initialize(
	          NULL,
	          4096,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_initialize(
	          &error_block_tree,
	          0,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_initialize(
	          &error_block_tree,
	          4096,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	error_block_tree = (libfsxfs_block_tree_t *) 0x12345678UL;

	result = libfsxfs_block_tree_initialize(
	          &error_block_tree,
	          4096,
	          512,
	          &error );

	error_block_tree = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )
	fsxfs_test_malloc_attempts_before_fail = 0;

	result = libfsxfs_block_tree_initialize(
	          &error_block_tree,
	          4096,
	          512,
	          &error );

	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;

		if( error_block_tree != NULL )
		{
			libfsxfs_block_tree_free(
			 &error_block_tree,
			 NULL,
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
	fsxfs_test_memset_attempts_before_fail = 0;

	result = libfsxfs_block_tree_initialize(
	          &error_block_tree,
	          4096,
	          512,
	          &error );

	if( fsxfs_test_memset_attempts_before_fail != -1 )
	{
		fsxfs_test_memset_attempts_before_fail = -1;

		if( error_block_tree != NULL )
		{
			libfsxfs_block_tree_free(
			 &error_block_tree,
			 NULL,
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

	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          &block_descriptor,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          NULL,
	          1024,
	          &block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          NULL,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_check_if_block_first_read(
	          NULL,
	          2,
	          1024,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_insert_block_descriptor_by_offset(
	          NULL,
	          1024,
	          block_descriptor,
	          &leaf_value_index,
	          &leaf_block_tree_node,
	          &existing_block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_insert_block_descriptor_by_offset(
	          block_tree,
	          -1,
	          NULL,
	          &leaf_value_index,
	          &leaf_block_tree_node,
	          &existing_block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_insert_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          NULL,
	          NULL,
	          &leaf_block_tree_node,
	          &existing_block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_insert_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          NULL,
	          &leaf_value_index,
	          NULL,
	          &existing_block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_insert_block_descriptor_by_offset(
	          block_tree,
	          1024,
	          NULL,
	          &leaf_value_index,
	          &leaf_block_tree_node,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_free(
	          &block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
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
	if( block_tree != NULL )
	{
		libfsxfs_block_tree_free(
		 &block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Value free function that fails
 * Returns -1
 */
int fsxfs_test_block_tree_failing_value_free(
     intptr_t **value FSXFS_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( value )

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
	 "fsxfs_test_block_tree_failing_value_free: unable to free value." );

	return( -1 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_block_tree functions with failing memory and value free functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_failures(
     void )
{
	libcdata_array_t *sub_nodes_array                          = NULL;
	libcerror_error_t *error                                   = NULL;
	libfsxfs_block_descriptor_t *block_descriptor              = NULL;
	libfsxfs_block_descriptor_t *existing_block_descriptor     = NULL;
	libfsxfs_block_tree_node_t *leaf_node                      = NULL;
	libfsxfs_block_tree_node_t *node                           = NULL;
	libfsxfs_block_tree_t *block_tree                          = NULL;
	off64_t block_offset                                       = 0;
	int leaf_value_index                                       = 0;
	int result                                                 = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int *attempts_before_fail       = NULL;
	int failure_type                = 0;
	int test_number                 = 0;
#endif

	result = libfsxfs_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( failure_type = 0;
	     failure_type < FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS;
	     failure_type++ )
	{
		attempts_before_fail = fsxfs_test_memory_get_attempts_before_fail(
		                        failure_type );

		for( test_number = 0;
		     test_number < 64;
		     test_number++ )
		{
			result = libfsxfs_block_tree_initialize(
			          &block_tree,
			          1048576,
			          1,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*attempts_before_fail = test_number;

			result = libfsxfs_block_tree_insert_block_descriptor_by_offset(
			          block_tree,
			          0,
			          block_descriptor,
			          &leaf_value_index,
			          &leaf_node,
			          &existing_block_descriptor,
			          &error );

			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;

				test_number = 64;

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
			result = libfsxfs_block_tree_free(
			          &block_tree,
			          NULL,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	/* Looking up an offset without a block descriptor
	 */
	result = libfsxfs_block_tree_initialize(
	          &block_tree,
	          1048576,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_block_tree_get_block_descriptor_by_offset(
	          block_tree,
	          0,
	          &existing_block_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_block_tree_insert_block_descriptor_by_offset(
	          block_tree,
	          0,
	          block_descriptor,
	          &leaf_value_index,
	          &leaf_node,
	          &existing_block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The value free function fails
	 */
	result = libfsxfs_block_tree_free(
	          &block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &fsxfs_test_block_tree_failing_value_free,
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

	/* The sub nodes array is missing
	 */
	result = libfsxfs_block_tree_node_initialize(
	          &node,
	          0,
	          1024,
	          1,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	sub_nodes_array = node->sub_nodes_array;

	node->sub_nodes_array = NULL;
	node->is_leaf_node    = 0;

	result = libfsxfs_block_tree_node_set_sub_node_at_offset(
	          node,
	          0,
	          node,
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

	node->is_leaf_node = 1;

	result = libfsxfs_block_tree_node_set_leaf_value_at_offset(
	          node,
	          0,
	          block_descriptor,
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

	node->sub_nodes_array = sub_nodes_array;

	result = libfsxfs_block_tree_node_free(
	          &node,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_block_descriptor_free(
	          &block_descriptor,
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
	if( node != NULL )
	{
		if( node->sub_nodes_array == NULL )
		{
			node->sub_nodes_array = sub_nodes_array;
		}
		libfsxfs_block_tree_node_free(
		 &node,
		 NULL,
		 NULL );
	}
	if( block_tree != NULL )
	{
		libfsxfs_block_tree_free(
		 &block_tree,
		 NULL,
		 NULL );
	}
	if( block_descriptor != NULL )
	{
		libfsxfs_block_descriptor_free(
		 &block_descriptor,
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
	 "libfsxfs_block_tree_initialize",
	 fsxfs_test_block_tree_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_block_tree_free",
	 fsxfs_test_block_tree_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_block_tree_check_if_block_first_read",
	 fsxfs_test_block_tree_check_if_block_first_read );

	FSXFS_TEST_RUN(
	 "libfsxfs_block_tree_failures",
	 fsxfs_test_block_tree_failures );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
