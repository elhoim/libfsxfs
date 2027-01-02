/*
 * Tools fsxfsinfo test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

/* The main program of the tool is renamed to fsxfsinfo_main
 * by the build of this test program
 */
#undef main
#undef wmain

/* The tests redirect the standard output and reset getopt
 */
#if defined( __GLIBC__ ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define HAVE_FSXFS_TEST_TOOL_MAIN	1
#endif

#if defined( HAVE_FSXFS_TEST_TOOL_MAIN )
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#endif

#include "fsxfs_test_data.h"
#include "fsxfs_test_libcerror.h"
#include "fsxfs_test_macros.h"
#include "fsxfs_test_memory.h"
#include "fsxfs_test_unused.h"

#include "../fsxfstools/fsxfstools_libcnotify.h"
#include "../fsxfstools/fsxfstools_signal.h"
#include "../fsxfstools/info_handle.h"
#include "../libfsxfs/libfsxfs_volume.h"

#include "fsxfs_test_rwlock.h"

extern info_handle_t *fsxfsinfo_info_handle;

extern int fsxfsinfo_abort;

void fsxfsinfo_signal_handler(
      fsxfstools_signal_t signal );

int fsxfsinfo_main(
     int argc,
     char * const argv[] );

#if defined( HAVE_FSXFS_TEST_TOOL_MAIN )

/* Runs the fsxfsinfo main program with its output redirected to a file
 * The output is stored in the output buffer
 * Returns the exit code of the program or -1 on error
 */
int fsxfs_test_tools_fsxfsinfo_run(
     const char **arguments,
     int number_of_arguments,
     char *output,
     size_t output_size )
{
	char *argv[ 16 ];

	ssize_t read_count    = 0;
	int argument_index    = 0;
	int file_descriptor   = -1;
	int result            = -1;
	int saved_stderr      = -1;
	int saved_stdout      = -1;

	for( argument_index = 0;
	     argument_index < number_of_arguments;
	     argument_index++ )
	{
		argv[ argument_index ] = (char *) arguments[ argument_index ];
	}
	argv[ number_of_arguments ] = NULL;

	fflush(
	 stdout );
	fflush(
	 stderr );

	file_descriptor = open(
	                   "tmp_fsxfs_test_tools_fsxfsinfo.log",
	                   O_RDWR | O_CREAT | O_TRUNC,
	                   0600 );

	if( file_descriptor == -1 )
	{
		return( -1 );
	}
	saved_stdout = dup(
	                1 );
	saved_stderr = dup(
	                2 );

	dup2(
	 file_descriptor,
	 1 );
	dup2(
	 file_descriptor,
	 2 );

	/* Reset getopt
	 */
	optind = 0;

	result = fsxfsinfo_main(
	          number_of_arguments,
	          argv );

	fflush(
	 stdout );
	fflush(
	 stderr );

	dup2(
	 saved_stdout,
	 1 );
	dup2(
	 saved_stderr,
	 2 );
	close(
	 saved_stdout );
	close(
	 saved_stderr );

	read_count = -1;

	if( lseek(
	     file_descriptor,
	     0,
	     SEEK_SET ) == 0 )
	{
		read_count = read(
		              file_descriptor,
		              output,
		              output_size - 1 );
	}
	close(
	 file_descriptor );

	if( read_count < 0 )
	{
		return( -1 );
	}
	output[ read_count ] = 0;

	return( result );
}

/* Writes the volume image to a file, after the given number of 0-byte values
 * One byte of the image is changed if change_offset is not 0
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_fsxfsinfo_write_image(
     const char *filename,
     size_t padding_size,
     size_t change_offset,
     uint8_t value )
{
	libcerror_error_t *error = NULL;
	FILE *file_stream        = NULL;
	uint8_t *image_data      = NULL;
	size_t image_size        = 0;
	size_t padding_index     = 0;
	int result               = 0;

	image_data = fsxfs_test_data_generate_volume_image(
	              &image_size,
	              &error );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	if( change_offset != 0 )
	{
		image_data[ change_offset ] = value;
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	for( padding_index = 0;
	     padding_index < padding_size;
	     padding_index++ )
	{
		fputc(
		 0,
		 file_stream );
	}
	result = (int) ( file_stream_write(
	                  file_stream,
	                  image_data,
	                  image_size ) == image_size );

	file_stream_close(
	 file_stream );

	memory_free(
	 image_data );

	return( result );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	remove(
	 filename );

	return( 0 );
}

/* Reads the start of a file into a string
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_fsxfsinfo_read_file(
     const char *filename,
     char *string,
     size_t string_size )
{
	FILE *file_stream = NULL;
	size_t read_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              string,
	              string_size - 1 );

	file_stream_close(
	 file_stream );

	string[ read_count ] = 0;

	return( 1 );
}

/* Tests the fsxfsinfo main program
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_fsxfsinfo_main(
     void )
{
	char output[ 16384 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_FSXFS_TEST_MEMORY )
	int test_number          = 0;
#endif
#if defined( HAVE_FSXFS_TEST_RWLOCK )
	int lock_index           = 0;
	int number_of_locks      = 0;
#endif

	/* Test options that do not open a volume
	 */
	{
		const char *arguments[] = { "fsxfsinfo", "-h" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Usage: fsxfsinfo" ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-V" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "fsxfsinfo " ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-Z" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Invalid argument: -Z" ) );

	{
		const char *arguments[] = { "fsxfsinfo" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          1,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Missing source volume." ) );

	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.missing" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unable to open: tmp_fsxfs_test_tools_fsxfsinfo.missing." ) );

	result = fsxfs_test_tools_fsxfsinfo_write_image(
	          "tmp_fsxfs_test_tools_fsxfsinfo.xfs",
	          0,
	          0,
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test the information that is printed
	 */
	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "xfs_test" ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-v", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          3,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "xfs_test" ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-E", "65", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Inode number\t\t: 65" ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-E", "all", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "fsxfsinfo " ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-F", "/subdir/nested.txt", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "nested.txt" ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-H", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          3,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "nested.txt" ) );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "sparse.bin" ) );

	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.bodyfile" );

	{
		const char *arguments[] = { "fsxfsinfo", "-d", "-B", "tmp_fsxfs_test_tools_fsxfsinfo.bodyfile", "-H", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          6,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = fsxfs_test_tools_fsxfsinfo_read_file(
	          "tmp_fsxfs_test_tools_fsxfsinfo.bodyfile",
	          output,
	          16384 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "746308829575e17c3331bbcb00c0898b|/file.txt|65|-rw-r--r--|1000|1000|14|" ) );

	/* Test invalid option values
	 */
	{
		const char *arguments[] = { "fsxfsinfo", "-o", "bad", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unsupported volume offset defaulting to: 0." ) );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "xfs_test" ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-B", "tmp_fsxfs_test_tools_fsxfsinfo.missing/bodyfile", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unable to set bodyfile." ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-E", "bad", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unable to copy file entry identifier string" ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-E", "4294967296", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Invalid file entry identifier value out of bounds." ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-E", "9999", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unable to print file entry: 9999." ) );

	/* Test a volume offset
	 */
	result = fsxfs_test_tools_fsxfsinfo_write_image(
	          "tmp_fsxfs_test_tools_fsxfsinfo.xfs",
	          512,
	          0,
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	{
		const char *arguments[] = { "fsxfsinfo", "-o", "512", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "xfs_test" ) );

	/* The signature of the inode of file.txt is not supported
	 */
	result = fsxfs_test_tools_fsxfsinfo_write_image(
	          "tmp_fsxfs_test_tools_fsxfsinfo.xfs",
	          0,
	          33280,
	          'X' );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	{
		const char *arguments[] = { "fsxfsinfo", "-F", "/file.txt", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          4,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unable to print file entry information." ) );

	{
		const char *arguments[] = { "fsxfsinfo", "-H", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          3,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unable to print file system hierarchy." ) );

	/* The volume label is not valid UTF-8
	 */
	result = fsxfs_test_tools_fsxfsinfo_write_image(
	          "tmp_fsxfs_test_tools_fsxfsinfo.xfs",
	          0,
	          108,
	          0xff );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "Unable to print volume information." ) );

	result = fsxfs_test_tools_fsxfsinfo_write_image(
	          "tmp_fsxfs_test_tools_fsxfsinfo.xfs",
	          0,
	          0,
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSXFS_TEST_RWLOCK )

	/* Determine the number of locks used by the program
	 */
	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		fsxfs_test_pthread_rwlock_lock_attempts_before_fail = 100000;

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );

		number_of_locks = 100000 - fsxfs_test_pthread_rwlock_lock_attempts_before_fail;

		fsxfs_test_pthread_rwlock_lock_attempts_before_fail = -1;
	}

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	/* Let the last locks fail, which are used to close the volume
	 */
	for( lock_index = number_of_locks - 1;
	     lock_index >= 0;
	     lock_index-- )
	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		fsxfs_test_pthread_rwlock_lock_attempts_before_fail = lock_index;

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );

		fsxfs_test_pthread_rwlock_lock_attempts_before_fail = -1;

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		if( strstr(
		     output,
		     "Unable to close info handle." ) != NULL )
		{
			break;
		}
	}
	FSXFS_TEST_ASSERT_GREATER_THAN_INT(
	 "lock_index",
	 lock_index,
	 -1 );

	/* Determine the number of locks that are destroyed by the program
	 */
	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = 100000;

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );

		number_of_locks = 100000 - fsxfs_test_pthread_rwlock_destroy_attempts_before_fail;

		fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = -1;
	}

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	/* The destruction of one of the last locks fails when the info handle is freed
	 */
	for( lock_index = number_of_locks - 1;
	     lock_index >= 0;
	     lock_index-- )
	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = lock_index;

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );

		fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		if( strstr(
		     output,
		     "Unable to free info handle." ) != NULL )
		{
			break;
		}
	}
	FSXFS_TEST_ASSERT_GREATER_THAN_INT(
	 "lock_index",
	 lock_index,
	 -1 );

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#if defined( HAVE_FSXFS_TEST_MEMORY )

	/* Let the allocations of the info handle fail
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		const char *arguments[] = { "fsxfsinfo", "tmp_fsxfs_test_tools_fsxfsinfo.xfs" };

		fsxfs_test_malloc_attempts_before_fail = test_number;

		result = fsxfs_test_tools_fsxfsinfo_run(
		          arguments,
		          2,
		          output,
		          16384 );

		if( fsxfs_test_malloc_attempts_before_fail != -1 )
		{
			fsxfs_test_malloc_attempts_before_fail = -1;
		}
		else if( strstr(
		          output,
		          "Unable to initialize info handle." ) == NULL )
		{
			test_number = 16;
		}
		else
		{
			FSXFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );
		}
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) */

	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.bodyfile" );
	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.log" );
	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.xfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.bodyfile" );
	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.log" );
	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.xfs" );

	return( 0 );
}

/* Tests the fsxfsinfo_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_fsxfsinfo_signal_handler(
     void )
{
	char output[ 1024 ];

	info_handle_t *handle           = NULL;
	libcerror_error_t *error        = NULL;
	int file_descriptor             = -1;
	int result                      = 0;
	int saved_stdin                 = -1;

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )
	libfsxfs_io_handle_t *io_handle = NULL;
	int saved_stderr                = -1;
#endif

	saved_stdin = dup(
	               0 );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "saved_stdin",
	 saved_stdin,
	 -1 );

	/* Without a handle only the abort value is set and stdin is closed
	 */
	fsxfsinfo_abort = 0;

	fsxfsinfo_signal_handler(
	 (fsxfstools_signal_t) SIGINT );

	result = close(
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "fsxfsinfo_abort",
	 fsxfsinfo_abort,
	 1 );

	dup2(
	 saved_stdin,
	 0 );

	result = info_handle_initialize(
	          &handle,
	          0,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsxfsinfo_info_handle = handle;

	fsxfsinfo_signal_handler(
	 (fsxfstools_signal_t) SIGINT );

	dup2(
	 saved_stdin,
	 0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "handle->abort",
	 handle->abort,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	/* A volume without an IO handle cannot be signalled to abort
	 */
	result = libfsxfs_volume_initialize(
	          &( handle->input_volume ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle = ( (libfsxfs_internal_volume_t *) handle->input_volume )->io_handle;

	( (libfsxfs_internal_volume_t *) handle->input_volume )->io_handle = NULL;

	fflush(
	 stderr );

	file_descriptor = open(
	                   "tmp_fsxfs_test_tools_fsxfsinfo.log",
	                   O_RDWR | O_CREAT | O_TRUNC,
	                   0600 );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "file_descriptor",
	 file_descriptor,
	 -1 );

	saved_stderr = dup(
	                2 );

	dup2(
	 file_descriptor,
	 2 );

	libcnotify_stream_set(
	 stderr,
	 NULL );

	fsxfsinfo_signal_handler(
	 (fsxfstools_signal_t) SIGINT );

	/* stdin cannot be closed a second time
	 */
	fsxfsinfo_signal_handler(
	 (fsxfstools_signal_t) SIGINT );

	fflush(
	 stderr );

	dup2(
	 saved_stderr,
	 2 );
	close(
	 saved_stderr );
	dup2(
	 saved_stdin,
	 0 );

	memory_set(
	 output,
	 0,
	 1024 );

	lseek(
	 file_descriptor,
	 0,
	 SEEK_SET );

	result = (int) ( read(
	                  file_descriptor,
	                  output,
	                  1023 ) > 0 );

	close(
	 file_descriptor );

	file_descriptor = -1;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "unable to signal info handle to abort." ) );

	( (libfsxfs_internal_volume_t *) handle->input_volume )->io_handle = io_handle;

	io_handle = NULL;

	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.log" );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	fsxfsinfo_info_handle = NULL;

	close(
	 saved_stdin );

	saved_stdin = -1;

	result = info_handle_free(
	          &handle,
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
	fsxfsinfo_info_handle = NULL;

	if( handle != NULL )
	{
#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )
		if( io_handle != NULL )
		{
			( (libfsxfs_internal_volume_t *) handle->input_volume )->io_handle = io_handle;
		}
#endif
		info_handle_free(
		 &handle,
		 NULL );
	}
	if( file_descriptor != -1 )
	{
		close(
		 file_descriptor );
	}
	if( saved_stdin != -1 )
	{
		dup2(
		 saved_stdin,
		 0 );
		close(
		 saved_stdin );
	}
	remove(
	 "tmp_fsxfs_test_tools_fsxfsinfo.log" );

	return( 0 );
}

#endif /* defined( HAVE_FSXFS_TEST_TOOL_MAIN ) */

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

#if defined( HAVE_FSXFS_TEST_TOOL_MAIN )

	FSXFS_TEST_RUN(
	 "fsxfsinfo_main",
	 fsxfs_test_tools_fsxfsinfo_main );

	FSXFS_TEST_RUN(
	 "fsxfsinfo_signal_handler",
	 fsxfs_test_tools_fsxfsinfo_signal_handler );

#endif /* defined( HAVE_FSXFS_TEST_TOOL_MAIN ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_FSXFS_TEST_TOOL_MAIN )
on_error:
	return( EXIT_FAILURE );
#endif
}
