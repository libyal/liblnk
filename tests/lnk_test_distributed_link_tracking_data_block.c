/*
 * Library distributed_link_tracking_data_block type test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "lnk_test_libcerror.h"
#include "lnk_test_liblnk.h"
#include "lnk_test_macros.h"
#include "lnk_test_memory.h"
#include "lnk_test_unused.h"

#include "../liblnk/liblnk_data_block.h"
#include "../liblnk/liblnk_definitions.h"
#include "../liblnk/liblnk_distributed_link_tracking_data_block.h"

/* Distributed link tracker properties data block payload (92 bytes):
 * signature: 0xa0000003
 * data_size: 88 (0x58)
 * data_version: 0
 * machine_identifier_string: "test-host\0..." (16 bytes)
 * droid_volume_identifier: 0x01..0x10 (16 bytes)
 * droid_file_identifier: 0x11..0x20 (16 bytes)
 * birth_droid_volume_identifier: 0x21..0x30 (16 bytes)
 * birth_droid_file_identifier: 0x31..0x40 (16 bytes)
 */
uint8_t lnk_test_distributed_link_tracking_data_block_data1[ 92 ] = {
	0x03, 0x00, 0x00, 0xa0, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x74, 0x65, 0x73, 0x74, 0x2d, 0x68, 0x6f, 0x73, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
	0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20,
	0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40 };

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

/* Helper to create and populate a distributed link tracking data block
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_create(
     liblnk_data_block_t **data_block,
     libcerror_error_t **error )
{
	int result = 0;

	result = liblnk_data_block_initialize(
	          data_block,
	          error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = liblnk_data_block_set_data(
	          *data_block,
	          lnk_test_distributed_link_tracking_data_block_data1,
	          92,
	          error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = liblnk_data_block_read_data(
	          *data_block,
	          lnk_test_distributed_link_tracking_data_block_data1,
	          92,
	          error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (liblnk_internal_data_block_t *) *data_block )->ascii_codepage = LIBLNK_CODEPAGE_WINDOWS_1252;

	result = liblnk_distributed_link_tracking_data_block_read(
	          *data_block,
	          error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( *data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracking_data_block_read function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_read(
     void )
{
	libcerror_error_t *error        = NULL;
	liblnk_data_block_t *data_block = NULL;
	int result                      = 0;

#if defined( HAVE_LNK_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = liblnk_data_block_initialize(
	          &data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "data_block",
	 data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->ascii_codepage = LIBLNK_CODEPAGE_WINDOWS_1252;

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracking_data_block_read(
	          NULL,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_distributed_link_tracking_data_block_read(
	          data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = liblnk_data_block_set_data(
	          data_block,
	          lnk_test_distributed_link_tracking_data_block_data1,
	          92,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_data_block_read_data(
	          data_block,
	          lnk_test_distributed_link_tracking_data_block_data1,
	          92,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_distributed_link_tracking_data_block_read(
	          data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = liblnk_internal_data_block_free(
	          (liblnk_internal_data_block_t **) &data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "data_block",
	 data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_LNK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test liblnk_distributed_link_tracking_data_block_read with malloc failing
		 */
		result = liblnk_data_block_initialize(
		          &data_block,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NOT_NULL(
		 "data_block",
		 data_block );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = liblnk_data_block_set_data(
		          data_block,
		          lnk_test_distributed_link_tracking_data_block_data1,
		          92,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		lnk_test_malloc_attempts_before_fail = test_number;

		result = liblnk_distributed_link_tracking_data_block_read(
		          data_block,
		          &error );

		if( lnk_test_malloc_attempts_before_fail != -1 )
		{
			lnk_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			LNK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			LNK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = liblnk_internal_data_block_free(
		          (liblnk_internal_data_block_t **) &data_block,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "data_block",
		 data_block );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( HAVE_LNK_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) &data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_utf8_machine_identifier_size(
     liblnk_data_block_t *data_block )
{
	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	size_t utf8_string_size               = 0;
	int result                            = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size(
	          data_block,
	          &utf8_string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 10 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_data_block_initialize(
	          &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size(
	          empty_data_block,
	          &utf8_string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_internal_data_block_free(
	          (liblnk_internal_data_block_t **) &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where data size is smaller than 4
	 */
	( (liblnk_internal_data_block_t *) data_block )->data_size = 2;

	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size(
	          data_block,
	          &utf8_string_size,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 92;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case where signature is unsupported
	 */
	( (liblnk_internal_data_block_t *) data_block )->signature = 0;

	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size(
	          data_block,
	          &utf8_string_size,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case where utf8_string_size is NULL
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size(
	          data_block,
	          NULL,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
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
	if( empty_data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) &empty_data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_utf8_machine_identifier(
     liblnk_data_block_t *data_block )
{
	uint8_t utf8_string[ 32 ];

	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier(
	          data_block,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          "test-host",
	          10 );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier(
	          NULL,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_data_block_initialize(
	          &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier(
	          empty_data_block,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_internal_data_block_free(
	          (liblnk_internal_data_block_t **) &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 2;

	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier(
	          data_block,
	          utf8_string,
	          32,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 92;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = 0;

	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier(
	          data_block,
	          utf8_string,
	          32,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier(
	          data_block,
	          NULL,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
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
	if( empty_data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) &empty_data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_utf16_machine_identifier_size(
     liblnk_data_block_t *data_block )
{
	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	size_t utf16_string_size              = 0;
	int result                            = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size(
	          data_block,
	          &utf16_string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 10 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_data_block_initialize(
	          &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size(
	          empty_data_block,
	          &utf16_string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_internal_data_block_free(
	          (liblnk_internal_data_block_t **) &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 2;

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size(
	          data_block,
	          &utf16_string_size,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 92;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = 0;

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size(
	          data_block,
	          &utf16_string_size,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size(
	          data_block,
	          NULL,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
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
	if( empty_data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) &empty_data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_utf16_machine_identifier(
     liblnk_data_block_t *data_block )
{
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier(
	          data_block,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier(
	          NULL,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_data_block_initialize(
	          &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier(
	          empty_data_block,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_internal_data_block_free(
	          (liblnk_internal_data_block_t **) &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 2;

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier(
	          data_block,
	          utf16_string,
	          32,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 92;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = 0;

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier(
	          data_block,
	          utf16_string,
	          32,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier(
	          data_block,
	          NULL,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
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
	if( empty_data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) &empty_data_block,
		 NULL );
	}
	return( 0 );
}

/* Helper to test a GUID identifier getter function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_guid_identifier(
     liblnk_data_block_t *data_block,
     int (*get_guid_function)( liblnk_data_block_t *, uint8_t *, size_t, libcerror_error_t ** ),
     const uint8_t *expected_guid )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	int result                            = 0;

	/* Test regular case
	 */
	result = get_guid_function(
	          data_block,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          guid_data,
	          expected_guid,
	          16 );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = get_guid_function(
	          NULL,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_data_block_initialize(
	          &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = get_guid_function(
	          empty_data_block,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_internal_data_block_free(
	          (liblnk_internal_data_block_t **) &empty_data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "empty_data_block",
	 empty_data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 2;

	result = get_guid_function(
	          data_block,
	          guid_data,
	          16,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 92;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = 0;

	result = get_guid_function(
	          data_block,
	          guid_data,
	          16,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = get_guid_function(
	          data_block,
	          NULL,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = get_guid_function(
	          data_block,
	          guid_data,
	          8,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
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
	if( empty_data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) &empty_data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_droid_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_droid_volume_identifier(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_distributed_link_tracking_data_block_get_guid_identifier(
	         data_block,
	         &liblnk_distributed_link_tracking_data_block_get_droid_volume_identifier,
	         &( lnk_test_distributed_link_tracking_data_block_data1[ 28 ] ) ) );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_droid_file_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_droid_file_identifier(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_distributed_link_tracking_data_block_get_guid_identifier(
	         data_block,
	         &liblnk_distributed_link_tracking_data_block_get_droid_file_identifier,
	         &( lnk_test_distributed_link_tracking_data_block_data1[ 44 ] ) ) );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_birth_droid_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_birth_droid_volume_identifier(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_distributed_link_tracking_data_block_get_guid_identifier(
	         data_block,
	         &liblnk_distributed_link_tracking_data_block_get_birth_droid_volume_identifier,
	         &( lnk_test_distributed_link_tracking_data_block_data1[ 60 ] ) ) );
}

/* Tests the liblnk_distributed_link_tracking_data_block_get_birth_droid_file_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracking_data_block_get_birth_droid_file_identifier(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_distributed_link_tracking_data_block_get_guid_identifier(
	         data_block,
	         &liblnk_distributed_link_tracking_data_block_get_birth_droid_file_identifier,
	         &( lnk_test_distributed_link_tracking_data_block_data1[ 76 ] ) ) );
}

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc LNK_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] LNK_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc LNK_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] LNK_TEST_ATTRIBUTE_UNUSED )
#endif
{
#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )
	libcerror_error_t *error        = NULL;
	liblnk_data_block_t *data_block = NULL;
	int result                      = 0;
#endif

	LNK_TEST_UNREFERENCED_PARAMETER( argc )
	LNK_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

	LNK_TEST_RUN(
	 "liblnk_distributed_link_tracking_data_block_read",
	 lnk_test_distributed_link_tracking_data_block_read );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize data_block for tests
	 */
	result = lnk_test_distributed_link_tracking_data_block_create(
	          &data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "data_block",
	 data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Run tests
	 */
	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier_size",
	 lnk_test_distributed_link_tracking_data_block_get_utf8_machine_identifier_size,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_utf8_machine_identifier",
	 lnk_test_distributed_link_tracking_data_block_get_utf8_machine_identifier,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier_size",
	 lnk_test_distributed_link_tracking_data_block_get_utf16_machine_identifier_size,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_utf16_machine_identifier",
	 lnk_test_distributed_link_tracking_data_block_get_utf16_machine_identifier,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_droid_volume_identifier",
	 lnk_test_distributed_link_tracking_data_block_get_droid_volume_identifier,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_droid_file_identifier",
	 lnk_test_distributed_link_tracking_data_block_get_droid_file_identifier,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_birth_droid_volume_identifier",
	 lnk_test_distributed_link_tracking_data_block_get_birth_droid_volume_identifier,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracking_data_block_get_birth_droid_file_identifier",
	 lnk_test_distributed_link_tracking_data_block_get_birth_droid_file_identifier,
	 data_block );

	/* Clean up
	 */
	result = liblnk_internal_data_block_free(
	          (liblnk_internal_data_block_t **) &data_block,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "data_block",
	 data_block );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

on_error:
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_block != NULL )
	{
		liblnk_internal_data_block_free(
		 (liblnk_internal_data_block_t **) &data_block,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */
}

