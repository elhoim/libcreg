/*
 * Tools creginfo program test program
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

/* The tools creginfo.c file is compiled with main renamed to creg_test_creginfo_main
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
#include "../cregtools/info_handle.h"

extern info_handle_t *creginfo_info_handle;
extern int creginfo_abort;

void creginfo_signal_handler(
      cregtools_signal_t signal );

int creg_test_creginfo_main(
     int argc,
     system_character_t * const argv[] );

info_handle_t creg_test_info_handle;
int creg_test_codepage_result                = 1;
const system_character_t *creg_test_source   = NULL;
const system_character_t *creg_test_codepage = NULL;

/* Replaces info_handle_initialize
 * Returns 1 if successful or -1 on error
 */
int info_handle_initialize(
     info_handle_t **info_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "initialize",
	     error ) != 0 )
	{
		return( -1 );
	}
	*info_handle = &creg_test_info_handle;

	return( 1 );
}

/* Replaces info_handle_free
 * Returns 1 if successful or -1 on error
 */
int info_handle_free(
     info_handle_t **info_handle,
     libcerror_error_t **error )
{
	if( creg_test_record_call(
	     "free",
	     error ) != 0 )
	{
		return( -1 );
	}
	*info_handle = NULL;

	return( 1 );
}

/* Replaces info_handle_signal_abort
 * Returns 1 if successful or -1 on error
 */
int info_handle_signal_abort(
     info_handle_t *info_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( info_handle )

	if( creg_test_record_call(
	     "signal_abort",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces info_handle_set_ascii_codepage
 * Returns 1, 0 if the codepage is not supported or -1 on error
 */
int info_handle_set_ascii_codepage(
     info_handle_t *info_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *string,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( info_handle )

	creg_test_codepage = string;

	if( creg_test_record_call(
	     "codepage",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( creg_test_codepage_result );
}

/* Replaces info_handle_open_input
 * Returns 1 if successful or -1 on error
 */
int info_handle_open_input(
     info_handle_t *info_handle CREG_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( info_handle )

	creg_test_source = filename;

	if( creg_test_record_call(
	     "open",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces info_handle_close_input
 * Returns 0 if successful or -1 on error
 */
int info_handle_close_input(
     info_handle_t *info_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( info_handle )

	if( creg_test_record_call(
	     "close",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replaces info_handle_file_fprint
 * Returns 1 if successful or -1 on error
 */
int info_handle_file_fprint(
     info_handle_t *info_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( info_handle )

	if( creg_test_record_call(
	     "file",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Replaces info_handle_key_value_hierarchy_fprint
 * Returns 1 if successful or -1 on error
 */
int info_handle_key_value_hierarchy_fprint(
     info_handle_t *info_handle CREG_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	CREG_TEST_UNREFERENCED_PARAMETER( info_handle )

	if( creg_test_record_call(
	     "hierarchy",
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the creginfo main function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_creginfo_main(
     void )
{
	system_character_t *argv1[ 2 ] = {
		_SYSTEM_STRING( "creginfo" ),
		_SYSTEM_STRING( "-h" ) };
	system_character_t *argv2[ 2 ] = {
		_SYSTEM_STRING( "creginfo" ),
		_SYSTEM_STRING( "-V" ) };
	system_character_t *argv3[ 2 ] = {
		_SYSTEM_STRING( "creginfo" ),
		_SYSTEM_STRING( "-Z" ) };
	system_character_t *argv4[ 1 ] = {
		_SYSTEM_STRING( "creginfo" ) };
	system_character_t *argv5[ 2 ] = {
		_SYSTEM_STRING( "creginfo" ),
		_SYSTEM_STRING( "source" ) };
	system_character_t *argv6[ 6 ] = {
		_SYSTEM_STRING( "creginfo" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "ascii" ),
		_SYSTEM_STRING( "-H" ),
		_SYSTEM_STRING( "source" ) };

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv1,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv2,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output copyright " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv3,
	  NULL,
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  1,
	  argv4,
	  NULL,
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  1,
	  argv4,
	  "locale",
	  EXIT_FAILURE,
	  "locale " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  1,
	  argv4,
	  "output",
	  EXIT_FAILURE,
	  "locale output " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv5,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output initialize open file close free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv5,
	  "initialize",
	  EXIT_FAILURE,
	  "locale output initialize " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv5,
	  "open",
	  EXIT_FAILURE,
	  "locale output initialize open free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv5,
	  "file",
	  EXIT_FAILURE,
	  "locale output initialize open file free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv5,
	  "close",
	  EXIT_FAILURE,
	  "locale output initialize open file close free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  2,
	  argv5,
	  "free",
	  EXIT_FAILURE,
	  "locale output initialize open file close free free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  6,
	  argv6,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output initialize codepage open hierarchy close free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  6,
	  argv6,
	  "codepage",
	  EXIT_FAILURE,
	  "locale output initialize codepage free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  6,
	  argv6,
	  "hierarchy",
	  EXIT_FAILURE,
	  "locale output initialize codepage open hierarchy free " ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "source",
	 (int) ( creg_test_source == argv6[ 5 ] ),
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "codepage",
	 (int) ( creg_test_codepage == argv6[ 3 ] ),
	 1 );

	/* Test with an unsupported codepage, which defaults to windows-1252
	 */
	creg_test_codepage_result = 0;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "run",
	 creg_test_tools_run_main(
	  &creg_test_creginfo_main,
	  6,
	  argv6,
	  NULL,
	  EXIT_SUCCESS,
	  "locale output initialize codepage open hierarchy close free " ),
	 1 );

	creg_test_codepage_result = 1;

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the creginfo_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_creginfo_signal_handler(
     void )
{
	creg_test_calls[ 0 ] = 0;
	creg_test_calls_length = 0;
	creginfo_abort       = 0;
	creginfo_info_handle = NULL;

	creg_test_tools_silence_output();

	creginfo_signal_handler(
	 0 );

	creg_test_tools_restore_output();

	CREG_TEST_ASSERT_EQUAL_INT(
	 "creginfo_abort",
	 creginfo_abort,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "creg_test_calls_length",
	 creg_test_calls_length,
	 (size_t) 0 );

#if !defined( WINAPI )
	/* Standard input is already closed, which is not supported by the MSVC runtime
	 */
	creginfo_info_handle = &creg_test_info_handle;
	creg_test_fail_call  = "signal_abort";

	creg_test_tools_silence_output();

	creginfo_signal_handler(
	 0 );

	creg_test_tools_restore_output();

	creginfo_info_handle = NULL;

	CREG_TEST_ASSERT_IS_NULL(
	 "creg_test_fail_call",
	 creg_test_fail_call );
#endif
	return( 1 );

on_error:
	creginfo_info_handle = NULL;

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
	 "creginfo_main",
	 creg_test_tools_creginfo_main );

	CREG_TEST_RUN(
	 "creginfo_signal_handler",
	 creg_test_tools_creginfo_signal_handler );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
