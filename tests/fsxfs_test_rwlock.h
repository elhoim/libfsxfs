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

#if !defined( _FSXFS_TEST_RWLOCK_H )
#define _FSXFS_TEST_RWLOCK_H

#include <common.h>

#include "fsxfs_test_memory.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* The read/write lock tests have the same requirements as the memory tests
 * and require pthread read/write locks
 */
#if defined( HAVE_FSXFS_TEST_MEMORY ) && defined( HAVE_MULTI_THREAD_SUPPORT ) && !defined( WINAPI )

#define HAVE_FSXFS_TEST_RWLOCK	1

#endif /* defined( HAVE_FSXFS_TEST_MEMORY ) && defined( HAVE_MULTI_THREAD_SUPPORT ) && !defined( WINAPI ) */

#if defined( HAVE_FSXFS_TEST_RWLOCK )

extern int fsxfs_test_pthread_rwlock_destroy_attempts_before_fail;

extern int fsxfs_test_pthread_rwlock_lock_attempts_before_fail;

extern int fsxfs_test_pthread_rwlock_unlock_attempts_before_fail;

#endif /* defined( HAVE_FSXFS_TEST_RWLOCK ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSXFS_TEST_RWLOCK_H ) */
