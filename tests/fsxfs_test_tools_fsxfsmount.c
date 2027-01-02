/*
 * Tools fsxfsmount test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

/* The main program of the tool is renamed to fsxfsmount_main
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
#include "../fsxfstools/mount_fuse.h"
#include "../fsxfstools/mount_handle.h"

/* Only the libfuse 3 functions are replaced
 * As of version 3.17 fuse_new is an inline function that cannot be replaced
 */
#if !defined( HAVE_LIBFUSE3 ) || ( FUSE_MINOR_VERSION >= 17 )
#undef HAVE_FSXFS_TEST_TOOL_MAIN
#endif

extern mount_handle_t *fsxfsmount_mount_handle;

extern int fsxfsmount_abort;

void fsxfsmount_signal_handler(
      fsxfstools_signal_t signal );

int fsxfsmount_main(
     int argc,
     char * const argv[] );

#if defined( HAVE_FSXFS_TEST_TOOL_MAIN )

/* Runs the fsxfsmount main program with its output redirected to a file
 * The output is stored in the output buffer
 * Returns the exit code of the program or -1 on error
 */
int fsxfs_test_tools_fsxfsmount_run(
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
	                   "tmp_fsxfs_test_tools_fsxfsmount.log",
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

	result = fsxfsmount_main(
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

/* The libfuse functions used by fsxfsmount are replaced by the test so that
 * nothing is mounted
 */
struct fsxfs_test_tools_fsxfsmount_fuse
{
	/* The operations passed to fuse_new
	 */
	struct fuse_operations operations;

	/* The arguments added by fuse_opt_add_arg
	 */
	char arguments[ 64 ];

	/* The result of fuse_loop
	 */
	int loop_result;

	/* The number of calls
	 */
	int number_of_arguments;
	int number_of_daemonize_calls;
	int number_of_loop_calls;
	int number_of_unmount_calls;
	int number_of_destroy_calls;

	/* The result of getattr on /file.txt in the fuse loop
	 */
	int getattr_result;

	/* The size of /file.txt
	 */
	int64_t file_size;
};

struct fsxfs_test_tools_fsxfsmount_fuse fsxfs_test_tools_fsxfsmount_fuse;

/* The value that represents the fuse handle
 */
int fsxfs_test_tools_fsxfsmount_fuse_handle = 0;

int fuse_opt_add_arg(
     struct fuse_args *args FSXFS_TEST_ATTRIBUTE_UNUSED,
     const char *argument )
{
	size_t arguments_length = 0;

	FSXFS_TEST_UNREFERENCED_PARAMETER( args )

	fsxfs_test_tools_fsxfsmount_fuse.number_of_arguments++;

	arguments_length = narrow_string_length(
	                    fsxfs_test_tools_fsxfsmount_fuse.arguments );

	narrow_string_snprintf(
	 &( fsxfs_test_tools_fsxfsmount_fuse.arguments[ arguments_length ] ),
	 64 - arguments_length,
	 "[%s]",
	 argument );

	return( 0 );
}

void fuse_opt_free_args(
      struct fuse_args *args FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( args )
}

struct fuse *fuse_new(
              struct fuse_args *args FSXFS_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size FSXFS_TEST_ATTRIBUTE_UNUSED,
              void *private_data FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	fsxfs_test_tools_fsxfsmount_fuse.operations = *operations;

	return( (struct fuse *) &fsxfs_test_tools_fsxfsmount_fuse_handle );
}

int fuse_mount(
     struct fuse *fuse_handle FSXFS_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )
	FSXFS_TEST_UNREFERENCED_PARAMETER( mount_point )

	return( 0 );
}

int fuse_daemonize(
     int foreground FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( foreground )

	fsxfs_test_tools_fsxfsmount_fuse.number_of_daemonize_calls++;

	return( 0 );
}

int fuse_loop(
     struct fuse *fuse_handle FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	struct stat stat_info;

	FSXFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fsxfs_test_tools_fsxfsmount_fuse.number_of_loop_calls++;

	fsxfs_test_tools_fsxfsmount_fuse.getattr_result = fsxfs_test_tools_fsxfsmount_fuse.operations.getattr(
	                                                   "/file.txt",
	                                                   &stat_info,
	                                                   NULL );

	fsxfs_test_tools_fsxfsmount_fuse.file_size = (int64_t) stat_info.st_size;

	return( fsxfs_test_tools_fsxfsmount_fuse.loop_result );
}

void fuse_unmount(
      struct fuse *fuse_handle FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fsxfs_test_tools_fsxfsmount_fuse.number_of_unmount_calls++;
}

void fuse_destroy(
      struct fuse *fuse_handle FSXFS_TEST_ATTRIBUTE_UNUSED )
{
	FSXFS_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fsxfs_test_tools_fsxfsmount_fuse.number_of_destroy_calls++;

	fsxfs_test_tools_fsxfsmount_fuse.operations.destroy(
	 NULL );
}

/* Resets the replaced libfuse functions
 */
void fsxfs_test_tools_fsxfsmount_fuse_reset(
      int loop_result )
{
	memory_set(
	 &fsxfs_test_tools_fsxfsmount_fuse,
	 0,
	 sizeof( struct fsxfs_test_tools_fsxfsmount_fuse ) );

	fsxfs_test_tools_fsxfsmount_fuse.loop_result = loop_result;
}

/* Tests the fsxfsmount main program
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_fsxfsmount_main(
     void )
{
	char output[ 16384 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	fsxfs_test_tools_fsxfsmount_fuse_reset(
	 0 );

	{
		const char *arguments[] = { "fsxfsmount", "-h" };

		result = fsxfs_test_tools_fsxfsmount_run(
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
	  "Usage: fsxfsmount" ) );

	{
		const char *arguments[] = { "fsxfsmount", "-V" };

		result = fsxfs_test_tools_fsxfsmount_run(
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
	  "fsxfsmount " ) );

	{
		const char *arguments[] = { "fsxfsmount", "-Z" };

		result = fsxfs_test_tools_fsxfsmount_run(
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
		const char *arguments[] = { "fsxfsmount" };

		result = fsxfs_test_tools_fsxfsmount_run(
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
		const char *arguments[] = { "fsxfsmount", "tmp_fsxfs_test_tools_fsxfsmount.xfs" };

		result = fsxfs_test_tools_fsxfsmount_run(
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
	  "Missing mount point." ) );

	{
		const char *arguments[] = { "fsxfsmount", "tmp_fsxfs_test_tools_fsxfsmount.missing", "mount_point" };

		result = fsxfs_test_tools_fsxfsmount_run(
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
	  "Unable to open source volume" ) );

	result = fsxfs_test_data_write_volume_image(
	          _SYSTEM_STRING( "tmp_fsxfs_test_tools_fsxfsmount.xfs" ),
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test that the file system is served until the fuse loop ends
	 */
	fsxfs_test_tools_fsxfsmount_fuse_reset(
	 0 );

	{
		const char *arguments[] = { "fsxfsmount", "tmp_fsxfs_test_tools_fsxfsmount.xfs", "mount_point" };

		result = fsxfs_test_tools_fsxfsmount_run(
		          arguments,
		          3,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_daemonize_calls",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_daemonize_calls,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_loop_calls",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_loop_calls,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_unmount_calls",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_unmount_calls,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_destroy_calls",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_destroy_calls,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "getattr_result",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.getattr_result,
	 0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "file_size",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.file_size,
	 14 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_arguments",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_arguments,
	 0 );

	FSXFS_TEST_ASSERT_IS_NULL(
	 "fsxfsmount_mount_handle",
	 fsxfsmount_mount_handle );

	/* In verbose mode fuse is not daemonized
	 */
	fsxfs_test_tools_fsxfsmount_fuse_reset(
	 0 );

	{
		const char *arguments[] = { "fsxfsmount", "-v", "-X", "ro", "tmp_fsxfs_test_tools_fsxfsmount.xfs", "mount_point" };

		result = fsxfs_test_tools_fsxfsmount_run(
		          arguments,
		          6,
		          output,
		          16384 );
	}
	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_daemonize_calls",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_daemonize_calls,
	 0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_loop_calls",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_loop_calls,
	 1 );

	result = narrow_string_compare(
	          fsxfs_test_tools_fsxfsmount_fuse.arguments,
	          "[][-o][ro]",
	          11 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	fsxfs_test_tools_fsxfsmount_fuse_reset(
	 0 );

	{
		const char *arguments[] = { "fsxfsmount", "-o", "bad", "tmp_fsxfs_test_tools_fsxfsmount.xfs", "mount_point" };

		result = fsxfs_test_tools_fsxfsmount_run(
		          arguments,
		          5,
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
	  "Unable to set volume offset." ) );

	fsxfs_test_tools_fsxfsmount_fuse_reset(
	 -1 );

	{
		const char *arguments[] = { "fsxfsmount", "tmp_fsxfs_test_tools_fsxfsmount.xfs", "mount_point" };

		result = fsxfs_test_tools_fsxfsmount_run(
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
	  "Unable to run fuse loop." ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_destroy_calls",
	 (int) fsxfs_test_tools_fsxfsmount_fuse.number_of_destroy_calls,
	 1 );

#if defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* The allocation of the mount handle fails
	 */
	{
		const char *arguments[] = { "fsxfsmount", "tmp_fsxfs_test_tools_fsxfsmount.xfs", "mount_point" };

		fsxfs_test_malloc_attempts_before_fail = 0;

		result = fsxfs_test_tools_fsxfsmount_run(
		          arguments,
		          3,
		          output,
		          16384 );
	}
	if( fsxfs_test_malloc_attempts_before_fail != -1 )
	{
		fsxfs_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		FSXFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		FSXFS_TEST_ASSERT_IS_NOT_NULL(
		 "output",
		 strstr(
		  output,
		  "Unable to initialize mount handle." ) );
	}
#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	remove(
	 "tmp_fsxfs_test_tools_fsxfsmount.log" );
	remove(
	 "tmp_fsxfs_test_tools_fsxfsmount.xfs" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 "tmp_fsxfs_test_tools_fsxfsmount.log" );
	remove(
	 "tmp_fsxfs_test_tools_fsxfsmount.xfs" );

	return( 0 );
}

/* Tests the fsxfsmount_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_fsxfsmount_signal_handler(
     void )
{
	char output[ 1024 ];

	libcerror_error_t *error         = NULL;
	mount_handle_t *handle           = NULL;
	int file_descriptor              = -1;
	int result                       = 0;
	int saved_stdin                  = -1;

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )
	mount_file_system_t *file_system = NULL;
	int saved_stderr                 = -1;
#endif

	saved_stdin = dup(
	               0 );

	FSXFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "saved_stdin",
	 saved_stdin,
	 -1 );

	/* Without a handle only the abort value is set and stdin is closed
	 */
	fsxfsmount_abort = 0;

	fsxfsmount_signal_handler(
	 (fsxfstools_signal_t) SIGINT );

	result = close(
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "fsxfsmount_abort",
	 fsxfsmount_abort,
	 1 );

	dup2(
	 saved_stdin,
	 0 );

	result = mount_handle_initialize(
	          &handle,
	          &error );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsxfsmount_mount_handle = handle;

	fsxfsmount_signal_handler(
	 (fsxfstools_signal_t) SIGINT );

	dup2(
	 saved_stdin,
	 0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "fsxfsmount_abort",
	 fsxfsmount_abort,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )

	/* A mount handle without a file system cannot be signalled to abort
	 */
	file_system         = handle->file_system;
	handle->file_system = NULL;

	fflush(
	 stderr );

	file_descriptor = open(
	                   "tmp_fsxfs_test_tools_fsxfsmount.log",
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

	fsxfsmount_signal_handler(
	 (fsxfstools_signal_t) SIGINT );

	/* stdin cannot be closed a second time
	 */
	fsxfsmount_signal_handler(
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
	  "unable to signal mount handle to abort." ) );

	handle->file_system = file_system;

	file_system = NULL;

	remove(
	 "tmp_fsxfs_test_tools_fsxfsmount.log" );

#endif /* defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT ) */

	fsxfsmount_mount_handle = NULL;

	close(
	 saved_stdin );

	saved_stdin = -1;

	result = mount_handle_free(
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
	fsxfsmount_mount_handle = NULL;

	if( handle != NULL )
	{
#if defined( __GNUC__ ) && !defined( LIBFSXFS_DLL_IMPORT )
		if( file_system != NULL )
		{
			handle->file_system = file_system;
		}
#endif
		mount_handle_free(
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
	 "tmp_fsxfs_test_tools_fsxfsmount.log" );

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
	 "fsxfsmount_main",
	 fsxfs_test_tools_fsxfsmount_main );

	FSXFS_TEST_RUN(
	 "fsxfsmount_signal_handler",
	 fsxfs_test_tools_fsxfsmount_signal_handler );

#endif /* defined( HAVE_FSXFS_TEST_TOOL_MAIN ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_FSXFS_TEST_TOOL_MAIN )
on_error:
	return( EXIT_FAILURE );
#endif
}
