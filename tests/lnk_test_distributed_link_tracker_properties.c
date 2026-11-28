/*
 * Library distributed_link_tracker_properties type test program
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
#include <byte_stream.h>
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
#include "../liblnk/liblnk_distributed_link_tracker_properties.h"

uint8_t lnk_test_distributed_link_tracker_properties_data1[ 92 ] = {
	0x03, 0x00, 0x00, 0xa0, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x77, 0x6f, 0x72, 0x6b, 0x73, 0x74, 0x61, 0x74, 0x69, 0x6f, 0x6e, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
	0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20,
	0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40 };

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

/* Tests the liblnk_distributed_link_tracker_properties_initialize function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_initialize(
     void )
{
	libcerror_error_t *error                                                          = NULL;
	liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties = NULL;
	int result                                                                        = 0;

#if defined( HAVE_LNK_TEST_MEMORY )
	int number_of_malloc_fail_tests                                                   = 1;
	int number_of_memset_fail_tests                                                   = 1;
	int test_number                                                                   = 0;
#endif

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracker_properties_initialize(
	          &distributed_link_tracker_properties,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "distributed_link_tracker_properties",
	 distributed_link_tracker_properties );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_distributed_link_tracker_properties_free(
	          &distributed_link_tracker_properties,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "distributed_link_tracker_properties",
	 distributed_link_tracker_properties );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracker_properties_initialize(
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

	distributed_link_tracker_properties = (liblnk_distributed_link_tracker_properties_t *) 0x12345678UL;

	result = liblnk_distributed_link_tracker_properties_initialize(
	          &distributed_link_tracker_properties,
	          &error );

	distributed_link_tracker_properties = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_LNK_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test liblnk_distributed_link_tracker_properties_initialize with malloc failing
		 */
		lnk_test_malloc_attempts_before_fail = test_number;

		result = liblnk_distributed_link_tracker_properties_initialize(
		          &distributed_link_tracker_properties,
		          &error );

		if( lnk_test_malloc_attempts_before_fail != -1 )
		{
			lnk_test_malloc_attempts_before_fail = -1;

			if( distributed_link_tracker_properties != NULL )
			{
				liblnk_distributed_link_tracker_properties_free(
				 &distributed_link_tracker_properties,
				 NULL );
			}
		}
		else
		{
			LNK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			LNK_TEST_ASSERT_IS_NULL(
			 "distributed_link_tracker_properties",
			 distributed_link_tracker_properties );

			LNK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test liblnk_distributed_link_tracker_properties_initialize with memset failing
		 */
		lnk_test_memset_attempts_before_fail = test_number;

		result = liblnk_distributed_link_tracker_properties_initialize(
		          &distributed_link_tracker_properties,
		          &error );

		if( lnk_test_memset_attempts_before_fail != -1 )
		{
			lnk_test_memset_attempts_before_fail = -1;

			if( distributed_link_tracker_properties != NULL )
			{
				liblnk_distributed_link_tracker_properties_free(
				 &distributed_link_tracker_properties,
				 NULL );
			}
		}
		else
		{
			LNK_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			LNK_TEST_ASSERT_IS_NULL(
			 "distributed_link_tracker_properties",
			 distributed_link_tracker_properties );

			LNK_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_LNK_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( distributed_link_tracker_properties != NULL )
	{
		liblnk_distributed_link_tracker_properties_free(
		 &distributed_link_tracker_properties,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracker_properties_free function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracker_properties_free(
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
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracker_properties_read function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_read(
     void )
{
	uint8_t invalid_data[ 92 ];

	libcerror_error_t *error                                                          = NULL;
	liblnk_data_block_t *data_block                                                   = NULL;
	liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties = NULL;
	int result                                                                        = 0;

#if defined( HAVE_LNK_TEST_MEMORY )
	int number_of_memcpy_fail_tests                                                   = 5;
	int test_number                                                                   = 0;
#endif

	/* Initialize test
	 */
	result = liblnk_distributed_link_tracker_properties_initialize(
	          &distributed_link_tracker_properties,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "distributed_link_tracker_properties",
	 distributed_link_tracker_properties );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracker_properties_read(
	          NULL,
	          data_block,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	result = liblnk_distributed_link_tracker_properties_read(
	          distributed_link_tracker_properties,
	          NULL,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	/* Test error case where data is missing in data block
	 */
	result = liblnk_distributed_link_tracker_properties_read(
	          distributed_link_tracker_properties,
	          data_block,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	/* Initialize data block data
	 */
	result = liblnk_data_block_set_data(
	          data_block,
	          lnk_test_distributed_link_tracker_properties_data1,
	          92,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracker_properties_read(
	          distributed_link_tracker_properties,
	          data_block,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where data size is too small
	 */
	( (liblnk_internal_data_block_t *) data_block )->data_size = 16;

	result = liblnk_distributed_link_tracker_properties_read(
	          distributed_link_tracker_properties,
	          data_block,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	/* Test error case where data version is unsupported
	 */
	memory_copy(
	 invalid_data,
	 lnk_test_distributed_link_tracker_properties_data1,
	 92 );

	byte_stream_copy_from_uint32_little_endian(
	 &( invalid_data[ 8 ] ),
	 1UL );

	memory_copy(
	 ( (liblnk_internal_data_block_t *) data_block )->data,
	 invalid_data,
	 92 );

	result = liblnk_distributed_link_tracker_properties_read(
	          distributed_link_tracker_properties,
	          data_block,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	/* Test error case where data size is unsupported
	 */
	memory_copy(
	 invalid_data,
	 lnk_test_distributed_link_tracker_properties_data1,
	 92 );

	byte_stream_copy_from_uint32_little_endian(
	 &( invalid_data[ 4 ] ),
	 40UL );

	memory_copy(
	 ( (liblnk_internal_data_block_t *) data_block )->data,
	 invalid_data,
	 92 );

	result = liblnk_distributed_link_tracker_properties_read(
	          distributed_link_tracker_properties,
	          data_block,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

#if defined( HAVE_LNK_TEST_MEMORY )

	memory_copy(
	 ( (liblnk_internal_data_block_t *) data_block )->data,
	 lnk_test_distributed_link_tracker_properties_data1,
	 92 );

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test liblnk_distributed_link_tracker_properties_read with memcpy failing
		 */
		lnk_test_memcpy_attempts_before_fail = test_number;

		result = liblnk_distributed_link_tracker_properties_read(
		          distributed_link_tracker_properties,
		          data_block,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          &error );

		if( lnk_test_memcpy_attempts_before_fail != -1 )
		{
			lnk_test_memcpy_attempts_before_fail = -1;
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
	}
#endif /* defined( HAVE_LNK_TEST_MEMORY ) */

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

	result = liblnk_distributed_link_tracker_properties_free(
	          &distributed_link_tracker_properties,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "distributed_link_tracker_properties",
	 distributed_link_tracker_properties );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( distributed_link_tracker_properties != NULL )
	{
		liblnk_distributed_link_tracker_properties_free(
		 &distributed_link_tracker_properties,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_utf8_machine_identifier_size(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier_size(
	          distributed_link_tracker_properties,
	          &utf8_string_size,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 12 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier_size(
	          NULL,
	          &utf8_string_size,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	result = liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier_size(
	          distributed_link_tracker_properties,
	          NULL,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_utf8_machine_identifier(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	uint8_t utf8_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier(
	          distributed_link_tracker_properties,
	          utf8_string,
	          32,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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
	          "workstation",
	          12 );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier(
	          NULL,
	          utf8_string,
	          32,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	result = liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier(
	          distributed_link_tracker_properties,
	          NULL,
	          32,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_utf16_machine_identifier_size(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier_size(
	          distributed_link_tracker_properties,
	          &utf16_string_size,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 12 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier_size(
	          NULL,
	          &utf16_string_size,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	result = liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier_size(
	          distributed_link_tracker_properties,
	          NULL,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_utf16_machine_identifier(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier(
	          distributed_link_tracker_properties,
	          utf16_string,
	          32,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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
	result = liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier(
	          NULL,
	          utf16_string,
	          32,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	result = liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier(
	          distributed_link_tracker_properties,
	          NULL,
	          32,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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
	return( 0 );
}

/* Helper to test a GUID identifier getter function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_guid_identifier(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties,
     int (*get_guid_function)( liblnk_distributed_link_tracker_properties_t *, uint8_t *, size_t, libcerror_error_t ** ),
     const uint8_t *expected_guid )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = get_guid_function(
	          distributed_link_tracker_properties,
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

	result = get_guid_function(
	          distributed_link_tracker_properties,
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
	          distributed_link_tracker_properties,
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

	result = get_guid_function(
	          distributed_link_tracker_properties,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_LNK_TEST_MEMORY )

	lnk_test_memcpy_attempts_before_fail = 0;

	result = get_guid_function(
	          distributed_link_tracker_properties,
	          guid_data,
	          16,
	          &error );

	if( lnk_test_memcpy_attempts_before_fail != -1 )
	{
		lnk_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_LNK_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_droid_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_droid_volume_identifier(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	return( lnk_test_distributed_link_tracker_properties_get_guid_identifier(
	         distributed_link_tracker_properties,
	         &liblnk_distributed_link_tracker_properties_get_droid_volume_identifier,
	         &( lnk_test_distributed_link_tracker_properties_data1[ 28 ] ) ) );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_droid_file_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_droid_file_identifier(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	return( lnk_test_distributed_link_tracker_properties_get_guid_identifier(
	         distributed_link_tracker_properties,
	         &liblnk_distributed_link_tracker_properties_get_droid_file_identifier,
	         &( lnk_test_distributed_link_tracker_properties_data1[ 44 ] ) ) );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_birth_droid_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_birth_droid_volume_identifier(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	return( lnk_test_distributed_link_tracker_properties_get_guid_identifier(
	         distributed_link_tracker_properties,
	         &liblnk_distributed_link_tracker_properties_get_birth_droid_volume_identifier,
	         &( lnk_test_distributed_link_tracker_properties_data1[ 60 ] ) ) );
}

/* Tests the liblnk_distributed_link_tracker_properties_get_birth_droid_file_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_distributed_link_tracker_properties_get_birth_droid_file_identifier(
     liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties )
{
	return( lnk_test_distributed_link_tracker_properties_get_guid_identifier(
	         distributed_link_tracker_properties,
	         &liblnk_distributed_link_tracker_properties_get_birth_droid_file_identifier,
	         &( lnk_test_distributed_link_tracker_properties_data1[ 76 ] ) ) );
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
	libcerror_error_t *error                                                          = NULL;
	liblnk_data_block_t *data_block                                                   = NULL;
	liblnk_distributed_link_tracker_properties_t *distributed_link_tracker_properties = NULL;
	int result                                                                        = 0;
#endif

	LNK_TEST_UNREFERENCED_PARAMETER( argc )
	LNK_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

	LNK_TEST_RUN(
	 "liblnk_distributed_link_tracker_properties_initialize",
	 lnk_test_distributed_link_tracker_properties_initialize );

	LNK_TEST_RUN(
	 "liblnk_distributed_link_tracker_properties_free",
	 lnk_test_distributed_link_tracker_properties_free );

	LNK_TEST_RUN(
	 "liblnk_distributed_link_tracker_properties_read",
	 lnk_test_distributed_link_tracker_properties_read );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize distributed_link_tracker_properties for tests
	 */
	result = liblnk_distributed_link_tracker_properties_initialize(
	          &distributed_link_tracker_properties,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "distributed_link_tracker_properties",
	 distributed_link_tracker_properties );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	          lnk_test_distributed_link_tracker_properties_data1,
	          92,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_distributed_link_tracker_properties_read(
	          distributed_link_tracker_properties,
	          data_block,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Run tests
	 */
	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier_size",
	 lnk_test_distributed_link_tracker_properties_get_utf8_machine_identifier_size,
	 distributed_link_tracker_properties );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_utf8_machine_identifier",
	 lnk_test_distributed_link_tracker_properties_get_utf8_machine_identifier,
	 distributed_link_tracker_properties );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier_size",
	 lnk_test_distributed_link_tracker_properties_get_utf16_machine_identifier_size,
	 distributed_link_tracker_properties );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_utf16_machine_identifier",
	 lnk_test_distributed_link_tracker_properties_get_utf16_machine_identifier,
	 distributed_link_tracker_properties );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_droid_volume_identifier",
	 lnk_test_distributed_link_tracker_properties_get_droid_volume_identifier,
	 distributed_link_tracker_properties );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_droid_file_identifier",
	 lnk_test_distributed_link_tracker_properties_get_droid_file_identifier,
	 distributed_link_tracker_properties );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_birth_droid_volume_identifier",
	 lnk_test_distributed_link_tracker_properties_get_birth_droid_volume_identifier,
	 distributed_link_tracker_properties );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_distributed_link_tracker_properties_get_birth_droid_file_identifier",
	 lnk_test_distributed_link_tracker_properties_get_birth_droid_file_identifier,
	 distributed_link_tracker_properties );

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

	result = liblnk_distributed_link_tracker_properties_free(
	          &distributed_link_tracker_properties,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "distributed_link_tracker_properties",
	 distributed_link_tracker_properties );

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
	if( distributed_link_tracker_properties != NULL )
	{
		liblnk_distributed_link_tracker_properties_free(
		 &distributed_link_tracker_properties,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */
}

