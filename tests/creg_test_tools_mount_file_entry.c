/*
 * Tools mount file entry test program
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

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../cregtools/mount_file_entry.h"
#include "../cregtools/mount_file_system.h"

#if !defined( S_IFDIR )
#define S_IFDIR 0x4000
#endif

#if !defined( S_IFREG )
#define S_IFREG 0x8000
#endif

/* Tests the mount_file_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_file_entry_t *file_entry  = NULL;
	mount_file_system_t *file_system = NULL;
	int result                      = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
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

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          (size_t) SSIZE_MAX,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_UNKNOWN,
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

	/* Test regular cases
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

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

	CREG_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case without a name
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          NULL,
	          0,
	          MOUNT_FILE_ENTRY_TYPE_VALUE,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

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

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test mount_file_entry_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "Test" ),
		          4,
		          MOUNT_FILE_ENTRY_TYPE_KEY,
		          NULL,
		          NULL,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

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
		/* Test mount_file_entry_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "Test" ),
		          4,
		          MOUNT_FILE_ENTRY_TYPE_KEY,
		          NULL,
		          NULL,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_free(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_file_entry_t *file_entry  = NULL;
	mount_file_system_t *file_system = NULL;
	int result                      = 0;

	/* Test error cases
	 */
	result = mount_file_entry_free(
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

	/* Test free without an initialized file entry
	 */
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

	/* Test free of a file entry with a key and a value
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_VALUES,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_get_parent_file_entry function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_get_parent_file_entry(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_entry_t *parent_entry = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_entry_get_parent_file_entry(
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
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

	parent_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	parent_entry = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_IS_NULL(
	 "parent_entry",
	 parent_entry );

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_get_creation_time, mount_file_entry_get_access_time,
 * mount_file_entry_get_modification_time and mount_file_entry_get_inode_change_time functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_get_times(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	uint64_t timestamp               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_entry_get_creation_time(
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

	result = mount_file_entry_get_access_time(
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

	result = mount_file_entry_get_modification_time(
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

	result = mount_file_entry_get_inode_change_time(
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	timestamp = 0;

	result = mount_file_entry_get_creation_time(
	          file_entry,
	          &timestamp,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "timestamp",
	 timestamp,
	 (uint64_t) 0 );

	timestamp = 0;

	result = mount_file_entry_get_access_time(
	          file_entry,
	          &timestamp,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "timestamp",
	 timestamp,
	 (uint64_t) 0 );

	timestamp = 0;

	result = mount_file_entry_get_modification_time(
	          file_entry,
	          &timestamp,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "timestamp",
	 timestamp,
	 (uint64_t) 0 );

	timestamp = 0;

	result = mount_file_entry_get_inode_change_time(
	          file_entry,
	          &timestamp,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "timestamp",
	 timestamp,
	 (uint64_t) 0 );

	/* Test error cases with a NULL timestamp output
	 */
	result = mount_file_entry_get_creation_time(
	          file_entry,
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

	result = mount_file_entry_get_access_time(
	          file_entry,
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

	result = mount_file_entry_get_modification_time(
	          file_entry,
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

	result = mount_file_entry_get_inode_change_time(
	          file_entry,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_get_file_mode function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_get_file_mode(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	uint16_t file_mode               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_entry_get_file_mode(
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

	/* Test regular cases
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_file_mode(
	          file_entry,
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

	file_mode = 0;

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFDIR | 0555 ) );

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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_VALUE,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_mode = 0;

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFREG | 0444 ) );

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_get_name_size and mount_file_entry_get_name functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_get_name(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t name_buffer[ 16 ];
	size_t string_size               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_entry_get_name_size(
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

	result = mount_file_entry_get_name_size(
	          NULL,
	          &string_size,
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

	result = mount_file_entry_get_name(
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

	/* Test regular cases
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_size = 0;

	result = mount_file_entry_get_name_size(
	          file_entry,
	          &string_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 5 );

	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
	          sizeof( name_buffer ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "compare",
	 system_string_compare(
	                 name_buffer,
	                 _SYSTEM_STRING( "Test" ),
	                 4 ),
	 0 );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "name_buffer[ 4 ]",
	 (uint8_t) name_buffer[ 4 ],
	 0 );

	/* Test error cases with a string size that is too small
	 */
	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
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

	result = mount_file_entry_get_name(
	          file_entry,
	          NULL,
	          sizeof( name_buffer ),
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
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with a file entry without a name
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          NULL,
	          0,
	          MOUNT_FILE_ENTRY_TYPE_VALUE,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
	          sizeof( name_buffer ),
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
	          &file_entry,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_get_number_of_sub_file_entries function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_get_number_of_sub_file_entries(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int number_of_sub_entries         = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_entry_get_number_of_sub_file_entries(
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

	/* Test regular cases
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_VALUE,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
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

	number_of_sub_entries = -1;

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_entries,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 0 );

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

	/* Test error cases with a key entry without a key
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_entries,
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
	          &file_entry,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_get_sub_file_entry_by_index function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_get_sub_file_entry_by_index(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_entry_t *sub_entry    = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          -1,
	          &sub_entry,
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_VALUE,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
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

	sub_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_entry,
	          &error );

	sub_entry = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases with an unsupported type
	 */
	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_entry,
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
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with a key entry without a key
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_entry,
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
	          &file_entry,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_read_buffer_at_offset and mount_file_entry_get_size functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_read_buffer_at_offset(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	uint8_t buffer[ 16 ]             = { 0 };
	size64_t size                    = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              sizeof( buffer ),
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

	/* Test regular cases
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

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with an unsupported type
	 */
	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              sizeof( buffer ),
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

	/* Test the size of a key entry
	 */
	size = (size64_t) -1;

	result = mount_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_INT64(
	 "size",
	 (int64_t) size,
	 (int64_t) 0 );

	result = mount_file_entry_get_size(
	          file_entry,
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

	result = mount_file_entry_get_size(
	          NULL,
	          &size,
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
	          &file_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with a value entry without a value
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_VALUE,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              sizeof( buffer ),
	              -1,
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

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              sizeof( buffer ),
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

	size = (size64_t) -1;

	result = mount_file_entry_get_size(
	          file_entry,
	          &size,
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
	          &file_entry,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry functions argument validation
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_validation(
      void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_entry_t *sub_entry    = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t name_buffer[ 16 ];
	int number_of_sub_file_entries    = 0;
	int result                       = 0;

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

	/* Test mount_file_entry_initialize with an invalid name length
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          (size_t) SSIZE_MAX,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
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

	/* Test mount_file_entry_initialize with an invalid type
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          0x12345678,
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

#if defined( HAVE_CREG_TEST_MEMORY )
	{
		int number_of_memcpy_fail_tests = 1;
		int test_number                 = 0;

		for( test_number = 0;
		     test_number < number_of_memcpy_fail_tests;
		     test_number++ )
		{
			/* Test mount_file_entry_initialize with memcpy failing
			 */
			creg_test_memcpy_attempts_before_fail = test_number;

			result = mount_file_entry_initialize(
			          &file_entry,
			          file_system,
			          _SYSTEM_STRING( "Test" ),
			          4,
			          MOUNT_FILE_ENTRY_TYPE_KEY,
			          NULL,
			          NULL,
			          &error );

			if( creg_test_memcpy_attempts_before_fail != -1 )
			{
				creg_test_memcpy_attempts_before_fail = -1;
			}
			else
			{
				CREG_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				CREG_TEST_ASSERT_IS_NULL(
				 "file_entry",
				 file_entry );

				CREG_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
		creg_test_memcpy_attempts_before_fail = -1;
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test mount_file_entry_get_number_of_sub_file_entries with a key type entry
	 * that has no associated key
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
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

	/* Test mount_file_entry_get_sub_file_entry_by_index with an invalid index
	 */
	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          -1,
	          &sub_entry,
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          1,
	          &sub_entry,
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

	/* Test mount_file_entry_read_buffer_at_offset with an invalid buffer size
	 */
	result = mount_file_entry_read_buffer_at_offset(
	          file_entry,
	          name_buffer,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test mount_file_entry_get_name with an invalid string size
	 */
	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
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

	/* Test mount_file_entry_get_name_size with an invalid string size pointer
	 */
	result = mount_file_entry_get_name_size(
	          file_entry,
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

	/* Test mount_file_entry_get_name regular and error cases
	 */
	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
	          sizeof( name_buffer ) / sizeof( system_character_t ),
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_name(
	          file_entry,
	          NULL,
	          sizeof( name_buffer ) / sizeof( system_character_t ),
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

	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
	          (size_t) SSIZE_MAX + 1,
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

	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
	          1,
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

#if defined( HAVE_CREG_TEST_MEMORY )
	{
		/* Test mount_file_entry_get_name with memcpy failing
		 */
		creg_test_memcpy_attempts_before_fail = 0;

		result = mount_file_entry_get_name(
		          file_entry,
		          name_buffer,
		          sizeof( name_buffer ) / sizeof( system_character_t ),
		          &error );

		if( creg_test_memcpy_attempts_before_fail != -1 )
		{
			creg_test_memcpy_attempts_before_fail = -1;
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
		creg_test_memcpy_attempts_before_fail = -1;
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test mount_file_entry_read_buffer_at_offset with a value type entry
	 */
	{
		mount_file_entry_t *value_file_entry = NULL;

		result = mount_file_entry_initialize(
		          &value_file_entry,
		          file_system,
		          _SYSTEM_STRING( "Test" ),
		          4,
		          MOUNT_FILE_ENTRY_TYPE_VALUE,
		          NULL,
		          NULL,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = mount_file_entry_read_buffer_at_offset(
		          value_file_entry,
		          name_buffer,
		          (size_t) SSIZE_MAX + 1,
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

		result = mount_file_entry_read_buffer_at_offset(
		          value_file_entry,
		          name_buffer,
		          sizeof( name_buffer ),
		          -1,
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
			CREG_TEST_ASSERT_GREATER_THAN_INT(
			 "result",
			 result,
			 -1 );
		}

		result = mount_file_entry_free(
		          &value_file_entry,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry functions with an input file
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_mount_file_entry_with_input(
     const system_character_t *source )
{
	libcerror_error_t *error         = NULL;
	libcreg_file_t *creg_file        = NULL;
	libcreg_key_t *creg_key          = NULL;
	libcreg_value_t *creg_value      = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_entry_t *sub_entry    = NULL;
	mount_file_system_t *file_system = NULL;
	int number_of_sub_file_entries   = 0;
	int result                       = 0;

	/* Open the source file and retrieve the root key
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

			/* Test mount_file_entry_get_number_of_sub_file_entries and
			 * mount_file_entry_get_sub_file_entry_by_index with a key type entry
			 */
			result = mount_file_entry_initialize(
			          &file_entry,
			          file_system,
			          _SYSTEM_STRING( "Test" ),
			          4,
			          MOUNT_FILE_ENTRY_TYPE_KEY,
			          creg_key,
			          NULL,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = mount_file_entry_get_number_of_sub_file_entries(
			          file_entry,
			          &number_of_sub_file_entries,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( number_of_sub_file_entries > 0 )
			{
				result = mount_file_entry_get_sub_file_entry_by_index(
				          file_entry,
				          0,
				          &sub_entry,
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

					if( sub_entry != NULL )
					{
						/* A values sub-entry borrows the parent key;
						 * detach it before freeing to avoid double-freeing creg_key.
						 */
						if( sub_entry->creg_key == creg_key )
						{
							sub_entry->creg_key = NULL;
						}
						result = mount_file_entry_free(
						          &sub_entry,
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
			}

			result = mount_file_entry_get_sub_file_entry_by_index(
			          file_entry,
			          999999,
			          &sub_entry,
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

			/* Detach creg_key before freeing file_entry so it can be reused
			 * by the subsequent values entry test and freed explicitly below.
			 */
			file_entry->creg_key   = NULL;
			file_entry->creg_value = NULL;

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

			/* Test mount_file_entry_get_number_of_sub_file_entries with a values type entry
			 */
			result = mount_file_entry_initialize(
			          &file_entry,
			          file_system,
			          _SYSTEM_STRING( "Test" ),
			          4,
			          MOUNT_FILE_ENTRY_TYPE_VALUES,
			          creg_key,
			          NULL,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = mount_file_entry_get_number_of_sub_file_entries(
			          file_entry,
			          &number_of_sub_file_entries,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			/* Detach creg_key before freeing file_entry so it is freed explicitly below.
			 */
			file_entry->creg_key   = NULL;
			file_entry->creg_value = NULL;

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

			/* Test mount_file_entry_read_buffer_at_offset with a value type entry
			 */
			result = mount_file_entry_initialize(
			          &file_entry,
			          file_system,
			          _SYSTEM_STRING( "Test" ),
			          4,
			          MOUNT_FILE_ENTRY_TYPE_VALUE,
			          NULL,
			          creg_value,
			          &error );

			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = mount_file_entry_read_buffer_at_offset(
			          file_entry,
			          NULL,
			          0,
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
				CREG_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}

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
	if( sub_entry != NULL )
	{
		if( sub_entry->creg_key == creg_key )
		{
			sub_entry->creg_key = NULL;
		}
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		if( file_entry->creg_key == creg_key )
		{
			file_entry->creg_key = NULL;
		}
		mount_file_entry_free(
		 &file_entry,
		 NULL );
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
	if( creg_value != NULL )
	{
		libcreg_value_free(
		 &creg_value,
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
	 "mount_file_entry_initialize",
	 creg_test_tools_mount_file_entry_initialize );

	CREG_TEST_RUN(
	 "mount_file_entry_free",
	 creg_test_tools_mount_file_entry_free );

	CREG_TEST_RUN(
	 "mount_file_entry_get_parent_file_entry",
	 creg_test_tools_mount_file_entry_get_parent_file_entry );

	CREG_TEST_RUN(
	 "mount_file_entry_get_times",
	 creg_test_tools_mount_file_entry_get_times );

	CREG_TEST_RUN(
	 "mount_file_entry_get_file_mode",
	 creg_test_tools_mount_file_entry_get_file_mode );

	CREG_TEST_RUN(
	 "mount_file_entry_get_name",
	 creg_test_tools_mount_file_entry_get_name );

	CREG_TEST_RUN(
	 "mount_file_entry_get_number_of_sub_file_entries",
	 creg_test_tools_mount_file_entry_get_number_of_sub_file_entries );

	CREG_TEST_RUN(
	 "mount_file_entry_get_sub_file_entry_by_index",
	 creg_test_tools_mount_file_entry_get_sub_file_entry_by_index );

	CREG_TEST_RUN(
	 "mount_file_entry_read_buffer_at_offset",
	 creg_test_tools_mount_file_entry_read_buffer_at_offset );

	CREG_TEST_RUN(
	 "mount_file_entry_validation",
	 creg_test_tools_mount_file_entry_validation );

	if( source != NULL )
	{
		CREG_TEST_RUN_WITH_ARGS(
		 "mount_file_entry with input",
		 creg_test_tools_mount_file_entry_with_input,
		 source );
	}

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
