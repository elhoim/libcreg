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

#include <common.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )
#include <pthread.h>
#endif

#include "creg_test_rwlock.h"

#if defined( HAVE_CREG_TEST_RWLOCK )

#if !defined( __USE_GNU )
#define __USE_GNU
#define CREG_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( CREG_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef CREG_TEST_DEFINITION_GNU
#endif

static int (*creg_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * ) = NULL;
int creg_test_pthread_rwlock_destroy_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_destroy for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *read_write_lock )
{
	if( creg_test_real_pthread_rwlock_destroy == NULL )
	{
		creg_test_real_pthread_rwlock_destroy = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_destroy" );

		if( creg_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EBUSY );
		}
	}
	if( creg_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		creg_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		/* The lock is still destroyed to keep its state consistent
		 */
		creg_test_real_pthread_rwlock_destroy(
		 read_write_lock );

		return( EBUSY );
	}
	else if( creg_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		creg_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( creg_test_real_pthread_rwlock_destroy(
	        read_write_lock ) );
}

static int (*creg_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int creg_test_pthread_rwlock_rdlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_rdlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *read_write_lock )
{
	if( creg_test_real_pthread_rwlock_rdlock == NULL )
	{
		creg_test_real_pthread_rwlock_rdlock = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_rwlock_rdlock" );

		if( creg_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EDEADLK );
		}
	}
	if( creg_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		creg_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EDEADLK );
	}
	else if( creg_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		creg_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( creg_test_real_pthread_rwlock_rdlock(
	        read_write_lock ) );
}

static int (*creg_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int creg_test_pthread_rwlock_wrlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_wrlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *read_write_lock )
{
	if( creg_test_real_pthread_rwlock_wrlock == NULL )
	{
		creg_test_real_pthread_rwlock_wrlock = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_rwlock_wrlock" );

		if( creg_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EDEADLK );
		}
	}
	if( creg_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		creg_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EDEADLK );
	}
	else if( creg_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		creg_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( creg_test_real_pthread_rwlock_wrlock(
	        read_write_lock ) );
}

static int (*creg_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int creg_test_pthread_rwlock_unlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_unlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *read_write_lock )
{
	if( creg_test_real_pthread_rwlock_unlock == NULL )
	{
		creg_test_real_pthread_rwlock_unlock = dlsym(
		                                             RTLD_NEXT,
		                                             "pthread_rwlock_unlock" );

		if( creg_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EPERM );
		}
	}
	if( creg_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		creg_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		/* The lock is still unlocked to keep its state consistent
		 */
		creg_test_real_pthread_rwlock_unlock(
		 read_write_lock );

		return( EPERM );
	}
	else if( creg_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		creg_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( creg_test_real_pthread_rwlock_unlock(
	        read_write_lock ) );
}

#endif /* defined( HAVE_CREG_TEST_RWLOCK ) */

