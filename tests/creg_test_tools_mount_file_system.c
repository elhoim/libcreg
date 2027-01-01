/*
 * Tools mount file system test program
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

#include "creg_test_function_hooks.h"
#include "creg_test_libcerror.h"

#include "creg_test_libcpath.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../cregtools/mount_file_system.h"

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_file_system_initialize(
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

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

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
		/* Test mount_file_system_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
		/* Test mount_file_system_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_free(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_free(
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

	/* Test free without an initialized file system
	 */
	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_signal_abort(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_signal_abort(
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

	/* Test regular case
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_set_file and mount_file_system_get_file functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_set_file(
     void )
{
	libcerror_error_t *error         = NULL;
	libcreg_file_t *creg_file        = NULL;
	mount_file_system_t *file_system = NULL;
	libcreg_file_t *safe_file        = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_set_file(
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

	result = mount_file_system_get_file(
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

	result = mount_file_system_get_file(
	          NULL,
	          &safe_file,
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
	result = libcreg_file_initialize(
	          &creg_file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "creg_file",
	 creg_file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_set_file(
	          file_system,
	          creg_file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_file(
	          file_system,
	          &safe_file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "safe_file",
	 safe_file );

	CREG_TEST_ASSERT_EQUAL_INTPTR(
	 "compare",
	 (intptr_t) safe_file,
	 (intptr_t) creg_file );

	result = mount_file_system_set_file(
	          file_system,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_file(
	          file_system,
	          &safe_file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_IS_NULL(
	 "safe_file",
	 safe_file );

	result = mount_file_system_get_file(
	          file_system,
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

	result = mount_file_system_free(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_free(
	          &creg_file,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( creg_file != NULL )
	{
		libcreg_file_free(
		 &creg_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_mounted_timestamp function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_get_mounted_timestamp(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	uint64_t mounted_timestamp        = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_get_mounted_timestamp(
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

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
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

	/* Test regular case
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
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

	mounted_timestamp = 0;

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "mounted_timestamp",
	 mounted_timestamp,
	 (uint64_t) 0 );

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_key_by_path function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_get_key_by_path(
     void )
{
	libcerror_error_t *error         = NULL;
	libcreg_key_t *creg_key          = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_get_key_by_path(
	          NULL,
	          _SYSTEM_STRING( "test" ),
	          4,
	          &creg_key,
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

	result = mount_file_system_get_key_by_path(
	          NULL,
	          NULL,
	          0,
	          &creg_key,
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

	/* Test with a file system without a file
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a relative path
	 */
	result = mount_file_system_get_key_by_path(
	          file_system,
	          _SYSTEM_STRING( "test" ),
	          4,
	          &creg_key,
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
	result = mount_file_system_get_key_by_path(
	          file_system,
	          _SYSTEM_STRING( "\\test" ),
	          5,
	          &creg_key,
	          &error );
#else
	result = mount_file_system_get_key_by_path(
	          file_system,
	          _SYSTEM_STRING( "/test" ),
	          5,
	          &creg_key,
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

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( creg_key != NULL )
	{
		libcreg_key_free(
		 &creg_key,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_value_name_from_filename function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_get_value_name_from_filename(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t *value_name    = NULL;
	size_t value_name_size            = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_get_value_name_from_filename(
	          NULL,
	          _SYSTEM_STRING( "TestName" ),
	          8,
	          &value_name,
	          &value_name_size,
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

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          NULL,
	          0,
	          &value_name,
	          &value_name_size,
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

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "TestName" ),
	          0,
	          &value_name,
	          &value_name_size,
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

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "TestName" ),
	          8,
	          NULL,
	          &value_name_size,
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

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "TestName" ),
	          8,
	          &value_name,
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

	/* Test regular case
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "TestName" ),
	          8,
	          &value_name,
	          &value_name_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "value_name",
	 value_name );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "value_name_size",
	 value_name_size,
	 (size_t) 9 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "compare",
	 system_string_compare(
	                value_name,
	                _SYSTEM_STRING( "TestName" ),
	                8 ),
	 0 );

	memory_free(
	 value_name );

	value_name = NULL;

#if !defined( WINAPI )

	/* Test escaped character in the filename
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "\\x1f" ),
	          4,
	          &value_name,
	          &value_name_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "value_name",
	 value_name );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "value_name_size",
	 value_name_size,
	 (size_t) 5 );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "value_name[ 0 ]",
	 (uint8_t) value_name[ 0 ],
	 (uint8_t) 0x1f );

	memory_free(
	 value_name );

	value_name = NULL;

	/* Test error cases with an invalid escaped character
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "\\xzz" ),
	          4,
	          &value_name,
	          &value_name_size,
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

	/* Test error cases with an escaped character value out of bounds
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "\\x41" ),
	          4,
	          &value_name,
	          &value_name_size,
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

	/* Test error cases with a trailing escape character
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "\\" ),
	          1,
	          &value_name,
	          &value_name_size,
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

	/* Test error cases with an unsupported character after the escape character
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "\\a" ),
	          2,
	          &value_name,
	          &value_name_size,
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

#endif /* !defined( WINAPI ) */

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( value_name != NULL )
	{
		memory_free(
		 value_name );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_value_by_filename function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_get_value_by_filename(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	libcreg_value_t *creg_value      = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_get_value_by_filename(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "TestName" ),
	          8,
	          &creg_value,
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

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test without a key
	 */
	result = mount_file_system_get_value_by_filename(
	          file_system,
	          NULL,
	          _SYSTEM_STRING( "TestName" ),
	          8,
	          &creg_value,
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

	/* Test without a key using the default value filename
	 */
	result = mount_file_system_get_value_by_filename(
	          file_system,
	          NULL,
	          _SYSTEM_STRING( "(default)" ),
	          9,
	          &creg_value,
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

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( creg_value != NULL )
	{
		libcreg_value_free(
		 &creg_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_filename_from_key function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_get_filename_from_key(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t *filename      = NULL;
	size_t filename_size              = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_get_filename_from_key(
	          NULL,
	          NULL,
	          &filename,
	          &filename_size,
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

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test without a key
	 */
	result = mount_file_system_get_filename_from_key(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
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

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_filename_from_value function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_get_filename_from_value(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t *filename      = NULL;
	size_t filename_size              = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_get_filename_from_value(
	          NULL,
	          NULL,
	          &filename,
	          &filename_size,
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

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test without a value
	 */
	result = mount_file_system_get_filename_from_value(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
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

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	return( 0 );
}

/* Tests the mount_file_system functions argument validation
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_validation(
      void )
{
	libcerror_error_t *error     = NULL;
	mount_file_system_t *file_system = NULL;
	libcreg_key_t *creg_key      = NULL;
	libcreg_value_t *creg_value  = NULL;
	system_character_t *value_name = NULL;
	size_t value_name_size        = 0;
	uint64_t mounted_timestamp    = 0;
	int result                   = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_system_set_file with a NULL file
	 */
	result = mount_file_system_set_file(
	          file_system,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_system_get_mounted_timestamp with a NULL timestamp
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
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

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_system_get_value_name_from_filename with invalid arguments
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          NULL,
	          0,
	          &value_name,
	          &value_name_size,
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

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          (size_t) SSIZE_MAX,
	          &value_name,
	          &value_name_size,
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

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          NULL,
	          &value_name_size,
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

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          &value_name,
	          NULL,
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
		system_character_t filename[ 6 ] = { 'T', 'e', 's', 't', 0xed, 0 };

		/* Test mount_file_system_get_value_name_from_filename with an invalid UTF-8 filename
		 */
		result = mount_file_system_get_value_name_from_filename(
		          file_system,
		          filename,
		          5,
		          &value_name,
		          &value_name_size,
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

			if( value_name != NULL )
			{
				memory_free(
				 value_name );

				value_name = NULL;
			}
		}
	}
	{
		system_character_t filename[ 9 ] = { '\\', 'x', '0', '3', '\\', 'x', '4', '1', 0 };

		/* Test mount_file_system_get_value_name_from_filename with an escaped filename
		 */
		result = mount_file_system_get_value_name_from_filename(
		          file_system,
		          filename,
		          8,
		          &value_name,
		          &value_name_size,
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

			if( value_name != NULL )
			{
				memory_free(
				 value_name );

				value_name = NULL;
			}
		}
	}
	{
		system_character_t filename[ 6 ] = { '\\', '\\', 'x', '0', '3', 0 };

		/* Test mount_file_system_get_value_name_from_filename with a doubled escape filename
		 */
		result = mount_file_system_get_value_name_from_filename(
		          file_system,
		          filename,
		          5,
		          &value_name,
		          &value_name_size,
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

			if( value_name != NULL )
			{
				memory_free(
				 value_name );

				value_name = NULL;
			}
		}
	}
	{
		system_character_t filename[ 6 ] = { '\\', 'q', '0', '3', 't', 0 };

		/* Test mount_file_system_get_value_name_from_filename with an invalid escape filename
		 */
		result = mount_file_system_get_value_name_from_filename(
		          file_system,
		          filename,
		          5,
		          &value_name,
		          &value_name_size,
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

			if( value_name != NULL )
			{
				memory_free(
				 value_name );

				value_name = NULL;
			}
		}
	}
	{
		system_character_t filename[ 12 ] = { '\\', 'U', '0', '0', '0', '0', '0', '0', '0', '3', 't', 0 };

		/* Test mount_file_system_get_value_name_from_filename with an invalid escaped filename
		 */
		result = mount_file_system_get_value_name_from_filename(
		          file_system,
		          filename,
		          11,
		          &value_name,
		          &value_name_size,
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

			if( value_name != NULL )
			{
				memory_free(
				 value_name );

				value_name = NULL;
			}
		}
	}

	/* Test mount_file_system_get_value_by_filename with invalid arguments
	 */
	result = mount_file_system_get_value_by_filename(
	          file_system,
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          &creg_value,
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

	result = mount_file_system_get_value_by_filename(
	          file_system,
	          creg_key,
	          NULL,
	          0,
	          &creg_value,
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

	/* Test mount_file_system_get_filename_from_key with invalid arguments
	 */
	result = mount_file_system_get_filename_from_key(
	          file_system,
	          NULL,
	          NULL,
	          NULL,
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

	/* Test mount_file_system_get_filename_from_value with invalid arguments
	 */
	result = mount_file_system_get_filename_from_value(
	          file_system,
	          NULL,
	          NULL,
	          NULL,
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

	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( value_name != NULL )
	{
		memory_free(
		 value_name );
	}
	if( creg_key != NULL )
	{
		libcreg_key_free(
		 &creg_key,
		 NULL );
	}
	if( creg_value != NULL )
	{
		libcreg_value_free(
		 &creg_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system functions with an input file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_with_input(
     const system_character_t *source )
{
	system_character_t nonexistent_path[ 17 ] = { LIBCPATH_SEPARATOR, 'n', 'o', 'n', 'e', 'x', 'i', 's', 't', 'e', 'n', 't', LIBCPATH_SEPARATOR, 'k', 'e', 'y', 0 };
	system_character_t root_path[ 2 ]         = { LIBCPATH_SEPARATOR, 0 };
	libcerror_error_t *error                  = NULL;
	libcreg_file_t *creg_file                 = NULL;
	libcreg_key_t *creg_key                   = NULL;
	libcreg_key_t *path_creg_key              = NULL;
	libcreg_key_t *sub_creg_key               = NULL;
	libcreg_value_t *creg_value               = NULL;
	mount_file_system_t *file_system          = NULL;
	system_character_t *filename              = NULL;
	system_character_t *value_name            = NULL;
	size_t filename_size                      = 0;
	size_t value_name_size                    = 0;
	int result                                = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests           = 1;
	int test_number                           = 0;
#endif

	/* Open the source file
	 */
	result = libcreg_file_initialize(
	          &creg_file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_open(
	          creg_file,
	          source,
	          LIBCREG_OPEN_READ,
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

		result = libcreg_file_get_root_key(
		          creg_file,
		          &creg_key,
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

			/* Retrieve a sub key with a non-empty name for the memory fault tests
			 */
			result = libcreg_key_get_sub_key_by_index(
			          creg_key,
			          0,
			          &sub_creg_key,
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
			}

			result = mount_file_system_initialize(
			          &file_system,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = mount_file_system_set_file(
			          file_system,
			          creg_file,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			/* Test mount_file_system_get_key_by_path with valid and invalid paths
			 */
			result = mount_file_system_get_key_by_path(
			          file_system,
			          root_path,
			          1,
			          &path_creg_key,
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

				if( path_creg_key != NULL )
				{
					result = libcreg_key_free(
					          &path_creg_key,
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
			result = mount_file_system_get_key_by_path(
			          file_system,
			          nonexistent_path,
			          16,
			          &path_creg_key,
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

				if( path_creg_key != NULL )
				{
					result = libcreg_key_free(
					          &path_creg_key,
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

			/* Test mount_file_system_get_value_name_from_filename with
			 * valid and invalid filenames
			 */
			result = mount_file_system_get_value_name_from_filename(
			          file_system,
			          _SYSTEM_STRING( "Test" ),
			          4,
			          &value_name,
			          &value_name_size,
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

				if( value_name != NULL )
				{
					memory_free(
					 value_name );

					value_name = NULL;
				}
			}

			/* Test mount_file_system_get_value_by_filename with an invalid filename
			 */
			result = mount_file_system_get_value_by_filename(
			          file_system,
			          creg_key,
			          _SYSTEM_STRING( "NonExistentValue" ),
			          16,
			          &creg_value,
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

				if( creg_value != NULL )
				{
					libcreg_value_free(
					 &creg_value,
					 NULL );
				}
			}

			/* Test mount_file_system_get_filename_from_key and
			 * mount_file_system_get_filename_from_value
			 */
			result = mount_file_system_get_filename_from_key(
			          file_system,
			          creg_key,
			          &filename,
			          &filename_size,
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

				if( filename != NULL )
				{
					memory_free(
					 filename );

					filename = NULL;
				}
			}

			result = mount_file_system_get_filename_from_value(
			          file_system,
			          creg_value,
			          &filename,
			          &filename_size,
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

				if( filename != NULL )
				{
					memory_free(
					 filename );

					filename = NULL;
				}
			}

#if defined( HAVE_CREG_TEST_MEMORY )
			for( test_number = 0;
			     test_number < number_of_malloc_fail_tests;
			     test_number++ )
			{
				/* Test mount_file_system_get_value_name_from_filename with malloc failing
				 */
				creg_test_malloc_attempts_before_fail = test_number;

				result = mount_file_system_get_value_name_from_filename(
				          file_system,
				          _SYSTEM_STRING( "Test" ),
				          4,
				          &value_name,
				          &value_name_size,
				          &error );

				if( creg_test_malloc_attempts_before_fail != -1 )
				{
					creg_test_malloc_attempts_before_fail = -1;

					if( value_name != NULL )
					{
						memory_free(
						 value_name );

						value_name = NULL;
					}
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

			for( test_number = 0;
			     test_number < number_of_malloc_fail_tests;
			     test_number++ )
			{
				/* Test mount_file_system_get_filename_from_key with malloc failing
				 */
				creg_test_malloc_attempts_before_fail = test_number;

				result = mount_file_system_get_filename_from_key(
				          file_system,
				          sub_creg_key,
				          &filename,
				          &filename_size,
				          &error );

				if( creg_test_malloc_attempts_before_fail != -1 )
				{
					creg_test_malloc_attempts_before_fail = -1;

					if( filename != NULL )
					{
						memory_free(
						 filename );

						filename = NULL;
					}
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

			result = mount_file_system_free(
			          &file_system,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( sub_creg_key != NULL )
			{
				result = libcreg_key_free(
				          &sub_creg_key,
				          &error );

				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				CREG_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
			if( creg_key != NULL )
			{
				result = libcreg_key_free(
				          &creg_key,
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

		result = libcreg_file_close(
		          creg_file,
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

	result = libcreg_file_free(
	          &creg_file,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( value_name != NULL )
	{
		memory_free(
		 value_name );
	}
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	if( creg_value != NULL )
	{
		libcreg_value_free(
		 &creg_value,
		 NULL );
	}
	if( path_creg_key != NULL )
	{
		libcreg_key_free(
		 &path_creg_key,
		 NULL );
	}
	if( creg_key != NULL )
	{
		libcreg_key_free(
		 &creg_key,
		 NULL );
	}
	if( sub_creg_key != NULL )
	{
		libcreg_key_free(
		 &sub_creg_key,
		 NULL );
	}
	if( creg_file != NULL )
	{
		libcreg_file_free(
		 &creg_file,
		 NULL );
	}
	return( 0 );
}

#if !defined( WINAPI )

/* Tests mount_file_system_get_value_name_from_filename with invalid and truncated escaped characters
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_get_value_name_from_filename_invalid(
     void )
{
	const system_character_t *filenames[ 3 ] = {
		_SYSTEM_STRING( "\\x0g" ),
		_SYSTEM_STRING( "\\xag" ),
		_SYSTEM_STRING( "\\x1f" ) };

	/* The last filename length ends within the escaped character
	 */
	size_t filename_lengths[ 3 ]     = { 4, 4, 3 };

	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t *value_name   = NULL;
	size_t value_name_size           = 0;
	int result                       = 0;
	int test_number                  = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = mount_file_system_get_value_name_from_filename(
		          file_system,
		          filenames[ test_number ],
		          filename_lengths[ test_number ],
		          &value_name,
		          &value_name_size,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "value_name",
		 value_name );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = mount_file_system_free(
	          &file_system,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#endif /* !defined( WINAPI ) */

#if defined( CREG_TEST_CLOCK_GETTIME_HOOK )

/* Tests mount_file_system_initialize with clock_gettime failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_system_initialize_clock_failure(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	creg_test_clock_gettime_attempts_before_fail = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	creg_test_clock_gettime_attempts_before_fail = -1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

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

#endif /* defined( CREG_TEST_CLOCK_GETTIME_HOOK ) */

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
	 "mount_file_system_initialize",
	 creg_test_tools_mount_file_system_initialize );

	CREG_TEST_RUN(
	 "mount_file_system_free",
	 creg_test_tools_mount_file_system_free );

	CREG_TEST_RUN(
	 "mount_file_system_signal_abort",
	 creg_test_tools_mount_file_system_signal_abort );

	CREG_TEST_RUN(
	 "mount_file_system_set_file",
	 creg_test_tools_mount_file_system_set_file );

	CREG_TEST_RUN(
	 "mount_file_system_get_mounted_timestamp",
	 creg_test_tools_mount_file_system_get_mounted_timestamp );

	CREG_TEST_RUN(
	 "mount_file_system_get_key_by_path",
	 creg_test_tools_mount_file_system_get_key_by_path );

	CREG_TEST_RUN(
	 "mount_file_system_get_value_name_from_filename",
	 creg_test_tools_mount_file_system_get_value_name_from_filename );

	CREG_TEST_RUN(
	 "mount_file_system_get_value_by_filename",
	 creg_test_tools_mount_file_system_get_value_by_filename );

	CREG_TEST_RUN(
	 "mount_file_system_get_filename_from_key",
	 creg_test_tools_mount_file_system_get_filename_from_key );

	CREG_TEST_RUN(
	 "mount_file_system_get_filename_from_value",
	 creg_test_tools_mount_file_system_get_filename_from_value );

	CREG_TEST_RUN(
	 "mount_file_system_validation",
	 creg_test_tools_mount_file_system_validation );

#if defined( CREG_TEST_CLOCK_GETTIME_HOOK )

	CREG_TEST_RUN(
	 "mount_file_system_initialize",
	 creg_test_tools_mount_file_system_initialize_clock_failure );

#endif /* defined( CREG_TEST_CLOCK_GETTIME_HOOK ) */

	if( source != NULL )
	{
		CREG_TEST_RUN_WITH_ARGS(
		 "mount_file_system with input",
		 creg_test_tools_mount_file_system_with_input,
		 source );
	}

#if !defined( WINAPI )

	CREG_TEST_RUN(
	 "mount_file_system_get_value_name_from_filename",
	 creg_test_tools_mount_file_system_get_value_name_from_filename_invalid );

#endif /* !defined( WINAPI ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
