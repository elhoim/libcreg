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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_rwlock.h"
#include "creg_test_unused.h"

#include "../cregtools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
#include "../libcreg/libcreg_definitions.h"
#include "../libcreg/libcreg_file.h"
#include "../libcreg/libcreg_io_handle.h"
#endif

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
	libcerror_error_t *error   = NULL;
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
	libcerror_error_t *error   = NULL;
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
	libcerror_error_t *error   = NULL;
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

/* A synthetic CREG file of 514 bytes with the keys "Values" and "Values\\Sub"
 */
uint8_t creg_test_tools_info_handle_values_data[ 514 ] = {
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
int creg_test_tools_info_handle_write_values_file(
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
	               creg_test_tools_info_handle_values_data,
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
int creg_test_tools_info_handle_output_contains(
     const char *string )
{
	char buffer[ 8192 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	file_stream = file_stream_open(
	               "info_handle_values.log",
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

/* Calls one of the info_handle functions that read the file
 * Returns the result of the function
 */
int creg_test_tools_info_handle_call_function(
     info_handle_t *info_handle,
     int function_index,
     libcerror_error_t **error )
{
	int result = 0;

	switch( function_index )
	{
		case 0:
			result = info_handle_key_value_hierarchy_fprint(
			          info_handle,
			          error );
			break;

		case 1:
			result = info_handle_file_fprint(
			          info_handle,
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
int creg_test_tools_info_handle_function_failures(
     info_handle_t *info_handle )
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

				result = creg_test_tools_info_handle_call_function(
				          info_handle,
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

/* Tests the info_handle functions with the synthetic CREG file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_values_file(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	FILE *notify_stream        = NULL;
	int result                 = 0;

	result = creg_test_tools_info_handle_write_values_file(
	          "info_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "info_handle_values.log",
	                 FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "info_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_key_value_hierarchy_fprint(
	          info_handle,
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
	 creg_test_tools_info_handle_output_contains(
	  "Values\\Sub" ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_info_handle_output_contains(
	  "v11" ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_info_handle_output_contains(
	  "v99" ),
	 1 );

	result = info_handle_file_fprint(
	          info_handle,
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
	 creg_test_tools_info_handle_output_contains(
	  "1.0" ),
	 1 );

#if defined( HAVE_CREG_TEST_MEMORY )
	result = creg_test_tools_info_handle_function_failures(
	          info_handle );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif
	result = info_handle_close_input(
	          info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

	file_stream_close(
	 notify_stream );

	remove(
	 "info_handle_values.creg" );
	remove(
	 "info_handle_values.log" );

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
	remove(
	 "info_handle_values.creg" );
	remove(
	 "info_handle_values.log" );

	return( 0 );
}

#if defined( HAVE_CREG_TEST_RWLOCK )

/* Tests the info_handle functions with the read/write lock functions failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_lock_errors(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test info_handle_open_input with setting the codepage of the input file failing
	 */
	creg_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "info_handle_missing_file" ),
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

	/* Test info_handle_free with the input file failing to free
	 */
	creg_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
	          &error );

	creg_test_pthread_rwlock_destroy_attempts_before_fail = -1;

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

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests info_handle_file_fprint with a file that is flagged as corrupted
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_info_handle_corrupted_file(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	FILE *notify_stream        = NULL;
	int result                 = 0;

	result = creg_test_tools_info_handle_write_values_file(
	          "info_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "info_handle_values.log",
	                 FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "info_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Nothing in the library sets the corrupted flag, hence it is set here
	 */
	( (libcreg_internal_file_t *) info_handle->input_file )->io_handle->flags |= LIBCREG_IO_HANDLE_FLAG_IS_CORRUPTED;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fflush(
	 notify_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "output",
	 creg_test_tools_info_handle_output_contains(
	  "File is corrupted" ),
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 notify_stream );

	remove(
	 "info_handle_values.creg" );
	remove(
	 "info_handle_values.log" );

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
	remove(
	 "info_handle_values.creg" );
	remove(
	 "info_handle_values.log" );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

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

	CREG_TEST_RUN(
	 "info_handle_values_file",
	 creg_test_tools_info_handle_values_file );

#if defined( HAVE_CREG_TEST_RWLOCK )

	CREG_TEST_RUN(
	 "info_handle_free",
	 creg_test_tools_info_handle_lock_errors );

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "info_handle_file_fprint",
	 creg_test_tools_info_handle_corrupted_file );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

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

