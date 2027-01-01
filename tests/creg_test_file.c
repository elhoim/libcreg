/*
 * Library file type test program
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

#include "creg_test_functions.h"
#include "creg_test_getopt.h"
#include "creg_test_libbfio.h"
#include "creg_test_libcerror.h"
#include "creg_test_libcreg.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_rwlock.h"
#include "creg_test_unused.h"

#include "../libcreg/libcreg_definitions.h"
#include "../libcreg/libcreg_file.h"
#include "../libcreg/libcreg_libfcache.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make creg_test_file generate verbose output
#define CREG_TEST_FILE_VERBOSE
 */

#if !defined( LIBCREG_HAVE_BFIO )

LIBCREG_EXTERN \
int libcreg_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBCREG_EXTERN \
int libcreg_file_open_file_io_handle(
     libcreg_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libcreg_error_t **error );

#endif /* !defined( LIBCREG_HAVE_BFIO ) */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int creg_test_file_open_source(
     libcreg_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "creg_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libcreg_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = libcreg_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libcreg_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int creg_test_file_close_source(
     libcreg_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "creg_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libcreg_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libcreg_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libcreg_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libcreg_file_t *file            = NULL;
	int result                      = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libcreg_file_initialize(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_free(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_initialize(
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

	file = (libcreg_file_t *) 0x12345678UL;

	result = libcreg_file_initialize(
	          &file,
	          &error );

	file = NULL;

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
		/* Test libcreg_file_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_file_initialize(
		          &file,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libcreg_file_free(
				 &file,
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
			 "file",
			 file );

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
		/* Test libcreg_file_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = libcreg_file_initialize(
		          &file,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libcreg_file_free(
				 &file,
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
			 "file",
			 file );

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
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_file_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_file_free(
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

/* Tests the libcreg_file_open function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libcreg_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = creg_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_initialize(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libcreg_file_open(
	          file,
	          narrow_source,
	          LIBCREG_OPEN_READ,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_open(
	          NULL,
	          narrow_source,
	          LIBCREG_OPEN_READ,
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

	result = libcreg_file_open(
	          file,
	          NULL,
	          LIBCREG_OPEN_READ,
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

	result = libcreg_file_open(
	          file,
	          narrow_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libcreg_file_open(
	          file,
	          narrow_source,
	          LIBCREG_OPEN_READ,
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

	/* Clean up
	 */
	result = libcreg_file_free(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libcreg_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libcreg_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = creg_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_initialize(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libcreg_file_open_wide(
	          file,
	          wide_source,
	          LIBCREG_OPEN_READ,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_open_wide(
	          NULL,
	          wide_source,
	          LIBCREG_OPEN_READ,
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

	result = libcreg_file_open_wide(
	          file,
	          NULL,
	          LIBCREG_OPEN_READ,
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

	result = libcreg_file_open_wide(
	          file,
	          wide_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libcreg_file_open_wide(
	          file,
	          wide_source,
	          LIBCREG_OPEN_READ,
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

	/* Clean up
	 */
	result = libcreg_file_free(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libcreg_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_file_t *file             = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_initialize(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libcreg_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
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

	result = libcreg_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBCREG_OPEN_READ,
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

	result = libcreg_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = libcreg_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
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

	/* Clean up
	 */
	result = libcreg_file_free(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_file_close function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_file_close(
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

/* Tests the libcreg_file_open and libcreg_file_close functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libcreg_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libcreg_file_initialize(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcreg_file_open_wide(
	          file,
	          source,
	          LIBCREG_OPEN_READ,
	          &error );
#else
	result = libcreg_file_open(
	          file,
	          source,
	          LIBCREG_OPEN_READ,
	          &error );
#endif

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_close(
	          file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcreg_file_open_wide(
	          file,
	          source,
	          LIBCREG_OPEN_READ,
	          &error );
#else
	result = libcreg_file_open(
	          file,
	          source,
	          LIBCREG_OPEN_READ,
	          &error );
#endif

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_close(
	          file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libcreg_file_free(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_signal_abort(
     libcreg_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_file_signal_abort(
	          file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_signal_abort(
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

/* Tests the libcreg_file_is_corrupted function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_is_corrupted(
     libcreg_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_file_is_corrupted(
	          file,
	          &error );

	CREG_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_is_corrupted(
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

/* Tests the libcreg_file_get_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_get_ascii_codepage(
     libcreg_file_t *file )
{
	libcerror_error_t *error  = NULL;
	int ascii_codepage        = 0;
	int ascii_codepage_is_set = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libcreg_file_get_ascii_codepage(
	          file,
	          &ascii_codepage,
	          &error );

	CREG_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ascii_codepage_is_set = result;

	/* Test error cases
	 */
	result = libcreg_file_get_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	if( ascii_codepage_is_set != 0 )
	{
		result = libcreg_file_get_ascii_codepage(
		          file,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcreg_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_set_ascii_codepage(
     libcreg_file_t *file )
{
	int supported_codepages[ 15 ] = {
		LIBCREG_CODEPAGE_ASCII,
		LIBCREG_CODEPAGE_WINDOWS_874,
		LIBCREG_CODEPAGE_WINDOWS_932,
		LIBCREG_CODEPAGE_WINDOWS_936,
		LIBCREG_CODEPAGE_WINDOWS_949,
		LIBCREG_CODEPAGE_WINDOWS_950,
		LIBCREG_CODEPAGE_WINDOWS_1250,
		LIBCREG_CODEPAGE_WINDOWS_1251,
		LIBCREG_CODEPAGE_WINDOWS_1252,
		LIBCREG_CODEPAGE_WINDOWS_1253,
		LIBCREG_CODEPAGE_WINDOWS_1254,
		LIBCREG_CODEPAGE_WINDOWS_1255,
		LIBCREG_CODEPAGE_WINDOWS_1256,
		LIBCREG_CODEPAGE_WINDOWS_1257,
		LIBCREG_CODEPAGE_WINDOWS_1258 };

	int unsupported_codepages[ 17 ] = {
		LIBCREG_CODEPAGE_ISO_8859_1,
		LIBCREG_CODEPAGE_ISO_8859_2,
		LIBCREG_CODEPAGE_ISO_8859_3,
		LIBCREG_CODEPAGE_ISO_8859_4,
		LIBCREG_CODEPAGE_ISO_8859_5,
		LIBCREG_CODEPAGE_ISO_8859_6,
		LIBCREG_CODEPAGE_ISO_8859_7,
		LIBCREG_CODEPAGE_ISO_8859_8,
		LIBCREG_CODEPAGE_ISO_8859_9,
		LIBCREG_CODEPAGE_ISO_8859_10,
		LIBCREG_CODEPAGE_ISO_8859_11,
		LIBCREG_CODEPAGE_ISO_8859_13,
		LIBCREG_CODEPAGE_ISO_8859_14,
		LIBCREG_CODEPAGE_ISO_8859_15,
		LIBCREG_CODEPAGE_ISO_8859_16,
		LIBCREG_CODEPAGE_KOI8_R,
		LIBCREG_CODEPAGE_KOI8_U };

	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int index                = 0;
	int result               = 0;

	/* Test set ASCII codepage
	 */
	for( index = 0;
	     index < 15;
	     index++ )
	{
		codepage = supported_codepages[ index ];

		result = libcreg_file_set_ascii_codepage(
		          file,
		          codepage,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libcreg_file_set_ascii_codepage(
	          NULL,
	          LIBCREG_CODEPAGE_ASCII,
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

	for( index = 0;
	     index < 17;
	     index++ )
	{
		codepage = unsupported_codepages[ index ];

		result = libcreg_file_set_ascii_codepage(
		          file,
		          codepage,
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
	/* Clean up
	 */
	result = libcreg_file_set_ascii_codepage(
	          file,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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
	return( 0 );
}

/* Tests the libcreg_file_get_type function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_get_type(
     libcreg_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t type            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_file_get_type(
	          file,
	          &type,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_get_type(
	          NULL,
	          &type,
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

	result = libcreg_file_get_type(
	          file,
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

/* Tests the libcreg_file_get_root_key function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_get_root_key(
     libcreg_file_t *file )
{
	libcerror_error_t *error = NULL;
	libcreg_key_t *root_key  = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_file_get_root_key(
	          file,
	          &root_key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "root_key",
	 root_key );

	result = libcreg_key_free(
	          &root_key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_get_root_key(
	          NULL,
	          &root_key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "root_key",
	 root_key );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_root_key(
	          file,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "root_key",
	 root_key );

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
	if( root_key != NULL )
	{
		libcreg_key_free(
		 &root_key,
		 NULL );
	}
	return( 0 );
}

/* Synthetic CREG image (347 bytes) for standalone tests without external input
 */
uint8_t creg_test_file_data1[ 347 ] = {
	/* 0x00: CREG file header
	 */
	0x43, 0x52, 0x45, 0x47, 0x01, 0x00, 0x01, 0x00, 0xb0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x20: RGKN header
	 */
	0x52, 0x47, 0x4b, 0x4e, 0xb0, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x40: Root (area 0x20)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x3c, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	/* 0x5c: Software (area 0x3c)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
	0x74, 0x00, 0x00, 0x00, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x78: System (area 0x58)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00,
	/* 0x94: Child (area 0x74)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x02, 0x00, 0x00, 0x00,
	/* 0xb0: RGDB header (size=171=0xab)
	 */
	0x52, 0x47, 0x44, 0x42, 0xab, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xab, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Key name entry 0: "Software", 2 values, size=68
	 */
	0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x08, 0x00, 0x02, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x44, 0x65, 0x66, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
	0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00,
	/* Key name entry 1: "System", size=26
	 */
	0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x79, 0x73, 0x74, 0x65, 0x6d,
	/* Key name entry 2: "Child", size=25
	 */
	0x19, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x43, 0x68, 0x69, 0x6c, 0x64,
	/* Key name entry 3: unused (index=0xffff), size=20
	 */
	0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

/* Tests the libcreg_file_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_get_format_version(
     libcreg_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint16_t major_version   = 0;
	uint16_t minor_version   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_file_get_format_version(
	          file,
	          &major_version,
	          &minor_version,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_file_get_format_version(
	          NULL,
	          &major_version,
	          &minor_version,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_format_version(
	          file,
	          NULL,
	          &minor_version,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_format_version(
	          file,
	          &major_version,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the libcreg_file_get_key_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_get_key_by_utf8_path(
     libcreg_file_t *file )
{
	libcerror_error_t *error = NULL;
	libcreg_key_t *key       = NULL;
	int result               = 0;

	/* Test empty path (returns root key)
	 */
	result = libcreg_file_get_key_by_utf8_path(
	          file,
	          (uint8_t *) "",
	          0,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	result = libcreg_key_free(
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-existent path (returns 0)
	 */
	result = libcreg_file_get_key_by_utf8_path(
	          file,
	          (uint8_t *) "NonExistentKeyPath",
	          18,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	/* Test error cases
	 */
	result = libcreg_file_get_key_by_utf8_path(
	          NULL,
	          (uint8_t *) "",
	          0,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_key_by_utf8_path(
	          file,
	          NULL,
	          0,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_key_by_utf8_path(
	          file,
	          (uint8_t *) "",
	          (size_t) SSIZE_MAX + 1,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_key_by_utf8_path(
	          file,
	          (uint8_t *) "",
	          0,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	key = (libcreg_key_t *) 0x12345678UL;

	result = libcreg_file_get_key_by_utf8_path(
	          file,
	          (uint8_t *) "",
	          0,
	          &key,
	          &error );

	key = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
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
	return( 0 );
}

/* Tests the libcreg_file_get_key_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_get_key_by_utf16_path(
     libcreg_file_t *file )
{
	uint16_t utf16_empty[ 1 ]        = { 0 };
	uint16_t utf16_missing[ 4 ]      = { 'N', 'o', 'p', 'e' };
	libcerror_error_t *error         = NULL;
	libcreg_key_t *key               = NULL;
	int result                       = 0;

	/* Test empty path (returns root key)
	 */
	result = libcreg_file_get_key_by_utf16_path(
	          file,
	          utf16_empty,
	          0,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	result = libcreg_key_free(
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-existent path (returns 0)
	 */
	result = libcreg_file_get_key_by_utf16_path(
	          file,
	          utf16_missing,
	          4,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	/* Test error cases
	 */
	result = libcreg_file_get_key_by_utf16_path(
	          NULL,
	          utf16_empty,
	          0,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_key_by_utf16_path(
	          file,
	          NULL,
	          0,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_key_by_utf16_path(
	          file,
	          utf16_empty,
	          (size_t) SSIZE_MAX + 1,
	          &key,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_file_get_key_by_utf16_path(
	          file,
	          utf16_empty,
	          0,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	key = (libcreg_key_t *) 0x12345678UL;

	result = libcreg_file_get_key_by_utf16_path(
	          file,
	          utf16_empty,
	          0,
	          &key,
	          &error );

	key = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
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
	return( 0 );
}

/* Tests libcreg_file functions using in-memory and temporary file fixtures
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_in_memory(
     void )
{
	uint8_t bad_count_data[ 347 ];
	uint8_t bad_sig[ 32 ]                     = { 'N', 'O', 'P', 'E' };
	uint8_t invalid_utf8[ 2 ]                 = { 0xff, 0xff };
	uint16_t invalid_utf16[ 1 ]               = { 0xd800 };
	uint16_t utf16_path[ 14 ]                 = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', '\\', 'C', 'h', 'i', 'l', 'd' };

	FILE *temp_file                           = NULL;
	libbfio_handle_t *file_io_handle          = NULL;
	libcerror_error_t *error                  = NULL;
	libcreg_file_t *file                      = NULL;
	libcreg_key_t *key                        = NULL;

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
	libcreg_internal_file_t *internal_file    = NULL;
	libcreg_io_handle_t *saved_io             = NULL;
	uint32_t file_type                        = 0;
	uint16_t major_ver                        = 0;
	uint16_t minor_ver                        = 0;
	int codepage                              = 0;
#if defined( HAVE_LIBCREG_MULTI_THREAD_SUPPORT )
	libcthreads_read_write_lock_t *saved_lock = NULL;
#endif
#endif
#if defined( HAVE_CREG_TEST_MEMORY )
	int test_number                           = 0;
#endif

	/* Test open / open_wide / close with a temporary file
	 */
	temp_file = fopen(
	             "creg_test_file_tmp.dat",
	             "wb" );

	if( temp_file != NULL )
	{
		fwrite(
		 creg_test_file_data1,
		 1,
		 347,
		 temp_file );

		fclose(
		 temp_file );
		temp_file = NULL;

		CREG_TEST_ASSERT_EQUAL_INT( "init", libcreg_file_initialize( &file, &error ), 1 );
		CREG_TEST_ASSERT_EQUAL_INT( "open", libcreg_file_open( file, "creg_test_file_tmp.dat", LIBCREG_OPEN_READ, &error ), 1 );
		/* Open error cases
		 */
		CREG_TEST_ASSERT_EQUAL_INT( "open(NULL)", libcreg_file_open( NULL, "creg_test_file_tmp.dat", LIBCREG_OPEN_READ, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open(NULL fn)", libcreg_file_open( file, NULL, LIBCREG_OPEN_READ, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open(0 flags)", libcreg_file_open( file, "creg_test_file_tmp.dat", 0, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open(WRITE)", libcreg_file_open( file, "creg_test_file_tmp.dat", LIBCREG_OPEN_WRITE, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open(already)", libcreg_file_open( file, "creg_test_file_tmp.dat", LIBCREG_OPEN_READ, &error ), -1 );
		libcerror_error_free( &error );
#if defined( HAVE_DEBUG_OUTPUT )
		libcreg_notify_set_verbose(
		 1 );
#endif
		CREG_TEST_ASSERT_EQUAL_INT( "close", libcreg_file_close( file, &error ), 0 );
#if defined( HAVE_DEBUG_OUTPUT )
		libcreg_notify_set_verbose(
		 0 );
#endif
		/* Close when already closed
		 */
		CREG_TEST_ASSERT_EQUAL_INT( "close(closed)", libcreg_file_close( file, &error ), -1 );
		libcerror_error_free( &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
		CREG_TEST_ASSERT_EQUAL_INT( "open_wide", libcreg_file_open_wide( file, L"creg_test_file_tmp.dat", LIBCREG_OPEN_READ, &error ), 1 );
		CREG_TEST_ASSERT_EQUAL_INT( "open_wide(NULL)", libcreg_file_open_wide( NULL, L"creg_test_file_tmp.dat", LIBCREG_OPEN_READ, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open_wide(NULL fn)", libcreg_file_open_wide( file, NULL, LIBCREG_OPEN_READ, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open_wide(0 flags)", libcreg_file_open_wide( file, L"creg_test_file_tmp.dat", 0, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open_wide(WRITE)", libcreg_file_open_wide( file, L"creg_test_file_tmp.dat", LIBCREG_OPEN_WRITE, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "open_wide(already)", libcreg_file_open_wide( file, L"creg_test_file_tmp.dat", LIBCREG_OPEN_READ, &error ), -1 );
		libcerror_error_free( &error );
		CREG_TEST_ASSERT_EQUAL_INT( "close", libcreg_file_close( file, &error ), 0 );
#endif
		CREG_TEST_ASSERT_EQUAL_INT( "free", libcreg_file_free( &file, &error ), 1 );

		remove(
		 "creg_test_file_tmp.dat" );
	}
	/* Test open_file_io_handle with unopened bfio handle (auto-open & auto-close) and all getters
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_init", libbfio_memory_range_initialize( &file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_set", libbfio_memory_range_set( file_io_handle, creg_test_file_data1, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "file_init", libcreg_file_initialize( &file, &error ), 1 );

	/* Test open_file_io_handle error cases
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(NULL)", libcreg_file_open_file_io_handle( NULL, file_io_handle, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(NULL io)", libcreg_file_open_file_io_handle( file, NULL, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(0)", libcreg_file_open_file_io_handle( file, file_io_handle, 0, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(WRITE)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_WRITE, &error ), -1 );
	libcerror_error_free( &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT( "open_io", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), 1 );
#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(already)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_signal_abort", creg_test_file_signal_abort, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_is_corrupted", creg_test_file_is_corrupted, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_get_ascii_codepage", creg_test_file_get_ascii_codepage, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_set_ascii_codepage", creg_test_file_set_ascii_codepage, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_get_format_version", creg_test_file_get_format_version, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_get_type", creg_test_file_get_type, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_get_root_key", creg_test_file_get_root_key, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_get_key_by_utf8_path", creg_test_file_get_key_by_utf8_path, file );
	CREG_TEST_RUN_WITH_ARGS( "libcreg_file_get_key_by_utf16_path", creg_test_file_get_key_by_utf16_path, file );

	/* Test real subkey paths and invalid UTF-8 / UTF-16 path errors
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf8 path", libcreg_file_get_key_by_utf8_path( file, (uint8_t *) "Software\\Child", 14, &key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "free key", libcreg_key_free( &key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16 path", libcreg_file_get_key_by_utf16_path( file, utf16_path, 14, &key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "free key", libcreg_key_free( &key, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8(bad)", libcreg_file_get_key_by_utf8_path( file, invalid_utf8, 2, &key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(bad)", libcreg_file_get_key_by_utf16_path( file, invalid_utf16, 1, &key, &error ), -1 );
	libcerror_error_free( &error );

	/* Test already-set root_key error
	 */
	key = (libcreg_key_t *) 0x12345678UL;
	CREG_TEST_ASSERT_EQUAL_INT( "root_key(already)", libcreg_file_get_root_key( file, &key, &error ), -1 );
	key = NULL;
	libcerror_error_free( &error );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
	/* Test corrupted flag and missing io_handle error paths
	 */
	internal_file = (libcreg_internal_file_t *) file;
	saved_io      = internal_file->io_handle;

	saved_io->flags |= LIBCREG_IO_HANDLE_FLAG_IS_CORRUPTED;
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(1)", libcreg_file_is_corrupted( file, &error ), 1 );
	saved_io->flags = 0;

	/* internal_file_open_read error cases
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "open_read(NULL)", libcreg_internal_file_open_read( NULL, file_io_handle, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "open_read(already)", libcreg_internal_file_open_read( internal_file, file_io_handle, &error ), -1 );
	libcerror_error_free( &error );

	internal_file->io_handle = NULL;
	CREG_TEST_ASSERT_EQUAL_INT( "open_read(no io)", libcreg_internal_file_open_read( internal_file, file_io_handle, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(no io)", libcreg_file_is_corrupted( file, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_cp(no io)", libcreg_file_get_ascii_codepage( file, &codepage, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "set_cp(no io)", libcreg_file_set_ascii_codepage( file, LIBCREG_CODEPAGE_ASCII, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_ver(no io)", libcreg_file_get_format_version( file, &major_ver, &minor_ver, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_type(no io)", libcreg_file_get_type( file, &file_type, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(no io)", libcreg_file_get_key_by_utf8_path( file, (uint8_t *) "", 0, &key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(no io)", libcreg_file_get_key_by_utf16_path( file, utf16_path, 0, &key, &error ), -1 );
	libcerror_error_free( &error );
	internal_file->io_handle = saved_io;

#if defined( HAVE_LIBCREG_MULTI_THREAD_SUPPORT )
	/* Test read/write lock grab failure paths across libcreg_file functions
	 */
	saved_lock                     = internal_file->read_write_lock;
	internal_file->read_write_lock = NULL;

	CREG_TEST_ASSERT_EQUAL_INT( "open_io(lock)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "close(lock)", libcreg_file_close( file, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(lock)", libcreg_file_is_corrupted( file, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_cp(lock)", libcreg_file_get_ascii_codepage( file, &codepage, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "set_cp(lock)", libcreg_file_set_ascii_codepage( file, LIBCREG_CODEPAGE_ASCII, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_ver(lock)", libcreg_file_get_format_version( file, &major_ver, &minor_ver, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_type(lock)", libcreg_file_get_type( file, &file_type, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(lock)", libcreg_file_get_key_by_utf8_path( file, (uint8_t *) "", 0, &key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(lock)", libcreg_file_get_key_by_utf16_path( file, utf16_path, 0, &key, &error ), -1 );
	libcerror_error_free( &error );

	internal_file->read_write_lock = saved_lock;
#endif /* defined( HAVE_LIBCREG_MULTI_THREAD_SUPPORT ) */

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test libcreg_file_get_root_key with malloc failing
	 */
	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_file_get_root_key(
	     file,
	     &key,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	if( key != NULL )
	{
		libcreg_key_free(
		 &key,
		 NULL );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	/* Free without explicit close exercises auto-close inside libcreg_file_free
	 */
#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT( "file_free", libcreg_file_free( &file, &error ), 1 );
#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_free", libbfio_handle_free( &file_io_handle, &error ), 1 );

	/* Test mismatched number_of_data_blocks in file header (triggers error in open_read)
	 */
	if( memory_copy(
	     bad_count_data,
	     creg_test_file_data1,
	     347 ) == NULL )
	{
		goto on_error;
	}
	bad_count_data[ 16 ] = 0x05;

	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, bad_count_data, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "file_init", libcreg_file_initialize( &file, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "open(bad count)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "file_free", libcreg_file_free( &file, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_close", creg_test_close_file_io_handle( &file_io_handle, &error ), 0 );

	/* Test header-only CREG file (32 bytes -> valid open with no RGKN/RGDB)
	 */
#if defined( HAVE_CREG_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, creg_test_file_data1, 347, &error ), 1 );
		CREG_TEST_ASSERT_EQUAL_INT( "file_init", libcreg_file_initialize( &file, &error ), 1 );

		creg_test_malloc_attempts_before_fail = test_number;

		if( libcreg_file_open_file_io_handle(
		     file,
		     file_io_handle,
		     LIBCREG_OPEN_READ,
		     &error ) == -1 )
		{
			libcerror_error_free(
			 &error );
		}
		creg_test_malloc_attempts_before_fail = -1;

		CREG_TEST_ASSERT_EQUAL_INT( "file_free", libcreg_file_free( &file, &error ), 1 );
		CREG_TEST_ASSERT_EQUAL_INT( "bfio_close", creg_test_close_file_io_handle( &file_io_handle, &error ), 0 );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, creg_test_file_data1, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "file_init", libcreg_file_initialize( &file, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "open(hdr only)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "close", libcreg_file_close( file, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "file_free", libcreg_file_free( &file, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_close", creg_test_close_file_io_handle( &file_io_handle, &error ), 0 );

	/* Test open / open_wide on non-existent file (exercises on_error cleanup)
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "file_init", libcreg_file_initialize( &file, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "open(nonexistent)", libcreg_file_open( file, "creg_test_nonexistent_file.dat", LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	CREG_TEST_ASSERT_EQUAL_INT( "open_wide(nonexistent)", libcreg_file_open_wide( file, L"creg_test_nonexistent_file.dat", LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
#endif

#if defined( HAVE_CREG_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		creg_test_malloc_attempts_before_fail = test_number;

		if( libcreg_file_open(
		     file,
		     "creg_test_nonexistent_file.dat",
		     LIBCREG_OPEN_READ,
		     &error ) == -1 )
		{
			libcerror_error_free(
			 &error );
		}
		creg_test_malloc_attempts_before_fail = -1;
	}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		creg_test_malloc_attempts_before_fail = test_number;

		if( libcreg_file_open_wide(
		     file,
		     L"creg_test_nonexistent_file.dat",
		     LIBCREG_OPEN_READ,
		     &error ) == -1 )
		{
			libcerror_error_free(
			 &error );
		}
		creg_test_malloc_attempts_before_fail = -1;
	}
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test open_file_io_handle with unopened bfio handle that fails to open_read (auto-closes on error)
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_init", libbfio_memory_range_initialize( &file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_set", libbfio_memory_range_set( file_io_handle, bad_sig, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(bad sig)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_free", libbfio_handle_free( &file_io_handle, &error ), 1 );
	/* Test truncated RGKN header (40 bytes) -> read_file_io_handle fails inside open_read
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, creg_test_file_data1, 40, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(trunc rgkn)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_close", creg_test_close_file_io_handle( &file_io_handle, &error ), 0 );

	/* Test truncated RGDB header (180 bytes) -> read_data_blocks fails inside open_read
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, creg_test_file_data1, 180, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "open_io(trunc rgdb)", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_close", creg_test_close_file_io_handle( &file_io_handle, &error ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "file_free", libcreg_file_free( &file, &error ), 1 );

	return( 1 );

on_error:
	if( temp_file != NULL )
	{
		fclose( temp_file );
	}
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( key != NULL )
	{
		libcreg_key_free( &key, NULL );
	}
	if( file != NULL )
	{
		libcreg_file_free( &file, NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free( &file_io_handle, NULL );
	}
	return( 0 );
}

/* The file IO handle used to test failing file IO functions
 */
typedef struct creg_test_file_io_handle creg_test_file_io_handle_t;

struct creg_test_file_io_handle
{
	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the file IO handle is open
	 */
	int is_open;

	/* The values returned by the is_open, close and get_size functions
	 */
	int is_open_result;
	int close_result;
	int get_size_result;
};

/* Opens the test file IO handle
 * Returns 1 if successful or -1 on error
 */
int creg_test_file_io_handle_open(
     creg_test_file_io_handle_t *io_handle,
     int access_flags CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( access_flags )
	CREG_TEST_UNREFERENCED_PARAMETER( error )

	io_handle->is_open = 1;
	io_handle->offset  = 0;

	return( 1 );
}

/* Closes the test file IO handle
 * Returns 0 if successful or -1 on error
 */
int creg_test_file_io_handle_close(
     creg_test_file_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	io_handle->is_open = 0;

	if( io_handle->close_result != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "creg_test_file_io_handle_close: unable to close." );
	}
	return( io_handle->close_result );
}

/* Reads from the test file IO handle
 * Returns the number of bytes read if successful or -1 on error
 */
ssize_t creg_test_file_io_handle_read(
         creg_test_file_io_handle_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->offset >= 347 )
	{
		return( 0 );
	}
	if( size > (size_t) ( 347 - io_handle->offset ) )
	{
		size = (size_t) ( 347 - io_handle->offset );
	}
	if( memory_copy(
	     buffer,
	     &( creg_test_file_data1[ io_handle->offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	io_handle->offset += size;

	return( (ssize_t) size );
}

/* Seeks an offset in the test file IO handle
 * Returns the offset if successful or -1 on error
 */
off64_t creg_test_file_io_handle_seek_offset(
         creg_test_file_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( error )

	if( whence == SEEK_CUR )
	{
		offset += io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += 347;
	}
	io_handle->offset = offset;

	return( offset );
}

/* Determines if the test file IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int creg_test_file_io_handle_is_open(
     creg_test_file_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	if( io_handle->is_open_result == -1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "creg_test_file_io_handle_is_open: unable to determine if open." );

		return( -1 );
	}
	return( io_handle->is_open );
}

/* Retrieves the size of the test file IO handle
 * Returns 1 if successful or -1 on error
 */
int creg_test_file_io_handle_get_size(
     creg_test_file_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error )
{
	if( io_handle->get_size_result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "creg_test_file_io_handle_get_size: unable to retrieve size." );

		return( -1 );
	}
	*size = 347;

	return( 1 );
}

/* Tests the file functions with file IO functions that fail
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_io_errors(
     void )
{
	creg_test_file_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_file_t *file             = NULL;
	int result                       = 0;

	io_handle.offset          = 0;
	io_handle.is_open         = 0;
	io_handle.is_open_result  = 1;
	io_handle.close_result    = 0;
	io_handle.get_size_result = 1;

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, int, libcerror_error_t **)) &creg_test_file_io_handle_open,
	          (int (*)(intptr_t *, libcerror_error_t **)) &creg_test_file_io_handle_close,
	          (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) &creg_test_file_io_handle_read,
	          NULL,
	          (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) &creg_test_file_io_handle_seek_offset,
	          NULL,
	          (int (*)(intptr_t *, libcerror_error_t **)) &creg_test_file_io_handle_is_open,
	          (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) &creg_test_file_io_handle_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_file_initialize(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libcreg_file_open_file_io_handle with the is open function failing
	 */
	io_handle.is_open_result = -1;

	result = libcreg_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
	          &error );

	io_handle.is_open_result = 1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcreg_check_file_signature_file_io_handle with the is open function failing
	 */
	io_handle.is_open_result = -1;

	result = libcreg_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	io_handle.is_open_result = 1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcreg_check_file_signature_file_io_handle with the close function failing
	 */
	io_handle.close_result = -1;

	result = libcreg_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	io_handle.close_result = 0;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcreg_file_open_file_io_handle with the get size function failing
	 */
	io_handle.get_size_result = -1;

	result = libcreg_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
	          &error );

	io_handle.get_size_result = 1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "io_handle.is_open",
	 io_handle.is_open,
	 0 );

	libcerror_error_free(
	 &error );

	/* Test libcreg_file_close and libcreg_file_free with the close function failing
	 */
	result = libcreg_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.close_result = -1;

	result = libcreg_file_close(
	          file,
	          &error );

	io_handle.close_result = 0;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcreg_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBCREG_OPEN_READ,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.close_result = -1;

	result = libcreg_file_free(
	          &file,
	          &error );

	io_handle.close_result = 0;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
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
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_CREG_TEST_MEMORY )

/* Tests libcreg_file_open with every allocation failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_open_memory(
     void )
{
	libcerror_error_t *error        = NULL;
	libcreg_file_t *file            = NULL;
	FILE *file_stream               = NULL;
	size_t write_count              = 0;
	int number_of_malloc_fail_tests = 1024;
	int result                      = 0;
	int test_number                 = 0;

	file_stream = file_stream_open(
	               "creg_test_file_open.creg",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               creg_test_file_data1,
	               347 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 347 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_file_initialize(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Fail every allocation in turn, until all of them succeed
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_file_open(
		          file,
		          "creg_test_file_open.creg",
		          LIBCREG_OPEN_READ,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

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
	 number_of_malloc_fail_tests );

	result = libcreg_file_close(
	          file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_file_free(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "creg_test_file_open.creg" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "creg_test_file_open.creg" );

	return( 0 );
}

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

#if defined( HAVE_CREG_TEST_RWLOCK )

/* Calls one of the file functions
 * Returns the result of the function
 */
int creg_test_file_call_function(
     libcreg_file_t *file,
     int function_index,
     libcerror_error_t **error )
{
	uint16_t utf16_string[ 8 ] = {
		'S', 'o', 'f', 't', 'w', 'a', 'r', 'e' };
	libcreg_key_t *key         = NULL;
	uint32_t file_type         = 0;
	uint16_t major_version     = 0;
	uint16_t minor_version     = 0;
	int codepage               = 0;
	int result                 = 0;

	switch( function_index )
	{
		case 0:
			result = libcreg_file_is_corrupted( file, error );
			break;

		case 1:
			result = libcreg_file_get_ascii_codepage( file, &codepage, error );
			break;

		case 2:
			result = libcreg_file_set_ascii_codepage( file, LIBCREG_CODEPAGE_WINDOWS_1252, error );
			break;

		case 3:
			result = libcreg_file_get_format_version( file, &major_version, &minor_version, error );
			break;

		case 4:
			result = libcreg_file_get_type( file, &file_type, error );
			break;

		case 5:
			result = libcreg_file_get_key_by_utf8_path( file, (uint8_t *) "Software", 8, &key, error );
			break;

		case 6:
			result = libcreg_file_get_key_by_utf16_path( file, utf16_string, 8, &key, error );
			break;

		default:
			break;
	}
	if( key != NULL )
	{
		libcreg_key_free(
		 &key,
		 NULL );
	}
	return( result );
}

/* Tests the file functions with the read/write lock functions failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_read_write_lock_errors(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_file_t *file             = NULL;
	int function_index               = 0;
	int result                       = 0;

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_file_data1,
	          347,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_file_open_source(
	          &file,
	          file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < 7;
	     function_index++ )
	{
		/* Test with the grab of the read/write lock failing
		 */
		creg_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
		creg_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

		result = creg_test_file_call_function(
		          file,
		          function_index,
		          &error );

		creg_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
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
	}
	for( function_index = 0;
	     function_index < 5;
	     function_index++ )
	{
		/* Test with the release of the read/write lock failing
		 */
		creg_test_pthread_rwlock_unlock_attempts_before_fail = 0;

		result = creg_test_file_call_function(
		          file,
		          function_index,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "creg_test_pthread_rwlock_unlock_attempts_before_fail",
		 creg_test_pthread_rwlock_unlock_attempts_before_fail,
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
	}
	/* Test libcreg_file_close with pthread_rwlock_unlock failing
	 */
	creg_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libcreg_file_close(
	          file,
	          &error );

	creg_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcreg_file_free with pthread_rwlock_destroy failing
	 */
	creg_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libcreg_file_free(
	          &file,
	          &error );

	creg_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	creg_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* A free function that fails
 * Returns -1
 */
int creg_test_file_failing_free(
     intptr_t **value CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( value )

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
	 "creg_test_file_failing_free: unable to free." );

	return( -1 );
}

/* Tests libcreg_file_close with the free of a file IO handle that is managed by the
 * file failing or the free of the key navigation failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_close_free_failures(
     void )
{
	creg_test_file_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libcreg_file_t *file                   = NULL;
	libcreg_internal_file_t *internal_file = NULL;
	intptr_t value                         = 0;
	uint8_t flags                          = 0;
	int result                             = 0;
	int test_number                        = 0;

	/* The first test number fails the free of the file IO handle,
	 * the second that of the key navigation
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		flags = LIBBFIO_FLAG_IO_HANDLE_MANAGED;

		if( test_number == 1 )
		{
			flags = LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED;
		}
		io_handle.offset          = 0;
		io_handle.is_open         = 0;
		io_handle.is_open_result  = 1;
		io_handle.close_result    = 0;
		io_handle.get_size_result = 1;

		result = libbfio_handle_initialize(
		          &file_io_handle,
		          (intptr_t *) &io_handle,
		          &creg_test_file_failing_free,
		          NULL,
		          (int (*)(intptr_t *, int, libcerror_error_t **)) &creg_test_file_io_handle_open,
		          (int (*)(intptr_t *, libcerror_error_t **)) &creg_test_file_io_handle_close,
		          (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) &creg_test_file_io_handle_read,
		          NULL,
		          (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) &creg_test_file_io_handle_seek_offset,
		          NULL,
		          (int (*)(intptr_t *, libcerror_error_t **)) &creg_test_file_io_handle_is_open,
		          (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) &creg_test_file_io_handle_get_size,
		          flags,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_file_initialize(
		          &file,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBCREG_OPEN_READ,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Have the file free the file IO handle
		 */
		internal_file = (libcreg_internal_file_t *) file;

		internal_file->file_io_handle_created_in_library = 1;
		file_io_handle                                   = NULL;

		if( test_number == 1 )
		{
			/* The cache of the data blocks contains a value that fails to free
			 */
			result = libfcache_cache_set_value_by_index(
			          internal_file->key_navigation->data_blocks_cache,
			          0,
			          0,
			          0,
			          0,
			          &value,
			          &creg_test_file_failing_free,
			          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = libcreg_file_close(
		          file,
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
		 "file_io_handle",
		 internal_file->file_io_handle );

		CREG_TEST_ASSERT_IS_NULL(
		 "key_navigation",
		 internal_file->key_navigation );

		result = libcreg_file_free(
		          &file,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_CREG_TEST_MEMORY )

/* Tests libcreg_file_close with the clear of the IO handle failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_file_close_memset_failure(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_file_t *file             = NULL;
	int result                       = 0;

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_file_data1,
	          347,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_file_open_source(
	          &file,
	          file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	creg_test_memset_attempts_before_fail = 0;

	result = libcreg_file_close(
	          file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "creg_test_memset_attempts_before_fail",
	 creg_test_memset_attempts_before_fail,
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

	result = libcreg_file_free(
	          &file,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	creg_test_memset_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */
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
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_file_t *file             = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int result                       = 0;

	while( ( option = creg_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( CREG_TEST_FILE_VERBOSE )
	libcreg_notify_set_verbose(
	 1 );
	libcreg_notify_set_stream(
	 stderr,
	 NULL );
#endif

	CREG_TEST_RUN(
	 "libcreg_file_initialize",
	 creg_test_file_initialize );

	CREG_TEST_RUN(
	 "libcreg_file_free",
	 creg_test_file_free );

	CREG_TEST_RUN(
	 "libcreg_file_close",
	 creg_test_file_close );

	CREG_TEST_RUN(
	 "libcreg_file_in_memory",
	 creg_test_file_in_memory );

	CREG_TEST_RUN(
	 "libcreg_file_io_errors",
	 creg_test_file_io_errors );

#if defined( HAVE_CREG_TEST_MEMORY )

	CREG_TEST_RUN(
	 "libcreg_file_open",
	 creg_test_file_open_memory );

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

#if defined( HAVE_CREG_TEST_RWLOCK )

	CREG_TEST_RUN(
	 "libcreg_file_read_write_lock_errors",
	 creg_test_file_read_write_lock_errors );

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_file_close",
	 creg_test_file_close_free_failures );

#if defined( HAVE_CREG_TEST_MEMORY )

	CREG_TEST_RUN(
	 "libcreg_file_close",
	 creg_test_file_close_memset_failure );

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        CREG_TEST_ASSERT_IS_NOT_NULL(
	         "file_io_handle",
	         file_io_handle );

	        CREG_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        CREG_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libcreg_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		CREG_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_open",
		 creg_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_open_wide",
		 creg_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_open_file_io_handle",
		 creg_test_file_open_file_io_handle,
		 source );

		CREG_TEST_RUN(
		 "libcreg_file_close",
		 creg_test_file_close );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_open_close",
		 creg_test_file_open_close,
		 source );

		/* Initialize file for tests
		 */
		result = creg_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_signal_abort",
		 creg_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

		/* TODO: add tests for libcreg_file_open_read
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_is_corrupted",
		 creg_test_file_is_corrupted,
		 file );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_get_ascii_codepage",
		 creg_test_file_get_ascii_codepage,
		 file );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_set_ascii_codepage",
		 creg_test_file_set_ascii_codepage,
		 file );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_get_format_version",
		 creg_test_file_get_format_version,
		 file );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_get_type",
		 creg_test_file_get_type,
		 file );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_get_root_key",
		 creg_test_file_get_root_key,
		 file );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_get_key_by_utf8_path",
		 creg_test_file_get_key_by_utf8_path,
		 file );

		CREG_TEST_RUN_WITH_ARGS(
		 "libcreg_file_get_key_by_utf16_path",
		 creg_test_file_get_key_by_utf16_path,
		 file );

		/* Clean up
		 */
		result = creg_test_file_close_source(
		          &file,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		CREG_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        CREG_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libcreg_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

