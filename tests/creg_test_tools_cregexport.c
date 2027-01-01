/*
 * Tools cregexport program test program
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

/* The tools cregexport.c file is compiled with main renamed to creg_test_cregexport_main
 * and this program and creg_test_tools_functions.c provide the functions that it uses
 */
#undef main
#undef wmain

#include <common.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_macros.h"
#include "creg_test_tools_functions.h"
#include "creg_test_unused.h"

#include "../cregtools/cregtools_signal.h"
#include "../cregtools/export_handle.h"
#include "../cregtools/log_handle.h"

extern export_handle_t *cregexport_export_handle;
extern int cregexport_abort;

void cregexport_signal_handler(
      cregtools_signal_t signal );

int creg_test_cregexport_main(
     int argc,
     system_character_t * const argv[] );

log_handle_t creg_test_log_handle;
const system_character_t *creg_test_log_filename = NULL;
const system_character_t *creg_test_key_path     = NULL;

/* Replaces log_handle_initialize
 * Returns 1 if successful or -1 on error
 */
int log_handle_initialize(
     log_handle_t **log_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "log_initialize",
	     error ) != 0 )
	{
		return( -1 );
	}
	*log_handle = &creg_test_log_handle;

	return( 1 );
}

/* Replaces log_handle_free
 * Returns 1 if successful or -1 on error
 */
int log_handle_free(
     log_handle_t **log_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "log_free",
	     error ) != 0 )
	{
		return( -1 );
	}
	*log_handle = NULL;

	return( 1 );
}

/* Replaces log_handle_open
 * Returns 1 if successful or -1 on error
 */
int log_handle_open(
     log_handle_t *log_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( log_handle )

	creg_test_log_filename = filename;

	if( creg_test_record_call(
	     "log_open",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces log_handle_close
 * Returns 0 if successful or -1 on error
 */
int log_handle_close(
     log_handle_t *log_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( log_handle )

	if( creg_test_record_call(
	     "log_close",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

export_handle_t creg_test_export_handle;
int creg_test_codepage_result                = 1;
const system_character_t *creg_test_source   = NULL;
const system_character_t *creg_test_codepage = NULL;

/* Replaces export_handle_initialize
 * Returns 1 if successful or -1 on error
 */
int export_handle_initialize(
     export_handle_t **export_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "initialize",
	     error ) != 0 )
	{
		return( -1 );
	}
	*export_handle = &creg_test_export_handle;

	return( 1 );
}

/* Replaces export_handle_free
 * Returns 1 if successful or -1 on error
 */
int export_handle_free(
     export_handle_t **export_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "free",
	     error ) != 0 )
	{
		return( -1 );
	}
	*export_handle = NULL;

	return( 1 );
}

/* Replaces export_handle_signal_abort
 * Returns 1 if successful or -1 on error
 */
int export_handle_signal_abort(
     export_handle_t *export_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( export_handle )

	if( creg_test_record_call(
	     "signal_abort",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces export_handle_set_ascii_codepage
 * Returns 1, 0 if the codepage is not supported or -1 on error
 */
int export_handle_set_ascii_codepage(
     export_handle_t *export_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *string,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( export_handle )

	creg_test_codepage = string;

	if( creg_test_record_call(
	     "codepage",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( creg_test_codepage_result );
}

/* Replaces export_handle_open_input
 * Returns 1 if successful or -1 on error
 */
int export_handle_open_input(
     export_handle_t *export_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( export_handle )

	creg_test_source = filename;

	if( creg_test_record_call(
	     "open",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces export_handle_close_input
 * Returns 0 if successful or -1 on error
 */
int export_handle_close_input(
     export_handle_t *export_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( export_handle )

	if( creg_test_record_call(
	     "close",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replaces export_handle_export_file
 * Returns 1 if successful or -1 on error
 */
int export_handle_export_file(
     export_handle_t *export_handle CREG_TEST_ATTRIBUTE_UNUSED,
     log_handle_t *log_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( export_handle )
	CREG_TEST_UNREFERENCED_PARAMETER( log_handle )

	if( creg_test_record_call(
	     "export_file",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces export_handle_export_key_path
 * Returns 1 if successful or -1 on error
 */
int export_handle_export_key_path(
     export_handle_t *export_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *key_path,
     log_handle_t *log_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( export_handle )
	CREG_TEST_UNREFERENCED_PARAMETER( log_handle )

	creg_test_key_path = key_path;

	if( creg_test_record_call(
	     "export_key_path",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the cregexport main function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_cregexport_main(
     void )
{
	system_character_t *argv1[ 2 ] = {
		_SYSTEM_STRING( "cregexport" ),
		_SYSTEM_STRING( "-h" ) };
	system_character_t *argv2[ 2 ] = {
		_SYSTEM_STRING( "cregexport" ),
		_SYSTEM_STRING( "-V" ) };
	system_character_t *argv3[ 2 ] = {
		_SYSTEM_STRING( "cregexport" ),
		_SYSTEM_STRING( "-Z" ) };
	system_character_t *argv4[ 1 ] = {
		_SYSTEM_STRING( "cregexport" ) };
	system_character_t *argv5[ 2 ] = {
		_SYSTEM_STRING( "cregexport" ),
		_SYSTEM_STRING( "source" ) };
	system_character_t *argv6[ 9 ] = {
		_SYSTEM_STRING( "cregexport" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "ascii" ),
		_SYSTEM_STRING( "-K" ),
		_SYSTEM_STRING( "Software" ),
		_SYSTEM_STRING( "-l" ),
		_SYSTEM_STRING( "export.log" ),
		_SYSTEM_STRING( "source" ) };
	system_character_t *argv7[ 4 ] = {
		_SYSTEM_STRING( "cregexport" ),
		_SYSTEM_STRING( "-l" ),
		_SYSTEM_STRING( "cregexport.log" ),
		_SYSTEM_STRING( "source" ) };

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv1,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv2,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output copyright " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv3,
	  NULL,
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  1,
	  argv4,
	  NULL,
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  1,
	  argv4,
	  "locale",
	  EXIT_FAILURE,
	  "locale " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  1,
	  argv4,
	  "output",
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output log_initialize initialize log_open open export_file close free log_close log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "log_initialize",
	  EXIT_FAILURE,
	  "locale output log_initialize " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "initialize",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  4,
	  argv7,
	  "log_open",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "open",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open open free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "export_file",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open open export_file free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "close",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open open export_file close free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "free",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open open export_file close free free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "log_close",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open open export_file close free log_close log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  2,
	  argv5,
	  "log_free",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open open export_file close free log_close log_free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  9,
	  argv6,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output log_initialize initialize log_open codepage open export_key_path close free log_close log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  9,
	  argv6,
	  "codepage",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open codepage free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  9,
	  argv6,
	  "export_key_path",
	  EXIT_FAILURE,
	  "locale output log_initialize initialize log_open codepage open export_key_path free log_free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "source",
	 (int) ( creg_test_source == argv6[ 8 ] ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "codepage",
	 (int) ( creg_test_codepage == argv6[ 3 ] ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "key_path",
	 (int) ( creg_test_key_path == argv6[ 5 ] ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "log_filename",
	 (int) ( creg_test_log_filename == argv6[ 7 ] ),
	 1 );

	/* Test with an unsupported codepage, which defaults to windows-1252
	 */
	creg_test_codepage_result = 0;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_cregexport_main,
	  9,
	  argv6,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output log_initialize initialize log_open codepage open export_key_path close free log_close log_free " ),
	 1 );

	creg_test_codepage_result = 1;

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the cregexport_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_cregexport_signal_handler(
     void )
{
	creg_test_calls[ 0 ]     = 0;
	creg_test_calls_length   = 0;
	cregexport_abort         = 0;
	cregexport_export_handle = NULL;

	creg_test_tools_silence_output();

	cregexport_signal_handler(
	 0 );

	creg_test_tools_restore_output();

	CREG_TEST_ASSERT_EQUAL_INT(
	 "cregexport_abort",
	 cregexport_abort,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "creg_test_calls_length",
	 creg_test_calls_length,
	 (size_t) 0 );

#if !defined( WINAPI )
	/* Standard input is already closed, which is not supported by the MSVC runtime
	 */
	cregexport_export_handle = &creg_test_export_handle;
	creg_test_fail_call      = "signal_abort";

	creg_test_tools_silence_output();

	cregexport_signal_handler(
	 0 );

	creg_test_tools_restore_output();

	cregexport_export_handle = NULL;

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );
#endif
	return( 1 );

on_error:
	cregexport_export_handle = NULL;

	return( 0 );
}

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
	 "cregexport_main",
	 creg_test_tools_cregexport_main );

	CREG_TEST_RUN(
	 "cregexport_signal_handler",
	 creg_test_tools_cregexport_signal_handler );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
