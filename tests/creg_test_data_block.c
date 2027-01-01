/*
 * Library data_block type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_functions.h"
#include "creg_test_libbfio.h"
#include "creg_test_libcerror.h"
#include "creg_test_libcreg.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../libcreg/libcreg_data_block.h"
#include "../libcreg/libcreg_key_name_entry.h"
#include "../libcreg/libcreg_libcdata.h"

/* Valid RGDB data block (size=106 bytes = 32 header + 28 entry0 + 20 unused entry + 26 entry1):
 * Header (32): "RGDB", size=106 (0x6a), unused_size=0, unknown1=0, index=0, used_size=106
 * Entry 0 (28): size=28, index=0, used_size=28, name_size=8, num_values=0, name="Software"
 * Unused entry (20): size=20, index=0xffff, used_size=20
 * Entry 1 (26): size=26, index=1, used_size=26, name_size=6, num_values=0, name="System"
 */
uint8_t creg_test_data_block_data1[ 106 ] = {
	0x52, 0x47, 0x44, 0x42, 0x6a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x6a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,

	0x1c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65,

	0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,

	0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x79, 0x73, 0x74, 0x65, 0x6d };

/* Non-RGDB data block header (signature "XXXX")
 */
uint8_t creg_test_data_block_invalid_sig[ 32 ] = {
	0x58, 0x58, 0x58, 0x58, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* RGDB data block with invalid entry (entry size < 20)
 */
uint8_t creg_test_data_block_bad_entry[ 52 ] = {
	0x52, 0x47, 0x44, 0x42, 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,

	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests the libcreg_data_block_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	libcreg_data_block_t *data_block = NULL;
	int result                       = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "data_block",
	 data_block );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_data_block_free(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "data_block",
	 data_block );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_data_block_initialize(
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

	data_block = (libcreg_data_block_t *) 0x12345678UL;

	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	data_block = NULL;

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
		/* Test libcreg_data_block_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_data_block_initialize(
		          &data_block,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( data_block != NULL )
			{
				libcreg_data_block_free(
				 &data_block,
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
			 "data_block",
			 data_block );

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
		/* Test libcreg_data_block_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = libcreg_data_block_initialize(
		          &data_block,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( data_block != NULL )
			{
				libcreg_data_block_free(
				 &data_block,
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
			 "data_block",
			 data_block );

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
	if( data_block != NULL )
	{
		libcreg_data_block_free(
		 &data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_data_block_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_data_block_free(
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

/* Tests the libcreg_data_block_read_header function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_read_header(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_data_block_t *data_block = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_data_block_data1,
	          106,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "data_block->size",
	 data_block->size,
	 (uint32_t) 106 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_data_block_read_header(
	          NULL,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_data_block_read_header(
	          data_block,
	          NULL,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read past end of buffer
	 */
	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          90,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test non-RGDB signature (returns 0)
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_data_block_invalid_sig,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libcreg_data_block_free(
	          &data_block,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( data_block != NULL )
	{
		libcreg_data_block_free(
		 &data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_data_block_read_entries function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_read_entries(
     void )
{
	uint8_t unused_entry_block[ 52 ] = {
		'R', 'G', 'D', 'B', 0x34, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		/* Unused KNE: size=20, index=0xffff
		 */
		0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_data_block_t *data_block = NULL;
	int result                       = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 10;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_data_block_data1,
	          106,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases before reading header (size == 0)
	 */
	result = libcreg_data_block_read_entries(
	          NULL,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_data_block_read_entries(
	          data_block,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Read valid header and entries
	 */
#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_entries(
	          data_block,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test calling read_entries when data is already set
	 */
	result = libcreg_data_block_read_entries(
	          data_block,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_data_block_free(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test data block containing an unused 0xffff key name entry (stops loop cleanly)
	 */
	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          unused_entry_block,
	          52,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	result = libcreg_data_block_read_entries(
	          data_block,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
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

	result = libcreg_data_block_free(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libcreg_data_block_read_entries with malloc failing
		 */
		result = libcreg_data_block_initialize(
		          &data_block,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = creg_test_open_file_io_handle(
		          &file_io_handle,
		          creg_test_data_block_data1,
		          106,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_data_block_read_header(
		          data_block,
		          file_io_handle,
		          0,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_data_block_read_entries(
		          data_block,
		          file_io_handle,
		          LIBCREG_CODEPAGE_WINDOWS_1252,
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
		result = creg_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libcreg_data_block_free(
		          &data_block,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test truncated data block (read failure)
	 */
	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_data_block_data1,
	          40,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_entries(
	          data_block,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_data_block_free(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test invalid entry inside data block
	 */
	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_data_block_bad_entry,
	          52,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_entries(
	          data_block,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_data_block_free(
	          &data_block,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( data_block != NULL )
	{
		libcreg_data_block_free(
		 &data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_data_block_get_number_of_entries function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_get_number_of_entries(
     libcreg_data_block_t *data_block )
{
	libcerror_error_t *error = NULL;
	int number_of_entries    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_data_block_get_number_of_entries(
	          data_block,
	          &number_of_entries,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 2 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_data_block_get_number_of_entries(
	          NULL,
	          &number_of_entries,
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

	result = libcreg_data_block_get_number_of_entries(
	          data_block,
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

/* Tests the libcreg_data_block_get_entry_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_get_entry_by_identifier(
     libcreg_data_block_t *data_block )
{
	libcerror_error_t *error                 = NULL;
	libcreg_data_block_t *empty_data_block   = NULL;
	libcreg_key_name_entry_t *key_name_entry = NULL;
	int result                               = 0;

	/* Test regular cases
	 */
	result = libcreg_data_block_get_entry_by_identifier(
	          data_block,
	          0,
	          &key_name_entry,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_name_entry",
	 key_name_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_name_entry = NULL;

	result = libcreg_data_block_get_entry_by_identifier(
	          data_block,
	          1,
	          &key_name_entry,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_name_entry",
	 key_name_entry );

	key_name_entry = NULL;

	/* Test non-existent identifier (returns 0)
	 */
	result = libcreg_data_block_get_entry_by_identifier(
	          data_block,
	          99,
	          &key_name_entry,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_name_entry",
	 key_name_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_data_block_get_entry_by_identifier(
	          NULL,
	          0,
	          &key_name_entry,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_data_block_initialize(
	          &empty_data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_get_entry_by_identifier(
	          empty_data_block,
	          0,
	          &key_name_entry,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_data_block_free(
	          &empty_data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_get_entry_by_identifier(
	          data_block,
	          0,
	          NULL,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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
	if( empty_data_block != NULL )
	{
		libcreg_data_block_free(
		 &empty_data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_data_block_get_entry_by_identifier function with a damaged data block
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_get_entry_damaged(
     void )
{
	uint8_t entries_data[ 1 ]                = { 0 };

	libcdata_array_t *saved_array            = NULL;
	libcerror_error_t *error                 = NULL;
	libcreg_data_block_t *data_block         = NULL;
	libcreg_key_name_entry_t *key_name_entry = NULL;
	int result                               = 0;

	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The data is set to pass the check for missing data
	 */
	data_block->data = entries_data;

	/* Test with a missing key name entry
	 */
	result = libcdata_array_resize(
	          data_block->entries_array,
	          1,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libcreg_key_name_entry_free,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_get_entry_by_identifier(
	          data_block,
	          0,
	          &key_name_entry,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_name_entry",
	 key_name_entry );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with a missing entries array
	 */
	saved_array               = data_block->entries_array;
	data_block->entries_array = NULL;

	result = libcreg_data_block_get_entry_by_identifier(
	          data_block,
	          0,
	          &key_name_entry,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	data_block->entries_array = saved_array;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_name_entry",
	 key_name_entry );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	data_block->data = NULL;

	result = libcreg_data_block_free(
	          &data_block,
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
	if( data_block != NULL )
	{
		data_block->data = NULL;

		libcreg_data_block_free(
		 &data_block,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_CREG_TEST_MEMORY )

/* Tests libcreg_data_block_read_entries with the resize of the entries array failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_block_read_entries_resize_failure(
     void )
{
	uint8_t data[ 372 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_data_block_t *data_block = NULL;
	int entry_index                  = 0;
	int number_of_entries            = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* A data block of 372 bytes with 17 key name entries of 20 bytes, which is
	 * one more than the number of entries the array preallocates
	 */
	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  data,
	  0,
	  372 ) );

	data[ 0 ] = (uint8_t) 'R';
	data[ 1 ] = (uint8_t) 'G';
	data[ 2 ] = (uint8_t) 'D';
	data[ 3 ] = (uint8_t) 'B';
	data[ 4 ] = 0x74;
	data[ 5 ] = 0x01;

	for( entry_index = 0;
	     entry_index < 17;
	     entry_index++ )
	{
		data[ 32 + ( entry_index * 20 ) ]      = 20;
		data[ 32 + ( entry_index * 20 ) + 4 ]  = (uint8_t) entry_index;
		data[ 32 + ( entry_index * 20 ) + 8 ]  = 20;
	}
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          372,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The first test number succeeds, the second fails the resize
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		result = libcreg_data_block_initialize(
		          &data_block,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_data_block_read_header(
		          data_block,
		          file_io_handle,
		          0,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number == 1 )
		{
			creg_test_realloc_attempts_before_fail = 0;
		}
		result = libcreg_data_block_read_entries(
		          data_block,
		          file_io_handle,
		          LIBCREG_CODEPAGE_WINDOWS_1252,
		          &error );

		if( test_number == 0 )
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcreg_data_block_get_number_of_entries(
			          data_block,
			          &number_of_entries,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "number_of_entries",
			 number_of_entries,
			 17 );
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "creg_test_realloc_attempts_before_fail",
			 creg_test_realloc_attempts_before_fail,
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
		result = libcreg_data_block_free(
		          &data_block,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	creg_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_block != NULL )
	{
		libcreg_data_block_free(
		 &data_block,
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
     int argc CREG_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] CREG_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc CREG_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] CREG_TEST_ATTRIBUTE_UNUSED )
#endif
{
#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_data_block_t *data_block = NULL;
	int result                       = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_data_block_initialize",
	 creg_test_data_block_initialize );

	CREG_TEST_RUN(
	 "libcreg_data_block_free",
	 creg_test_data_block_free );

	CREG_TEST_RUN(
	 "libcreg_data_block_read_header",
	 creg_test_data_block_read_header );

	CREG_TEST_RUN(
	 "libcreg_data_block_read_entries",
	 creg_test_data_block_read_entries );

	CREG_TEST_RUN(
	 "libcreg_data_block_get_entry_damaged",
	 creg_test_data_block_get_entry_damaged );

#if defined( HAVE_CREG_TEST_MEMORY )

	CREG_TEST_RUN(
	 "libcreg_data_block_read_entries",
	 creg_test_data_block_read_entries_resize_failure );

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize data block with entries for getter tests
	 */
	result = libcreg_data_block_initialize(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_data_block_data1,
	          106,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_header(
	          data_block,
	          file_io_handle,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_data_block_read_entries(
	          data_block,
	          file_io_handle,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_data_block_get_number_of_entries",
	 creg_test_data_block_get_number_of_entries,
	 data_block );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_data_block_get_entry_by_identifier",
	 creg_test_data_block_get_entry_by_identifier,
	 data_block );

	/* Clean up
	 */
	result = libcreg_data_block_free(
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

on_error:
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( data_block != NULL )
	{
		libcreg_data_block_free(
		 &data_block,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */
}
