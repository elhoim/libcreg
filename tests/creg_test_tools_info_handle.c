/*
 * Tools info_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../cregtools/info_handle.h"

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort and info_handle_set_ascii_codepage functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error  = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	result = info_handle_set_ascii_codepage(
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
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input and info_handle_close_input functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_open_input(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error  = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_open_input(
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

	result = info_handle_close_input(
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
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "creg_test_info_handle_nonexistent_file" ),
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

	result = info_handle_close_input(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_name_value_fprint, info_handle_key_fprint,
 * info_handle_key_value_hierarchy_fprint and info_handle_file_fprint functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_fprint(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases with a NULL handle
	 */
	result = info_handle_name_value_fprint(
	          NULL,
	          NULL,
	          0,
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

	result = info_handle_key_fprint(
	          NULL,
	          NULL,
	          NULL,
	          0,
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

	result = info_handle_key_value_hierarchy_fprint(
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

	result = info_handle_file_fprint(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle functions argument validation
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_validation(
      void )
{
	libcerror_error_t *error       = NULL;
	info_handle_t *info_handle     = NULL;
	FILE *notify_stream            = NULL;
	int result                     = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = file_stream_open(
	               _SYSTEM_STRING( "info_handle_test.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	/* Test info_handle_name_value_fprint with an invalid value string
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          0,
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

	/* Test info_handle_name_value_fprint with an invalid value string length
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "Test" ),
	          (size_t) SSIZE_MAX,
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

	{
		system_character_t value_string[ 4 ] = { 'T', 'e', 's', 't' };

		/* Test info_handle_name_value_fprint with an invalid UTF-8 value string
		 */
		value_string[ 1 ] = 0xed;
		value_string[ 2 ] = 0xa0;
		value_string[ 3 ] = 0x80;

		result = info_handle_name_value_fprint(
		          info_handle,
		          value_string,
		          4,
		          &error );

		if( result == -1 )
		{
			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	{
		system_character_t value_string[ 4 ] = { 'T', 0x03, 0x7f, 't' };

		/* Test info_handle_name_value_fprint with control characters
		 */
		result = info_handle_name_value_fprint(
		          info_handle,
		          value_string,
		          4,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	/* Test info_handle_name_value_fprint regular case
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_CREG_TEST_MEMORY )
	{
		for( test_number = 0;
		     test_number < number_of_malloc_fail_tests;
		     test_number++ )
		{
			/* Test info_handle_name_value_fprint with malloc failing
			 */
			creg_test_malloc_attempts_before_fail = test_number;

			result = info_handle_name_value_fprint(
			          info_handle,
			          _SYSTEM_STRING( "Test" ),
			          4,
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
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test info_handle_key_fprint with an invalid key
	 */
	result = info_handle_key_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          0,
	          &error );

	if( result == -1 )
	{
		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else
	{
		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	/* Test info_handle_key_value_hierarchy_fprint and info_handle_file_fprint
	 * with a handle without an open input file
	 */
	result = info_handle_key_value_hierarchy_fprint(
	          info_handle,
	          &error );

	if( result == -1 )
	{
		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else
	{
		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	if( result == -1 )
	{
		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else
	{
		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	/* Test info_handle_open_input with malloc failing
	 */
#if defined( HAVE_CREG_TEST_MEMORY )
	{
		info_handle_t *safe_info_handle = NULL;

		result = info_handle_initialize(
		          &safe_info_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		creg_test_malloc_attempts_before_fail = 0;

		result = info_handle_open_input(
		          safe_info_handle,
		          _SYSTEM_STRING( "info_handle_test.log" ),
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
		creg_test_malloc_attempts_before_fail = -1;

		result = info_handle_free(
		          &safe_info_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	result = file_stream_close(
	          notify_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( 0 );
}

/* Tests the info_handle functions with an input file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_with_input(
     const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error  = NULL;
	FILE *notify_stream        = NULL;
	int result                 = 0;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = file_stream_open(
	               _SYSTEM_STRING( "info_handle_test.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          source,
	          &error );

	if( result == -1 )
	{
		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else
	{
		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_key_value_hierarchy_fprint(
		          info_handle,
		          &error );

		if( result == -1 )
		{
			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		if( result == -1 )
		{
			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}

		result = info_handle_close_input(
		          info_handle,
		          &error );

		if( result == -1 )
		{
			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}

	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( 0 );
}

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
	system_character_t *source = NULL;

	if( argc > 1 )
	{
		source = argv[ argc - 1 ];
	}

	CREG_TEST_RUN(
	 "info_handle_initialize",
	 creg_test_tools_info_handle_initialize );

	CREG_TEST_RUN(
	 "info_handle_free",
	 creg_test_tools_info_handle_free );

	CREG_TEST_RUN(
	 "info_handle_signal_abort",
	 creg_test_tools_info_handle_signal_abort );

	CREG_TEST_RUN(
	 "info_handle_open_input",
	 creg_test_tools_info_handle_open_input );

	CREG_TEST_RUN(
	 "info_handle_fprint",
	 creg_test_tools_info_handle_fprint );

	CREG_TEST_RUN(
	 "info_handle_validation",
	 creg_test_tools_info_handle_validation );

	if( source != NULL )
	{
		CREG_TEST_RUN_WITH_ARGS(
		 "info_handle with input",
		 creg_test_tools_info_handle_with_input,
		 source );
	}

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

