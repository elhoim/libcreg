/*
 * Read/write lock functions for testing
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

#if !defined( _CREG_TEST_RWLOCK_H )
#define _CREG_TEST_RWLOCK_H

#include <common.h>

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( HAVE_MEMORY_TESTS ) && defined( HAVE_MULTI_THREAD_SUPPORT )

/* Read/write lock tests only support aarch64, x86 or x86-64 architectures
 */
#if defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ )

/* Read/write lock tests cannot be used in combination with DLLs, CygWin or WINAPI
 */
#if !defined( LIBCREG_DLL_IMPORT ) && !defined( __CYGWIN__ ) && !defined( WINAPI )

/* Read/write lock tests require pthread and dlsym and cannot be used with clang
 */
#if defined( HAVE_PTHREAD_H ) && defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ )

#define HAVE_CREG_TEST_RWLOCK	1

#endif /* defined( HAVE_PTHREAD_H ) && defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) */
#endif /* !defined( LIBCREG_DLL_IMPORT ) && !defined( __CYGWIN__ ) && !defined( WINAPI ) */
#endif /* defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ ) */
#endif /* defined( HAVE_MEMORY_TESTS ) && defined( HAVE_MULTI_THREAD_SUPPORT ) */

#if defined( HAVE_CREG_TEST_RWLOCK )

extern int creg_test_pthread_rwlock_destroy_attempts_before_fail;

extern int creg_test_pthread_rwlock_rdlock_attempts_before_fail;

extern int creg_test_pthread_rwlock_wrlock_attempts_before_fail;

extern int creg_test_pthread_rwlock_unlock_attempts_before_fail;

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _CREG_TEST_RWLOCK_H ) */

