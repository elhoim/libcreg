/*
 * Tools mount_path_string functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_libcpath.h"
#include "creg_test_libcreg.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../cregtools/mount_path_string.h"

#if defined( WINAPI ) || defined( __MINGW32__ )
#define ESCAPE_CHARACTER (system_character_t) '^'
#else
#define ESCAPE_CHARACTER (system_character_t) '\\'
#endif

/* Tests the mount_path_string_copy_hexadecimal_to_integer_32_bit function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit(
     void )
{
	system_character_t error_string[ 5 ]     = { '2', '0', 'Z', '8', 0 };
	system_character_t lowercase_string[ 5 ] = { '2', '0', 'a', 'b', 0 };
	system_character_t string[ 5 ]             = { '2', '0', '2', '8', 0 };
	libcerror_error_t *error             = NULL;
	uint32_t value_32bit                 = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
	          &value_32bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x2028 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          lowercase_string,
	          4,
	          &value_32bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x20ab );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          NULL,
	          4,
	          &value_32bit,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          0,
	          &value_32bit,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          (size_t) SSIZE_MAX + 1,
	          &value_32bit,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          error_string,
	          4,
	          &value_32bit,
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

/* Tests the mount_path_string_copy_from_key_path function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_path_string_copy_from_key_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t key_path3[ 5 ]       = { 't', 'e', 0x2028, 't', 0 };
	system_character_t key_path4[ 5 ]       = { 't', 'e', '\\', 't', 0 };
	system_character_t key_path5[ 5 ]       = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ] = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
	system_character_t expected_path5[ 6 ]  = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t key_path3[ 7 ]       = { 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t key_path4[ 5 ]       = { 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	system_character_t key_path5[ 5 ]       = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ] = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
#if defined( WINAPI ) || defined( __MINGW32__ )
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
#else
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '2', 'f', 't', 0 };
#endif
	system_character_t expected_path5[ 6 ]  = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	system_character_t key_path1[ 5 ]       = { 't', 'e', 's', 't', 0 };
	system_character_t key_path2[ 5 ]       = { 't', 'e', 0x03, 't', 0 };
	system_character_t expected_path1[ 5 ]  = { 't', 'e', 's', 't', 0 };
	libcerror_error_t *error                = NULL;
	system_character_t *path                = NULL;
	size_t path_size                        = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path1,
	          4,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path1,
	          5 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path2,
	          4,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path2,
	          8 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path3,
	          4,
	          &error );
#else
	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path3,
	          6,
	          &error );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );
#else
	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 61 );
#endif
	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path3,
	          14 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path4,
	          4,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path4,
	          8 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path5,
	          4,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path5,
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_from_key_path(
	          NULL,
	          &path_size,
	          key_path1,
	          4,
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

	result = mount_path_string_copy_from_key_path(
	          &path,
	          NULL,
	          key_path1,
	          4,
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

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          NULL,
	          4,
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

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path1,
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

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path1,
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_CREG_TEST_MEMORY )
	{
		int number_of_malloc_fail_tests = 1;
		int test_number                 = 0;

		for( test_number = 0;
		     test_number < number_of_malloc_fail_tests;
		     test_number++ )
		{
			/* Test mount_path_string_copy_from_key_path with malloc failing
			 */
			creg_test_malloc_attempts_before_fail = test_number;

			result = mount_path_string_copy_from_key_path(
			          &path,
			          &path_size,
			          key_path1,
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

				CREG_TEST_ASSERT_IS_NULL(
				 "path",
				 path );

				CREG_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	{
		system_character_t key_path_exceeds_maximum[ 5 ] = { 't', 'e', 's', 't', 0 };

		result = mount_path_string_copy_from_key_path(
		          &path,
		          &path_size,
		          key_path_exceeds_maximum,
		          (size_t) ( ( SSIZE_MAX - 1 ) / ( sizeof( system_character_t ) * 10 ) ) + 1,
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
	}

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	{
		system_character_t key_path_invalid[ 4 ] = { 't', 'e', 0xd800, 't', 0 };

		result = mount_path_string_copy_from_key_path(
		          &path,
		          &path_size,
		          key_path_invalid,
		          3,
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

			memory_free(
			 path );

			path = NULL;
		}
	}
	{
		system_character_t key_path_special[ 9 ] = {
			0x0000e000, 0x0000f8ff, 0x0000fdd0, 0x0000fffe,
			0x000f0000, 0x000ffffd, 0x00100000, 0x0010fffd,
			0 };

		result = mount_path_string_copy_from_key_path(
		          &path,
		          &path_size,
		          key_path_special,
		          8,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "path",
		 path );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		memory_free(
		 path );

		path = NULL;
	}
#else
	{
		system_character_t key_path_invalid[ 7 ] = { 't', 'e', 0xed, 0xa0, 0x80, 't', 0 };

		result = mount_path_string_copy_from_key_path(
		          &path,
		          &path_size,
		          key_path_invalid,
		          5,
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

			memory_free(
			 path );

			path = NULL;
		}
	}
	{
		system_character_t key_path_special[ 29 ] = {
			0xee, 0x80, 0x80, 0xef, 0xa3, 0xbf, 0xef, 0xb7,
			0x90, 0xef, 0xbf, 0xbe, 0xf3, 0xb0, 0x80, 0x80,
			0xf3, 0xbf, 0xbf, 0xbd, 0xf4, 0x80, 0x80, 0x80,
			0xf4, 0x8f, 0xbf, 0xbd, 0 };

		result = mount_path_string_copy_from_key_path(
		          &path,
		          &path_size,
		          key_path_special,
		          28,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "path",
		 path );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		memory_free(
		 path );

		path = NULL;
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	{
		system_character_t key_path_with_nul[ 5 ] = { 't', 'e', 0, 't', 0 };

		result = mount_path_string_copy_from_key_path(
		          &path,
		          &path_size,
		          key_path_with_nul,
		          4,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "path",
		 path );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		memory_free(
		 path );

		path = NULL;
	}

	return( 1 );

on_error:
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_path_string_copy_to_key_path function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_path_string_copy_to_key_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t expected_key_path3[ 6 ] = { LIBCREG_SEPARATOR, 't', 'e', 0x2028, 't', 0 };
	system_character_t expected_key_path4[ 6 ] = { LIBCREG_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]             = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t expected_key_path3[ 8 ] = { LIBCREG_SEPARATOR, 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t expected_key_path4[ 6 ] = { LIBCREG_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]             = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif

	system_character_t expected_key_path1[ 6 ] = { LIBCREG_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t expected_key_path2[ 6 ] = { LIBCREG_SEPARATOR, 't', 'e', 0x03, 't', 0 };
	system_character_t expected_key_path5[ 6 ] = { LIBCREG_SEPARATOR, 't', 'e', LIBCREG_SEPARATOR, 't', 0 };
	system_character_t path1[ 6 ]              = { LIBCPATH_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t path5[ 6 ]              = { LIBCPATH_SEPARATOR, 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	libcerror_error_t *error                   = NULL;
	system_character_t *key_path               = NULL;
	size_t key_path_size                       = 0;
	int result                                 = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_to_key_path(
	          path1,
	          5,
	          &key_path,
	          &key_path_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 6 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path1,
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path2,
	          8,
	          &key_path,
	          &key_path_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 9 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path2,
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path3,
	          14,
	          &key_path,
	          &key_path_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 15 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = memory_compare(
	          key_path,
	          expected_key_path3,
	          6 );
#else
	result = memory_compare(
	          key_path,
	          expected_key_path3,
	          8 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path4,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 7 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path4,
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path5,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 7 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path5,
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_to_key_path(
	          NULL,
	          5,
	          &key_path,
	          &key_path_size,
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

	result = mount_path_string_copy_to_key_path(
	          path1,
	          0,
	          &key_path,
	          &key_path_size,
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

	result = mount_path_string_copy_to_key_path(
	          path1,
	          (size_t) SSIZE_MAX + 1,
	          &key_path,
	          &key_path_size,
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

	result = mount_path_string_copy_to_key_path(
	          path1,
	          5,
	          NULL,
	          &key_path_size,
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

	result = mount_path_string_copy_to_key_path(
	          path1,
	          5,
	          &key_path,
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

#if defined( HAVE_CREG_TEST_MEMORY )
	{
		int number_of_malloc_fail_tests = 1;
		int test_number                 = 0;

		for( test_number = 0;
		     test_number < number_of_malloc_fail_tests;
		     test_number++ )
		{
			/* Test mount_path_string_copy_to_key_path with malloc failing
			 */
			creg_test_malloc_attempts_before_fail = test_number;

			result = mount_path_string_copy_to_key_path(
			          path1,
			          5,
			          &key_path,
			          &key_path_size,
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

				CREG_TEST_ASSERT_IS_NULL(
				 "key_path",
				 key_path );

				CREG_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	{
		system_character_t path_exceeds_maximum[ 2 ] = { LIBCPATH_SEPARATOR, 0 };

		result = mount_path_string_copy_to_key_path(
		          path_exceeds_maximum,
		          (size_t) ( ( SSIZE_MAX / sizeof( system_character_t ) ) + 1 ),
		          &key_path,
		          &key_path_size,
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
	}

	{
		system_character_t path_with_nul[ 6 ] = { LIBCPATH_SEPARATOR, 't', 'e', 0, 't', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_with_nul,
		          5,
		          &key_path,
		          &key_path_size,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "key_path",
		 key_path );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		memory_free(
		 key_path );

		key_path = NULL;
	}

	{
		system_character_t path_trailing_escape[ 5 ]     = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 0 };

		result = mount_path_string_copy_to_key_path(
		          path_trailing_escape,
		          4,
		          &key_path,
		          &key_path_size,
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
	}

	{
		system_character_t path_short_x_escape[ 6 ]               = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'x', '0', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_short_x_escape,
		          5,
		          &key_path,
		          &key_path_size,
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
	}

	{
		system_character_t path_invalid_x_escape[ 7 ]             = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'x', 'Z', 'Z', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_invalid_x_escape,
		          6,
		          &key_path,
		          &key_path_size,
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
	}

	{
		system_character_t path_out_of_bounds_x_escape[ 7 ]           = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'x', '4', '1', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_out_of_bounds_x_escape,
		          6,
		          &key_path,
		          &key_path_size,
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
	}

	{
		system_character_t path_short_u_escape[ 7 ]               = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', '0', '0', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_short_u_escape,
		          5,
		          &key_path,
		          &key_path_size,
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
	}

	{
		system_character_t path_invalid_u_escape[ 13 ]             = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', 'Z', 'Z', 'Z', 'Z', 'Z', 'Z', 'Z', 'Z', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_invalid_u_escape,
		          10,
		          &key_path,
		          &key_path_size,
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
	}
	/* Test with an invalid last hexadecimal digit and with a value that does not need to be escaped
	 */
	{
		system_character_t invalid_paths[ 2 ][ 13 ] = {
			{ LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '0', '0', '0', 'g', 0 },
			{ LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '0', '0', '4', '1', 0 } };

		int path_index = 0;

		for( path_index = 0;
		     path_index < 2;
		     path_index++ )
		{
			result = mount_path_string_copy_to_key_path(
			          invalid_paths[ path_index ],
			          12,
			          &key_path,
			          &key_path_size,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "key_path",
			 key_path );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}


	{
		system_character_t path_out_of_bounds_u_escape[ 13 ]           = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '0', '0', '4', '1', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_out_of_bounds_u_escape,
		          10,
		          &key_path,
		          &key_path_size,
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
	}

	{
		system_character_t path_invalid_escape[ 5 ]                 = { LIBCPATH_SEPARATOR, 't', ESCAPE_CHARACTER, 'q', 0 };

		result = mount_path_string_copy_to_key_path(
		          path_invalid_escape,
		          4,
		          &key_path,
		          &key_path_size,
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
	}

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	{
		system_character_t path_invalid_utf16[ 5 ]                 = { LIBCPATH_SEPARATOR, 't', 'e', 0xd800, 0 };

		result = mount_path_string_copy_to_key_path(
		          path_invalid_utf16,
		          3,
		          &key_path,
		          &key_path_size,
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

			memory_free(
			 key_path );

			key_path = NULL;
		}
	}
#else
	{
		system_character_t path_invalid_utf8[ 7 ]                   = { LIBCPATH_SEPARATOR, 't', 'e', 0xed, 0xa0, 0x80, 0 };

		result = mount_path_string_copy_to_key_path(
		          path_invalid_utf8,
		          5,
		          &key_path,
		          &key_path_size,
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

			memory_free(
			 key_path );

			key_path = NULL;
		}
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );

on_error:
	if( key_path != NULL )
	{
		memory_free(
		 key_path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

/* Tests mount_path_string_copy_to_key_path with the escaped characters that are allowed
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_path_string_copy_to_key_path_escaped(
     void )
{
	const char *escaped_characters[ 14 ] = {
		"x01",
		"x7f",
		"x9f",
		"U00002029",
		"U0000e000",
		"U0000f8ff",
		"U0000fdd0",
		"U0000fddf",
		"U0000fffe",
		"U0001ffff",
		"U000f0000",
		"U000ffffd",
		"U00100000",
		"U0010fffd" };

	uint8_t expected_characters[ 14 ][ 5 ] = {
		{ 0x01, 0x00, 0x00, 0x00, 0x00 },
		{ 0x7f, 0x00, 0x00, 0x00, 0x00 },
		{ 0xc2, 0x9f, 0x00, 0x00, 0x00 },
		{ 0xe2, 0x80, 0xa9, 0x00, 0x00 },
		{ 0xee, 0x80, 0x80, 0x00, 0x00 },
		{ 0xef, 0xa3, 0xbf, 0x00, 0x00 },
		{ 0xef, 0xb7, 0x90, 0x00, 0x00 },
		{ 0xef, 0xb7, 0x9f, 0x00, 0x00 },
		{ 0xef, 0xbf, 0xbe, 0x00, 0x00 },
		{ 0xf0, 0x9f, 0xbf, 0xbf, 0x00 },
		{ 0xf3, 0xb0, 0x80, 0x80, 0x00 },
		{ 0xf3, 0xbf, 0xbf, 0xbd, 0x00 },
		{ 0xf4, 0x80, 0x80, 0x80, 0x00 },
		{ 0xf4, 0x8f, 0xbf, 0xbd, 0x00 } };

	system_character_t path[ 16 ];

	libcerror_error_t *error     = NULL;
	system_character_t *key_path = NULL;
	size_t character_length      = 0;
	size_t key_path_size         = 0;
	size_t path_length           = 0;
	int result                   = 0;
	int test_number              = 0;

	for( test_number = 0;
	     test_number < 14;
	     test_number++ )
	{
		path[ 0 ] = LIBCPATH_SEPARATOR;
		path[ 1 ] = ESCAPE_CHARACTER;

		for( path_length = 0;
		     escaped_characters[ test_number ][ path_length ] != 0;
		     path_length++ )
		{
			path[ path_length + 2 ] = (system_character_t) escaped_characters[ test_number ][ path_length ];
		}
		path_length        += 2;
		path[ path_length ] = 0;

		result = mount_path_string_copy_to_key_path(
		          path,
		          path_length,
		          &key_path,
		          &key_path_size,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "key_path",
		 key_path );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		character_length = narrow_string_length(
		                    (char *) expected_characters[ test_number ] );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "separator",
		 (int) key_path[ 0 ],
		 (int) LIBCREG_SEPARATOR );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "character",
		 memory_compare(
		  &( key_path[ 1 ] ),
		  expected_characters[ test_number ],
		  character_length + 1 ),
		 0 );

		memory_free(
		 key_path );

		key_path = NULL;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key_path != NULL )
	{
		memory_free(
		 key_path );
	}
	return( 0 );
}

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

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
	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

	CREG_TEST_RUN(
	 "mount_path_string_copy_hexadecimal_to_integer_32_bit",
	 creg_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit )

	CREG_TEST_RUN(
	 "mount_path_string_copy_from_key_path",
	 creg_test_tools_mount_path_string_copy_from_key_path )

	CREG_TEST_RUN(
	 "mount_path_string_copy_to_key_path",
	 creg_test_tools_mount_path_string_copy_to_key_path )

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	CREG_TEST_RUN(
	 "mount_path_string_copy_to_key_path",
	 creg_test_tools_mount_path_string_copy_to_key_path_escaped );

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

