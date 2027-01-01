/*
 * Library key_item type test program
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

#include "../libcreg/libcreg_definitions.h"
#include "../libcreg/libcreg_io_handle.h"
#include "../libcreg/libcreg_key_descriptor.h"
#include "../libcreg/libcreg_key_item.h"
#include "../libcreg/libcreg_key_name_entry.h"
#include "../libcreg/libcreg_key_navigation.h"
#include "../libcreg/libcreg_libcdata.h"
#include "../libcreg/libcreg_value_entry.h"

/* Complete synthetic CREG file image (347 bytes)
 */
uint8_t creg_test_key_item_file_data[ 347 ] = {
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
	/* Key name entry 0: "Software", 2 values (default "Def\0", "StrVal" -> "Hello\0")
	 */
	0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x08, 0x00, 0x02, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x44, 0x65, 0x66, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
	0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00,
	/* Key name entry 1: "System", 0 values
	 */
	0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x79, 0x73, 0x74, 0x65, 0x6d,
	/* Key name entry 2: "Child", 0 values
	 */
	0x19, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x43, 0x68, 0x69, 0x6c, 0x64,
	/* Key name entry 3: unused (index=0xffff)
	 */
	0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests libcreg_key_item_initialize and libcreg_key_item_free
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_item_initialize_and_free(
     void )
{
	libcerror_error_t *error        = NULL;
	libcreg_key_item_t *key_item    = NULL;
	int result                      = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Regular case
	 */
	result = libcreg_key_item_initialize(
	          &key_item,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_item",
	 key_item );

	result = libcreg_key_item_free(
	          &key_item,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_item",
	 key_item );

	/* Error cases
	 */
	result = libcreg_key_item_initialize(
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	key_item = (libcreg_key_item_t *) 0x12345678UL;

	result = libcreg_key_item_initialize(
	          &key_item,
	          &error );

	key_item = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_item_free(
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libcreg_key_item_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_key_item_initialize(
		          &key_item,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( key_item != NULL )
			{
				libcreg_key_item_free(
				 &key_item,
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
			 "key_item",
			 key_item );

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
		/* Test libcreg_key_item_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = libcreg_key_item_initialize(
		          &key_item,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( key_item != NULL )
			{
				libcreg_key_item_free(
				 &key_item,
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
			 "key_item",
			 key_item );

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
		libcerror_error_free( &error );
	}
	if( key_item != NULL )
	{
		libcreg_key_item_free( &key_item, NULL );
	}
	return( 0 );
}

/* Tests libcreg_key_item_read and all key_item getters
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_item_read_and_getters(
     void )
{
	uint8_t cyclic_data[ 347 ];
	uint8_t invalid_utf8[ 2 ]                     = { 0xff, 0xff };
	uint16_t invalid_utf16[ 1 ]                   = { 0xd800 };
	uint16_t utf16_strval[ 6 ]                    = { 'S', 't', 'r', 'V', 'a', 'l' };
	uint16_t utf16_software[ 8 ]                  = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e' };
	uint16_t utf16_missing[ 4 ]                   = { 'N', 'o', 'p', 'e' };
	uint8_t bad_data[ 347 ];
	uint8_t name_buf[ 32 ];
	uint16_t utf16_buf[ 32 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcerror_error_t *error                      = NULL;
	libcreg_io_handle_t *io_handle                = NULL;
	libcreg_key_descriptor_t *sub_key_descriptor  = NULL;
	libcreg_key_item_t *root_item                 = NULL;
	libcreg_key_item_t *soft_item                 = NULL;
	libcreg_key_item_t *sys_item                  = NULL;
	libcreg_key_item_t *bad_item                  = NULL;
	libcreg_key_navigation_t *key_navigation      = NULL;
	libcreg_value_entry_t *value_entry            = NULL;
	size_t size                                   = 0;
	int count                                     = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int test_number                               = 0;
#endif

	/* Set up io_handle, file_io_handle, key_navigation
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "io_init", libcreg_io_handle_initialize( &io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, creg_test_key_item_file_data, 347, &error ), 1 );
	libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );

	/* Read root (no key_name_entry), Software (2 values, 1 subkey), System (0 values, 0 subkeys)
	 */
#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT( "init root", libcreg_key_item_initialize( &root_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read root", libcreg_key_item_read( root_item, file_io_handle, key_navigation, 0x20, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "init soft", libcreg_key_item_initialize( &soft_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read soft", libcreg_key_item_read( soft_item, file_io_handle, key_navigation, 0x3c, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "init sys", libcreg_key_item_initialize( &sys_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read sys", libcreg_key_item_read( sys_item, file_io_handle, key_navigation, 0x58, &error ), 1 );
#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif

	/* Test read error cases
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "read(NULL)", libcreg_key_item_read( NULL, file_io_handle, key_navigation, 0x20, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "read(already set)", libcreg_key_item_read( soft_item, file_io_handle, key_navigation, 0x3c, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "read(NULL nav)", libcreg_key_item_read( root_item, file_io_handle, NULL, 0x20, &error ), -1 );
	libcerror_error_free( &error );
	key_navigation->io_handle = NULL;
	CREG_TEST_ASSERT_EQUAL_INT( "read(no io)", libcreg_key_item_read( root_item, file_io_handle, key_navigation, 0x20, &error ), -1 );
	libcerror_error_free( &error );
	key_navigation->io_handle = io_handle;
	CREG_TEST_ASSERT_EQUAL_INT( "read(bad offset)", libcreg_key_item_read( root_item, file_io_handle, key_navigation, 0x9999, &error ), -1 );
	libcerror_error_free( &error );

	/* Test is_corrupted
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(0)", libcreg_key_item_is_corrupted( soft_item, &error ), 0 );
	soft_item->item_flags |= LIBCREG_ITEM_FLAG_IS_CORRUPTED;
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(1)", libcreg_key_item_is_corrupted( soft_item, &error ), 1 );
	soft_item->item_flags = 0;
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(NULL)", libcreg_key_item_is_corrupted( NULL, &error ), -1 );
	libcerror_error_free( &error );

	/* Test name getters on root (key_name_entry == NULL) and soft (key_name_entry != NULL)
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "root name_sz", libcreg_key_item_get_name_size( root_item, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "root name_sz(NULL out)", libcreg_key_item_get_name_size( root_item, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "name_sz(NULL)", libcreg_key_item_get_name_size( NULL, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "soft name_sz(NULL out)", libcreg_key_item_get_name_size( soft_item, NULL, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "root name", libcreg_key_item_get_name( root_item, name_buf, 1, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root name(sz 0)", libcreg_key_item_get_name( root_item, name_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "root name(NULL buf)", libcreg_key_item_get_name( root_item, NULL, 1, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "name(NULL)", libcreg_key_item_get_name( NULL, name_buf, 16, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "soft name(small)", libcreg_key_item_get_name( soft_item, name_buf, 2, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "root utf8_sz", libcreg_key_item_get_utf8_name_size( root_item, &size, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root utf8_sz(NULL out)", libcreg_key_item_get_utf8_name_size( root_item, NULL, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_sz(NULL)", libcreg_key_item_get_utf8_name_size( NULL, &size, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "soft utf8_sz(NULL out)", libcreg_key_item_get_utf8_name_size( soft_item, NULL, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "root utf8", libcreg_key_item_get_utf8_name( root_item, name_buf, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root utf8(sz 0)", libcreg_key_item_get_utf8_name( root_item, name_buf, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "root utf8(NULL buf)", libcreg_key_item_get_utf8_name( root_item, NULL, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(NULL)", libcreg_key_item_get_utf8_name( NULL, name_buf, 16, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "soft utf8(small)", libcreg_key_item_get_utf8_name( soft_item, name_buf, 2, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "root utf16_sz", libcreg_key_item_get_utf16_name_size( root_item, &size, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root utf16_sz(NULL out)", libcreg_key_item_get_utf16_name_size( root_item, NULL, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_sz(NULL)", libcreg_key_item_get_utf16_name_size( NULL, &size, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "soft utf16_sz(NULL out)", libcreg_key_item_get_utf16_name_size( soft_item, NULL, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "root utf16", libcreg_key_item_get_utf16_name( root_item, utf16_buf, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root utf16(sz 0)", libcreg_key_item_get_utf16_name( root_item, utf16_buf, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "root utf16(NULL buf)", libcreg_key_item_get_utf16_name( root_item, NULL, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(NULL)", libcreg_key_item_get_utf16_name( NULL, utf16_buf, 16, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "soft utf16(small)", libcreg_key_item_get_utf16_name( soft_item, utf16_buf, 2, LIBCREG_CODEPAGE_WINDOWS_1252, &error ), -1 );
	libcerror_error_free( &error );

	/* Test value getters
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "root num_vals", libcreg_key_item_get_number_of_value_entries( root_item, &count, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root num_vals(NULL out)", libcreg_key_item_get_number_of_value_entries( root_item, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "num_vals(NULL)", libcreg_key_item_get_number_of_value_entries( NULL, &count, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "soft num_vals(NULL out)", libcreg_key_item_get_number_of_value_entries( soft_item, NULL, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(NULL)", libcreg_key_item_get_value_entry_by_index( NULL, 0, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(-1)", libcreg_key_item_get_value_entry_by_index( soft_item, -1, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(0)", libcreg_key_item_get_value_entry_by_index( soft_item, 0, &value_entry, &error ), 1 );

	/* Value by UTF-8 name: found (default & named), 0 values key, not found, errors
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(sys 0 vals)", libcreg_key_item_get_value_by_utf8_name( sys_item, (uint8_t *) "a", 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(default)", libcreg_key_item_get_value_by_utf8_name( soft_item, NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(StrVal)", libcreg_key_item_get_value_by_utf8_name( soft_item, (uint8_t *) "StrVal", 6, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(miss)", libcreg_key_item_get_value_by_utf8_name( soft_item, (uint8_t *) "Nope", 4, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(NULL item)", libcreg_key_item_get_value_by_utf8_name( NULL, (uint8_t *) "a", 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(NULL str len>0)", libcreg_key_item_get_value_by_utf8_name( soft_item, NULL, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(len>max)", libcreg_key_item_get_value_by_utf8_name( soft_item, (uint8_t *) "a", (size_t) SSIZE_MAX + 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(NULL out)", libcreg_key_item_get_value_by_utf8_name( soft_item, (uint8_t *) "a", 1, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(no kne)", libcreg_key_item_get_value_by_utf8_name( root_item, (uint8_t *) "a", 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(bad utf8)", libcreg_key_item_get_value_by_utf8_name( soft_item, invalid_utf8, 2, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(bad cp)", libcreg_key_item_get_value_by_utf8_name( soft_item, (uint8_t *) "StrVal", 6, -1, &value_entry, &error ), -1 );
	libcerror_error_free( &error );

	/* Value by UTF-16 name
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(sys 0 vals)", libcreg_key_item_get_value_by_utf16_name( sys_item, utf16_strval, 6, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(default)", libcreg_key_item_get_value_by_utf16_name( soft_item, NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(StrVal)", libcreg_key_item_get_value_by_utf16_name( soft_item, utf16_strval, 6, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(miss)", libcreg_key_item_get_value_by_utf16_name( soft_item, utf16_missing, 4, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(NULL item)", libcreg_key_item_get_value_by_utf16_name( NULL, utf16_strval, 6, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(NULL str len>0)", libcreg_key_item_get_value_by_utf16_name( soft_item, NULL, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(len>max)", libcreg_key_item_get_value_by_utf16_name( soft_item, utf16_strval, (size_t) SSIZE_MAX + 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(NULL out)", libcreg_key_item_get_value_by_utf16_name( soft_item, utf16_strval, 6, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(no kne)", libcreg_key_item_get_value_by_utf16_name( root_item, utf16_strval, 6, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(bad utf16)", libcreg_key_item_get_value_by_utf16_name( soft_item, invalid_utf16, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(bad cp)", libcreg_key_item_get_value_by_utf16_name( soft_item, utf16_strval, 6, -1, &value_entry, &error ), -1 );
	libcerror_error_free( &error );

	/* Sub key descriptor getters
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "num_sub(NULL)", libcreg_key_item_get_number_of_sub_key_descriptors( NULL, &count, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "num_sub(NULL out)", libcreg_key_item_get_number_of_sub_key_descriptors( root_item, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_idx(NULL)", libcreg_key_item_get_sub_key_descriptor_by_index( NULL, 0, &sub_key_descriptor, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_idx(-1)", libcreg_key_item_get_sub_key_descriptor_by_index( root_item, -1, &sub_key_descriptor, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8(NULL)", libcreg_key_item_get_sub_key_descriptor_by_utf8_name( NULL, file_io_handle, key_navigation, (uint8_t *) "Software", 8, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8(bad cp)", libcreg_key_item_get_sub_key_descriptor_by_utf8_name( root_item, file_io_handle, key_navigation, (uint8_t *) "Software", 8, -1, &sub_key_descriptor, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8(System)", libcreg_key_item_get_sub_key_descriptor_by_utf8_name( root_item, file_io_handle, key_navigation, (uint8_t *) "System", 6, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16(NULL)", libcreg_key_item_get_sub_key_descriptor_by_utf16_name( NULL, file_io_handle, key_navigation, utf16_software, 8, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16(bad cp)", libcreg_key_item_get_sub_key_descriptor_by_utf16_name( root_item, file_io_handle, key_navigation, utf16_software, 8, -1, &sub_key_descriptor, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16(Software)", libcreg_key_item_get_sub_key_descriptor_by_utf16_name( root_item, file_io_handle, key_navigation, utf16_software, 8, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error ), 1 );

	/* Test sub_key_descriptor read failures with NULL key_navigation and malloc failure
	 */
	CREG_TEST_ASSERT_EQUAL_INT(
	 "sub_utf8(NULL nav)",
	 libcreg_key_item_get_sub_key_descriptor_by_utf8_name(
	  root_item,
	  file_io_handle,
	  NULL,
	  (uint8_t *) "Software",
	  8,
	  LIBCREG_CODEPAGE_WINDOWS_1252,
	  &sub_key_descriptor,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "sub_utf16(NULL nav)",
	 libcreg_key_item_get_sub_key_descriptor_by_utf16_name(
	  root_item,
	  file_io_handle,
	  NULL,
	  utf16_software,
	  8,
	  LIBCREG_CODEPAGE_WINDOWS_1252,
	  &sub_key_descriptor,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CREG_TEST_MEMORY )
	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_item_get_sub_key_descriptor_by_utf8_name(
	     root_item,
	     file_io_handle,
	     key_navigation,
	     (uint8_t *) "Software",
	     8,
	     LIBCREG_CODEPAGE_WINDOWS_1252,
	     &sub_key_descriptor,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_item_get_sub_key_descriptor_by_utf16_name(
	     root_item,
	     file_io_handle,
	     key_navigation,
	     utf16_software,
	     8,
	     LIBCREG_CODEPAGE_WINDOWS_1252,
	     &sub_key_descriptor,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Clean up first set
	 */
#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		/* Test libcreg_key_item_read with malloc failing
		 */
		CREG_TEST_ASSERT_EQUAL_INT(
		 "init bad",
		 libcreg_key_item_initialize(
		  &bad_item,
		  &error ),
		 1 );

		creg_test_malloc_attempts_before_fail = test_number;

		if( libcreg_key_item_read(
		     bad_item,
		     file_io_handle,
		     key_navigation,
		     0x20,
		     &error ) == -1 )
		{
			libcerror_error_free(
			 &error );
		}
		creg_test_malloc_attempts_before_fail = -1;

		libcreg_key_item_free(
		 &bad_item,
		 NULL );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	libcreg_key_item_free( &sys_item, NULL );
	libcreg_key_item_free( &soft_item, NULL );
	libcreg_key_item_free( &root_item, NULL );
	creg_test_close_file_io_handle( &file_io_handle, NULL );
	libcreg_key_navigation_free( &key_navigation, NULL );

	/* Test cyclic sibling next_key_offset detection in libcreg_key_item_read
	 * Software (0x3c) has next_key_offset = 0x58, System (0x58) -> point back to 0x3c!
	 */
	if( memory_copy(
	     cyclic_data,
	     creg_test_key_item_file_data,
	     347 ) == NULL )
	{
		goto on_error;
	}
	/* At file offset 0x78 (System KHE), next_key_offset is at offset +20 = 0x8c
	 */
	cyclic_data[ 0x8c ] = 0x3c;
	cyclic_data[ 0x8d ] = 0x00;
	cyclic_data[ 0x8e ] = 0x00;
	cyclic_data[ 0x8f ] = 0x00;

	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, cyclic_data, 347, &error ), 1 );
	libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "init bad", libcreg_key_item_initialize( &bad_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read cyclic", libcreg_key_item_read( bad_item, file_io_handle, key_navigation, 0x20, &error ), -1 );
	libcerror_error_free( &error );

	libcreg_key_item_free( &bad_item, NULL );
	creg_test_close_file_io_handle( &file_io_handle, NULL );
	libcreg_key_navigation_free( &key_navigation, NULL );

	/* Test invalid data_block_number, missing key_name_entry_number, invalid sub_key_offset,
	 * and searching for default value (NULL) when key has only named values
	 */
	/* Out-of-bounds data_block_number = 5 on Software KHE (at 0x5c, +26 = 0x76)
	 */
	if( memory_copy(
	     bad_data,
	     creg_test_key_item_file_data,
	     347 ) == NULL )
	{
		goto on_error;
	}
	bad_data[ 0x76 ] = 0x05;
	bad_data[ 0x77 ] = 0x00;
	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, bad_data, 347, &error ), 1 );
	libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "init bad", libcreg_key_item_initialize( &bad_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read bad db", libcreg_key_item_read( bad_item, file_io_handle, key_navigation, 0x3c, &error ), -1 );
	libcerror_error_free( &error );
	libcreg_key_item_free( &bad_item, NULL );
	creg_test_close_file_io_handle( &file_io_handle, NULL );
	libcreg_key_navigation_free( &key_navigation, NULL );

	/* Missing key_name_entry_number = 99 on Software KHE (at 0x5c, +24 = 0x74)
	 */
	if( memory_copy(
	     bad_data,
	     creg_test_key_item_file_data,
	     347 ) == NULL )
	{
		goto on_error;
	}
	bad_data[ 0x74 ] = 0x63;
	bad_data[ 0x75 ] = 0x00;
	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, bad_data, 347, &error ), 1 );
	libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "init bad", libcreg_key_item_initialize( &bad_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read bad kne", libcreg_key_item_read( bad_item, file_io_handle, key_navigation, 0x3c, &error ), -1 );
	libcerror_error_free( &error );
	libcreg_key_item_free( &bad_item, NULL );
	creg_test_close_file_io_handle( &file_io_handle, NULL );
	libcreg_key_navigation_free( &key_navigation, NULL );

	/* Out-of-bounds sub_key_offset = 0x1000 on root KHE (at 0x40, +16 = 0x50)
	 */
	if( memory_copy(
	     bad_data,
	     creg_test_key_item_file_data,
	     347 ) == NULL )
	{
		goto on_error;
	}
	bad_data[ 0x50 ] = 0x00;
	bad_data[ 0x51 ] = 0x10;
	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, bad_data, 347, &error ), 1 );
	libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "init bad", libcreg_key_item_initialize( &bad_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read bad sub", libcreg_key_item_read( bad_item, file_io_handle, key_navigation, 0x20, &error ), -1 );
	libcerror_error_free( &error );
	libcreg_key_item_free( &bad_item, NULL );
	creg_test_close_file_io_handle( &file_io_handle, NULL );
	libcreg_key_navigation_free( &key_navigation, NULL );

	/* Software KNE with named first value (give default value a 1-byte name 'D', 3-byte data "ef\0")
	 * Software KNE starts at 0xd0: header(20) + "Software"(8) = 0xec; value 0 has name_size=0, data_size=4
	 * Set name_size=1, data_size=3 so both values are named and default lookup returns 0!
	 */
	if( memory_copy(
	     bad_data,
	     creg_test_key_item_file_data,
	     347 ) == NULL )
	{
		goto on_error;
	}
	bad_data[ 0xec + 8 ] = 0x01;
	bad_data[ 0xec + 10 ] = 0x03;
	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, bad_data, 347, &error ), 1 );
	libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "init bad", libcreg_key_item_initialize( &bad_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "read named", libcreg_key_item_read( bad_item, file_io_handle, key_navigation, 0x3c, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8 default miss", libcreg_key_item_get_value_by_utf8_name( bad_item, NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16 default miss", libcreg_key_item_get_value_by_utf16_name( bad_item, NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error ), 0 );
	libcreg_key_item_free( &bad_item, NULL );
	creg_test_close_file_io_handle( &file_io_handle, NULL );
	libcreg_key_navigation_free( &key_navigation, NULL );
	libcreg_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( bad_item != NULL )
	{
		libcreg_key_item_free( &bad_item, NULL );
	}
	if( sys_item != NULL )
	{
		libcreg_key_item_free( &sys_item, NULL );
	}
	if( soft_item != NULL )
	{
		libcreg_key_item_free( &soft_item, NULL );
	}
	if( root_item != NULL )
	{
		libcreg_key_item_free( &root_item, NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free( &file_io_handle, NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free( &key_navigation, NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free( &io_handle, NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_item functions with a damaged key item
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_item_damaged(
     void )
{
	uint16_t utf16_name[ 4 ]                     = { 'N', 'o', 'p', 'e' };

	libbfio_handle_t *file_io_handle             = NULL;
	libcdata_array_t *saved_array                = NULL;
	libcerror_error_t *error                     = NULL;
	libcreg_io_handle_t *io_handle               = NULL;
	libcreg_key_descriptor_t *sub_key_descriptor = NULL;
	libcreg_key_item_t *key_item                 = NULL;
	libcreg_key_navigation_t *key_navigation     = NULL;
	libcreg_value_entry_t *value_entry           = NULL;
	int result                                   = 0;

	CREG_TEST_ASSERT_EQUAL_INT( "io_init", libcreg_io_handle_initialize( &io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, creg_test_key_item_file_data, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "seek", (int) libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error ), 0x20 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );

	/* Read "Software", which has 2 values and 1 sub key
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "item_init", libcreg_key_item_initialize( &key_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "item_read", libcreg_key_item_read( key_item, file_io_handle, key_navigation, 0x3c, &error ), 1 );

	/* Test with a missing sub key descriptor
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "resize", libcdata_array_resize( key_item->sub_key_descriptors_array, 2, (int (*)(intptr_t **, libcerror_error_t **)) &libcreg_key_descriptor_free, &error ), 1 );

	result = libcreg_key_item_get_sub_key_descriptor_by_utf8_name( key_item, file_io_handle, key_navigation, (uint8_t *) "Nope", 4, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	CREG_TEST_ASSERT_IS_NULL( "sub_key_descriptor", sub_key_descriptor );
	CREG_TEST_ASSERT_IS_NOT_NULL( "error", error );

	libcerror_error_free( &error );

	result = libcreg_key_item_get_sub_key_descriptor_by_utf16_name( key_item, file_io_handle, key_navigation, utf16_name, 4, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	CREG_TEST_ASSERT_IS_NULL( "sub_key_descriptor", sub_key_descriptor );
	CREG_TEST_ASSERT_IS_NOT_NULL( "error", error );

	libcerror_error_free( &error );

	/* Test with a missing sub key descriptors array
	 */
	saved_array                         = key_item->sub_key_descriptors_array;
	key_item->sub_key_descriptors_array = NULL;

	result = libcreg_key_item_get_sub_key_descriptor_by_utf8_name( key_item, file_io_handle, key_navigation, (uint8_t *) "Nope", 4, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error );

	key_item->sub_key_descriptors_array = saved_array;

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	CREG_TEST_ASSERT_IS_NOT_NULL( "error", error );

	libcerror_error_free( &error );

	key_item->sub_key_descriptors_array = NULL;

	result = libcreg_key_item_get_sub_key_descriptor_by_utf16_name( key_item, file_io_handle, key_navigation, utf16_name, 4, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key_descriptor, &error );

	key_item->sub_key_descriptors_array = saved_array;

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	CREG_TEST_ASSERT_IS_NOT_NULL( "error", error );

	libcerror_error_free( &error );

	/* Test with a missing value entry
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "resize", libcdata_array_resize( key_item->key_name_entry->entries_array, 3, (int (*)(intptr_t **, libcerror_error_t **)) &libcreg_value_entry_free, &error ), 1 );

	result = libcreg_key_item_get_value_by_utf8_name( key_item, (uint8_t *) "Nope", 4, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	CREG_TEST_ASSERT_IS_NULL( "value_entry", value_entry );
	CREG_TEST_ASSERT_IS_NOT_NULL( "error", error );

	libcerror_error_free( &error );

	result = libcreg_key_item_get_value_by_utf16_name( key_item, utf16_name, 4, LIBCREG_CODEPAGE_WINDOWS_1252, &value_entry, &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	CREG_TEST_ASSERT_IS_NULL( "value_entry", value_entry );
	CREG_TEST_ASSERT_IS_NOT_NULL( "error", error );

	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "item_free", libcreg_key_item_free( &key_item, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_free", libcreg_key_navigation_free( &key_navigation, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_close", creg_test_close_file_io_handle( &file_io_handle, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "io_free", libcreg_io_handle_free( &io_handle, &error ), 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( key_item != NULL )
	{
		libcreg_key_item_free( &key_item, NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free( &key_navigation, NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free( &file_io_handle, NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free( &io_handle, NULL );
	}
	return( 0 );
}

/* Sets the data of a key navigation at offset 0x20 with a key without a data block
 * that has a number of sub keys
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_item_set_sub_keys_data(
     uint8_t *data,
     size_t data_size,
     int number_of_sub_keys )
{
	size_t entry_offset      = 0;
	uint32_t next_key_offset = 0;
	int entry_index          = 0;

	if( memory_set(
	     data,
	     0,
	     data_size ) == NULL )
	{
		return( 0 );
	}
	data[ 0x20 ] = (uint8_t) 'R';
	data[ 0x21 ] = (uint8_t) 'G';
	data[ 0x22 ] = (uint8_t) 'K';
	data[ 0x23 ] = (uint8_t) 'N';

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x24 ] ),
	 (uint32_t) ( data_size - 0x20 ) );

	data[ 0x28 ] = 0x20;

	for( entry_index = 0;
	     entry_index <= number_of_sub_keys;
	     entry_index++ )
	{
		entry_offset = 0x40 + ( (size_t) entry_index * 28 );

		/* The first entry refers to the first sub key, the others to the next key
		 */
		next_key_offset = 0xffffffffUL;

		if( ( entry_index > 0 )
		 && ( entry_index < number_of_sub_keys ) )
		{
			next_key_offset = 0x20 + ( (uint32_t) ( entry_index + 1 ) * 28 );
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ entry_offset + 16 ] ),
		 ( entry_index == 0 ) ? 0x3c : 0xffffffffUL );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ entry_offset + 20 ] ),
		 next_key_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ entry_offset + 24 ] ),
		 0xffffffffUL );
	}
	return( 1 );
}

#if defined( HAVE_CREG_TEST_MEMORY )

/* Tests libcreg_key_item_read with the resize of the sub key descriptors array failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_item_read_resize_failure(
     void )
{
	uint8_t data[ 600 ];

	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libcreg_io_handle_t *io_handle           = NULL;
	libcreg_key_item_t *key_item             = NULL;
	libcreg_key_navigation_t *key_navigation = NULL;
	int number_of_sub_keys                   = 0;
	int result                               = 0;
	int test_number                          = 0;

	/* 17 sub keys, which is one more than the number of entries the array preallocates
	 */
	CREG_TEST_ASSERT_EQUAL_INT(
	 "set_data",
	 creg_test_key_item_set_sub_keys_data(
	  data,
	  600,
	  17 ),
	 1 );

	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          600,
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
		result = libcreg_key_navigation_initialize(
		          &key_navigation,
		          io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "offset",
		 (int) libbfio_handle_seek_offset(
		        file_io_handle,
		        0x20,
		        SEEK_SET,
		        &error ),
		 0x20 );

		result = libcreg_key_navigation_read_file_io_handle(
		          key_navigation,
		          file_io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_key_item_initialize(
		          &key_item,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number == 1 )
		{
			creg_test_realloc_attempts_before_fail = 0;
		}
		result = libcreg_key_item_read(
		          key_item,
		          file_io_handle,
		          key_navigation,
		          0x20,
		          &error );

		if( test_number == 0 )
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcreg_key_item_get_number_of_sub_key_descriptors(
			          key_item,
			          &number_of_sub_keys,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "number_of_sub_keys",
			 number_of_sub_keys,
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
		result = libcreg_key_item_free(
		          &key_item,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_key_navigation_free(
		          &key_navigation,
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

	result = libcreg_io_handle_free(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	creg_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key_item != NULL )
	{
		libcreg_key_item_free(
		 &key_item,
		 NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free(
		 &key_navigation,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

/* Tests libcreg_key_item_read with the maximum number of sub keys and one more
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_item_read_maximum_sub_keys(
     void )
{
	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libcreg_io_handle_t *io_handle           = NULL;
	libcreg_key_item_t *key_item             = NULL;
	libcreg_key_navigation_t *key_navigation = NULL;
	uint8_t *data                            = NULL;
	size_t data_size                         = 0;
	int number_of_sub_key_descriptors        = 0;
	int number_of_sub_keys                   = 0;
	int result                               = 0;

	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The recursion depth of the last sub key is the number of sub keys minus 1
	 */
	for( number_of_sub_keys = LIBCREG_MAXIMUM_SUB_KEY_RECURSION_DEPTH + 1;
	     number_of_sub_keys <= LIBCREG_MAXIMUM_SUB_KEY_RECURSION_DEPTH + 2;
	     number_of_sub_keys++ )
	{
		/* The key hierarchy entries are followed by 32 bytes of unused space
		 */
		data_size = 0x60 + ( ( (size_t) number_of_sub_keys + 1 ) * 28 );

		data = (uint8_t *) memory_allocate(
		                    data_size );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 data );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "set_data",
		 creg_test_key_item_set_sub_keys_data(
		  data,
		  data_size,
		  number_of_sub_keys ),
		 1 );

		result = creg_test_open_file_io_handle(
		          &file_io_handle,
		          data,
		          data_size,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_key_navigation_initialize(
		          &key_navigation,
		          io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "offset",
		 (int) libbfio_handle_seek_offset(
		        file_io_handle,
		        0x20,
		        SEEK_SET,
		        &error ),
		 0x20 );

		result = libcreg_key_navigation_read_file_io_handle(
		          key_navigation,
		          file_io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_key_item_initialize(
		          &key_item,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_key_item_read(
		          key_item,
		          file_io_handle,
		          key_navigation,
		          0x20,
		          &error );

		if( number_of_sub_keys == ( LIBCREG_MAXIMUM_SUB_KEY_RECURSION_DEPTH + 1 ) )
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcreg_key_item_get_number_of_sub_key_descriptors(
			          key_item,
			          &number_of_sub_key_descriptors,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "number_of_sub_key_descriptors",
			 number_of_sub_key_descriptors,
			 number_of_sub_keys );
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
		result = libcreg_key_item_free(
		          &key_item,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcreg_key_navigation_free(
		          &key_navigation,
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

		memory_free(
		 data );

		data = NULL;
	}
	result = libcreg_io_handle_free(
	          &io_handle,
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
	if( key_item != NULL )
	{
		libcreg_key_item_free(
		 &key_item,
		 NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free(
		 &key_navigation,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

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
	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_key_item_initialize_and_free",
	 creg_test_key_item_initialize_and_free );

	CREG_TEST_RUN(
	 "libcreg_key_item_read_and_getters",
	 creg_test_key_item_read_and_getters );

	CREG_TEST_RUN(
	 "libcreg_key_item_damaged",
	 creg_test_key_item_damaged );

	CREG_TEST_RUN(
	 "libcreg_key_item_read",
	 creg_test_key_item_read_maximum_sub_keys );

#if defined( HAVE_CREG_TEST_MEMORY )

	CREG_TEST_RUN(
	 "libcreg_key_item_read",
	 creg_test_key_item_read_resize_failure );

#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
