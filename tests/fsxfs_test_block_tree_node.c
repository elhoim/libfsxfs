/*
 * Library block_tree_node type test program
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

#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_block_descriptor.h"
#include "../libfsxfs/libfsxfs_block_tree_node.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_block_tree_node_initialize and free functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_node_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsxfs_block_tree_node_t *block_tree_node = NULL;
	int result                                  = 0;

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          4096,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_block_tree_node_free(
	          &block_tree_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	/* Error cases
	 */
	result = libfsxfs_block_tree_node_initialize(
	          NULL,
	          0,
	          4096,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	block_tree_node = (libfsxfs_block_tree_node_t *) 0x12345678UL;

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          4096,
	          512,
	          &error );

	block_tree_node = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          -1,
	          4096,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          0,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          4096,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSXFS_TEST_MEMORY )
	fsxfs_test_malloc_attempts_before_fail = 0;

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          4096,
	          512,
	          &error );

	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;

		if( block_tree_node != NULL )
		{
			libfsxfs_block_tree_node_free(
			 &block_tree_node,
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
	fsxfs_test_malloc_attempts_before_fail = 1;

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          4096,
	          512,
	          &error );

	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;

		if( block_tree_node != NULL )
		{
			libfsxfs_block_tree_node_free(
			 &block_tree_node,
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

	result = libfsxfs_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          4096,
	          512,
	          &error );

	if( fsxfs_test_memset_attempts_before_fail != -1 )
	{
		fsxfs_test_memset_attempts_before_fail = -1;

		if( block_tree_node != NULL )
		{
			libfsxfs_block_tree_node_free(
			 &block_tree_node,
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

	result = libfsxfs_block_tree_node_free(
	          NULL,
	          NULL,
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
	if( block_tree_node != NULL )
	{
		libfsxfs_block_tree_node_free(
		 &block_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
		 NULL );
	}
	return( 0 );
}

/* Tests leaf and sub-node getters and setters
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_node_get_and_set(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfsxfs_block_descriptor_t *block_descriptor = NULL;
	libfsxfs_block_descriptor_t *found_descriptor = NULL;
	libfsxfs_block_tree_node_t *branch_node       = NULL;
	libfsxfs_block_tree_node_t *found_sub_node    = NULL;
	libfsxfs_block_tree_node_t *leaf_node         = NULL;
	off64_t block_offset                          = 0;
	int result                                    = 0;

	/* Create leaf node and set/get a descriptor
	 */
	result = libfsxfs_block_tree_node_initialize(
	          &leaf_node,
	          0,
	          4096,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	block_descriptor->block_number = 3;

	result = libfsxfs_block_tree_node_set_leaf_value_at_offset(
	          leaf_node,
	          1536,
	          block_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	block_descriptor = NULL;

	result = libfsxfs_block_tree_node_get_leaf_value_at_offset(
	          leaf_node,
	          1536,
	          &found_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "found_descriptor",
	 found_descriptor );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "found_descriptor->block_number",
	 found_descriptor->block_number,
	 (uint64_t) 3 );

	/* Create branch node (size > 256 * 512) and attach leaf_node
	 */
	result = libfsxfs_block_tree_node_initialize(
	          &branch_node,
	          0,
	          1024 * 1024,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          0,
	          leaf_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	leaf_node = NULL;

	result = libfsxfs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          0,
	          &found_sub_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "found_sub_node",
	 found_sub_node );

	/* Out-of-bounds offset and NULL argument error cases
	 */
	result = libfsxfs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          -1,
	          &found_sub_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_get_sub_node_at_offset(
	          NULL,
	          0,
	          &found_sub_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_get_sub_node_at_offset(
	          branch_node,
	          0,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_sub_node_at_offset(
	          NULL,
	          0,
	          found_sub_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          -1,
	          found_sub_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_sub_node_at_offset(
	          branch_node,
	          1024 * 1024,
	          found_sub_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_get_leaf_value_at_offset(
	          NULL,
	          0,
	          &found_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_get_leaf_value_at_offset(
	          found_sub_node,
	          -1,
	          &found_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_get_leaf_value_at_offset(
	          found_sub_node,
	          0,
	          NULL,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_get_leaf_value_at_offset(
	          found_sub_node,
	          0,
	          &found_descriptor,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_leaf_value_at_offset(
	          NULL,
	          0,
	          found_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_leaf_value_at_offset(
	          found_sub_node,
	          -1,
	          found_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_leaf_value_at_offset(
	          found_sub_node,
	          4096,
	          found_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Calling leaf ops on branch node and sub-node ops on leaf node
	 */
	result = libfsxfs_block_tree_node_get_sub_node_at_offset(
	          found_sub_node,
	          0,
	          &leaf_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_sub_node_at_offset(
	          found_sub_node,
	          0,
	          branch_node,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_get_leaf_value_at_offset(
	          branch_node,
	          0,
	          &found_descriptor,
	          &block_offset,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_set_leaf_value_at_offset(
	          branch_node,
	          0,
	          found_descriptor,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_block_tree_node_free(
	          &branch_node,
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
	if( block_descriptor != NULL )
	{
		libfsxfs_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	if( leaf_node != NULL )
	{
		libfsxfs_block_tree_node_free(
		 &leaf_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
		 NULL );
	}
	if( branch_node != NULL )
	{
		libfsxfs_block_tree_node_free(
		 &branch_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_block_descriptor_free,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_block_tree_node functions with indexes that are out of bounds
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_block_tree_node_index_bounds(
     void )
{
	libcerror_error_t *error                        = NULL;
	libfsxfs_block_descriptor_t *block_descriptor   = NULL;
	libfsxfs_block_tree_node_t *node                = NULL;
	libfsxfs_block_tree_node_t *sub_node            = NULL;
	off64_t block_offset                            = 0;
	int result                                      = 0;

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

	/* The sub node or leaf value index does not fit in an integer
	 */
	node->end_offset    = (off64_t) INT64_MAX;
	node->sub_node_size = 1;
	node->is_leaf_node  = 0;

	result = libfsxfs_block_tree_node_get_sub_node_at_offset(
	          node,
	          (off64_t) INT_MAX + 1,
	          &sub_node,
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

	result = libfsxfs_block_tree_node_set_sub_node_at_offset(
	          node,
	          (off64_t) INT_MAX + 1,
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

	result = libfsxfs_block_tree_node_get_leaf_value_at_offset(
	          node,
	          (off64_t) INT_MAX + 1,
	          &block_descriptor,
	          &block_offset,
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

	result = libfsxfs_block_tree_node_set_leaf_value_at_offset(
	          node,
	          (off64_t) INT_MAX + 1,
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

	result = libfsxfs_block_tree_node_free(
	          &node,
	          NULL,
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
		libfsxfs_block_tree_node_free(
		 &node,
		 NULL,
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
	 "libfsxfs_block_tree_node_initialize",
	 fsxfs_test_block_tree_node_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_block_tree_node_get_and_set",
	 fsxfs_test_block_tree_node_get_and_set );

	FSXFS_TEST_RUN(
	 "libfsxfs_block_tree_node_index_bounds",
	 fsxfs_test_block_tree_node_index_bounds );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
