/*
 * Tools mount_fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../cregtools/mount_fuse.h"
#include "../cregtools/mount_handle.h"

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
#define CREG_TEST_HAVE_FUSE
#endif

mount_handle_t *cregmount_mount_handle = NULL;

#if defined( CREG_TEST_HAVE_FUSE )

/* This program provides the mount handle and file entry functions used by mount_fuse.c
 */
mount_handle_t creg_test_mount_handle;
mount_file_entry_t creg_test_file_entry;

const char *creg_test_fail_call      = NULL;
size64_t creg_test_file_size         = 6;
int creg_test_number_of_file_entries = 0;
int creg_test_parent_result          = 1;
int creg_test_path_result            = 1;
int creg_test_sub_file_entry_index   = 0;

char creg_test_names[ 64 ];
size_t creg_test_names_length        = 0;
int creg_test_filler_calls           = 0;
int creg_test_filler_fail_index      = -1;
int creg_test_number_of_stat_infos   = 0;

/* Determines if a replaced function should fail
 * Returns 1 if the function should fail or 0 if not
 */
int creg_test_should_fail(
     const char *name,
     libcerror_error_t **error )
{
	if( ( creg_test_fail_call != NULL )
	 && ( narrow_string_length(
	       creg_test_fail_call ) == narrow_string_length(
	                                 name ) )
	 && ( narrow_string_compare(
	       creg_test_fail_call,
	       name,
	       narrow_string_length(
	        name ) ) == 0 ) )
	{
		creg_test_fail_call = NULL;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GENERIC,
		 "creg_test_should_fail: %s failed.",
		 name );

		return( 1 );
	}
	return( 0 );
}

/* Replaces mount_handle_get_file_entry_by_path
 * Returns 1 if successful, 0 if no such file entry or -1 on error
 */
int mount_handle_get_file_entry_by_path(
     mount_handle_t *mount_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *path CREG_TEST_ATTRIBUTE_UNUSED,
     mount_file_entry_t **file_entry,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( mount_handle )
	CREG_TEST_UNREFERENCED_PARAMETER( path )

	if( creg_test_should_fail(
	     "path",
	     error ) != 0 )
	{
		return( -1 );
	}
	if( creg_test_path_result != 0 )
	{
		creg_test_number_of_file_entries++;

		*file_entry = &creg_test_file_entry;
	}
	return( creg_test_path_result );
}

/* Replaces mount_handle_close
 * Returns 0 if successful or -1 on error
 */
int mount_handle_close(
     mount_handle_t *mount_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( mount_handle )

	if( creg_test_should_fail(
	     "close",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replaces mount_handle_free
 * Returns 1 if successful or -1 on error
 */
int mount_handle_free(
     mount_handle_t **mount_handle,
     libcerror_error_t **error )
{
	if( creg_test_should_fail(
	     "handle_free",
	     error ) != 0 )
	{
		return( -1 );
	}
	*mount_handle = NULL;

	return( 1 );
}

/* Replaces mount_file_entry_free
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_free(
     mount_file_entry_t **file_entry,
     libcerror_error_t **error )
{
	if( creg_test_should_fail(
	     "free",
	     error ) != 0 )
	{
		return( -1 );
	}
	if( ( *file_entry != NULL )
	 && ( creg_test_should_fail(
	       "free_set",
	       error ) != 0 ) )
	{
		return( -1 );
	}
	if( *file_entry != NULL )
	{
		creg_test_number_of_file_entries--;

		*file_entry = NULL;
	}
	return( 1 );
}

/* Replaces mount_file_entry_get_parent_file_entry
 * Returns 1 if successful, 0 if no such file entry or -1 on error
 */
int mount_file_entry_get_parent_file_entry(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     mount_file_entry_t **parent_file_entry,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "parent",
	     error ) != 0 )
	{
		return( -1 );
	}
	if( creg_test_parent_result != 0 )
	{
		creg_test_number_of_file_entries++;

		*parent_file_entry = &creg_test_file_entry;
	}
	return( creg_test_parent_result );
}

/* Replaces mount_file_entry_get_size
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_size(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     size64_t *size,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "size",
	     error ) != 0 )
	{
		return( -1 );
	}
	*size = creg_test_file_size;

	return( 1 );
}

/* Replaces mount_file_entry_get_file_mode
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_file_mode(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     uint16_t *file_mode,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "mode",
	     error ) != 0 )
	{
		return( -1 );
	}
	*file_mode = 0x8000 | 0444;

	return( 1 );
}

/* Replaces mount_file_entry_get_access_time
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_access_time(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     uint64_t *access_time,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "atime",
	     error ) != 0 )
	{
		return( -1 );
	}
	*access_time = (uint64_t) 1000000000UL;

	return( 1 );
}

/* Replaces mount_file_entry_get_modification_time
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_modification_time(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     uint64_t *modification_time,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "mtime",
	     error ) != 0 )
	{
		return( -1 );
	}
	*modification_time = (uint64_t) 2000000000UL;

	return( 1 );
}

/* Replaces mount_file_entry_get_inode_change_time
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_inode_change_time(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     uint64_t *inode_change_time,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "ctime",
	     error ) != 0 )
	{
		return( -1 );
	}
	*inode_change_time = (uint64_t) 3000000000UL;

	return( 1 );
}

/* Replaces mount_file_entry_get_number_of_sub_file_entries
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_number_of_sub_file_entries(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     int *number_of_sub_entries,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "number_of_sub",
	     error ) != 0 )
	{
		return( -1 );
	}
	*number_of_sub_entries = 2;

	return( 1 );
}

/* Replaces mount_file_entry_get_sub_file_entry_by_index
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_sub_file_entry_by_index(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     int sub_file_entry_index,
     mount_file_entry_t **sub_file_entry,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "sub",
	     error ) != 0 )
	{
		return( -1 );
	}
	creg_test_number_of_file_entries++;

	creg_test_sub_file_entry_index = sub_file_entry_index;

	*sub_file_entry = &creg_test_file_entry;

	return( 1 );
}

/* Replaces mount_file_entry_get_name_size
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_name_size(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     size_t *string_size,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "name_size",
	     error ) != 0 )
	{
		return( -1 );
	}
	*string_size = 4;

	return( 1 );
}

/* Replaces mount_file_entry_get_name
 * Returns 1 if successful or -1 on error
 */
int mount_file_entry_get_name(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     system_character_t *string,
     size_t string_size,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "name",
	     error ) != 0 )
	{
		return( -1 );
	}
	if( string_size < 4 )
	{
		return( -1 );
	}
	string[ 0 ] = (system_character_t) 's';
	string[ 1 ] = (system_character_t) 'u';
	string[ 2 ] = (system_character_t) '0' + (system_character_t) creg_test_sub_file_entry_index;
	string[ 3 ] = 0;

	return( 1 );
}

/* Replaces mount_file_entry_read_buffer_at_offset
 * Returns the number of bytes read or -1 on error
 */
ssize_t mount_file_entry_read_buffer_at_offset(
     mount_file_entry_t *file_entry CREG_TEST_ATTRIBUTE_UNUSED,
     void *buffer,
     size_t buffer_size,
     off64_t offset,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( file_entry )

	if( creg_test_should_fail(
	     "read",
	     error ) != 0 )
	{
		return( -1 );
	}
	if( ( offset >= 6 )
	 || ( buffer_size < 6 ) )
	{
		return( 0 );
	}
	if( memory_copy(
	     buffer,
	     "Hello",
	     6 ) == NULL )
	{
		return( -1 );
	}
	return( 6 );
}

/* Checks the stat information of the file entry
 * Returns 1 if it contains the expected values or 0 if not
 */
int creg_test_check_stat_info(
     const mount_fuse_stat_t *stat_info,
     int size,
     int file_mode,
     int number_of_links )
{
#if defined( __APPLE__ )
	return( ( stat_info->size == size )
	     && ( stat_info->mode == file_mode )
	     && ( stat_info->nlink == number_of_links )
	     && ( stat_info->atimespec.tv_sec == 1 )
	     && ( stat_info->mtimespec.tv_sec == 2 )
	     && ( stat_info->ctimespec.tv_sec == 3 ) );
#else
	return( ( stat_info->st_size == (off_t) size )
	     && ( stat_info->st_mode == (mode_t) file_mode )
	     && ( stat_info->st_nlink == (nlink_t) number_of_links )
	     && ( stat_info->st_atime == 1 )
	     && ( stat_info->st_mtime == 2 )
	     && ( stat_info->st_ctime == 3 ) );
#endif
}

/* Records the names of the directory entries and counts those with stat information
 * Returns 1 if the buffer is full or 0 if not
 */
#if defined( HAVE_LIBFUSE3 )
int creg_test_filler(
     void *buffer CREG_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset CREG_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags CREG_TEST_ATTRIBUTE_UNUSED )
#else
int creg_test_filler(
     void *buffer CREG_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset CREG_TEST_ATTRIBUTE_UNUSED )
#endif
{
	size_t name_length = 0;

	CREG_TEST_UNREFERENCED_PARAMETER( buffer )
	CREG_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	CREG_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	if( creg_test_filler_calls++ == creg_test_filler_fail_index )
	{
		return( 1 );
	}
	if( ( stat_info != NULL )
	 && ( creg_test_check_stat_info(
	       stat_info,
	       6,
	       0x8000 | 0444,
	       1 ) == 1 ) )
	{
		creg_test_number_of_stat_infos++;
	}
	name_length = narrow_string_length(
	               name );

	if( ( creg_test_names_length + name_length + 2 ) <= 64 )
	{
		if( memory_copy(
		     &( creg_test_names[ creg_test_names_length ] ),
		     name,
		     name_length ) != NULL )
		{
			creg_test_names_length                     += name_length;
			creg_test_names[ creg_test_names_length++ ] = ' ';
			creg_test_names[ creg_test_names_length ]   = 0;
		}
	}
	return( 0 );
}

/* Calls mount_fuse_readdir
 * Returns the result of the function
 */
int creg_test_readdir(
     const char *path,
     struct fuse_file_info *file_info )
{
	creg_test_names[ 0 ]           = 0;
	creg_test_names_length         = 0;
	creg_test_filler_calls         = 0;
	creg_test_number_of_stat_infos = 0;

#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         (mount_fuse_fill_dir_t) &creg_test_filler,
	         0,
	         file_info,
	         (enum fuse_readdir_flags) 0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         (mount_fuse_fill_dir_t) &creg_test_filler,
	         0,
	         file_info ) );
#endif
}

/* Calls mount_fuse_getattr
 * Returns the result of the function
 */
int creg_test_getattr(
     const char *path,
     mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0,
	          0,
	          0,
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

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &stat_info,
	  0,
	  sizeof( mount_fuse_stat_t ) ) );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x4000 | 0555,
	          1000000000,
	          3000000000,
	          2000000000,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "stat_info",
	 creg_test_check_stat_info(
	  &stat_info,
	  1234,
	  0x4000 | 0555,
	  2 ),
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &stat_info,
	  0,
	  sizeof( mount_fuse_stat_t ) ) );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x8000 | 0444,
	          1000000000,
	          3000000000,
	          2000000000,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "stat_info",
	 creg_test_check_stat_info(
	  &stat_info,
	  1234,
	  0x8000 | 0444,
	  1 ),
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_open and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_open(
     void )
{
	struct fuse_file_info file_info;

	int result = 0;

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/",
	          NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.fh = 1;

	result = mount_fuse_open(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.fh    = 0;
	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags     = O_RDONLY;
	creg_test_fail_call = "path";

	result = mount_fuse_open(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	result = mount_fuse_open(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 1 );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/",
	          NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	creg_test_fail_call = "free";

	result = mount_fuse_release(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_release(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh == 0 ),
	 1 );

	result = mount_fuse_release(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	creg_test_fail_call = NULL;

	return( 0 );
}

/* Tests the mount_fuse_opendir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_opendir(
     void )
{
	struct fuse_file_info file_info;

	int result = 0;

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.fh = 1;

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.fh = 0;

	creg_test_fail_call = "path";

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 1 );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	creg_test_fail_call = "free";

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh == 0 ),
	 1 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	creg_test_fail_call = NULL;

	return( 0 );
}

/* Tests the mount_fuse_read function
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_read(
     void )
{
	struct fuse_file_info file_info;

	char buffer[ 16 ];

	int result = 0;

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/",
	          buffer,
	          16,
	          0,
	          NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/",
	          buffer,
	          16,
	          0,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/",
	          buffer,
	          16,
	          0,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 memory_compare(
	  buffer,
	  "Hello",
	  6 ),
	 0 );

	result = mount_fuse_read(
	          "/",
	          buffer,
	          16,
	          6,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	creg_test_fail_call = "read";

	result = mount_fuse_read(
	          "/",
	          buffer,
	          16,
	          0,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_release(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	return( 1 );

on_error:
	creg_test_fail_call = NULL;

	return( 0 );
}

/* Tests the mount_fuse_readdir function
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_readdir(
     void )
{
	const char *fail_calls[ 11 ] = {
		"size", "mode", "atime", "mtime", "ctime", "parent", "number_of_sub", "sub", "name_size", "name", "free" };

	struct fuse_file_info file_info;

	int fail_call_index = 0;
	int result          = 0;

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	result = creg_test_readdir(
	          NULL,
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = creg_test_readdir(
	          "/",
	          NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = creg_test_readdir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = creg_test_readdir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "names",
	 narrow_string_compare(
	  creg_test_names,
	  ". .. su0 su1 ",
	  14 ),
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_stat_infos",
	 creg_test_number_of_stat_infos,
	 4 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 1 );

	/* Test a directory without a parent
	 */
	creg_test_parent_result = 0;

	result = creg_test_readdir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "names",
	 narrow_string_compare(
	  creg_test_names,
	  ". .. su0 su1 ",
	  14 ),
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_stat_infos",
	 creg_test_number_of_stat_infos,
	 3 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 1 );

	/* Without a parent the first set file entry that is freed is a sub file entry
	 */
	creg_test_fail_call = "free_set";

	result = creg_test_readdir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );

	creg_test_parent_result = 1;

	/* Test with every function that is used failing
	 */
	for( fail_call_index = 0;
	     fail_call_index < 11;
	     fail_call_index++ )
	{
		creg_test_fail_call = fail_calls[ fail_call_index ];

		result = creg_test_readdir(
		          "/",
		          &file_info );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		CREG_TEST_ASSERT_IS_NULL(
		 "creg_test_fail_call",
		 creg_test_fail_call );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "number_of_file_entries",
		 creg_test_number_of_file_entries,
		 1 );
	}
	/* Test with a file size that does not fit in the stat information
	 */
	creg_test_file_size = (size64_t) UINT64_MAX;

	result = creg_test_readdir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 1 );

	creg_test_file_size = 6;

	/* Test with the directory buffer being full for ".", ".." and a sub entry
	 */
	for( creg_test_filler_fail_index = 0;
	     creg_test_filler_fail_index < 3;
	     creg_test_filler_fail_index++ )
	{
		result = creg_test_readdir(
		          "/",
		          &file_info );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "number_of_file_entries",
		 creg_test_number_of_file_entries,
		 1 );
	}
	creg_test_filler_fail_index = -1;

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test with the allocation of the sub entry name failing
	 */
	creg_test_malloc_attempts_before_fail = 1;

	result = creg_test_readdir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "creg_test_malloc_attempts_before_fail",
	 creg_test_malloc_attempts_before_fail,
	 -1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 1 );
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	return( 1 );

on_error:
#if defined( HAVE_CREG_TEST_MEMORY )
	creg_test_malloc_attempts_before_fail = -1;
#endif
	creg_test_fail_call         = NULL;
	creg_test_file_size         = 6;
	creg_test_filler_fail_index = -1;
	creg_test_parent_result     = 1;

	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_filldir(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          ".",
	          &stat_info,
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

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_getattr(
     void )
{
	const char *fail_calls[ 6 ] = {
		"size", "mode", "atime", "mtime", "ctime", "free" };

	mount_fuse_stat_t stat_info;

	int fail_call_index = 0;
	int result          = 0;

	result = creg_test_getattr(
	          NULL,
	          &stat_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	result = creg_test_getattr(
	          "/",
	          NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	result = creg_test_getattr(
	          "/",
	          &stat_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "stat_info",
	 creg_test_check_stat_info(
	  &stat_info,
	  6,
	  0x8000 | 0444,
	  1 ),
	 1 );

	creg_test_path_result = 0;

	result = creg_test_getattr(
	          "/",
	          &stat_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	creg_test_path_result = 1;
	creg_test_fail_call   = "path";

	result = creg_test_getattr(
	          "/",
	          &stat_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	/* Test with every function that is used failing
	 */
	for( fail_call_index = 0;
	     fail_call_index < 6;
	     fail_call_index++ )
	{
		creg_test_fail_call = fail_calls[ fail_call_index ];

		result = creg_test_getattr(
		          "/",
		          &stat_info );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		CREG_TEST_ASSERT_IS_NULL(
		 "creg_test_fail_call",
		 creg_test_fail_call );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "number_of_file_entries",
		 creg_test_number_of_file_entries,
		 0 );
	}
	/* Test with a file size that does not fit in the stat information
	 */
	creg_test_file_size = (size64_t) UINT64_MAX;

	result = creg_test_getattr(
	          "/",
	          &stat_info );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_file_entries",
	 creg_test_number_of_file_entries,
	 0 );

	creg_test_file_size = 6;

	return( 1 );

on_error:
	creg_test_fail_call   = NULL;
	creg_test_file_size   = 6;
	creg_test_path_result = 1;

	return( 0 );
}

/* Tests the mount_fuse_destroy function
 * Returns 1 if successful or 0 if not
 */
int creg_test_mount_fuse_destroy(
     void )
{
	cregmount_mount_handle = &creg_test_mount_handle;

	mount_fuse_destroy(
	 NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "mount_handle",
	 (int) ( cregmount_mount_handle == NULL ),
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );

	creg_test_fail_call    = "close";
	cregmount_mount_handle = &creg_test_mount_handle;

	mount_fuse_destroy(
	 NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "mount_handle",
	 (int) ( cregmount_mount_handle == NULL ),
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );

	creg_test_fail_call    = "handle_free";
	cregmount_mount_handle = &creg_test_mount_handle;

	mount_fuse_destroy(
	 NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "mount_handle",
	 (int) ( cregmount_mount_handle == NULL ),
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );

	cregmount_mount_handle = NULL;

	mount_fuse_destroy(
	 NULL );

	return( 1 );

on_error:
	creg_test_fail_call    = NULL;
	cregmount_mount_handle = NULL;

	return( 0 );
}

#endif /* defined( CREG_TEST_HAVE_FUSE ) */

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

#if defined( CREG_TEST_HAVE_FUSE )

	CREG_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 creg_test_mount_fuse_set_stat_info );

	CREG_TEST_RUN(
	 "mount_fuse_filldir",
	 creg_test_mount_fuse_filldir );

	CREG_TEST_RUN(
	 "mount_fuse_open",
	 creg_test_mount_fuse_open );

	CREG_TEST_RUN(
	 "mount_fuse_read",
	 creg_test_mount_fuse_read );

	CREG_TEST_RUN(
	 "mount_fuse_opendir",
	 creg_test_mount_fuse_opendir );

	CREG_TEST_RUN(
	 "mount_fuse_readdir",
	 creg_test_mount_fuse_readdir );

	CREG_TEST_RUN(
	 "mount_fuse_getattr",
	 creg_test_mount_fuse_getattr );

	CREG_TEST_RUN(
	 "mount_fuse_destroy",
	 creg_test_mount_fuse_destroy );

#endif /* defined( CREG_TEST_HAVE_FUSE ) */

	return( EXIT_SUCCESS );

#if defined( CREG_TEST_HAVE_FUSE )
on_error:
	return( EXIT_FAILURE );
#endif
}
