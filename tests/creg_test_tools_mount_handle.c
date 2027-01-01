/*
 * Tools mount handle test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"

#include "creg_test_libcpath.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_rwlock.h"
#include "creg_test_unused.h"

#include "../cregtools/cregtools_libcpath.h"
#include "../cregtools/mount_handle.h"

/* Tests the mount_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_initialize(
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

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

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
		/* Test mount_handle_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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
		/* Test mount_handle_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_free(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = mount_handle_free(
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
	result = mount_handle_free(
	          &mount_handle,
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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_signal_abort and mount_handle_set_ascii_codepage functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_signal_abort(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = mount_handle_signal_abort(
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

	result = mount_handle_set_ascii_codepage(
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
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_ascii_codepage(
	          mount_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_open and mount_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_open(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = mount_handle_open(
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

	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "creg_test_mount_handle_nonexistent_file" ),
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
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_open(
	          mount_handle,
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

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "creg_test_mount_handle_nonexistent_file" ),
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

	/* Test closing a handle without an open file
	 */
	result = mount_handle_close(
	          mount_handle,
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

	result = mount_handle_free(
	          &mount_handle,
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
		int number_of_malloc_fail_tests = 2;
		int test_number                 = 0;

		result = mount_handle_initialize(
		          &mount_handle,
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
			/* Test mount_handle_open with malloc failing
			 */
			creg_test_malloc_attempts_before_fail = test_number;

			result = mount_handle_open(
			          mount_handle,
			          _SYSTEM_STRING( "creg_test_mount_handle_nonexistent_file" ),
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

		result = mount_handle_free(
		          &mount_handle,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_get_file_entry_by_path function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_get_file_entry_by_path(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_handle_t *mount_handle     = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_handle_get_file_entry_by_path(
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

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "test" ),
	          &file_entry,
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

	/* Test with a handle without an open file
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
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

	/* Test with a relative path
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "test" ),
	          &file_entry,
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

	/* Test with an absolute path
	 */
#if defined( WINAPI )
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "\\test" ),
	          &file_entry,
	          &error );
#else
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/test" ),
	          &file_entry,
	          &error );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_close function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_close(
      void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = mount_handle_close(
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

	/* Test closing without an open file
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_close(
	          mount_handle,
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

	result = mount_handle_free(
	          &mount_handle,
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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_get_file_entry_by_path function with various paths
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_get_file_entry_by_path_variants(
      void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_handle_t *mount_handle     = NULL;
	int result                       = 0;

	/* Test with a handle without an open file
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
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

	{
		system_character_t path[ 2 ] = { LIBCPATH_SEPARATOR, 0 };

		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          path,
		          &file_entry,
		          &error );
	}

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

	{
		system_character_t path[ 7 ] = { LIBCPATH_SEPARATOR, 't', 'e', 's', 't', LIBCPATH_SEPARATOR, 0 };

		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          path,
		          &file_entry,
		          &error );
	}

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

	{
		system_character_t path[ 10 ] = { LIBCPATH_SEPARATOR, '(', 'v', 'a', 'l', 'u', 'e', 's', ')', 0 };

		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          path,
		          &file_entry,
		          &error );
	}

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

	result = mount_handle_free(
	          &mount_handle,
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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle functions with an input file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_with_input(
     const system_character_t *source )
{
	system_character_t nonexistent_path[ 17 ] = { LIBCPATH_SEPARATOR, 'n', 'o', 'n', 'e', 'x', 'i', 's', 't', 'e', 'n', 't', LIBCPATH_SEPARATOR, 'k', 'e', 'y', 0 };
	system_character_t root_path[ 2 ]         = { LIBCPATH_SEPARATOR, 0 };
	system_character_t test_path[ 7 ]         = { LIBCPATH_SEPARATOR, 't', 'e', 's', 't', LIBCPATH_SEPARATOR, 0 };
	system_character_t values_path[ 10 ]      = { LIBCPATH_SEPARATOR, '(', 'v', 'a', 'l', 'u', 'e', 's', ')', 0 };
	libcerror_error_t *error                  = NULL;
	mount_file_entry_t *file_entry            = NULL;
	mount_handle_t *mount_handle              = NULL;
	int result                                = 0;

	/* Test regular case
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_open(
	          mount_handle,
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

		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          root_path,
		          &file_entry,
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
			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( file_entry != NULL )
			{
				result = mount_file_entry_free(
				          &file_entry,
				          &error );

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				CREG_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          nonexistent_path,
		          &file_entry,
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
			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( file_entry != NULL )
			{
				result = mount_file_entry_free(
				          &file_entry,
				          &error );

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				CREG_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          test_path,
		          &file_entry,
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
			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( file_entry != NULL )
			{
				result = mount_file_entry_free(
				          &file_entry,
				          &error );

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				CREG_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          values_path,
		          &file_entry,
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
			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( file_entry != NULL )
			{
				result = mount_file_entry_free(
				          &file_entry,
				          &error );

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				CREG_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
		result = mount_handle_close(
		          mount_handle,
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

	result = mount_handle_free(
	          &mount_handle,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* A synthetic CREG file of 514 bytes with the keys "Values" and "Values\\Sub"
 */
uint8_t creg_test_tools_mount_handle_values_data[ 514 ] = {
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
int creg_test_tools_mount_handle_write_values_file(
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
	               creg_test_tools_mount_handle_values_data,
	               514 );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == 514 );
}

/* Copies an ASCII path, replacing / by the path segment separator
 */
void creg_test_tools_mount_handle_copy_path(
      system_character_t *path,
      const char *string )
{
	size_t string_index = 0;

	do
	{
		path[ string_index ] = (system_character_t) string[ string_index ];

		if( string[ string_index ] == '/' )
		{
			path[ string_index ] = (system_character_t) LIBCPATH_SEPARATOR;
		}
	}
	while( string[ string_index++ ] != 0 );
}

/* Reads the names and data of a file entry and of its sub file entries up to a depth
 * Returns 1 if successful or -1 on error
 */
int creg_test_tools_mount_handle_walk(
     mount_file_entry_t *file_entry,
     int depth,
     int *number_of_file_entries,
     size64_t *total_data_size,
     libcerror_error_t **error )
{
	system_character_t name[ 128 ];
	uint8_t data[ 32 ];

	mount_file_entry_t *sub_file_entry = NULL;
	size64_t size                      = 0;
	size_t name_size                   = 0;
	ssize_t read_count                 = 0;
	int number_of_sub_file_entries     = 0;
	int result                         = 1;
	int sub_file_entry_index           = 0;

	*number_of_file_entries += 1;

	if( ( mount_file_entry_get_name_size(
	       file_entry,
	       &name_size,
	       error ) != 1 )
	 || ( mount_file_entry_get_name(
	       file_entry,
	       name,
	       128,
	       error ) != 1 )
	 || ( mount_file_entry_get_size(
	       file_entry,
	       &size,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	if( size > 0 )
	{
		read_count = mount_file_entry_read_buffer_at_offset(
		              file_entry,
		              data,
		              32,
		              0,
		              error );

		if( read_count != (ssize_t) size )
		{
			return( -1 );
		}
		*total_data_size += size;
	}
	if( mount_file_entry_get_number_of_sub_file_entries(
	     file_entry,
	     &number_of_sub_file_entries,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( depth == 0 )
	{
		return( 1 );
	}
	for( sub_file_entry_index = 0;
	     sub_file_entry_index < number_of_sub_file_entries;
	     sub_file_entry_index++ )
	{
		if( mount_file_entry_get_sub_file_entry_by_index(
		     file_entry,
		     sub_file_entry_index,
		     &sub_file_entry,
		     error ) != 1 )
		{
			return( -1 );
		}
		result = creg_test_tools_mount_handle_walk(
		          sub_file_entry,
		          depth - 1,
		          number_of_file_entries,
		          total_data_size,
		          error );

		if( mount_file_entry_free(
		     &sub_file_entry,
		     ( result == 1 ) ? error : NULL ) != 1 )
		{
			result = -1;
		}
		if( result != 1 )
		{
			break;
		}
	}
	return( result );
}

/* Retrieves a file entry by path and walks it
 * Returns 1 if successful or -1 on error
 */
int creg_test_tools_mount_handle_walk_path(
     mount_handle_t *mount_handle,
     const char *path_string,
     int *number_of_file_entries,
     size64_t *total_data_size,
     libcerror_error_t **error )
{
	system_character_t path[ 64 ];

	mount_file_entry_t *file_entry = NULL;
	int result                     = 0;

	*number_of_file_entries = 0;
	*total_data_size        = 0;

	creg_test_tools_mount_handle_copy_path(
	 path,
	 path_string );

	if( mount_handle_get_file_entry_by_path(
	     mount_handle,
	     path,
	     &file_entry,
	     error ) != 1 )
	{
		return( -1 );
	}
	result = creg_test_tools_mount_handle_walk(
	          file_entry,
	          1,
	          number_of_file_entries,
	          total_data_size,
	          error );

	if( mount_file_entry_free(
	     &file_entry,
	     ( result == 1 ) ? error : NULL ) != 1 )
	{
		result = -1;
	}
	return( result );
}

#if defined( HAVE_CREG_TEST_MEMORY )

/* The paths of the file entries in the synthetic CREG file
 */
const char *creg_test_tools_mount_handle_paths[ 3 ] = {
	"/",
	"/Values/(values)",
	"/Values/Sub" };

/* Calls one of the mount handle functions that read the file
 * Returns the result of the function
 */
int creg_test_tools_mount_handle_call_function(
     mount_handle_t *mount_handle,
     int function_index,
     libcerror_error_t **error )
{
	size64_t total_data_size   = 0;
	int number_of_file_entries = 0;

	return( creg_test_tools_mount_handle_walk_path(
	         mount_handle,
	         creg_test_tools_mount_handle_paths[ function_index ],
	         &number_of_file_entries,
	         &total_data_size,
	         error ) );
}

/* Tests the functions that read the file with the memory and lock functions failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_function_failures(
     mount_handle_t *mount_handle )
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
	     function_index < 3;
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

				result = creg_test_tools_mount_handle_call_function(
				          mount_handle,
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

/* Tests mount_handle_open and mount_handle_close with memory and lock functions failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_open_close_failures(
     void )
{
	int *attempts_before_fail[] = {
		&creg_test_malloc_attempts_before_fail,
		&creg_test_memset_attempts_before_fail,
#if defined( HAVE_CREG_TEST_RWLOCK )
		&creg_test_pthread_rwlock_wrlock_attempts_before_fail,
		&creg_test_pthread_rwlock_destroy_attempts_before_fail,
#endif
		NULL };
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int hook_index               = 0;
	int result                   = 0;
	int test_number              = 0;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_handle_open with the memory functions failing
	 */
	for( hook_index = 0;
	     hook_index < 2;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 1024;
		     test_number++ )
		{
			*( attempts_before_fail[ hook_index ] ) = test_number;

			result = mount_handle_open(
			          mount_handle,
			          _SYSTEM_STRING( "mount_handle_values.creg" ),
			          &error );

			if( *( attempts_before_fail[ hook_index ] ) != -1 )
			{
				*( attempts_before_fail[ hook_index ] ) = -1;

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = mount_handle_close(
				          mount_handle,
				          &error );

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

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
#if defined( HAVE_CREG_TEST_RWLOCK )
	/* Test mount_handle_close with the lock functions failing
	 */
	for( hook_index = 2;
	     attempts_before_fail[ hook_index ] != NULL;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 16;
		     test_number++ )
		{
			result = mount_handle_open(
			          mount_handle,
			          _SYSTEM_STRING( "mount_handle_values.creg" ),
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( attempts_before_fail[ hook_index ] ) = test_number;

			result = mount_handle_close(
			          mount_handle,
			          &error );

			if( *( attempts_before_fail[ hook_index ] ) != -1 )
			{
				*( attempts_before_fail[ hook_index ] ) = -1;

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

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
		 16 );
	}
#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

/* Tests the mount handle and file entry functions with the synthetic CREG file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_values_file(
     void )
{
	system_character_t path[ 64 ];
	uint8_t data[ 16 ];

	uint8_t expected_data[ 3 ]            = { 0x01, 0x02, 0x03 };
	libcerror_error_t *error              = NULL;
	mount_file_entry_t *file_entry        = NULL;
	mount_file_entry_t *values_file_entry = NULL;
	mount_handle_t *mount_handle          = NULL;
	size64_t total_data_size              = 0;
	ssize_t read_count                    = 0;
	int number_of_file_entries            = 0;
	int result                            = 0;

	result = creg_test_tools_mount_handle_write_values_file(
	          "mount_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The root and "Values"
	 */
	result = creg_test_tools_mount_handle_walk_path(
	          mount_handle,
	          "/",
	          &number_of_file_entries,
	          &total_data_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 number_of_file_entries,
	 2 );

	/* "(values)" and its 15 values with 35 bytes of data
	 */
	result = creg_test_tools_mount_handle_walk_path(
	          mount_handle,
	          "/Values/(values)",
	          &number_of_file_entries,
	          &total_data_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 number_of_file_entries,
	 16 );

	CREG_TEST_ASSERT_EQUAL_UINT64(
	 "total_data_size",
	 (uint64_t) total_data_size,
	 (uint64_t) 35 );

	/* Test reading part of the data of a value, which is "bad" the 14th value
	 */
	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values/(values)" );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &values_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          values_file_entry,
	          13,
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              data,
	              2,
	              0,
	              &error );

	CREG_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "data",
	 memory_compare(
	  data,
	  expected_data,
	  2 ),
	 0 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              data,
	              16,
	              3,
	              &error );

	CREG_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &values_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_CREG_TEST_MEMORY )
	result = creg_test_tools_mount_handle_function_failures(
	          mount_handle );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif
	result = mount_handle_close(
	          mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_CREG_TEST_MEMORY )
	result = creg_test_tools_mount_handle_open_close_failures();

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif
	remove(
	 "mount_handle_values.creg" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( values_file_entry != NULL )
	{
		mount_file_entry_free(
		 &values_file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "mount_handle_values.creg" );

	return( 0 );
}

/* Tests the mount handle functions with invalid value paths and a missing
 * file system
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_path_errors(
     void )
{
	system_character_t path[ 64 ];

	libcerror_error_t *error          = NULL;
	mount_file_entry_t *file_entry    = NULL;
	mount_file_system_t *file_system  = NULL;
	mount_handle_t *mount_handle      = NULL;
	int result                        = 0;

	result = creg_test_tools_mount_handle_write_values_file(
	          "mount_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with an unsupported escape sequence in the value name
	 */
	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values/(values)/?z" );

	/* On Windows \ is the path segment separator and ^ the escape character
	 */
#if defined( WINAPI )
	path[ 17 ] = (system_character_t) '^';
#else
	path[ 17 ] = (system_character_t) '\\';
#endif

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &file_entry,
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

	CREG_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	/* Test with a file entry that is already set, which fails after the key and value
	 * were retrieved
	 */
	file_entry = (mount_file_entry_t *) 0x12345678UL;

	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values/(values)/bad" );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &file_entry,
	          &error );

	file_entry = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with a missing file system
	 */
	file_system               = mount_handle->file_system;
	mount_handle->file_system = NULL;

	result = mount_handle_signal_abort(
	          mount_handle,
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

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_values.creg" ),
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

	result = mount_handle_close(
	          mount_handle,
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

	mount_handle->file_system = file_system;
	file_system               = NULL;

	result = mount_handle_close(
	          mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "mount_handle_values.creg" );

	return( 1 );

on_error:
	if( file_system != NULL )
	{
		mount_handle->file_system = file_system;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "mount_handle_values.creg" );

	return( 0 );
}

/* Tests mount_file_system_get_value_by_filename with a value of the synthetic CREG file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_value_by_filename(
     void )
{
	system_character_t path[ 64 ];

	libcerror_error_t *error     = NULL;
	libcreg_key_t *key           = NULL;
	libcreg_value_t *value       = NULL;
	mount_handle_t *mount_handle = NULL;
	size_t data_size             = 0;
	int result                   = 0;

	result = creg_test_tools_mount_handle_write_values_file(
	          "mount_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values" );

	result = mount_file_system_get_key_by_path(
	          mount_handle->file_system,
	          path,
	          7,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_value_by_filename(
	          mount_handle->file_system,
	          key,
	          _SYSTEM_STRING( "bad" ),
	          3,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_value_get_value_data_size(
	          value,
	          &data_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 3 );

	result = libcreg_value_free(
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_free(
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "mount_handle_values.creg" );

	return( 1 );

on_error:
	if( value != NULL )
	{
		libcreg_value_free(
		 &value,
		 NULL );
	}
	if( key != NULL )
	{
		libcreg_key_free(
		 &key,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "mount_handle_values.creg" );

	return( 0 );
}

/* Tests the file entry functions with values of the synthetic CREG file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_handle_file_entry_errors(
     void )
{
	system_character_t path[ 64 ];
	uint8_t data[ 16 ];

	libcerror_error_t *error              = NULL;
	mount_file_entry_t *file_entry        = NULL;
	mount_file_entry_t *key_file_entry    = NULL;
	mount_file_entry_t *sub_file_entry    = NULL;
	mount_file_entry_t *values_file_entry = NULL;
	mount_handle_t *mount_handle          = NULL;
	ssize_t read_count                    = 0;
	int result                            = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	size64_t size                         = 0;
#endif

	result = creg_test_tools_mount_handle_write_values_file(
	          "mount_handle_values.creg" );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_values.creg" ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values/(values)" );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &values_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading the default value, which has no data
	 */
	result = mount_file_entry_get_sub_file_entry_by_index(
	          values_file_entry,
	          14,
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              data,
	              16,
	              0,
	              &error );

	CREG_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a cached data size that is smaller than the data of "bad"
	 */
	result = mount_file_entry_get_sub_file_entry_by_index(
	          values_file_entry,
	          13,
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry->value_data_size = 1;

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              data,
	              16,
	              0,
	              &error );

	CREG_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with a cached data size that exceeds the maximum
	 */
	file_entry->value_data_size = (size64_t) SSIZE_MAX + 1;

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              data,
	              16,
	              0,
	              &error );

	CREG_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test with the copy of the data failing
	 */
	file_entry->value_data_size = 0;

	result = mount_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              data,
	              16,
	              0,
	              &error );

	CREG_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 3 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	creg_test_memcpy_attempts_before_fail = 0;

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              data,
	              16,
	              0,
	              &error );

	creg_test_memcpy_attempts_before_fail = -1;

	CREG_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a sub file entry index that is out of bounds for a key without values
	 */
	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values/Sub" );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &key_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          key_file_entry,
	          0,
	          &sub_file_entry,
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

	result = mount_file_entry_free(
	          &key_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test with the allocation of the "(values)" sub file entry failing
	 */
	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values" );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &key_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	creg_test_malloc_attempts_before_fail = 0;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          key_file_entry,
	          1,
	          &sub_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "creg_test_malloc_attempts_before_fail",
	 creg_test_malloc_attempts_before_fail,
	 -1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &key_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

#if defined( HAVE_CREG_TEST_RWLOCK )
	/* Test with the retrieval of the number of values failing, which is the
	 * second time the lock of the key is grabbed
	 */
	creg_test_tools_mount_handle_copy_path(
	 path,
	 "/Values" );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path,
	          &key_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	creg_test_pthread_rwlock_wrlock_attempts_before_fail = 1;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          key_file_entry,
	          1,
	          &sub_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "creg_test_pthread_rwlock_wrlock_attempts_before_fail",
	 creg_test_pthread_rwlock_wrlock_attempts_before_fail,
	 -1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &key_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

	result = mount_file_entry_free(
	          &values_file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "mount_handle_values.creg" );

	return( 1 );

on_error:
#if defined( HAVE_CREG_TEST_MEMORY )
	creg_test_malloc_attempts_before_fail = -1;
	creg_test_memcpy_attempts_before_fail = -1;

#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( key_file_entry != NULL )
	{
		mount_file_entry_free(
		 &key_file_entry,
		 NULL );
	}
	if( values_file_entry != NULL )
	{
		mount_file_entry_free(
		 &values_file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "mount_handle_values.creg" );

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
	 "mount_handle_initialize",
	 creg_test_tools_mount_handle_initialize );

	CREG_TEST_RUN(
	 "mount_handle_free",
	 creg_test_tools_mount_handle_free );

	CREG_TEST_RUN(
	 "mount_handle_signal_abort",
	 creg_test_tools_mount_handle_signal_abort );

	CREG_TEST_RUN(
	 "mount_handle_open",
	 creg_test_tools_mount_handle_open );

	CREG_TEST_RUN(
	 "mount_handle_get_file_entry_by_path",
	 creg_test_tools_mount_handle_get_file_entry_by_path );

	CREG_TEST_RUN(
	 "mount_handle_get_file_entry_by_path_variants",
	 creg_test_tools_mount_handle_get_file_entry_by_path_variants );

	CREG_TEST_RUN(
	 "mount_handle_close",
	 creg_test_tools_mount_handle_close );

	CREG_TEST_RUN(
	 "mount_handle_values_file",
	 creg_test_tools_mount_handle_values_file );

	CREG_TEST_RUN(
	 "mount_handle_path_errors",
	 creg_test_tools_mount_handle_path_errors );

	CREG_TEST_RUN(
	 "mount_handle_value_by_filename",
	 creg_test_tools_mount_handle_value_by_filename );

	CREG_TEST_RUN(
	 "mount_handle_file_entry_errors",
	 creg_test_tools_mount_handle_file_entry_errors );

	if( source != NULL )
	{
		CREG_TEST_RUN_WITH_ARGS(
		 "mount_handle with input",
		 creg_test_tools_mount_handle_with_input,
		 source );
	}

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
