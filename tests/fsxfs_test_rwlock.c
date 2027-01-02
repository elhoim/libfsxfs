/*
 * Read/write lock functions for testing
 *
 * Copyright (C) 2020-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "fsxfs_test_rwlock.h"

#if defined( HAVE_FSXFS_TEST_RWLOCK )

#if !defined( __USE_GNU )
#define __USE_GNU
#define FSXFS_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( FSXFS_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FSXFS_TEST_DEFINITION_GNU
#endif

#include <errno.h>
#include <pthread.h>

static int (*fsxfs_test_real_pthread_rwlock_destroy)(pthread_rwlock_t *) = NULL;
static int (*fsxfs_test_real_pthread_rwlock_rdlock)(pthread_rwlock_t *) = NULL;
static int (*fsxfs_test_real_pthread_rwlock_wrlock)(pthread_rwlock_t *) = NULL;
static int (*fsxfs_test_real_pthread_rwlock_unlock)(pthread_rwlock_t *) = NULL;

int fsxfs_test_pthread_rwlock_destroy_attempts_before_fail = -1;
int fsxfs_test_pthread_rwlock_lock_attempts_before_fail    = -1;
int fsxfs_test_pthread_rwlock_unlock_attempts_before_fail  = -1;

/* Determines if a lock attempt should fail
 * Returns 1 if the attempt should fail or 0 if not
 */
static int fsxfs_test_rwlock_attempt_fails(
            int *attempts_before_fail )
{
	if( *attempts_before_fail == 0 )
	{
		*attempts_before_fail = -1;

		return( 1 );
	}
	else if( *attempts_before_fail > 0 )
	{
		*attempts_before_fail -= 1;
	}
	return( 0 );
}

/* Custom pthread_rwlock_destroy for testing error cases
 * The lock is destroyed even if the function fails
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( fsxfs_test_real_pthread_rwlock_destroy == NULL )
	{
		fsxfs_test_real_pthread_rwlock_destroy = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_rwlock_destroy" );
	}
	result = fsxfs_test_real_pthread_rwlock_destroy(
	          rwlock );

	if( fsxfs_test_rwlock_attempt_fails(
	     &fsxfs_test_pthread_rwlock_destroy_attempts_before_fail ) != 0 )
	{
		return( EBUSY );
	}
	return( result );
}

/* Custom pthread_rwlock_rdlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	if( fsxfs_test_real_pthread_rwlock_rdlock == NULL )
	{
		fsxfs_test_real_pthread_rwlock_rdlock = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_rdlock" );
	}
	if( fsxfs_test_rwlock_attempt_fails(
	     &fsxfs_test_pthread_rwlock_lock_attempts_before_fail ) != 0 )
	{
		return( EBUSY );
	}
	return( fsxfs_test_real_pthread_rwlock_rdlock(
	         rwlock ) );
}

/* Custom pthread_rwlock_wrlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	if( fsxfs_test_real_pthread_rwlock_wrlock == NULL )
	{
		fsxfs_test_real_pthread_rwlock_wrlock = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_wrlock" );
	}
	if( fsxfs_test_rwlock_attempt_fails(
	     &fsxfs_test_pthread_rwlock_lock_attempts_before_fail ) != 0 )
	{
		return( EBUSY );
	}
	return( fsxfs_test_real_pthread_rwlock_wrlock(
	         rwlock ) );
}

/* Custom pthread_rwlock_unlock for testing error cases
 * The lock is released even if the function fails so that it can be used again
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( fsxfs_test_real_pthread_rwlock_unlock == NULL )
	{
		fsxfs_test_real_pthread_rwlock_unlock = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_unlock" );
	}
	result = fsxfs_test_real_pthread_rwlock_unlock(
	          rwlock );

	if( fsxfs_test_rwlock_attempt_fails(
	     &fsxfs_test_pthread_rwlock_unlock_attempts_before_fail ) != 0 )
	{
		return( EBUSY );
	}
	return( result );
}

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */
