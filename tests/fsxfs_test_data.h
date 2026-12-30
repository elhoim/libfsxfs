/*
 * Synthetic XFS test data helpers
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

#if !defined( _FSXFS_TEST_DATA_H )
#define _FSXFS_TEST_DATA_H

#include <common.h>
#include <types.h>

#include "fsxfs_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

#define FSXFS_TEST_DATA_VOLUME_IMAGE_SIZE	65536

#define FSXFS_TEST_DATA_ROOT_INODE_NUMBER	64
#define FSXFS_TEST_DATA_FILE_INODE_NUMBER	65
#define FSXFS_TEST_DATA_SUBDIR_INODE_NUMBER	66
#define FSXFS_TEST_DATA_NESTED_INODE_NUMBER	67
#define FSXFS_TEST_DATA_SYMLINK_INODE_NUMBER	68
#define FSXFS_TEST_DATA_CHARDEV_INODE_NUMBER	69
#define FSXFS_TEST_DATA_BLKDEV_INODE_NUMBER	70
#define FSXFS_TEST_DATA_EMPTY_INODE_NUMBER	71
#define FSXFS_TEST_DATA_EXTLINK_INODE_NUMBER	72
#define FSXFS_TEST_DATA_SPARSE_INODE_NUMBER	73

uint8_t *fsxfs_test_data_generate_volume_image(
          size_t *image_size,
          libcerror_error_t **error );

int fsxfs_test_data_write_volume_image(
     const system_character_t *filename,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSXFS_TEST_DATA_H ) */
