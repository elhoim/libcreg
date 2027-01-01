/*
 * Tools cregmount program test program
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

/* The tools cregmount.c file is compiled with main renamed to creg_test_cregmount_main
 * and this program and creg_test_tools_functions.c provide the functions that it uses
 */
#undef main
#undef wmain

#include <common.h>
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
#include "creg_test_tools_functions.h"
#include "creg_test_unused.h"

#include "../cregtools/cregtools_signal.h"
#include "../cregtools/mount_fuse.h"
#include "../cregtools/mount_handle.h"

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
#define CREG_TEST_HAVE_FUSE

/* As of libfuse 3.17 fuse_new is an inline function that cannot be replaced
 */
#if !defined( HAVE_LIBFUSE3 ) || ( FUSE_VERSION < 317 )
#define CREG_TEST_REPLACE_FUSE
#endif
#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

#if defined( CREG_TEST_REPLACE_FUSE )
#define CREG_TEST_FREE_ARGS "free_args "
#else
#define CREG_TEST_FREE_ARGS ""
#endif

/* libfuse3 creates the fuse handle before mounting, libfuse2 after
 */
#if defined( HAVE_LIBFUSE3 )
#define CREG_TEST_MOUNT_CALLS "new mount "
#else
#define CREG_TEST_MOUNT_CALLS "mount new "
#endif

extern mount_handle_t *cregmount_mount_handle;
extern int cregmount_abort;

void cregmount_signal_handler(
      cregtools_signal_t signal );

int creg_test_cregmount_main(
     int argc,
     system_character_t * const argv[] );

mount_handle_t creg_test_mount_handle;
int creg_test_codepage_result                = 1;
const system_character_t *creg_test_source   = NULL;
const system_character_t *creg_test_codepage = NULL;

/* Replaces mount_handle_initialize
 * Returns 1 if successful or -1 on error
 */
int mount_handle_initialize(
     mount_handle_t **mount_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "initialize",
	     error ) != 0 )
	{
		return( -1 );
	}
	*mount_handle = &creg_test_mount_handle;

	return( 1 );
}

/* Replaces mount_handle_free
 * Returns 1 if successful or -1 on error
 */
int mount_handle_free(
     mount_handle_t **mount_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "free",
	     error ) != 0 )
	{
		return( -1 );
	}
	*mount_handle = NULL;

	return( 1 );
}

/* Replaces mount_handle_signal_abort
 * Returns 1 if successful or -1 on error
 */
int mount_handle_signal_abort(
     mount_handle_t *mount_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( mount_handle )

	if( creg_test_record_call(
	     "signal_abort",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces mount_handle_set_ascii_codepage
 * Returns 1, 0 if the codepage is not supported or -1 on error
 */
int mount_handle_set_ascii_codepage(
     mount_handle_t *mount_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *string,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( mount_handle )

	creg_test_codepage = string;

	if( creg_test_record_call(
	     "codepage",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( creg_test_codepage_result );
}

/* Replaces mount_handle_open
 * Returns 1 if successful or -1 on error
 */
int mount_handle_open(
     mount_handle_t *mount_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( mount_handle )

	creg_test_source = filename;

	if( creg_test_record_call(
	     "open",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

#if defined( CREG_TEST_REPLACE_FUSE )

/* The libfuse functions are replaced so that nothing is mounted
 */
char creg_test_arguments[ 64 ];
size_t creg_test_arguments_length          = 0;
const char *creg_test_mount_point          = NULL;
int creg_test_add_arg_attempts_before_fail = -1;
int creg_test_fuse                         = 0;

int fuse_opt_add_arg(
     struct fuse_args *args CREG_TEST_ATTRIBUTE_UNUSED,
     const char *arg )
{
	size_t arg_length = 0;

	CREG_TEST_UNREFERENCED_PARAMETER( args )

	creg_test_record_call(
	 "add_arg",
	 NULL );

	/* The first argument is empty and starts a new list of arguments
	 */
	if( *arg == 0 )
	{
		creg_test_arguments_length = 0;
	}
	arg_length = narrow_string_length(
	              arg );

	if( ( creg_test_arguments_length + arg_length + 2 ) <= 64 )
	{
		if( memory_copy(
		     &( creg_test_arguments[ creg_test_arguments_length ] ),
		     arg,
		     arg_length ) != NULL )
		{
			creg_test_arguments_length                         += arg_length;
			creg_test_arguments[ creg_test_arguments_length++ ] = ' ';
			creg_test_arguments[ creg_test_arguments_length ]   = 0;
		}
	}
	if( creg_test_add_arg_attempts_before_fail == 0 )
	{
		creg_test_add_arg_attempts_before_fail = -1;

		return( -1 );
	}
	else if( creg_test_add_arg_attempts_before_fail > 0 )
	{
		creg_test_add_arg_attempts_before_fail--;
	}
	return( 0 );
}

void fuse_opt_free_args(
      struct fuse_args *args CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( args )

	creg_test_record_call(
	 "free_args",
	 NULL );
}

#if defined( HAVE_LIBFUSE3 )
struct fuse *fuse_new(
              struct fuse_args *args CREG_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size CREG_TEST_ATTRIBUTE_UNUSED,
              void *private_data CREG_TEST_ATTRIBUTE_UNUSED )
#else
struct fuse *fuse_new(
              struct fuse_chan *channel CREG_TEST_ATTRIBUTE_UNUSED,
              struct fuse_args *args CREG_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size CREG_TEST_ATTRIBUTE_UNUSED,
              void *private_data CREG_TEST_ATTRIBUTE_UNUSED )
#endif
{
#if !defined( HAVE_LIBFUSE3 )
	CREG_TEST_UNREFERENCED_PARAMETER( channel )
#endif
	CREG_TEST_UNREFERENCED_PARAMETER( args )
	CREG_TEST_UNREFERENCED_PARAMETER( operations_size )
	CREG_TEST_UNREFERENCED_PARAMETER( private_data )

	if( creg_test_record_call(
	     "new",
	     NULL ) != 0 )
	{
		return( NULL );
	}
	/* Check if the file system operations are set
	 */
	if( ( operations->open != &mount_fuse_open )
	 || ( operations->read != &mount_fuse_read )
	 || ( operations->release != &mount_fuse_release )
	 || ( operations->opendir != &mount_fuse_opendir )
	 || ( operations->readdir != &mount_fuse_readdir )
	 || ( operations->releasedir != &mount_fuse_releasedir )
	 || ( operations->getattr != &mount_fuse_getattr )
	 || ( operations->destroy != &mount_fuse_destroy ) )
	{
		return( NULL );
	}
	return( (struct fuse *) &creg_test_fuse );
}

#if defined( HAVE_LIBFUSE3 )
int fuse_mount(
     struct fuse *fuse_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point )
{
	CREG_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	creg_test_mount_point = mount_point;

	if( creg_test_record_call(
	     "mount",
	     NULL ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

void fuse_unmount(
      struct fuse *fuse_handle CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	creg_test_record_call(
	 "unmount",
	 NULL );
}

#else
struct fuse_chan *fuse_mount(
                   const char *mount_point,
                   struct fuse_args *args CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( args )

	creg_test_mount_point = mount_point;

	if( creg_test_record_call(
	     "mount",
	     NULL ) != 0 )
	{
		return( NULL );
	}
	return( (struct fuse_chan *) &creg_test_fuse );
}

void fuse_unmount(
      const char *mount_point CREG_TEST_ATTRIBUTE_UNUSED,
      struct fuse_chan *channel CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( mount_point )
	CREG_TEST_UNREFERENCED_PARAMETER( channel )

	creg_test_record_call(
	 "unmount",
	 NULL );
}

#endif /* defined( HAVE_LIBFUSE3 ) */

int fuse_daemonize(
     int foreground CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( foreground )

	if( creg_test_record_call(
	     "daemonize",
	     NULL ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

int fuse_loop(
     struct fuse *fuse_handle CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	if( creg_test_record_call(
	     "loop",
	     NULL ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

void fuse_destroy(
      struct fuse *fuse_handle CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	creg_test_record_call(
	 "destroy",
	 NULL );
}

#endif /* defined( CREG_TEST_REPLACE_FUSE ) */

#if defined( CREG_TEST_HAVE_FUSE )

/* The mount_fuse functions are only used by their address
 */
int mount_fuse_open(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( path )
	CREG_TEST_UNREFERENCED_PARAMETER( file_info )

	return( 0 );
}

int mount_fuse_read(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     char *buffer CREG_TEST_ATTRIBUTE_UNUSED,
     size_t size CREG_TEST_ATTRIBUTE_UNUSED,
     off_t offset CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( path )
	CREG_TEST_UNREFERENCED_PARAMETER( buffer )
	CREG_TEST_UNREFERENCED_PARAMETER( size )
	CREG_TEST_UNREFERENCED_PARAMETER( offset )
	CREG_TEST_UNREFERENCED_PARAMETER( file_info )

	return( 0 );
}

int mount_fuse_release(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( path )
	CREG_TEST_UNREFERENCED_PARAMETER( file_info )

	return( 0 );
}

int mount_fuse_opendir(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( path )
	CREG_TEST_UNREFERENCED_PARAMETER( file_info )

	return( 0 );
}

#if defined( HAVE_LIBFUSE3 )
int mount_fuse_readdir(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     void *buffer CREG_TEST_ATTRIBUTE_UNUSED,
     mount_fuse_fill_dir_t filler CREG_TEST_ATTRIBUTE_UNUSED,
     off_t offset CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED,
     enum fuse_readdir_flags flags CREG_TEST_ATTRIBUTE_UNUSED )
#else
int mount_fuse_readdir(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     void *buffer CREG_TEST_ATTRIBUTE_UNUSED,
     mount_fuse_fill_dir_t filler CREG_TEST_ATTRIBUTE_UNUSED,
     off_t offset CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED )
#endif
{
	CREG_TEST_UNREFERENCED_PARAMETER( path )
	CREG_TEST_UNREFERENCED_PARAMETER( buffer )
	CREG_TEST_UNREFERENCED_PARAMETER( filler )
	CREG_TEST_UNREFERENCED_PARAMETER( offset )
	CREG_TEST_UNREFERENCED_PARAMETER( file_info )
#if defined( HAVE_LIBFUSE3 )
	CREG_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	return( 0 );
}

int mount_fuse_releasedir(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( path )
	CREG_TEST_UNREFERENCED_PARAMETER( file_info )

	return( 0 );
}

#if defined( HAVE_LIBFUSE3 )
int mount_fuse_getattr(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     mount_fuse_stat_t *stat_info CREG_TEST_ATTRIBUTE_UNUSED,
     struct fuse_file_info *file_info CREG_TEST_ATTRIBUTE_UNUSED )
#else
int mount_fuse_getattr(
     const char *path CREG_TEST_ATTRIBUTE_UNUSED,
     mount_fuse_stat_t *stat_info CREG_TEST_ATTRIBUTE_UNUSED )
#endif
{
	CREG_TEST_UNREFERENCED_PARAMETER( path )
	CREG_TEST_UNREFERENCED_PARAMETER( stat_info )
#if defined( HAVE_LIBFUSE3 )
	CREG_TEST_UNREFERENCED_PARAMETER( file_info )
#endif

	return( 0 );
}

void mount_fuse_destroy(
      void *private_data CREG_TEST_ATTRIBUTE_UNUSED )
{
	CREG_TEST_UNREFERENCED_PARAMETER( private_data )
}

#endif /* defined( CREG_TEST_HAVE_FUSE ) */

/* Tests the cregmount main function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_cregmount_main(
     void )
{
	system_character_t *argv1[ 2 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "-h" ) };
	system_character_t *argv2[ 2 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "-V" ) };
	system_character_t *argv3[ 2 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "-Z" ) };
	system_character_t *argv4[ 1 ] = {
		_SYSTEM_STRING( "cregmount" ) };
	system_character_t *argv5[ 2 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "source" ) };
	system_character_t *argv6[ 3 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "source" ),
		_SYSTEM_STRING( "mount_point" ) };
	system_character_t *argv7[ 6 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "ascii" ),
		_SYSTEM_STRING( "source" ),
		_SYSTEM_STRING( "mount_point" ) };
#if defined( CREG_TEST_REPLACE_FUSE )
	system_character_t *argv8[ 8 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "-X" ),
		_SYSTEM_STRING( "allow_other" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "ascii" ),
		_SYSTEM_STRING( "source" ),
		_SYSTEM_STRING( "mount_point" ) };
#endif

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  2,
	  argv1,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  2,
	  argv2,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output copyright " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  2,
	  argv3,
	  NULL,
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  1,
	  argv4,
	  NULL,
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  2,
	  argv5,
	  NULL,
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "locale",
	  EXIT_FAILURE,
	  "locale " CREG_TEST_FREE_ARGS ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "output",
	  EXIT_FAILURE,
	  "locale output " CREG_TEST_FREE_ARGS ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "initialize",
	  EXIT_FAILURE,
	  "locale output initialize " CREG_TEST_FREE_ARGS ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "open",
	  EXIT_FAILURE,
	  "locale output initialize open " CREG_TEST_FREE_ARGS "free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  6,
	  argv7,
	  "codepage",
	  EXIT_FAILURE,
	  "locale output initialize codepage " CREG_TEST_FREE_ARGS "free " ),
	 1 );

	/* Test with an unsupported codepage, which defaults to windows-1252
	 */
	creg_test_codepage_result = 0;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  6,
	  argv7,
	  "open",
	  EXIT_FAILURE,
	  "locale output initialize codepage open " CREG_TEST_FREE_ARGS "free " ),
	 1 );

	creg_test_codepage_result = 1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "source",
	 (int) ( creg_test_source == argv7[ 4 ] ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "codepage",
	 (int) ( creg_test_codepage == argv7[ 3 ] ),
	 1 );

#if defined( CREG_TEST_REPLACE_FUSE )
	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output initialize open " CREG_TEST_MOUNT_CALLS "daemonize loop unmount destroy free_args " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "mount_point",
	 (int) ( creg_test_mount_point == argv6[ 2 ] ),
	 1 );

#if defined( HAVE_LIBFUSE3 )
	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "new",
	  EXIT_FAILURE,
	  "locale output initialize open new free_args free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "mount",
	  EXIT_FAILURE,
	  "locale output initialize open new mount destroy free_args free " ),
	 1 );

#else
	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "mount",
	  EXIT_FAILURE,
	  "locale output initialize open mount free_args free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "new",
	  EXIT_FAILURE,
	  "locale output initialize open mount new free_args free " ),
	 1 );

#endif /* defined( HAVE_LIBFUSE3 ) */

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "daemonize",
	  EXIT_FAILURE,
	  "locale output initialize open " CREG_TEST_MOUNT_CALLS "daemonize destroy free_args free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  "loop",
	  EXIT_FAILURE,
	  "locale output initialize open " CREG_TEST_MOUNT_CALLS "daemonize loop destroy free_args free " ),
	 1 );

	/* Test with extended options and verbose output, which prevents running as a daemon
	 */
	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  8,
	  argv8,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output initialize codepage open add_arg add_arg add_arg " CREG_TEST_MOUNT_CALLS "loop unmount destroy free_args " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "arguments",
	 narrow_string_compare(
	  creg_test_arguments,
	  " -o allow_other ",
	  17 ),
	 0 );

	/* Test with the first call of fuse_opt_add_arg failing
	 */
	creg_test_add_arg_attempts_before_fail = 0;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  8,
	  argv8,
	  NULL,
	  EXIT_FAILURE,
	  "locale output initialize codepage open add_arg free_args free " ),
	 1 );

	/* Test with the second call of fuse_opt_add_arg failing
	 */
	creg_test_add_arg_attempts_before_fail = 1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  8,
	  argv8,
	  NULL,
	  EXIT_FAILURE,
	  "locale output initialize codepage open add_arg add_arg free_args free " ),
	 1 );

	/* Test with the third call of fuse_opt_add_arg failing
	 */
	creg_test_add_arg_attempts_before_fail = 2;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  8,
	  argv8,
	  NULL,
	  EXIT_FAILURE,
	  "locale output initialize codepage open add_arg add_arg add_arg free_args free " ),
	 1 );

#elif !defined( CREG_TEST_HAVE_FUSE )
	/* Test without a sub system to mount
	 */
	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregmount_main,
	  3,
	  argv6,
	  NULL,
	  EXIT_FAILURE,
	  "locale output initialize open " ),
	 1 );

#endif /* defined( CREG_TEST_REPLACE_FUSE ) */

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the cregmount_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_cregmount_signal_handler(
     void )
{
	creg_test_calls[ 0 ]   = 0;
	creg_test_calls_length = 0;
	cregmount_abort        = 0;
	cregmount_mount_handle = NULL;

	creg_test_tools_silence_output();

	cregmount_signal_handler(
	 0 );

	creg_test_tools_restore_output();

	CREG_TEST_ASSERT_EQUAL_INT(
	 "cregmount_abort",
	 cregmount_abort,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "creg_test_calls_length",
	 creg_test_calls_length,
	 (size_t) 0 );

#if !defined( WINAPI )
	/* Standard input is already closed, which is not supported by the MSVC runtime
	 */
	cregmount_mount_handle = &creg_test_mount_handle;
	creg_test_fail_call    = "signal_abort";

	creg_test_tools_silence_output();

	cregmount_signal_handler(
	 0 );

	creg_test_tools_restore_output();

	cregmount_mount_handle = NULL;

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );
#endif
	return( 1 );

on_error:
	cregmount_mount_handle = NULL;

	return( 0 );
}

#if defined( CREG_TEST_REPLACE_FUSE ) && defined( HAVE_CREG_TEST_MEMORY )

/* Tests the cregmount main function with the clear of the fuse operations failing
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_cregmount_main_memset_failure(
     void )
{
	system_character_t *argv[ 3 ] = {
		_SYSTEM_STRING( "cregmount" ),
		_SYSTEM_STRING( "source" ),
		_SYSTEM_STRING( "mount_point" ) };
	int result                    = 0;

	creg_test_memset_attempts_before_fail = 0;

	result = creg_test_tools_run_main(
	          &creg_test_cregmount_main,
	          3,
	          argv,
	          NULL,
	          EXIT_FAILURE,
	          "locale output initialize open free_args free " );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "creg_test_memset_attempts_before_fail",
	 creg_test_memset_attempts_before_fail,
	 -1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	creg_test_memset_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( CREG_TEST_REPLACE_FUSE ) && defined( HAVE_CREG_TEST_MEMORY ) */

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
	 "cregmount_main",
	 creg_test_tools_cregmount_main );

	CREG_TEST_RUN(
	 "cregmount_signal_handler",
	 creg_test_tools_cregmount_signal_handler );

#if defined( CREG_TEST_REPLACE_FUSE ) && defined( HAVE_CREG_TEST_MEMORY )

	CREG_TEST_RUN(
	 "cregmount_main",
	 creg_test_tools_cregmount_main_memset_failure );

#endif /* defined( CREG_TEST_REPLACE_FUSE ) && defined( HAVE_CREG_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
