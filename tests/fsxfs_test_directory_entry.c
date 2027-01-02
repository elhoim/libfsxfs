/*
 * Library directory_entry type test program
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

#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_directory_entry.h"

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_directory_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_entry_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsxfs_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 1;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;
#endif

	/* Test regular cases
	 */
	result = libfsxfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_directory_entry_initialize(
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

	directory_entry = (libfsxfs_directory_entry_t *) 0x12345678UL;

	result = libfsxfs_directory_entry_initialize(
	          &directory_entry,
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

	directory_entry = NULL;

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsxfs_directory_entry_initialize with malloc failing
		 */
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libfsxfs_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
		/* Test libfsxfs_directory_entry_initialize with memset failing
		 */
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = libfsxfs_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libfsxfs_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
	if( directory_entry != NULL )
	{
		libfsxfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_directory_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_directory_entry_free(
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

/* Tests clone, getters, and string comparison on directory_entry
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_entry_clone_and_getters(
     void )
{
	uint8_t utf8_string[ 32 ];
	uint16_t utf16_string[ 32 ];
	uint16_t utf16_test[ 5 ] = { 't', 'e', 's', 't', 0 };

	libcerror_error_t *error                                = NULL;
	libfsxfs_directory_entry_t *cloned_directory_entry      = NULL;
	libfsxfs_directory_entry_t *directory_entry             = NULL;
	uint64_t inode_number                                   = 0;
	size_t string_size                                      = 0;
	int result                                              = 0;

	result = libfsxfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	directory_entry->inode_number = 65;
	directory_entry->name_size    = 4;
	directory_entry->name[ 0 ]    = 't';
	directory_entry->name[ 1 ]    = 'e';
	directory_entry->name[ 2 ]    = 's';
	directory_entry->name[ 3 ]    = 't';

	/* Test clone regular & NULL source
	 */
	result = libfsxfs_directory_entry_clone(
	          &cloned_directory_entry,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "cloned_directory_entry",
	 cloned_directory_entry );

	result = libfsxfs_directory_entry_clone(
	          &cloned_directory_entry,
	          directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "cloned_directory_entry",
	 cloned_directory_entry );

	/* Clone error cases
	 */
	result = libfsxfs_directory_entry_clone(
	          NULL,
	          directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_clone(
	          &cloned_directory_entry,
	          directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_free(
	          &cloned_directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSXFS_TEST_MEMORY )
	fsxfs_test_malloc_attempts_before_fail = 0;

	result = libfsxfs_directory_entry_clone(
	          &cloned_directory_entry,
	          directory_entry,
	          &error );

	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;

		if( cloned_directory_entry != NULL )
		{
			libfsxfs_directory_entry_free(
			 &cloned_directory_entry,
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
	fsxfs_test_memcpy_attempts_before_fail = 0;

	result = libfsxfs_directory_entry_clone(
	          &cloned_directory_entry,
	          directory_entry,
	          &error );

	if( fsxfs_test_memcpy_attempts_before_fail != -1 )
	{
		fsxfs_test_memcpy_attempts_before_fail = -1;

		if( cloned_directory_entry != NULL )
		{
			libfsxfs_directory_entry_free(
			 &cloned_directory_entry,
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

	/* Test getters & error cases
	 */
	result = libfsxfs_directory_entry_get_inode_number(
	          directory_entry,
	          &inode_number,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT64(
	 "inode_number",
	 inode_number,
	 (uint64_t) 65 );

	result = libfsxfs_directory_entry_get_inode_number(
	          NULL,
	          &inode_number,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_get_inode_number(
	          directory_entry,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_get_utf8_name_size(
	          directory_entry,
	          &string_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_entry_get_utf8_name(
	          directory_entry,
	          utf8_string,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_entry_get_utf16_name_size(
	          directory_entry,
	          &string_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_entry_get_utf16_name(
	          directory_entry,
	          utf16_string,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_entry_compare_with_utf8_string(
	          directory_entry,
	          (const uint8_t *) "test",
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_directory_entry_compare_with_utf16_string(
	          directory_entry,
	          utf16_test,
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* NULL argument errors for name & compare functions
	 */
	result = libfsxfs_directory_entry_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_get_utf8_name(
	          NULL,
	          utf8_string,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_get_utf16_name(
	          NULL,
	          utf16_string,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_compare_with_utf8_string(
	          NULL,
	          (const uint8_t *) "test",
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_compare_with_utf16_string(
	          NULL,
	          utf16_test,
	          4,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_directory_entry_free(
	          &directory_entry,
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
	if( cloned_directory_entry != NULL )
	{
		libfsxfs_directory_entry_free(
		 &cloned_directory_entry,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsxfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_directory_entry name size functions with an invalid name
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_directory_entry_invalid_name(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsxfs_directory_entry_t *directory_entry = NULL;
	size_t name_size                            = 0;
	int result                                  = 0;

	result = libfsxfs_directory_entry_initialize(
	          &directory_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The name is not a valid UTF-8 stream
	 */
	directory_entry->name[ 0 ] = 0xff;
	directory_entry->name[ 1 ] = 0xfe;
	directory_entry->name_size = 2;

	result = libfsxfs_directory_entry_get_utf8_name_size(
	          directory_entry,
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

	result = libfsxfs_directory_entry_get_utf16_name_size(
	          directory_entry,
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

	result = libfsxfs_directory_entry_free(
	          &directory_entry,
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
	if( directory_entry != NULL )
	{
		libfsxfs_directory_entry_free(
		 &directory_entry,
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
	 "libfsxfs_directory_entry_initialize",
	 fsxfs_test_directory_entry_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_directory_entry_free",
	 fsxfs_test_directory_entry_free );

	FSXFS_TEST_RUN(
	 "libfsxfs_directory_entry_clone_and_getters",
	 fsxfs_test_directory_entry_clone_and_getters );

	FSXFS_TEST_RUN(
	 "libfsxfs_directory_entry_invalid_name",
	 fsxfs_test_directory_entry_invalid_name );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

