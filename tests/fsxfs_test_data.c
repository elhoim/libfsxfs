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

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include "fsxfs_test_data.h"
#include "fsxfs_test_libcerror.h"

/* Encodes a 16-byte XFS extent record
 */
static void fsxfs_test_data_set_extent(
             uint8_t *data,
             uint64_t logical_block,
             uint64_t physical_block,
             uint32_t number_of_blocks,
             uint8_t is_sparse )
{
	uint64_t upper = 0;
	uint64_t lower = 0;

	upper = ( (uint64_t) ( is_sparse != 0 ? 1 : 0 ) << 63 )
	      | ( ( logical_block & 0x3fffffffffffffULL ) << 9 )
	      | ( ( physical_block >> 43 ) & 0x1ffULL );

	lower = ( ( physical_block & 0x7ffffffffffULL ) << 21 )
	      | ( (uint64_t) number_of_blocks & 0x1fffffULL );

	byte_stream_copy_from_uint64_big_endian(
	 &( data[ 0 ] ),
	 upper );

	byte_stream_copy_from_uint64_big_endian(
	 &( data[ 8 ] ),
	 lower );
}

/* Initializes a common XFS v3 inode header
 */
static void fsxfs_test_data_init_inode_v3(
             uint8_t *inode_data,
             uint64_t inode_number,
             uint16_t file_mode,
             uint8_t fork_type,
             uint32_t number_of_links,
             uint32_t owner_identifier,
             uint32_t group_identifier,
             uint64_t data_size,
             uint64_t number_of_blocks,
             uint32_t number_of_data_extents )
{
	inode_data[ 0 ] = 'I';
	inode_data[ 1 ] = 'N';

	byte_stream_copy_from_uint16_big_endian(
	 &( inode_data[ 2 ] ),
	 file_mode );

	inode_data[ 4 ] = 3;
	inode_data[ 5 ] = fork_type;

	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 8 ] ),
	 owner_identifier );

	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 12 ] ),
	 group_identifier );

	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 16 ] ),
	 number_of_links );

	/* Access time: 1700000000.000000100
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 32 ] ),
	 1700000000UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 36 ] ),
	 100UL );

	/* Modification time: 1700000100.000000200
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 40 ] ),
	 1700000100UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 44 ] ),
	 200UL );

	/* Inode change time: 1700000200.000000300
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 48 ] ),
	 1700000200UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 52 ] ),
	 300UL );

	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 56 ] ),
	 data_size );

	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 64 ] ),
	 number_of_blocks );

	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 76 ] ),
	 number_of_data_extents );

	/* Creation time: 1700000050.000000400 (offset 144 in v3 inode)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 144 ] ),
	 1700000050UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 148 ] ),
	 400UL );

	byte_stream_copy_from_uint64_big_endian(
	 &( inode_data[ 152 ] ),
	 inode_number );
}

/* Appends a v5 shortform directory entry (32-bit inode + 1-byte file type)
 * Returns the number of bytes written
 */
static size_t fsxfs_test_data_append_sf_dir_entry(
               uint8_t *buffer,
               uint16_t entry_offset,
               const char *name,
               uint8_t file_type,
               uint32_t inode_number )
{
	size_t name_length = 0;

	name_length = narrow_string_length(
	               name );

	buffer[ 0 ] = (uint8_t) name_length;

	byte_stream_copy_from_uint16_big_endian(
	 &( buffer[ 1 ] ),
	 entry_offset );

	if( memory_copy(
	     &( buffer[ 3 ] ),
	     name,
	     name_length ) == NULL )
	{
		return( 0 );
	}
	buffer[ 3 + name_length ] = file_type;

	byte_stream_copy_from_uint32_big_endian(
	 &( buffer[ 4 + name_length ] ),
	 inode_number );

	return( 8 + name_length );
}

/* Generates a minimal synthetic XFS v5 volume image in memory
 * Layout (16 blocks x 4096 bytes = 65536 bytes, inode_size = 512, 8 inodes/block):
 *   Block 0: offset 0 = Superblock v5, offset 1024 = XAGI v5
 *   Block 2: IAB3 inode B+ tree leaf covering inodes 64..127 (64..73 allocated)
 *   Block 8: Inodes 64..71:
 *     64: root directory '/'
 *     65: regular file 'file.txt' (14 bytes, 1 extent -> block 10, 2 inline xattrs)
 *     66: directory 'subdir' (contains 'nested.txt' -> 67)
 *     67: regular file 'nested.txt' (5 bytes, 1 extent -> block 11)
 *     68: symlink 'symlink' (inline target '/file.txt')
 *     69: char device 'chardev' (major 1, minor 3)
 *     70: block device 'blkdev' (major 8, minor 1)
 *     71: empty regular file 'empty.txt' (0 bytes)
 *   Block 9: Inodes 72..73:
 *     72: symlink 'extlink' (extent target '/subdir/nested.txt' -> block 12)
 *     73: sparse regular file 'sparse.bin' (8192 bytes, logical block 1 -> block 10)
 *   Block 10: "Hello, world!\n"
 *   Block 11: "hello"
 *   Block 12: "/subdir/nested.txt"
 * Returns a newly allocated buffer if successful or NULL on error
 */
uint8_t *fsxfs_test_data_generate_volume_image(
          size_t *image_size,
          libcerror_error_t **error )
{
	uint8_t uuid_bytes[ 16 ] = {
		0xaa, 0xf0, 0xa2, 0xfc, 0x3b, 0x18, 0x47, 0xa6,
		0x8e, 0xce, 0x3d, 0x94, 0x3a, 0x9f, 0x12, 0x4d };

	uint8_t *image        = NULL;
	uint8_t *inode_data   = NULL;
	uint8_t *table_data   = NULL;
	static char *function = "fsxfs_test_data_generate_volume_image";
	size_t dir_offset     = 0;
	size_t entry_size     = 0;

	if( image_size == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid image size.",
		 function );

		return( NULL );
	}
	image = (uint8_t *) memory_allocate(
	                     FSXFS_TEST_DATA_VOLUME_IMAGE_SIZE );

	if( image == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create image buffer.",
		 function );

		goto on_error;
	}
	if( memory_set(
	     image,
	     0,
	     FSXFS_TEST_DATA_VOLUME_IMAGE_SIZE ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear image buffer.",
		 function );

		goto on_error;
	}
	/* Superblock v5 at offset 0
	 */
	image[ 0 ] = 'X';
	image[ 1 ] = 'F';
	image[ 2 ] = 'S';
	image[ 3 ] = 'B';

	/* block_size = 4096
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 4 ] ),
	 4096UL );

	/* number_of_blocks = 16
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( image[ 8 ] ),
	 16ULL );

	/* file_system_identifier (UUID)
	 */
	if( memory_copy(
	     &( image[ 32 ] ),
	     uuid_bytes,
	     16 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy UUID.",
		 function );

		goto on_error;
	}
	/* root_directory_inode_number = 64
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( image[ 56 ] ),
	 (uint64_t) FSXFS_TEST_DATA_ROOT_INODE_NUMBER );

	/* allocation_group_size = 16
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 84 ] ),
	 16UL );

	/* number_of_allocation_groups = 1
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 88 ] ),
	 1UL );

	/* version_and_feature_flags = 0xb4b5 (v5)
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( image[ 100 ] ),
	 0xb4b5 );

	/* sector_size = 512
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( image[ 102 ] ),
	 512 );

	/* inode_size = 512
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( image[ 104 ] ),
	 512 );

	/* number_of_inodes_per_block = 8
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( image[ 106 ] ),
	 8 );

	/* volume_label = "xfs_test"
	 */
	if( memory_copy(
	     &( image[ 108 ] ),
	     "xfs_test",
	     8 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy volume label.",
		 function );

		goto on_error;
	}
	/* block_size_log2 = 12, sector_size_log2 = 9, inode_size_log2 = 9,
	 * number_of_inodes_per_block_log2 = 3, allocation_group_size_log2 = 4
	 */
	image[ 120 ] = 12;
	image[ 121 ] = 9;
	image[ 122 ] = 9;
	image[ 123 ] = 3;
	image[ 124 ] = 4;

	/* number_of_inodes = 64
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( image[ 128 ] ),
	 64ULL );

	/* secondary_feature_flags = 0x0000018a, copy = 0x0000018a
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 200 ] ),
	 0x0000018aUL );
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 204 ] ),
	 0x0000018aUL );

	/* v5 feature flags: compat=0, ro_compat=0x05, incompat=0x01 (FTYPE), log_incompat=0
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 208 ] ),
	 0x00000000UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 212 ] ),
	 0x00000005UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 216 ] ),
	 0x00000001UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 220 ] ),
	 0x00000000UL );

	/* XAGI v5 at offset 1024 (2 * sector_size)
	 */
	image[ 1024 + 0 ] = 'X';
	image[ 1024 + 1 ] = 'A';
	image[ 1024 + 2 ] = 'G';
	image[ 1024 + 3 ] = 'I';

	/* format_version = 1
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 1024 + 4 ] ),
	 1UL );

	/* sequence_number = 0
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 1024 + 8 ] ),
	 0UL );

	/* unknown1 (ag length) = 16
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 1024 + 12 ] ),
	 16UL );

	/* number_of_inodes = 64
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 1024 + 16 ] ),
	 64UL );

	/* inode_btree_root_block_number = 2
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 1024 + 20 ] ),
	 2UL );

	/* inode_btree_depth = 1
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 1024 + 24 ] ),
	 1UL );

	/* unlinked_hash_table filled with 0xff
	 */
	if( memory_set(
	     &( image[ 1024 + 40 ] ),
	     0xff,
	     64 * 4 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to set unlinked hash table.",
		 function );

		goto on_error;
	}
	/* IAB3 leaf at block 2 (offset 8192): 56-byte v5 header + 16-byte record
	 */
	image[ 8192 + 0 ] = 'I';
	image[ 8192 + 1 ] = 'A';
	image[ 8192 + 2 ] = 'B';
	image[ 8192 + 3 ] = '3';

	/* level = 0, number_of_records = 1
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( image[ 8192 + 4 ] ),
	 0 );
	byte_stream_copy_from_uint16_big_endian(
	 &( image[ 8192 + 6 ] ),
	 1 );

	/* prev / next = 0xffffffff
	 */
	if( memory_set(
	     &( image[ 8192 + 8 ] ),
	     0xff,
	     8 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to set sibling pointers.",
		 function );

		goto on_error;
	}
	/* Record 0 at offset 8192 + 56: startino=64, unused=54, bitmap=~0x3ffULL (inodes 64..73 allocated)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 8192 + 56 ] ),
	 64UL );
	byte_stream_copy_from_uint32_big_endian(
	 &( image[ 8192 + 60 ] ),
	 54UL );
	byte_stream_copy_from_uint64_big_endian(
	 &( image[ 8192 + 64 ] ),
	 0xfffffffffffffc00ULL );

	/* Inode 64 (root directory '/') at block 8 (offset 32768)
	 */
	inode_data = &( image[ 32768 ] );
	table_data = &( inode_data[ 176 ] );

	/* Shortform directory header: count=8, i8count=0, parent=64
	 */
	table_data[ 0 ] = 8;
	table_data[ 1 ] = 0;
	byte_stream_copy_from_uint32_big_endian(
	 &( table_data[ 2 ] ),
	 FSXFS_TEST_DATA_ROOT_INODE_NUMBER );
	dir_offset = 6;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x0040,
	               "file.txt",
	               1,
	               FSXFS_TEST_DATA_FILE_INODE_NUMBER );
	dir_offset += entry_size;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x0058,
	               "subdir",
	               2,
	               FSXFS_TEST_DATA_SUBDIR_INODE_NUMBER );
	dir_offset += entry_size;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x0070,
	               "symlink",
	               7,
	               FSXFS_TEST_DATA_SYMLINK_INODE_NUMBER );
	dir_offset += entry_size;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x0088,
	               "chardev",
	               3,
	               FSXFS_TEST_DATA_CHARDEV_INODE_NUMBER );
	dir_offset += entry_size;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x00a0,
	               "blkdev",
	               4,
	               FSXFS_TEST_DATA_BLKDEV_INODE_NUMBER );
	dir_offset += entry_size;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x00b8,
	               "empty.txt",
	               1,
	               FSXFS_TEST_DATA_EMPTY_INODE_NUMBER );
	dir_offset += entry_size;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x00d0,
	               "extlink",
	               7,
	               FSXFS_TEST_DATA_EXTLINK_INODE_NUMBER );
	dir_offset += entry_size;

	entry_size  = fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x00e8,
	               "sparse.bin",
	               1,
	               FSXFS_TEST_DATA_SPARSE_INODE_NUMBER );
	dir_offset += entry_size;

	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_ROOT_INODE_NUMBER,
	 0x41ed,
	 1,
	 3,
	 0,
	 0,
	 (uint64_t) dir_offset,
	 0,
	 0 );

	/* Inode 65 (regular file 'file.txt') at offset 33280
	 */
	inode_data = &( image[ 33280 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_FILE_INODE_NUMBER,
	 0x81a4,
	 2,
	 1,
	 1000,
	 1000,
	 14,
	 1,
	 1 );

	/* 1 data extent: logical 0 -> physical block 10, count 1
	 */
	fsxfs_test_data_set_extent(
	 &( inode_data[ 176 ] ),
	 0,
	 10,
	 1,
	 0 );

	/* Inline extended attributes fork at offset 176 + 16 * 8 = 304
	 */
	inode_data[ 82 ] = 16;
	inode_data[ 83 ] = 1;

	table_data = &( inode_data[ 304 ] );
	/* Header: total_size = 4 + (3+4+5) + (3+7+5) = 31, count = 2
	 */
	byte_stream_copy_from_uint16_big_endian(
	 &( table_data[ 0 ] ),
	 31 );
	table_data[ 2 ] = 2;
	table_data[ 3 ] = 0;

	/* Attr 0: user.test = "hello" (flags = 0x00)
	 */
	table_data[ 4 ] = 4;
	table_data[ 5 ] = 5;
	table_data[ 6 ] = 0x00;
	if( memory_copy(
	     &( table_data[ 7 ] ),
	     "testhello",
	     9 ) == NULL )
	{
		goto on_error;
	}
	/* Attr 1: secure.selinux = "sys_u" (flags = 0x04)
	 */
	table_data[ 16 ] = 7;
	table_data[ 17 ] = 5;
	table_data[ 18 ] = 0x04;
	if( memory_copy(
	     &( table_data[ 19 ] ),
	     "selinuxsys_u",
	     12 ) == NULL )
	{
		goto on_error;
	}
	/* Inode 66 (directory 'subdir') at offset 33792
	 */
	inode_data = &( image[ 33792 ] );
	table_data = &( inode_data[ 176 ] );
	table_data[ 0 ] = 1;
	table_data[ 1 ] = 0;
	byte_stream_copy_from_uint32_big_endian(
	 &( table_data[ 2 ] ),
	 FSXFS_TEST_DATA_ROOT_INODE_NUMBER );
	dir_offset = 6;
	dir_offset += fsxfs_test_data_append_sf_dir_entry(
	               &( table_data[ dir_offset ] ),
	               0x0040,
	               "nested.txt",
	               1,
	               FSXFS_TEST_DATA_NESTED_INODE_NUMBER );

	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_SUBDIR_INODE_NUMBER,
	 0x41ed,
	 1,
	 2,
	 1000,
	 1000,
	 (uint64_t) dir_offset,
	 0,
	 0 );

	/* Inode 67 (regular file 'nested.txt') at offset 34304
	 */
	inode_data = &( image[ 34304 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_NESTED_INODE_NUMBER,
	 0x81a4,
	 2,
	 1,
	 1000,
	 1000,
	 5,
	 1,
	 1 );
	fsxfs_test_data_set_extent(
	 &( inode_data[ 176 ] ),
	 0,
	 11,
	 1,
	 0 );

	/* Inode 68 (inline symlink 'symlink' -> '/file.txt') at offset 34816
	 */
	inode_data = &( image[ 34816 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_SYMLINK_INODE_NUMBER,
	 0xa1ff,
	 1,
	 1,
	 1000,
	 1000,
	 9,
	 0,
	 0 );
	if( memory_copy(
	     &( inode_data[ 176 ] ),
	     "/file.txt",
	     9 ) == NULL )
	{
		goto on_error;
	}
	/* Inode 69 (char device 'chardev', major 1, minor 3) at offset 35328
	 */
	inode_data = &( image[ 35328 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_CHARDEV_INODE_NUMBER,
	 0x21b6,
	 0,
	 1,
	 0,
	 0,
	 0,
	 0,
	 0 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 176 ] ),
	 ( 1UL << 18 ) | 3UL );

	/* Inode 70 (block device 'blkdev', major 8, minor 1) at offset 35840
	 */
	inode_data = &( image[ 35840 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_BLKDEV_INODE_NUMBER,
	 0x61b0,
	 0,
	 1,
	 0,
	 0,
	 0,
	 0,
	 0 );
	byte_stream_copy_from_uint32_big_endian(
	 &( inode_data[ 176 ] ),
	 ( 8UL << 18 ) | 1UL );

	/* Inode 71 (empty regular file 'empty.txt') at offset 36352
	 */
	inode_data = &( image[ 36352 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_EMPTY_INODE_NUMBER,
	 0x81a4,
	 2,
	 1,
	 1000,
	 1000,
	 0,
	 0,
	 0 );

	/* Inode 72 (extent symlink 'extlink' -> '/subdir/nested.txt') at block 9 (offset 36864)
	 */
	inode_data = &( image[ 36864 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_EXTLINK_INODE_NUMBER,
	 0xa1ff,
	 2,
	 1,
	 1000,
	 1000,
	 18,
	 1,
	 1 );
	fsxfs_test_data_set_extent(
	 &( inode_data[ 176 ] ),
	 0,
	 12,
	 1,
	 0 );

	/* Inode 73 (sparse regular file 'sparse.bin', 8192 bytes, logical block 1 -> block 10) at offset 37376
	 */
	inode_data = &( image[ 37376 ] );
	fsxfs_test_data_init_inode_v3(
	 inode_data,
	 FSXFS_TEST_DATA_SPARSE_INODE_NUMBER,
	 0x81a4,
	 2,
	 1,
	 1000,
	 1000,
	 8192,
	 1,
	 1 );
	fsxfs_test_data_set_extent(
	 &( inode_data[ 176 ] ),
	 1,
	 10,
	 1,
	 0 );

	/* Block 10 (offset 40960): file.txt content
	 */
	if( memory_copy(
	     &( image[ 40960 ] ),
	     "Hello, world!\n",
	     14 ) == NULL )
	{
		goto on_error;
	}
	/* Block 11 (offset 45056): nested.txt content
	 */
	if( memory_copy(
	     &( image[ 45056 ] ),
	     "hello",
	     5 ) == NULL )
	{
		goto on_error;
	}
	/* Block 12 (offset 49152): extlink target
	 */
	if( memory_copy(
	     &( image[ 49152 ] ),
	     "/subdir/nested.txt",
	     18 ) == NULL )
	{
		goto on_error;
	}
	*image_size = FSXFS_TEST_DATA_VOLUME_IMAGE_SIZE;

	return( image );

on_error:
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( NULL );
}

/* Writes a minimal synthetic XFS v5 volume image to a file
 * Returns 1 if successful or -1 on error
 */
int fsxfs_test_data_write_volume_image(
     const system_character_t *filename,
     libcerror_error_t **error )
{
	FILE *file_stream     = NULL;
	uint8_t *image        = NULL;
	static char *function = "fsxfs_test_data_write_volume_image";
	size_t image_size     = 0;
	size_t write_count    = 0;

	if( filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid filename.",
		 function );

		return( -1 );
	}
	image = fsxfs_test_data_generate_volume_image(
	         &image_size,
	         error );

	if( image == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to generate volume image.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	file_stream = file_stream_open_wide(
	               filename,
	               L"wb" );
#else
	file_stream = file_stream_open(
	               filename,
	               "wb" );
#endif
	if( file_stream == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               image,
	               image_size );

	if( write_count != image_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_WRITE_FAILED,
		 "%s: unable to write volume image.",
		 function );

		goto on_error;
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		goto on_error;
	}
	file_stream = NULL;

	memory_free(
	 image );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( image != NULL )
	{
		memory_free(
		 image );
	}
	return( -1 );
}
