/*
 * Library volume type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsxfs_test_data.h"
#include "fsxfs_test_functions.h"
#include "fsxfs_test_getopt.h"
#include "fsxfs_test_libbfio.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_libfsxfs.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_rwlock.h"
#include "fsxfs_test_unused.h"

#include "../libfsxfs/libfsxfs_volume.h"

#if !defined( LIBFSXFS_HAVE_BFIO )

LIBFSXFS_EXTERN \
int libfsxfs_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSXFS_EXTERN \
int libfsxfs_volume_open_file_io_handle(
     libfsxfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsxfs_error_t **error );

#endif /* !defined( LIBFSXFS_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsxfs_test_volume generate verbose output
#define FSXFS_TEST_VOLUME_VERBOSE
 */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_open_source(
     libfsxfs_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsxfs_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libfsxfs_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libfsxfs_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libfsxfs_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_close_source(
     libfsxfs_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "fsxfs_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libfsxfs_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libfsxfs_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfsxfs_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsxfs_volume_t *volume       = NULL;
	int result                      = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_initialize(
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

	volume = (libfsxfs_volume_t *) 0x12345678UL;

	result = libfsxfs_volume_initialize(
	          &volume,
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

	volume = NULL;

#if defined( HAVE_FSXFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsxfs_volume_initialize with malloc failing
		 */
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_volume_initialize(
		          &volume,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsxfs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
		/* Test libfsxfs_volume_initialize with memset failing
		 */
		fsxfs_test_memset_attempts_before_fail = test_number;

		result = libfsxfs_volume_initialize(
		          &volume,
		          &error );

		if( fsxfs_test_memset_attempts_before_fail != -1 )
		{
			fsxfs_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsxfs_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_volume_free(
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

/* Tests the libfsxfs_volume_open function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfsxfs_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fsxfs_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsxfs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSXFS_OPEN_READ,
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
	result = libfsxfs_volume_open(
	          NULL,
	          narrow_source,
	          LIBFSXFS_OPEN_READ,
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

	result = libfsxfs_volume_open(
	          volume,
	          NULL,
	          LIBFSXFS_OPEN_READ,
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

	result = libfsxfs_volume_open(
	          volume,
	          narrow_source,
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

	/* Test open when already opened
	 */
	result = libfsxfs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSXFS_OPEN_READ,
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
	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsxfs_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libfsxfs_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = fsxfs_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsxfs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSXFS_OPEN_READ,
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
	result = libfsxfs_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBFSXFS_OPEN_READ,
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

	result = libfsxfs_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSXFS_OPEN_READ,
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

	result = libfsxfs_volume_open_wide(
	          volume,
	          wide_source,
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

	/* Test open when already opened
	 */
	result = libfsxfs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSXFS_OPEN_READ,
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
	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsxfs_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

        FSXFS_TEST_ASSERT_IS_NOT_NULL(
         "source",
         source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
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

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        FSXFS_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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
	result = libfsxfs_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSXFS_OPEN_READ,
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

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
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

	/* Test open when already opened
	 */
	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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
	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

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
	return( 0 );
}

/* Tests the libfsxfs_volume_close function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsxfs_volume_close(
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

/* Tests the libfsxfs_volume_open and libfsxfs_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libfsxfs_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsxfs_volume_open_wide(
	          volume,
	          source,
	          LIBFSXFS_OPEN_READ,
	          &error );
#else
	result = libfsxfs_volume_open(
	          volume,
	          source,
	          LIBFSXFS_OPEN_READ,
	          &error );
#endif

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_volume_close(
	          volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsxfs_volume_open_wide(
	          volume,
	          source,
	          LIBFSXFS_OPEN_READ,
	          &error );
#else
	result = libfsxfs_volume_open(
	          volume,
	          source,
	          LIBFSXFS_OPEN_READ,
	          &error );
#endif

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_volume_close(
	          volume,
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
	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_signal_abort(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_signal_abort(
	          volume,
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
	result = libfsxfs_volume_signal_abort(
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

/* Tests the libfsxfs_volume_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_format_version(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint8_t format_version   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_format_version(
	          volume,
	          &format_version,
	          &error );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_format_version(
	          NULL,
	          &format_version,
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

	result = libfsxfs_volume_get_format_version(
	          volume,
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

/* Tests the libfsxfs_volume_get_features_flags function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_features_flags(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error                     = NULL;
	uint32_t compatible_features_flags           = 0;
	uint32_t incompatible_features_flags         = 0;
	uint32_t journal_incompatible_features_flags = 0;
	uint32_t read_only_compatible_features_flags = 0;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_features_flags(
	          volume,
	          &compatible_features_flags,
	          &read_only_compatible_features_flags,
	          &incompatible_features_flags,
	          &journal_incompatible_features_flags,
	          &error );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_features_flags(
	          NULL,
	          &compatible_features_flags,
	          &read_only_compatible_features_flags,
	          &incompatible_features_flags,
	          &journal_incompatible_features_flags,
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

	result = libfsxfs_volume_get_features_flags(
	          volume,
	          NULL,
	          &read_only_compatible_features_flags,
	          &incompatible_features_flags,
	          &journal_incompatible_features_flags,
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

	result = libfsxfs_volume_get_features_flags(
	          volume,
	          &compatible_features_flags,
	          NULL,
	          &incompatible_features_flags,
	          &journal_incompatible_features_flags,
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

	result = libfsxfs_volume_get_features_flags(
	          volume,
	          &compatible_features_flags,
	          &read_only_compatible_features_flags,
	          NULL,
	          &journal_incompatible_features_flags,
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

	result = libfsxfs_volume_get_features_flags(
	          volume,
	          &compatible_features_flags,
	          &read_only_compatible_features_flags,
	          &incompatible_features_flags,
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

/* Tests the libfsxfs_volume_get_utf8_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_utf8_label_size(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf8_label_size   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_utf8_label_size(
	          volume,
	          &utf8_label_size,
	          &error );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_utf8_label_size(
	          NULL,
	          &utf8_label_size,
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

	result = libfsxfs_volume_get_utf8_label_size(
	          volume,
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

/* Tests the libfsxfs_volume_get_utf8_label function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_utf8_label(
     libfsxfs_volume_t *volume )
{
	uint8_t utf8_label[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_utf8_label(
	          NULL,
	          utf8_label,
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

	result = libfsxfs_volume_get_utf8_label(
	          volume,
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

	result = libfsxfs_volume_get_utf8_label(
	          volume,
	          utf8_label,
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

	result = libfsxfs_volume_get_utf8_label(
	          volume,
	          utf8_label,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsxfs_volume_get_utf16_label_size function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_utf16_label_size(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf16_label_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_utf16_label_size(
	          volume,
	          &utf16_label_size,
	          &error );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_utf16_label_size(
	          NULL,
	          &utf16_label_size,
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

	result = libfsxfs_volume_get_utf16_label_size(
	          volume,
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

/* Tests the libfsxfs_volume_get_utf16_label function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_utf16_label(
     libfsxfs_volume_t *volume )
{
	uint16_t utf16_label[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          512,
	          &error );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_utf16_label(
	          NULL,
	          utf16_label,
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

	result = libfsxfs_volume_get_utf16_label(
	          volume,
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

	result = libfsxfs_volume_get_utf16_label(
	          volume,
	          utf16_label,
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

	result = libfsxfs_volume_get_utf16_label(
	          volume,
	          utf16_label,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsxfs_volume_get_root_directory function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_root_directory(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error              = NULL;
	libfsxfs_file_entry_t *root_directory = 0;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "root_directory",
	 root_directory );

	result = libfsxfs_file_entry_free(
	          &root_directory,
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
	result = libfsxfs_volume_get_root_directory(
	          NULL,
	          &root_directory,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_root_directory(
	          volume,
	          NULL,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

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

/* Tests the libfsxfs_volume_get_file_entry_by_inode function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_file_entry_by_inode(
     libfsxfs_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	uint64_t inode_number             = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_file_entry_get_inode_number(
	          file_entry,
	          &inode_number,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_file_entry_by_inode(
	          volume,
	          inode_number,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_file_entry_by_inode(
	          NULL,
	          inode_number,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_file_entry_by_inode(
	          volume,
	          inode_number,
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

	file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_volume_get_file_entry_by_inode(
	          volume,
	          inode_number,
	          &file_entry,
	          &error );

	file_entry = NULL;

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
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_volume_get_file_entry_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_file_entry_by_utf8_path(
     libfsxfs_volume_t *volume )
{
	uint8_t nonexistent_path[ 12 ] = { '/', 'n', 'o', '_', 's', 'u', 'c', 'h', '_', 'f', 's', 0 };
	uint8_t root_path[ 2 ]         = { '/', 0 };

	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          nonexistent_path,
	          11,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          NULL,
	          root_path,
	          1,
	          &file_entry,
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

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          NULL,
	          1,
	          &file_entry,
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

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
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

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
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

	file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	file_entry = NULL;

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
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsxfs_volume_get_file_entry_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_get_file_entry_by_utf16_path(
     libfsxfs_volume_t *volume )
{
	uint16_t nonexistent_path[ 12 ] = { '/', 'n', 'o', '_', 's', 'u', 'c', 'h', '_', 'f', 's', 0 };
	uint16_t root_path[ 2 ]         = { '/', 0 };

	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          nonexistent_path,
	          11,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          NULL,
	          root_path,
	          1,
	          &file_entry,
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

	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          NULL,
	          1,
	          &file_entry,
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

	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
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

	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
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

	file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          root_path,
	          1,
	          &file_entry,
	          &error );

	file_entry = NULL;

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
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests libfsxfs_internal_volume_open_read and unopened volume error paths
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_open_read_and_errors(
     void )
{
	uint8_t utf8_label[ 32 ];
	uint16_t utf16_label[ 32 ];
	uint16_t utf16_nested[ 20 ] = { '/', 's', 'u', 'b', 'd', 'i', 'r', '/', 'n', 'e', 's', 't', 'e', 'd', '.', 't', 'x', 't', 0 };

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	libfsxfs_volume_t *volume         = NULL;
	uint8_t *image_data               = NULL;
	size_t image_size                 = 0;
	size_t label_size                 = 0;
	uint32_t compat_flags             = 0;
	uint32_t incompat_flags           = 0;
	uint32_t journal_flags            = 0;
	uint32_t ro_compat_flags          = 0;
	uint8_t format_version            = 0;
	int result                        = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int test_number                   = 0;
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

	/* Test unopened volume getters return -1
	 */
	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_get_format_version(
	          volume,
	          &format_version,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT8(
	 "format_version",
	 format_version,
	 0 );

	result = libfsxfs_volume_get_features_flags(
	          volume,
	          &compat_flags,
	          &ro_compat_flags,
	          &incompat_flags,
	          &journal_flags,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_utf8_label_size(
	          volume,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_utf8_label(
	          volume,
	          utf8_label,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_utf16_label_size(
	          volume,
	          &label_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_utf16_label(
	          volume,
	          utf16_label,
	          32,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_file_entry_by_inode(
	          volume,
	          64,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/",
	          1,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_nested,
	          18,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test internal_volume_open_read error cases
	 */
	result = libfsxfs_internal_volume_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open valid image and test nested paths & missing inode
	 */
	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Calling internal_volume_open_read again fails (superblock already set)
	 */
	result = libfsxfs_internal_volume_open_read(
	          (libfsxfs_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Non-existent inode in AG 0 -> returns -1
	 */
	result = libfsxfs_volume_get_file_entry_by_inode(
	          volume,
	          32,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	libcerror_error_free(
	 &error );

	/* Out-of-bounds AG inode -> returns -1
	 */
	result = libfsxfs_volume_get_file_entry_by_inode(
	          volume,
	          999,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Nested UTF-8 and UTF-16 paths
	 */
	result = libfsxfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (const uint8_t *) "/subdir/nested.txt",
	          18,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_nested,
	          18,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libfsxfs_file_entry_free(
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsxfs_volume_close(
	          volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSXFS_TEST_MEMORY )

	/* Test open_file_io_handle with malloc failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		result = libfsxfs_volume_initialize(
		          &volume,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSXFS_OPEN_READ,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;
		}
		if( result == 1 )
		{
			libfsxfs_volume_close(
			 volume,
			 NULL );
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
		result = libfsxfs_volume_free(
		          &volume,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	/* Test corrupt XAGI path (library tolerates corrupt XAGI and returns 1)
	 */
	image_data[ 1024 ] = 'Z';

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

	result = libfsxfs_volume_close(
	          volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test corrupt superblock failure path
	 */
	image_data[ 0 ] = 'Z';

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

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

/* The values of a file IO handle that can fail
 */
typedef struct fsxfs_test_volume_io_handle fsxfs_test_volume_io_handle_t;

struct fsxfs_test_volume_io_handle
{
	/* The data
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the handle is open
	 */
	int is_open;

	/* Values to indicate a function should fail
	 */
	int fail_open;
	int fail_close;
	int fail_is_open;
	int fail_get_size;

	/* The number of reads before a read fails, -1 to never fail
	 */
	int reads_before_fail;
};

/* Opens the file IO handle
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_io_handle_open(
     intptr_t *io_handle,
     int access_flags FSXFS_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	fsxfs_test_volume_io_handle_t *test_io_handle = (fsxfs_test_volume_io_handle_t *) io_handle;

	FSXFS_TEST_UNREFERENCED_PARAMETER( access_flags )

	if( test_io_handle->fail_open != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "fsxfs_test_volume_io_handle_open: unable to open." );

		return( -1 );
	}
	test_io_handle->is_open = 1;

	return( 1 );
}

/* Closes the file IO handle
 * Returns 0 if successful or -1 on error
 */
int fsxfs_test_volume_io_handle_close(
     intptr_t *io_handle,
     libcerror_error_t **error )
{
	fsxfs_test_volume_io_handle_t *test_io_handle = (fsxfs_test_volume_io_handle_t *) io_handle;

	if( test_io_handle->fail_close != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "fsxfs_test_volume_io_handle_close: unable to close." );

		return( -1 );
	}
	test_io_handle->is_open = 0;

	return( 0 );
}

/* Reads from the file IO handle
 * Returns the number of bytes read or -1 on error
 */
ssize_t fsxfs_test_volume_io_handle_read(
         intptr_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error )
{
	fsxfs_test_volume_io_handle_t *test_io_handle = (fsxfs_test_volume_io_handle_t *) io_handle;
	size_t data_index                             = 0;

	if( test_io_handle->reads_before_fail == 0 )
	{
		test_io_handle->reads_before_fail = -1;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "fsxfs_test_volume_io_handle_read: unable to read." );

		return( -1 );
	}
	else if( test_io_handle->reads_before_fail > 0 )
	{
		test_io_handle->reads_before_fail -= 1;
	}
	/* Do not use memory_copy so that the read is not affected by the memory tests
	 */
	for( data_index = 0;
	     data_index < size;
	     data_index++ )
	{
		if( (size64_t) test_io_handle->offset >= (size64_t) test_io_handle->data_size )
		{
			break;
		}
		buffer[ data_index ] = test_io_handle->data[ test_io_handle->offset ];

		test_io_handle->offset += 1;
	}
	return( (ssize_t) data_index );
}

/* Seeks an offset in the file IO handle
 * Returns the offset or -1 on error
 */
off64_t fsxfs_test_volume_io_handle_seek_offset(
         intptr_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	fsxfs_test_volume_io_handle_t *test_io_handle = (fsxfs_test_volume_io_handle_t *) io_handle;

	FSXFS_TEST_UNREFERENCED_PARAMETER( error )

	if( whence == SEEK_CUR )
	{
		offset += test_io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += (off64_t) test_io_handle->data_size;
	}
	test_io_handle->offset = offset;

	return( offset );
}

/* Determines if the file IO handle exists
 * Returns 1 if the handle exists
 */
int fsxfs_test_volume_io_handle_exists(
     intptr_t *io_handle FSXFS_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( io_handle )
	FSXFS_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

/* Determines if the file IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int fsxfs_test_volume_io_handle_is_open(
     intptr_t *io_handle,
     libcerror_error_t **error )
{
	fsxfs_test_volume_io_handle_t *test_io_handle = (fsxfs_test_volume_io_handle_t *) io_handle;

	if( test_io_handle->fail_is_open != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "fsxfs_test_volume_io_handle_is_open: unable to determine if open." );

		return( -1 );
	}
	return( test_io_handle->is_open );
}

/* Retrieves the size of the file IO handle
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_io_handle_get_size(
     intptr_t *io_handle,
     size64_t *size,
     libcerror_error_t **error )
{
	fsxfs_test_volume_io_handle_t *test_io_handle = (fsxfs_test_volume_io_handle_t *) io_handle;

	if( test_io_handle->fail_get_size != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "fsxfs_test_volume_io_handle_get_size: unable to retrieve size." );

		return( -1 );
	}
	*size = (size64_t) test_io_handle->data_size;

	return( 1 );
}

/* Creates a file IO handle that can fail
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_file_io_handle_initialize(
     libbfio_handle_t **file_io_handle,
     fsxfs_test_volume_io_handle_t *io_handle,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	memory_set(
	 io_handle,
	 0,
	 sizeof( fsxfs_test_volume_io_handle_t ) );

	io_handle->data              = data;
	io_handle->data_size         = data_size;
	io_handle->reads_before_fail = -1;

	return( libbfio_handle_initialize(
	         file_io_handle,
	         (intptr_t *) io_handle,
	         NULL,
	         NULL,
	         &fsxfs_test_volume_io_handle_open,
	         &fsxfs_test_volume_io_handle_close,
	         &fsxfs_test_volume_io_handle_read,
	         NULL,
	         &fsxfs_test_volume_io_handle_seek_offset,
	         &fsxfs_test_volume_io_handle_exists,
	         &fsxfs_test_volume_io_handle_is_open,
	         &fsxfs_test_volume_io_handle_get_size,
	         LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	         error ) );
}

/* The paths that are visited by the walk function
 */
const char *fsxfs_test_volume_walk_paths[ 9 ] = {
	"/", "/file.txt", "/subdir", "/subdir/nested.txt", "/symlink", "/chardev", "/blkdev", "/empty.txt",
	"/sparse.bin" };

/* Reads the data of a file entry that is read on demand
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_walk_file_entry(
     libfsxfs_file_entry_t *file_entry,
     libcerror_error_t **error )
{
	uint8_t data[ 32 ];

	libfsxfs_extended_attribute_t *extended_attribute = NULL;
	libfsxfs_file_entry_t *sub_file_entry             = NULL;
	size64_t size                                     = 0;
	size_t string_size                                = 0;
	uint16_t file_mode                                = 0;
	int entry_index                                   = 0;
	int number_of_entries                             = 0;
	int result                                        = 1;

	if( libfsxfs_file_entry_get_file_mode(
	     file_entry,
	     &file_mode,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libfsxfs_file_entry_get_number_of_sub_file_entries(
	     file_entry,
	     &number_of_entries,
	     error ) != 1 )
	{
		return( -1 );
	}
	for( entry_index = 0;
	     entry_index < number_of_entries;
	     entry_index++ )
	{
		if( libfsxfs_file_entry_get_sub_file_entry_by_index(
		     file_entry,
		     entry_index,
		     &sub_file_entry,
		     error ) != 1 )
		{
			return( -1 );
		}
		if( libfsxfs_file_entry_free(
		     &sub_file_entry,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	if( libfsxfs_file_entry_get_number_of_extended_attributes(
	     file_entry,
	     &number_of_entries,
	     error ) != 1 )
	{
		return( -1 );
	}
	for( entry_index = 0;
	     entry_index < number_of_entries;
	     entry_index++ )
	{
		if( libfsxfs_file_entry_get_extended_attribute_by_index(
		     file_entry,
		     entry_index,
		     &extended_attribute,
		     error ) != 1 )
		{
			return( -1 );
		}
		if( libfsxfs_extended_attribute_read_buffer(
		     extended_attribute,
		     data,
		     32,
		     error ) == -1 )
		{
			result = -1;
		}
		if( libfsxfs_extended_attribute_free(
		     &extended_attribute,
		     ( result == 1 ) ? error : NULL ) != 1 )
		{
			result = -1;
		}
		if( result != 1 )
		{
			return( -1 );
		}
	}
	if( ( file_mode & 0xf000 ) == 0xa000 )
	{
		if( libfsxfs_file_entry_get_utf8_symbolic_link_target_size(
		     file_entry,
		     &string_size,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	else if( ( file_mode & 0xf000 ) == 0x8000 )
	{
		if( libfsxfs_file_entry_get_size(
		     file_entry,
		     &size,
		     error ) != 1 )
		{
			return( -1 );
		}
		if( libfsxfs_file_entry_read_buffer_at_offset(
		     file_entry,
		     data,
		     32,
		     0,
		     error ) == -1 )
		{
			return( -1 );
		}
	}
	return( 1 );
}

/* Reads all of the file entries of a volume
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_walk(
     libfsxfs_volume_t *volume,
     libcerror_error_t **error )
{
	libfsxfs_file_entry_t *file_entry = NULL;
	int path_index                    = 0;

	for( path_index = 0;
	     path_index < 9;
	     path_index++ )
	{
		if( libfsxfs_volume_get_file_entry_by_utf8_path(
		     volume,
		     (const uint8_t *) fsxfs_test_volume_walk_paths[ path_index ],
		     narrow_string_length(
		      fsxfs_test_volume_walk_paths[ path_index ] ),
		     &file_entry,
		     error ) != 1 )
		{
			return( -1 );
		}
		if( fsxfs_test_volume_walk_file_entry(
		     file_entry,
		     error ) != 1 )
		{
			libfsxfs_file_entry_free(
			 &file_entry,
			 NULL );

			return( -1 );
		}
		if( libfsxfs_file_entry_free(
		     &file_entry,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	return( 1 );
}

/* Retrieves the directories of a volume
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_volume_walk_directories(
     libfsxfs_volume_t *volume,
     libcerror_error_t **error )
{
	uint16_t utf16_path[ 8 ]          = { '/', 's', 'u', 'b', 'd', 'i', 'r', 0 };
	libfsxfs_file_entry_t *file_entry = NULL;
	int function_index                = 0;
	int result                        = 0;

	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		switch( function_index )
		{
			case 0:
				result = libfsxfs_volume_get_root_directory(
				          volume,
				          &file_entry,
				          error );
				break;

			case 1:
				result = libfsxfs_volume_get_file_entry_by_inode(
				          volume,
				          FSXFS_TEST_DATA_SUBDIR_INODE_NUMBER,
				          &file_entry,
				          error );
				break;

			case 2:
				result = libfsxfs_volume_get_file_entry_by_utf8_path(
				          volume,
				          (const uint8_t *) "/subdir",
				          7,
				          &file_entry,
				          error );
				break;

			default:
				result = libfsxfs_volume_get_file_entry_by_utf16_path(
				          volume,
				          utf16_path,
				          7,
				          &file_entry,
				          error );
				break;
		}
		if( result != 1 )
		{
			return( -1 );
		}
		if( libfsxfs_file_entry_free(
		     &file_entry,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	return( 1 );
}

/* Tests reading a volume with failing reads and memory functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_walk_failures(
     void )
{
	fsxfs_test_volume_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int *attempts_before_fail        = NULL;
	int failure_type                 = 0;
	int number_of_failure_types      = 1;
	int result                       = 0;
	int test_number                  = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	number_of_failure_types = FSXFS_TEST_NUMBER_OF_MEMORY_FUNCTIONS + 1;
#endif

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = fsxfs_test_volume_file_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          image_data,
	          image_size,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( failure_type = 0;
	     failure_type < number_of_failure_types;
	     failure_type++ )
	{
		attempts_before_fail = &( io_handle.reads_before_fail );

#if defined( HAVE_FSXFS_TEST_MEMORY )
		if( failure_type > 0 )
		{
			attempts_before_fail = fsxfs_test_memory_get_attempts_before_fail(
			                        failure_type - 1 );
		}
#endif
		for( test_number = 0;
		     test_number < 4096;
		     test_number++ )
		{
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

			*attempts_before_fail = test_number;

			if( failure_type == 0 )
			{
				result = fsxfs_test_volume_walk(
				          volume,
				          &error );
			}
			else
			{
				result = fsxfs_test_volume_walk_directories(
				          volume,
				          &error );
			}
			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;

				FSXFS_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				test_number = 4096;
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
			result = libfsxfs_volume_free(
			          &volume,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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

/* Tests the libfsxfs_volume open and close functions with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_file_io_handle_failures(
     void )
{
	fsxfs_test_volume_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int result                       = 0;

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = fsxfs_test_volume_file_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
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

	/* Test a volume that is not open
	 */
	result = libfsxfs_volume_close(
	          volume,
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

	/* Test open with invalid arguments
	 */
	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSXFS_OPEN_READ,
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

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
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

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_ACCESS_FLAG_WRITE,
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

	result = libfsxfs_volume_open(
	          volume,
	          "tmp_fsxfs_test_volume_missing.xfs",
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

	/* The is open function of the file IO handle fails
	 */
	io_handle.fail_is_open = 1;

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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

	io_handle.fail_is_open = 0;
	io_handle.is_open = 0;

	/* The open function of the file IO handle fails
	 */
	io_handle.fail_open = 1;

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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

	io_handle.fail_open = 0;
	io_handle.is_open = 0;

	/* The get size function of the file IO handle fails
	 */
	io_handle.fail_get_size = 1;

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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

	io_handle.fail_get_size = 0;

	/* The read function of the file IO handle fails
	 */
	io_handle.reads_before_fail = 0;

	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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

	/* The close function of the file IO handle fails
	 */
	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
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
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The file IO handle is only closed if it was opened by the library
	 */
	( (libfsxfs_internal_volume_t *) volume )->file_io_handle_opened_in_library = 1;
	io_handle.fail_close = 1;

	result = libfsxfs_volume_close(
	          volume,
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

	io_handle.fail_close = 0;

	/* Free closes the volume and reports the failing close
	 */
	result = libfsxfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSXFS_OPEN_READ,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libfsxfs_internal_volume_t *) volume )->file_io_handle_opened_in_library = 1;

	io_handle.fail_close = 1;

	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	io_handle.fail_close = 0;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test check volume signature with a file IO handle that fails
	 */
	io_handle.is_open = 0;
	io_handle.offset  = 0;

	result = libfsxfs_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.fail_is_open = 1;

	result = libfsxfs_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	io_handle.fail_is_open = 0;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle.fail_open = 1;

	result = libfsxfs_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	io_handle.fail_open = 0;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Reset the state that was changed by the failed calls
	 */
	io_handle.is_open = 0;

	io_handle.fail_close = 1;

	result = libfsxfs_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	io_handle.fail_close = 0;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

/* Tests the libfsxfs_volume functions with internal values that are missing or already set
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_missing_values(
     void )
{
	fsxfs_test_volume_io_handle_t test_io_handle;

	uint16_t utf16_path[ 2 ]                    = { '/', 0 };
	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libfsxfs_file_entry_t *file_entry           = NULL;
	libfsxfs_internal_volume_t *internal_volume = NULL;
	libfsxfs_io_handle_t *io_handle             = NULL;
	libfsxfs_volume_t *volume                   = NULL;
	uint8_t *image_data                         = NULL;
	size_t image_size                           = 0;
	uint8_t format_version                      = 0;
	int result                                  = 0;

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	result = libfsxfs_internal_volume_open_read(
	          NULL,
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

	result = libfsxfs_internal_volume_get_root_directory(
	          NULL,
	          &file_entry,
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

	result = libfsxfs_internal_volume_get_file_entry_by_inode(
	          NULL,
	          64,
	          &file_entry,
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

	result = libfsxfs_internal_volume_get_file_entry_by_utf8_path(
	          NULL,
	          (const uint8_t *) "/",
	          1,
	          &file_entry,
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

	result = libfsxfs_internal_volume_get_file_entry_by_utf16_path(
	          NULL,
	          utf16_path,
	          1,
	          &file_entry,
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

	result = libfsxfs_volume_initialize(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfsxfs_internal_volume_t *) volume;

	/* The superblock or file system value is already set
	 */
	internal_volume->superblock = (libfsxfs_superblock_t *) 0x12345678UL;

	result = libfsxfs_internal_volume_open_read(
	          internal_volume,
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

	internal_volume->superblock  = NULL;
	internal_volume->file_system = (libfsxfs_file_system_t *) 0x12345678UL;

	result = libfsxfs_internal_volume_open_read(
	          internal_volume,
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

	internal_volume->file_system = NULL;

	/* The IO handle is missing
	 */
	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libfsxfs_internal_volume_open_read(
	          internal_volume,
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

	result = libfsxfs_volume_signal_abort(
	          volume,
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

	result = libfsxfs_volume_get_format_version(
	          volume,
	          &format_version,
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

	internal_volume->io_handle = io_handle;

	io_handle = NULL;

	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get root directory with a file entry that is already set
	 */
	result = fsxfs_test_volume_file_io_handle_initialize(
	          &file_io_handle,
	          &test_io_handle,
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

	result = libfsxfs_internal_volume_get_file_entry_by_inode(
	          (libfsxfs_internal_volume_t *) volume,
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

	file_entry = (libfsxfs_file_entry_t *) 0x12345678UL;

	result = libfsxfs_internal_volume_get_file_entry_by_inode(
	          (libfsxfs_internal_volume_t *) volume,
	          64,
	          &file_entry,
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

	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &file_entry,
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

	file_entry = NULL;

	/* A root directory inode number of -1 indicates there is no root directory
	 */
	( (libfsxfs_internal_volume_t *) volume )->superblock->root_directory_inode_number = (uint64_t) UINT64_MAX;

	result = libfsxfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	result = libfsxfs_volume_free(
	          &volume,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		if( io_handle != NULL )
		{
			internal_volume->io_handle = io_handle;
		}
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

/* Tests reading a volume with 2 allocation groups
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_allocation_groups(
     void )
{
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsxfs_file_entry_t *file_entry = NULL;
	libfsxfs_volume_t *volume         = NULL;
	uint8_t *image_data               = NULL;
	uint8_t *large_image_data         = NULL;
	size_t image_size                 = 0;
	int result                        = 0;

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	large_image_data = (uint8_t *) memory_allocate(
	                                image_size * 2 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "large_image_data",
	 large_image_data );

	/* The second allocation group is a copy of the first
	 */
	memory_copy(
	 large_image_data,
	 image_data,
	 image_size );

	memory_copy(
	 &( large_image_data[ image_size ] ),
	 image_data,
	 image_size );

	/* number_of_allocation_groups = 2
	 */
	large_image_data[ 91 ]              = 2;
	large_image_data[ image_size + 91 ] = 2;

	result = fsxfs_test_open_file_io_handle(
	          &file_io_handle,
	          large_image_data,
	          image_size * 2,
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
	 large_image_data );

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
	if( large_image_data != NULL )
	{
		memory_free(
		 large_image_data );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

#if defined( HAVE_FSXFS_TEST_RWLOCK )

/* Calls a volume function and frees the object it returns
 * Returns 1 if successful, 0 if not available or -1 on error
 */
int fsxfs_test_volume_call_function(
     libfsxfs_volume_t *volume,
     int function_index,
     libcerror_error_t **error )
{
	uint16_t utf16_label[ 32 ];
	uint8_t utf8_label[ 32 ];

	uint16_t utf16_path[ 10 ]         = { '/', 'f', 'i', 'l', 'e', '.', 't', 'x', 't', 0 };
	libfsxfs_file_entry_t *file_entry = NULL;
	size_t value_size                 = 0;
	uint8_t value_8bit                = 0;
	int result                        = -1;

	switch( function_index )
	{
		case 0:
			result = libfsxfs_volume_get_format_version(
			          volume,
			          &value_8bit,
			          error );
			break;

		case 1:
			result = libfsxfs_volume_get_utf8_label_size(
			          volume,
			          &value_size,
			          error );
			break;

		case 2:
			result = libfsxfs_volume_get_utf8_label(
			          volume,
			          utf8_label,
			          32,
			          error );
			break;

		case 3:
			result = libfsxfs_volume_get_utf16_label_size(
			          volume,
			          &value_size,
			          error );
			break;

		case 4:
			result = libfsxfs_volume_get_utf16_label(
			          volume,
			          utf16_label,
			          32,
			          error );
			break;

		case 5:
			result = libfsxfs_volume_get_root_directory(
			          volume,
			          &file_entry,
			          error );
			break;

		case 6:
			result = libfsxfs_volume_get_file_entry_by_utf8_path(
			          volume,
			          (const uint8_t *) "/file.txt",
			          9,
			          &file_entry,
			          error );
			break;

		case 7:
			result = libfsxfs_volume_get_file_entry_by_utf16_path(
			          volume,
			          utf16_path,
			          9,
			          &file_entry,
			          error );
			break;

		default:
			break;
	}
	if( file_entry != NULL )
	{
		libfsxfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( result );
}

/* Tests the libfsxfs_volume functions with failing read/write locks
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_lock_failures(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	int *attempts_before_fail        = NULL;
	size_t image_size                = 0;
	int failure_type                 = 0;
	int function_index               = 0;
	int result                       = 0;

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
		result = libfsxfs_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSXFS_OPEN_READ,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( function_index = 0;
		     function_index < 8;
		     function_index++ )
		{
			*attempts_before_fail = 0;

			result = fsxfs_test_volume_call_function(
			          volume,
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
		/* Close
		 */
		*attempts_before_fail = 0;

		result = libfsxfs_volume_close(
		          volume,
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

		/* A failed grab of the lock leaves the volume open
		 */
		if( ( (libfsxfs_internal_volume_t *) volume )->file_io_handle != NULL )
		{
			result = libfsxfs_volume_close(
			          volume,
			          &error );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}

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

#if defined( HAVE_FSXFS_TEST_MEMORY )

/* Tests the libfsxfs_volume_initialize function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_initialize_failures(
     void )
{
	libcerror_error_t *error  = NULL;
	libfsxfs_volume_t *volume = NULL;
	int result                = 0;
	int test_number           = 0;

	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_volume_initialize(
		          &volume,
		          &error );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			test_number = 64;
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSXFS_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			FSXFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	result = libfsxfs_volume_free(
	          &volume,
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
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

#if defined( HAVE_FSXFS_TEST_RWLOCK )

/* Tests reading a volume with failing destruction of read/write locks
 * Every object that is freed while reading or closing reports the failure
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_walk_free_failures(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsxfs_volume_t *volume        = NULL;
	uint8_t *image_data              = NULL;
	size_t image_size                = 0;
	int free_result                  = 0;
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

	for( test_number = 0;
	     test_number < 4096;
	     test_number++ )
	{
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

		fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = test_number;

		result = fsxfs_test_volume_walk(
		          volume,
		          &error );

		free_result = libfsxfs_volume_free(
		               &volume,
		               ( error == NULL ) ? &error : NULL );

		FSXFS_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		if( fsxfs_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
		{
			fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = -1;

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "free_result",
			 free_result,
			 1 );

			test_number = 4096;
		}
		else
		{
			if( result == 1 )
			{
				result = free_result;
			}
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

#if defined( HAVE_FSXFS_TEST_MEMORY )

/* Tests the libfsxfs_volume_open function with a file that does not exist
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_volume_open_missing_file(
     void )
{
	libcerror_error_t *error  = NULL;
	libfsxfs_volume_t *volume = NULL;
	int result                = 0;
	int test_number           = 0;

	/* Let the allocations done while opening a file that does not exist fail
	 */
	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		result = libfsxfs_volume_initialize(
		          &volume,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = libfsxfs_volume_open(
		          volume,
		          "tmp_fsxfs_test_missing.xfs",
		          LIBFSXFS_OPEN_READ,
		          &error );

		fsxfs_test_malloc_attempts_before_fail = -1;

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libfsxfs_volume_free(
		          &volume,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsxfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsxfs_volume_t *volume         = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int has_temp_file                 = 0;
	int result                        = 0;

	while( ( option = fsxfs_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( source == NULL )
	{
		result = fsxfs_test_data_write_volume_image(
		          _SYSTEM_STRING( "tmp_fsxfs_test_volume.xfs" ),
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSXFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		source        = _SYSTEM_STRING( "tmp_fsxfs_test_volume.xfs" );
		has_temp_file = 1;
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fsxfs_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FSXFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSXFS_TEST_VOLUME_VERBOSE )
	libfsxfs_notify_set_verbose(
	 1 );
	libfsxfs_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_initialize",
	 fsxfs_test_volume_initialize );

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_free",
	 fsxfs_test_volume_free );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	FSXFS_TEST_RUN(
	 "libfsxfs_internal_volume_open_read_and_errors",
	 fsxfs_test_volume_open_read_and_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_walk_failures",
	 fsxfs_test_volume_walk_failures );

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_file_io_handle_failures",
	 fsxfs_test_volume_file_io_handle_failures );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_missing_values",
	 fsxfs_test_volume_missing_values );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_initialize_failures",
	 fsxfs_test_volume_initialize_failures );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_allocation_groups",
	 fsxfs_test_volume_allocation_groups );

#if defined( HAVE_FSXFS_TEST_RWLOCK )

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_walk_free_failures",
	 fsxfs_test_volume_walk_free_failures );

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_lock_failures",
	 fsxfs_test_volume_lock_failures );

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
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

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FSXFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FSXFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libfsxfs_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSXFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_open",
		 fsxfs_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_open_wide",
		 fsxfs_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_open_file_io_handle",
		 fsxfs_test_volume_open_file_io_handle,
		 source );

		FSXFS_TEST_RUN(
		 "libfsxfs_volume_close",
		 fsxfs_test_volume_close );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_open_close",
		 fsxfs_test_volume_open_close,
		 source );
	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = fsxfs_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		FSXFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_signal_abort",
		 fsxfs_test_volume_signal_abort,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

		/* TODO: add tests for libfsxfs_volume_open_read
		 */

		/* TODO: add tests for libfsxfs_volume_read_allocation_groups
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_format_version",
		 fsxfs_test_volume_get_format_version,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_features_flags",
		 fsxfs_test_volume_get_features_flags,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_utf8_label_size",
		 fsxfs_test_volume_get_utf8_label_size,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_utf8_label",
		 fsxfs_test_volume_get_utf8_label,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_utf16_label_size",
		 fsxfs_test_volume_get_utf16_label_size,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_utf16_label",
		 fsxfs_test_volume_get_utf16_label,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

		/* TODO: add tests for libfsxfs_internal_volume_get_root_directory
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_root_directory",
		 fsxfs_test_volume_get_root_directory,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_file_entry_by_inode",
		 fsxfs_test_volume_get_file_entry_by_inode,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_file_entry_by_utf8_path",
		 fsxfs_test_volume_get_file_entry_by_utf8_path,
		 volume );

		FSXFS_TEST_RUN_WITH_ARGS(
		 "libfsxfs_volume_get_file_entry_by_utf16_path",
		 fsxfs_test_volume_get_file_entry_by_utf16_path,
		 volume );

		/* Clean up
		 */
		result = fsxfs_test_volume_close_source(
		          &volume,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSXFS_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSXFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSXFS_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        FSXFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	if( has_temp_file != 0 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		_wremove(
		 _SYSTEM_STRING( "tmp_fsxfs_test_volume.xfs" ) );
#else
		remove(
		 "tmp_fsxfs_test_volume.xfs" );
#endif
	}
#if defined( HAVE_FSXFS_TEST_MEMORY )

	FSXFS_TEST_RUN(
	 "libfsxfs_volume_open_missing_file",
	 fsxfs_test_volume_open_missing_file );

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	if( has_temp_file != 0 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		_wremove(
		 _SYSTEM_STRING( "tmp_fsxfs_test_volume.xfs" ) );
#else
		remove(
		 "tmp_fsxfs_test_volume.xfs" );
#endif
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	return( EXIT_FAILURE );
}

