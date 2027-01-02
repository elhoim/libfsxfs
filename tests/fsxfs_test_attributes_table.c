/*
 * Library attributes_table type test program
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

#include "fsxfs_test_libcdata.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_attribute_values.h"
#include "../libfsxfs/libfsxfs_attributes_table.h"

uint8_t fsxfs_test_attributes_table_data1[ 51 ] = {
	0x00, 0x33, 0x01, 0x00, 0x07, 0x25, 0x04, 0x73, 0x65, 0x6c, 0x69, 0x6e, 0x75, 0x78, 0x75, 0x6e,
	0x63, 0x6f, 0x6e, 0x66, 0x69, 0x6e, 0x65, 0x64, 0x5f, 0x75, 0x3a, 0x6f, 0x62, 0x6a, 0x65, 0x63,
	0x74, 0x5f, 0x72, 0x3a, 0x75, 0x6e, 0x6c, 0x61, 0x62, 0x65, 0x6c, 0x65, 0x64, 0x5f, 0x74, 0x3a,
	0x73, 0x30, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_attributes_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_table_initialize(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfsxfs_attributes_table_t *attributes_table = NULL;
	int result                                    = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 1;
	int number_of_memset_fail_tests               = 1;
	int test_number                               = 0;
#endif

	/* Test regular cases
	 */
	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes_table",
	 attributes_table );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "attributes_table",
	 attributes_table );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_attributes_table_initialize(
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

	attributes_table = (libfsxfs_attributes_table_t *) 0x12345678UL;

	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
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

	attributes_table = NULL;

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsxfs_attributes_table_initialize with malloc failing
		 */
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_attributes_table_initialize(
		          &attributes_table,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( attributes_table != NULL )
			{
				libfsxfs_attributes_table_free(
				 &attributes_table,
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
			 "attributes_table",
			 attributes_table );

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
		/* Test libfsxfs_attributes_table_initialize with memset failing
		 */
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = libfsxfs_attributes_table_initialize(
		          &attributes_table,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( attributes_table != NULL )
			{
				libfsxfs_attributes_table_free(
				 &attributes_table,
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
			 "attributes_table",
			 attributes_table );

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
	if( attributes_table != NULL )
	{
		libfsxfs_attributes_table_free(
		 &attributes_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_attributes_table_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_attributes_table_free(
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

/* Tests the libfsxfs_attributes_table_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_table_read_data(
     void )
{
	libcdata_array_t *extended_attributes_array   = NULL;
	libcerror_error_t *error                      = NULL;
	libfsxfs_attributes_table_t *attributes_table = NULL;
	int result                                    = 0;

	/* Initialize test
	 */
	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "attributes_table",
	 attributes_table );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          fsxfs_test_attributes_table_data1,
	          51,
	          extended_attributes_array,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_attributes_table_read_data(
	          NULL,
	          fsxfs_test_attributes_table_data1,
	          51,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          NULL,
	          6,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          fsxfs_test_attributes_table_data1,
	          (size_t) SSIZE_MAX + 1,
	          extended_attributes_array,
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

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          fsxfs_test_attributes_table_data1,
	          0,
	          extended_attributes_array,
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
	result = libcdata_array_free(
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "extended_attributes_array",
	 extended_attributes_array );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "attributes_table",
	 attributes_table );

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
	if( extended_attributes_array != NULL )
	{
		libcdata_array_free(
		 &extended_attributes_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
		 NULL );
	}
	if( attributes_table != NULL )
	{
		libfsxfs_attributes_table_free(
		 &attributes_table,
		 NULL );
	}
	return( 0 );
}

/* Tests libfsxfs_attributes_table_read_data error paths and malloc fail
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_table_read_data_errors(
     void )
{
	uint8_t bad_data[ 16 ] = { 0x00, 0x10, 0x01, 0x00, 0x40, 0x05, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	libcdata_array_t *extended_attributes_array   = NULL;
	libcerror_error_t *error                      = NULL;
	libfsxfs_attributes_table_t *attributes_table = NULL;
	int result                                    = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int test_number                               = 0;
#endif

	result = libcdata_array_initialize(
	          &extended_attributes_array,
	          0,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Header already set error
	 */
	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          fsxfs_test_attributes_table_data1,
	          51,
	          extended_attributes_array,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          fsxfs_test_attributes_table_data1,
	          51,
	          extended_attributes_array,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Name size out of bounds
	 */
	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          bad_data,
	          16,
	          extended_attributes_array,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Value size out of bounds
	 */
	bad_data[ 4 ] = 2;
	bad_data[ 5 ] = 0x40;

	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          bad_data,
	          16,
	          extended_attributes_array,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Header data_size > buffer data_size
	 */
	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          fsxfs_test_attributes_table_data1,
	          10,
	          extended_attributes_array,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Entry offset out of bounds (header data_size = 4, count = 1)
	 */
	bad_data[ 1 ] = 4;
	bad_data[ 2 ] = 1;

	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          bad_data,
	          4,
	          extended_attributes_array,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );
	libcerror_error_free(
	 &error );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSXFS_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		result = libfsxfs_attributes_table_initialize(
		          &attributes_table,
		          &error );
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_attributes_table_read_data(
		          attributes_table,
		          fsxfs_test_attributes_table_data1,
		          51,
		          extended_attributes_array,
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
		result = libfsxfs_attributes_table_free(
		          &attributes_table,
		          &error );
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	result = libcdata_array_free(
	          &extended_attributes_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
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
	if( extended_attributes_array != NULL )
	{
		libcdata_array_free(
		 &extended_attributes_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
		 NULL );
	}
	if( attributes_table != NULL )
	{
		libfsxfs_attributes_table_free(
		 &attributes_table,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_attributes_table_read_data function with invalid values
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_table_read_data_bounds(
     void )
{
	uint8_t data[ 16 ] = {
		0, 16, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	libcdata_array_t *entries_array                 = NULL;
	libcerror_error_t *error                        = NULL;
	libfsxfs_attributes_table_t *attributes_table   = NULL;
	int result                                      = 0;

	result = libcdata_array_initialize(
	          &entries_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          NULL,
	          16,
	          entries_array,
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

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          data,
	          1,
	          entries_array,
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

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          data,
	          (size_t) SSIZE_MAX + 1,
	          entries_array,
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

	/* The size in the header is too small for the header
	 */
	data[ 1 ] = 2;

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          data,
	          16,
	          entries_array,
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

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &entries_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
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
	if( attributes_table != NULL )
	{
		libfsxfs_attributes_table_free(
		 &attributes_table,
		 NULL );
	}
	if( entries_array != NULL )
	{
		libcdata_array_free(
		 &entries_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_attributes_table_read_data function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_attributes_table_read_data_failures(
     void )
{
	/* Data size = 12, number of entries = 1, entry: name "a" and value "bc"
	 */
	uint8_t data[ 16 ] = {
		0x00, 0x0c, 0x01, 0x00, 0x01, 0x02, 0x00, 'a', 'b', 'c', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libcdata_array_t *entries_array               = NULL;
	libcerror_error_t *error                      = NULL;
	libfsxfs_attributes_table_t *attributes_table = NULL;
	int number_of_entries                         = 0;
	int result                                    = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int *attempts_before_fail       = NULL;
	int failure_type                = 0;
	int test_number                 = 0;
#endif

	result = libcdata_array_initialize(
	          &entries_array,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The data is too small for the header or for an entry
	 */
	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          data,
	          3,
	          entries_array,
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

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data[ 1 ] = 5;

	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          data,
	          5,
	          entries_array,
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

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data[ 1 ] = 12;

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
			result = libfsxfs_attributes_table_initialize(
			          &attributes_table,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*attempts_before_fail = test_number;

			result = libfsxfs_attributes_table_read_data(
			          attributes_table,
			          data,
			          16,
			          entries_array,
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
			result = libfsxfs_attributes_table_free(
			          &attributes_table,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_array_empty(
			          entries_array,
			          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	/* An attribute flagged as incomplete is ignored
	 */
	data[ 6 ] = 0x08;

	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          data,
	          16,
	          entries_array,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          entries_array,
	          &number_of_entries,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The extended attributes array is missing
	 */
	data[ 6 ] = 0;

	result = libfsxfs_attributes_table_initialize(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_attributes_table_read_data(
	          attributes_table,
	          data,
	          16,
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

	result = libfsxfs_attributes_table_free(
	          &attributes_table,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &entries_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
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
	if( attributes_table != NULL )
	{
		libfsxfs_attributes_table_free(
		 &attributes_table,
		 NULL );
	}
	if( entries_array != NULL )
	{
		libcdata_array_free(
		 &entries_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsxfs_attribute_values_free,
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
	 "libfsxfs_attributes_table_initialize",
	 fsxfs_test_attributes_table_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_table_free",
	 fsxfs_test_attributes_table_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_table_read_data",
	 fsxfs_test_attributes_table_read_data );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_table_read_data_errors",
	 fsxfs_test_attributes_table_read_data_errors );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_table_read_data_bounds",
	 fsxfs_test_attributes_table_read_data_bounds );

	FSXFS_TEST_RUN(
	 "libfsxfs_attributes_table_read_data_failures",
	 fsxfs_test_attributes_table_read_data_failures );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

