/*
 * Functions for testing the main functions of the tools
 *
 * Copyright (C) 2013-2026, Joachim Metz <joachim.metz@gmail.com>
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

#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )
#include <unistd.h>
#endif

#if defined( WINAPI )
#include <io.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_macros.h"
#include "creg_test_tools_functions.h"
#include "creg_test_unused.h"

#include "../cregtools/cregtools_getopt.h"
#include "../cregtools/cregtools_output.h"

#if defined( WINAPI )
#define CREG_TEST_NULL_DEVICE	"NUL"
#define creg_test_dup		_dup
#define creg_test_dup2		_dup2
#define creg_test_close		_close
#define creg_test_fileno	_fileno
#else
#define CREG_TEST_NULL_DEVICE	"/dev/null"
#define creg_test_dup		dup
#define creg_test_dup2		dup2
#define creg_test_close		close
#define creg_test_fileno	fileno
#endif

char creg_test_calls[ 512 ];
size_t creg_test_calls_length   = 0;
const char *creg_test_fail_call = NULL;

/* Records a call of a function that replaces a function used by the tool
 * Returns 1 if the function should fail or 0 if not
 */
int creg_test_record_call(
     const char *name,
     libcerror_error_t **error )
{
	size_t name_length = 0;

	name_length = narrow_string_length(
	               name );

	if( ( creg_test_calls_length + name_length + 2 ) <= 512 )
	{
		if( memory_copy(
		     &( creg_test_calls[ creg_test_calls_length ] ),
		     name,
		     name_length ) != NULL )
		{
			creg_test_calls_length                     += name_length;
			creg_test_calls[ creg_test_calls_length++ ] = ' ';
			creg_test_calls[ creg_test_calls_length ]   = 0;
		}
	}
	if( ( creg_test_fail_call != NULL )
	 && ( narrow_string_length(
	       creg_test_fail_call ) == name_length )
	 && ( narrow_string_compare(
	       creg_test_fail_call,
	       name,
	       name_length ) == 0 ) )
	{
		creg_test_fail_call = NULL;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "creg_test_record_call: %s failed.",
		 name );

		return( 1 );
	}
	return( 0 );
}

/* Replaces libclocale_initialize
 * Returns 1 if successful or -1 on error
 */
int creg_test_libclocale_initialize(
     const char *domain_name CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( domain_name )

	if( creg_test_record_call(
	     "locale",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces cregtools_output_initialize
 * Returns 1 if successful or -1 on error
 */
int cregtools_output_initialize(
     int stdio_mode CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( stdio_mode )

	if( creg_test_record_call(
	     "output",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces cregtools_output_copyright_fprint
 */
void cregtools_output_copyright_fprint(
      FILE *stream CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( stream )

	creg_test_record_call(
	 "copyright",
	 NULL );
}

/* Replaces cregtools_output_version_fprint
 */
void cregtools_output_version_fprint(
      FILE *stream CREG_TEST_ATTRIBUTE_UNUSED,
      const char *program CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( stream )
	CREG_TEST_UNREFERENCED_PARAMETER( program )
}

int creg_test_stdout_copy = -1;
int creg_test_stderr_copy = -1;

/* Redirects standard output and error to the null device, since the test suite
 * does not expect any output of a test program
 */
void creg_test_tools_silence_output(
      void )
{
	FILE *null_stream = NULL;

	fflush(
	 stdout );
	fflush(
	 stderr );

	/* The stream is opened before duplicating, so that the copies do not use
	 * the file descriptor of a closed standard input
	 */
	null_stream = file_stream_open(
	               CREG_TEST_NULL_DEVICE,
	               FILE_STREAM_OPEN_WRITE );

	if( null_stream != NULL )
	{
		creg_test_stdout_copy = creg_test_dup(
		                         1 );
		creg_test_stderr_copy = creg_test_dup(
		                         2 );

		creg_test_dup2(
		 creg_test_fileno(
		  null_stream ),
		 1 );
		creg_test_dup2(
		 creg_test_fileno(
		  null_stream ),
		 2 );

		file_stream_close(
		 null_stream );
	}
}

/* Restores standard output and error
 */
void creg_test_tools_restore_output(
      void )
{
	fflush(
	 stdout );
	fflush(
	 stderr );

	if( creg_test_stdout_copy != -1 )
	{
		creg_test_dup2(
		 creg_test_stdout_copy,
		 1 );
		creg_test_close(
		 creg_test_stdout_copy );

		creg_test_stdout_copy = -1;
	}
	if( creg_test_stderr_copy != -1 )
	{
		creg_test_dup2(
		 creg_test_stderr_copy,
		 2 );
		creg_test_close(
		 creg_test_stderr_copy );

		creg_test_stderr_copy = -1;
	}
}

/* Runs the main function of the tool and checks the result and the functions called
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_run_main(
     int (*main_function)( int, system_character_t * const[] ),
     int argc,
     system_character_t * const argv[],
     const char *fail_call,
     int expected_result,
     const char *expected_calls )
{
	int result = 0;

	creg_test_calls[ 0 ]   = 0;
	creg_test_calls_length = 0;
	creg_test_fail_call    = fail_call;

#if defined( __GLIBC__ )
	optind = 0;
#else
	optind = 1;
#endif
	creg_test_tools_silence_output();

	result = main_function(
	          argc,
	          argv );

	creg_test_tools_restore_output();

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_result );

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );

	result = narrow_string_compare(
	          creg_test_calls,
	          expected_calls,
	          narrow_string_length(
	           expected_calls ) + 1 );

	if( result != 0 )
	{
		fprintf(
		 stdout,
		 "unexpected calls: %s\n",
		 creg_test_calls );

		goto on_error;
	}
	return( 1 );

on_error:
	return( 0 );
}

