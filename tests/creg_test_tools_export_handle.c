/*
 * Tools export handle test program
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
#include <system_string.h>
#include <types.h>

#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_function_hooks.h"
#include "creg_test_libcerror.h"

#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_rwlock.h"
#include "creg_test_unused.h"

#include "../cregtools/export_handle.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test export_handle_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "export_handle",
			 export_handle );

			CREG_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test export_handle_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "export_handle",
			 export_handle );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_free(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_free(
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test free without an initialized handle
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_signal_abort and export_handle_set_ascii_codepage functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_signal_abort(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_print_data function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_print_data(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error      = NULL;
	uint8_t data[ 16 ]            = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	FILE *file_stream             = NULL;
	int result                    = 0;

	/* Test error cases
	 */
	result = export_handle_print_data(
	          NULL,
	          NULL,
	          data,
	          sizeof( data ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_data(
	          export_handle,
	          NULL,
	          data,
	          sizeof( data ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test printing without data
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "export_handle_test.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	result = export_handle_print_data(
	          export_handle,
	          file_stream,
	          NULL,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = export_handle_print_data(
	          export_handle,
	          file_stream,
	          data,
	          sizeof( data ),
	          &error );

	CREG_TEST_ASSERT_GREATER_THAN_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the export_handle_open_input and export_handle_close_input functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_open_input(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_open_input(
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_close_input(
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test opening and closing a non-existent file
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "creg_test_export_handle_nonexistent_file" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test closing a handle without an open input file
	 */
	result = export_handle_close_input(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_key_path and export_handle_export_file functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_export_key_path(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_key_path(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_export_file(
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with a handle without an open input file
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_key_path(
	          export_handle,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_export_key_path(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_key function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_export_key(
      void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_key(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_key(
	          export_handle,
	          NULL,
	          0,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_export_key(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          (size_t) SSIZE_MAX,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_export_key(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          4,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( CREG_TEST_FUNCTION_HOOKS )
/* Tests the export_handle_print_data function with the fprintf function failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_print_data_function_hooks(
      void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error      = NULL;
	uint8_t data[ 16 ]            = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	FILE *file_stream             = NULL;
	int number_of_fprintf_fail_tests = 46;
	int result                      = 0;
	int test_number                 = 0;

	/* Test error cases with the fprintf function failing
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "export_handle_test.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	for( test_number = 0;
	     test_number < number_of_fprintf_fail_tests;
	     test_number++ )
	{
		creg_test_fprintf_attempts_before_fail = test_number;

		result = export_handle_print_data(
		          export_handle,
		          file_stream,
		          data,
		          sizeof( data ),
		          &error );

		if( creg_test_fprintf_attempts_before_fail != -1 )
		{
			creg_test_fprintf_attempts_before_fail = -1;
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_fprintf_fail_tests;
	     test_number++ )
	{
		creg_test_fprintf_attempts_before_fail = test_number;

		result = export_handle_print_data(
		          export_handle,
		          file_stream,
		          data,
		          5,
		          &error );

		if( creg_test_fprintf_attempts_before_fail != -1 )
		{
			creg_test_fprintf_attempts_before_fail = -1;
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	creg_test_fprintf_attempts_before_fail = -1;

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}
#endif /* defined( CREG_TEST_FUNCTION_HOOKS ) */

/* Tests the export_handle_export_file function with an input file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_export_file_with_input(
     const system_character_t *source )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	FILE *notify_stream            = NULL;
	int result                     = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                 = 0;
#endif

	/* Test regular case
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = file_stream_open(
	               _SYSTEM_STRING( "export_handle_test.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          source,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test error cases with malloc failing
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          source,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		creg_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_file(
		          export_handle,
		          NULL,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	creg_test_malloc_attempts_before_fail = -1;

	result = export_handle_close_input(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	result = file_stream_close(
	          notify_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	notify_stream = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( 0 );
}

/* Tests the export_handle_export_key_path function with an input file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_export_key_path_with_input(
     const system_character_t *source )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	FILE *notify_stream            = NULL;
	int result                     = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                 = 0;
#endif

	/* Test regular case
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = file_stream_open(
	               _SYSTEM_STRING( "export_handle_test.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          source,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test a key path that does not exist
	 */
	result = export_handle_export_key_path(
	          export_handle,
	          _SYSTEM_STRING( "NonExistentKeyPath" ),
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an empty key path that refers to the root key
	 */
	result = export_handle_export_key_path(
	          export_handle,
	          _SYSTEM_STRING( "" ),
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test error cases with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		creg_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_key_path(
		          export_handle,
		          _SYSTEM_STRING( "" ),
		          NULL,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	creg_test_malloc_attempts_before_fail = -1;
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	result = export_handle_close_input(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          notify_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	notify_stream = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( 0 );
}

/* A synthetic CREG file of 514 bytes with the keys "Values" and "Values\\Sub"
 */
uint8_t creg_test_tools_export_handle_values_data[ 514 ] = {
	/* File header: version 1.0, data blocks at 0xb0, 1 data block
	 */
	0x43, 0x52, 0x45, 0x47, 0x00, 0x00, 0x01, 0x00, 0xb0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Key navigation header: size 0xb0, entries at 0x20
	 */
	0x52, 0x47, 0x4b, 0x4e, 0xb0, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Key hierarchy entries: root, "Values" and "Sub", and unused space
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x3c, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x58, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Data block header: size 338
	 */
	0x52, 0x47, 0x44, 0x42, 0x52, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x52, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Key name entry 0: "Values" with 15 values of the different types, including
	 * a 32-bit integer of 3 bytes and a default value without data
	 */
	0x1b, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1b, 0x01, 0x00, 0x00, 0x06, 0x00, 0x0f, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x56, 0x61, 0x6c, 0x75, 0x65, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x03, 0x00, 0x01, 0x00, 0x76, 0x30, 0x30, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x03, 0x00, 0x02, 0x00, 0x76, 0x30, 0x31, 0x41, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x03, 0x00, 0x02, 0x00, 0x76, 0x30, 0x32, 0x42, 0x00, 0x03, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x02, 0x00, 0x76, 0x30, 0x33, 0x01, 0x02, 0x04, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x04, 0x00, 0x76, 0x30, 0x34, 0x78, 0x56, 0x34, 0x12,
	0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x04, 0x00, 0x76, 0x30, 0x35, 0x12,
	0x34, 0x56, 0x78, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x02, 0x00, 0x76,
	0x30, 0x36, 0x4c, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x03, 0x00,
	0x76, 0x30, 0x37, 0x43, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00,
	0x01, 0x00, 0x76, 0x30, 0x38, 0x08, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00,
	0x01, 0x00, 0x76, 0x30, 0x39, 0x09, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00,
	0x01, 0x00, 0x76, 0x31, 0x30, 0x0a, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00,
	0x08, 0x00, 0x76, 0x31, 0x31, 0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01, 0x63, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x01, 0x00, 0x76, 0x39, 0x39, 0x63, 0x04, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x03, 0x00, 0x62, 0x61, 0x64, 0x01, 0x02, 0x03, 0x01,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Key name entry 1: "Sub" without values
	 */
	0x17, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x75, 0x62 };

/* Writes the synthetic CREG file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_write_values_file(
     const char *filename )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               creg_test_tools_export_handle_values_data,
	               514 );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == 514 );
}

/* Determines if the output file contains a string
 * Returns 1 if the string was found or 0 if not
 */
int creg_test_tools_export_handle_output_contains(
     const char *string )
{
	char buffer[ 8192 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	file_stream = file_stream_open(
	               "export_handle_values.log",
	               FILE_STREAM_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              8191 );

	file_stream_close(
	 file_stream );

	buffer[ read_count ] = 0;

	return( narrow_string_search_string(
	         buffer,
	         string,
	         narrow_string_length(
	          string ) ) != NULL );
}

#if defined( HAVE_CREG_TEST_MEMORY )

/* Calls one of the export_handle functions that read the file
 * Returns the result of the function
 */
int creg_test_tools_export_handle_call_function(
     export_handle_t *export_handle,
     int function_index,
     libcerror_error_t **error )
{
	int result = 0;

	switch( function_index )
	{
		case 0:
			result = export_handle_export_file(
			          export_handle,
			          NULL,
			          error );
			break;

		case 1:
			result = export_handle_export_key_path(
			          export_handle,
			          _SYSTEM_STRING( "Values" ),
			          NULL,
			          error );
			break;

		default:
			break;
	}
	return( result );
}

/* Tests the functions that read the file with the memory and lock functions failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_function_failures(
     export_handle_t *export_handle )
{
	int *attempts_before_fail[] = {
		&creg_test_malloc_attempts_before_fail,
		&creg_test_memset_attempts_before_fail,
		&creg_test_realloc_attempts_before_fail,
		&creg_test_memcpy_attempts_before_fail,
#if defined( HAVE_CREG_TEST_RWLOCK )
		&creg_test_pthread_rwlock_rdlock_attempts_before_fail,
		&creg_test_pthread_rwlock_wrlock_attempts_before_fail,
		&creg_test_pthread_rwlock_destroy_attempts_before_fail,
#endif
		NULL };
	libcerror_error_t *error    = NULL;
	int function_index          = 0;
	int hook_index              = 0;
	int result                  = 0;
	int test_number             = 0;

	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
		for( hook_index = 0;
		     attempts_before_fail[ hook_index ] != NULL;
		     hook_index++ )
		{
			/* Fail every call of the function in turn, until it is no longer reached
			 */
			for( test_number = 0;
			     test_number < 1024;
			     test_number++ )
			{
				*( attempts_before_fail[ hook_index ] ) = test_number;

				result = creg_test_tools_export_handle_call_function(
				          export_handle,
				          function_index,
				          &error );

				if( *( attempts_before_fail[ hook_index ] ) != -1 )
				{
					*( attempts_before_fail[ hook_index ] ) = -1;

					CREG_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					CREG_TEST_ASSERT_IS_NULL(
					 "error",
					 error );

					break;
				}
				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				CREG_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			CREG_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 1024 );
		}
	}
	return( 1 );

on_error:
	for( hook_index = 0;
	     attempts_before_fail[ hook_index ] != NULL;
	     hook_index++ )
	{
		*( attempts_before_fail[ hook_index ] ) = -1;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

/* Tests the export_handle functions with the synthetic CREG file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_values_file(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	FILE *notify_stream            = NULL;
	int result                     = 0;

	result = creg_test_tools_export_handle_write_values_file(
	          "export_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "export_handle_values.log",
	                 FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fflush(
	 notify_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: undefined (REG_NONE)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: string (REG_SZ)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: expandable string (REG_EXPAND_SZ)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: binary data (REG_BINARY)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: 32-bit integer little-endian (REG_DWORD_LITTLE_ENDIAN)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: 32-bit integer big-endian (REG_DWORD_BIG_ENDIAN)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: symbolic link (REG_LINK)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: multi-value string (REG_MULTI_SZ)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: resource list (REG_RESOURCE_LIST)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: full resource descriptor (REG_FULL_RESOURCE_DESCRIPTOR)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: resource requirements list (REG_RESOURCE_REQUIREMENTS_LIST)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: 64-bit integer little-endian (REG_QWORD_LITTLE_ENDIAN)\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Type: unknown: 0x00000063\nData size: " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Data: 305419896" ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Data: 72623859790382856" ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Mismatch in data size" ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Values\\Sub" ),
	 1 );

#if defined( HAVE_CREG_TEST_MEMORY )
	result = creg_test_tools_export_handle_function_failures(
	          export_handle );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif
	result = export_handle_close_input(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream_close(
	 notify_stream );

	remove(
	 "export_handle_values.creg" );
	remove(
	 "export_handle_values.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "export_handle_values.creg" );
	remove(
	 "export_handle_values.log" );

	return( 0 );
}

/* Writes the synthetic CREG file with one byte changed and opens it
 * Returns 1 if successful or -1 on error
 */
int creg_test_tools_export_handle_open_changed_file(
     export_handle_t *export_handle,
     size_t data_offset,
     uint8_t byte_value,
     libcerror_error_t **error )
{
	uint8_t original_byte_value = 0;
	int result                  = 0;

	original_byte_value = creg_test_tools_export_handle_values_data[ data_offset ];

	creg_test_tools_export_handle_values_data[ data_offset ] = byte_value;

	result = creg_test_tools_export_handle_write_values_file(
	          "export_handle_values.creg" );

	creg_test_tools_export_handle_values_data[ data_offset ] = original_byte_value;

	if( result != 1 )
	{
		return( -1 );
	}
	return( export_handle_open_input(
	         export_handle,
	         _SYSTEM_STRING( "export_handle_values.creg" ),
	         error ) );
}

/* Tests the export_handle functions with a changed synthetic CREG file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_changed_values_file(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	FILE *notify_stream            = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "export_handle_values.log",
	                 FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	/* Test with the default value being a 32-bit integer without data
	 */
	result = creg_test_tools_export_handle_open_changed_file(
	          export_handle,
	          479,
	          4,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fflush(
	 notify_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_export_handle_output_contains(
	  "Mismatch in data size and that required for data type.\n\n" ),
	 1 );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream_close(
	 notify_stream );

	remove(
	 "export_handle_values.creg" );
	remove(
	 "export_handle_values.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "export_handle_values.creg" );
	remove(
	 "export_handle_values.log" );

	return( 0 );
}

#if defined( HAVE_CREG_TEST_RWLOCK )

/* Tests the export_handle functions with the read/write lock functions failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_lock_errors(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_handle_open_input with setting the codepage of the input file failing
	 */
	creg_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_missing_file" ),
	          &error );

	creg_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test export_handle_free with the input file failing to free
	 */
	creg_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = export_handle_free(
	          &export_handle,
	          &error );

	creg_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	CREG_TEST_ASSERT_IS_NOT_NULL(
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

/* Tests export_handle_export_file and export_handle_export_key with an abort,
 * a too long key path and a failing fprintf
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_export_handle_export_key_errors(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	libcreg_key_t *key             = NULL;
	FILE *notify_stream            = NULL;
	int result                     = 0;

#if defined( CREG_TEST_FUNCTION_HOOKS )
	int number_of_failures         = 0;
	int test_number                = 0;
#endif

	result = creg_test_tools_export_handle_write_values_file(
	          "export_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "export_handle_values.log",
	                 FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a key path length that together with the key name exceeds the maximum
	 */
	result = libcreg_file_get_key_by_utf8_path(
	          export_handle->input_file,
	          (uint8_t *) "Values",
	          6,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_key(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          (size_t) SSIZE_MAX - 1,
	          key,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcreg_key_free(
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with the export being aborted before the first sub key
	 */
	export_handle->abort = 1;

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	export_handle->abort = 0;

#if defined( CREG_TEST_FUNCTION_HOOKS )
	/* Test with every call of fprintf failing in turn, only the failures while
	 * printing value data are reported
	 */
	for( test_number = 0;
	     test_number < 4096;
	     test_number++ )
	{
		creg_test_fprintf_attempts_before_fail = test_number;

		result = export_handle_export_file(
		          export_handle,
		          NULL,
		          &error );

		if( creg_test_fprintf_attempts_before_fail != -1 )
		{
			creg_test_fprintf_attempts_before_fail = -1;

			break;
		}
		if( result == -1 )
		{
			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			number_of_failures++;
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	CREG_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 4096 );

	CREG_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_failures",
	 number_of_failures,
	 0 );

#endif /* defined( CREG_TEST_FUNCTION_HOOKS ) */

	result = export_handle_close_input(
	          export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 notify_stream );

	remove(
	 "export_handle_values.creg" );
	remove(
	 "export_handle_values.log" );

	return( 1 );

on_error:
#if defined( CREG_TEST_FUNCTION_HOOKS )
	creg_test_fprintf_attempts_before_fail = -1;

#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key != NULL )
	{
		libcreg_key_free(
		 &key,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "export_handle_values.creg" );
	remove(
	 "export_handle_values.log" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc CREG_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] CREG_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc CREG_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] CREG_TEST_ATTRIBUTE_UNUSED )
#endif
{
	system_character_t *source = NULL;

	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

	if( argc > 1 )
	{
		source = argv[ argc - 1 ];
	}

	CREG_TEST_RUN(
	 "export_handle_initialize",
	 creg_test_tools_export_handle_initialize );

	CREG_TEST_RUN(
	 "export_handle_free",
	 creg_test_tools_export_handle_free );

	CREG_TEST_RUN(
	 "export_handle_signal_abort",
	 creg_test_tools_export_handle_signal_abort );

	CREG_TEST_RUN(
	 "export_handle_print_data",
	 creg_test_tools_export_handle_print_data );

	CREG_TEST_RUN(
	 "export_handle_open_input",
	 creg_test_tools_export_handle_open_input );

	CREG_TEST_RUN(
	 "export_handle_export_key",
	 creg_test_tools_export_handle_export_key );

	CREG_TEST_RUN(
	 "export_handle_export_key_path",
	 creg_test_tools_export_handle_export_key_path );

#if defined( CREG_TEST_FUNCTION_HOOKS )
	CREG_TEST_RUN(
	 "export_handle_print_data_function_hooks",
	 creg_test_tools_export_handle_print_data_function_hooks );
#endif /* defined( CREG_TEST_FUNCTION_HOOKS ) */

	CREG_TEST_RUN(
	 "export_handle_values_file",
	 creg_test_tools_export_handle_values_file );

	CREG_TEST_RUN(
	 "export_handle_changed_values_file",
	 creg_test_tools_export_handle_changed_values_file );

#if defined( HAVE_CREG_TEST_RWLOCK )

	CREG_TEST_RUN(
	 "export_handle_free",
	 creg_test_tools_export_handle_lock_errors );

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

	CREG_TEST_RUN(
	 "export_handle_export_key",
	 creg_test_tools_export_handle_export_key_errors );

	if( source != NULL )
	{
		CREG_TEST_RUN_WITH_ARGS(
		 "export_handle_export_file with input",
		 creg_test_tools_export_handle_export_file_with_input,
		 source );


		CREG_TEST_RUN_WITH_ARGS(
		 "export_handle_export_key_path with input",
		 creg_test_tools_export_handle_export_key_path_with_input,
		 source );
	}

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
