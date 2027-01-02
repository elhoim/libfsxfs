/*
 * Tools getopt functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsxfs_test_macros.h"
#include "fsxfs_test_unused.h"

#include "../fsxfstools/fsxfstools_getopt.h"

/* The test options used by the tests
 */
static const fsxfstools_option_t fsxfs_test_tools_getopt_options[] =
{
	{ 'B', "bodyfile", "Output file system information as a bodyfile" },
	{ 'E', "inode_number", "Show information about a specific inode number" },
	{ 'F', "file_entry_path", "Show information about a specific file entry path" },
	{ 'o', "volume_offset_in_bytes", "Specify the volume offset in bytes for the source volume image" },
	{ 'd', NULL, "Calculate a MD5 hash" },
	{ 'h', NULL, "Shows this help" },
	{ 'H', NULL, "Shows the file system hierarchy" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 0, "source", "The source volume" },
	{ 'x', NULL, NULL },
};

/* Tests the fsxfstools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 32 ];
	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = fsxfstools_getopt_get_options_string(
	          fsxfs_test_tools_getopt_options,
	          11,
	          options_string,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	FSXFS_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 13 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "B:E:F:o:dhHvV" ),
	          13 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = fsxfstools_getopt_get_options_string(
	          fsxfs_test_tools_getopt_options,
	          0,
	          options_string,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSXFS_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = fsxfstools_getopt_get_options_string(
	          NULL,
	          11,
	          options_string,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsxfstools_getopt_get_options_string(
	          fsxfs_test_tools_getopt_options,
	          11,
	          NULL,
	          32 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsxfstools_getopt_get_options_string(
	          fsxfs_test_tools_getopt_options,
	          11,
	          options_string,
	          0 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsxfstools_getopt_get_options_string(
	          fsxfs_test_tools_getopt_options,
	          11,
	          options_string,
	          1 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsxfstools_getopt_get_options_string(
	          fsxfs_test_tools_getopt_options,
	          11,
	          options_string,
	          13 );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fsxfstools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsxfstools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsxfstools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsxfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	fsxfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	fsxfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	fsxfstools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsxfstools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSXFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	FSXFS_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_lines",
	 number_of_lines,
	 2 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsxfstools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "tmp_fsxfs_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "tmp_fsxfs_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the fsxfstools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 2048 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsxfstools_getopt_usage_fprint(
	 NULL,
	 "fsxfsinfo",
	 "Test description.",
	 fsxfs_test_tools_getopt_options,
	 11 );

	fsxfstools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description.",
	 fsxfs_test_tools_getopt_options,
	 11 );

	fsxfstools_getopt_usage_fprint(
	 stdout,
	 "fsxfsinfo",
	 "Test description.",
	 NULL,
	 11 );

	/* Test printing usage with description and line wrapping
	 */
	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsxfstools_getopt_usage_fprint(
	 file_stream,
	 "fsxfsinfo",
	 "Use fsxfsinfo to determine information about a X File System (XFS) volume.",
	 fsxfs_test_tools_getopt_options,
	 11 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSXFS_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing usage without description
	 */
	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsxfstools_getopt_usage_fprint(
	 file_stream,
	 "fsxfsinfo",
	 NULL,
	 fsxfs_test_tools_getopt_options,
	 11 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "tmp_fsxfs_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "tmp_fsxfs_test_tools_getopt.log" );

	return( 0 );
}

#if !defined( HAVE_GETOPT )

/* Tests the fsxfstools_getopt function
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_getopt(
     void )
{
	system_character_t *argv1[] = {
		_SYSTEM_STRING( "fsxfsinfo" ),
		_SYSTEM_STRING( "-hv" ),
		_SYSTEM_STRING( "-o" ),
		_SYSTEM_STRING( "512" ),
		_SYSTEM_STRING( "-Bbody.txt" ),
		_SYSTEM_STRING( "--" ),
		_SYSTEM_STRING( "volume.xfs" ) };
	system_character_t *argv2[] = {
		_SYSTEM_STRING( "fsxfsinfo" ),
		_SYSTEM_STRING( "-Z" ),
		_SYSTEM_STRING( "-o" ) };

	system_integer_t option = 0;

	optind = 1;

	option = fsxfstools_getopt(
	          7,
	          argv1,
	          _SYSTEM_STRING( "B:ho:v" ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'h' );

	option = fsxfstools_getopt(
	          7,
	          argv1,
	          _SYSTEM_STRING( "B:ho:v" ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'v' );

	option = fsxfstools_getopt(
	          7,
	          argv1,
	          _SYSTEM_STRING( "B:ho:v" ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'o' );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	option = fsxfstools_getopt(
	          7,
	          argv1,
	          _SYSTEM_STRING( "B:ho:v" ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'B' );

	option = fsxfstools_getopt(
	          7,
	          argv1,
	          _SYSTEM_STRING( "B:ho:v" ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	optind = 1;

	option = fsxfstools_getopt(
	          3,
	          argv2,
	          _SYSTEM_STRING( "o:" ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) '?' );

	option = fsxfstools_getopt(
	          3,
	          argv2,
	          _SYSTEM_STRING( "o:" ) );

	FSXFS_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) ':' );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_GETOPT ) */

/* Tests the fsxfstools_getopt_usage_fprint function with arguments that wrap
 * Returns 1 if successful or 0 if not
 */
int fsxfs_test_tools_getopt_usage_wrap(
     void )
{
	/* A positional argument that does not fit on one line
	 */
	fsxfstools_option_t options[ 1 ] = {
		{ 0, "a_positional_argument_with_a_name_that_is_longer_than_the_maximum_line_length_of_80_characters", "Long" } };

	char buffer[ 1024 ];

	FILE *file_stream        = NULL;
	size_t read_count        = 0;

	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt_wrap.log",
	               FILE_STREAM_OPEN_WRITE );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsxfstools_getopt_usage_fprint(
	 file_stream,
	 "fsxfsinfo",
	 "Test description.",
	 options,
	 1 );

	file_stream_close(
	 file_stream );

	file_stream = file_stream_open(
	               "tmp_fsxfs_test_tools_getopt_wrap.log",
	               FILE_STREAM_OPEN_READ );

	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              1023 );

	file_stream_close(
	 file_stream );

	file_stream = NULL;

	buffer[ read_count ] = 0;

	/* The argument is printed on a new line
	 */
	FSXFS_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 strstr(
	  buffer,
	  "Usage: fsxfsinfo\n                 a_positional_argument_with_a_name_that_is_longer_than_the_maximum_line_length_of_80_characters\n" ) );

	remove(
	 "tmp_fsxfs_test_tools_getopt_wrap.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "tmp_fsxfs_test_tools_getopt_wrap.log" );

	return( 0 );
}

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

	FSXFS_TEST_RUN(
	 "fsxfstools_getopt_get_options_string",
	 fsxfs_test_tools_getopt_get_options_string );

	FSXFS_TEST_RUN(
	 "fsxfstools_getopt_wrapped_fprint",
	 fsxfs_test_tools_getopt_wrapped_fprint );

	FSXFS_TEST_RUN(
	 "fsxfstools_getopt_usage_fprint",
	 fsxfs_test_tools_getopt_usage_fprint );

#if !defined( HAVE_GETOPT )

	FSXFS_TEST_RUN(
	 "fsxfstools_getopt",
	 fsxfs_test_tools_getopt );

#endif /* !defined( HAVE_GETOPT ) */

	FSXFS_TEST_RUN(
	 "fsxfstools_getopt_usage_wrap",
	 fsxfs_test_tools_getopt_usage_wrap );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
