/*
 * Library strings_data_block type test program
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
#include "../liblnk/liblnk_definitions.h"
#include "../liblnk/liblnk_strings_data_block.h"

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

/* Helper to build a 784-byte strings data block payload
 */
void lnk_test_strings_data_block_init_buffer(
      uint8_t *buffer,
      uint32_t signature,
      const char *ascii_string,
      int terminate_ascii,
      const char *unicode_string,
      int terminate_unicode )
{
	size_t character_index = 0;

	memory_set(
	 buffer,
	 0,
	 784 );

	byte_stream_copy_from_uint32_little_endian(
	 buffer,
	 signature );

	if( terminate_ascii != 0 )
	{
		if( ascii_string != NULL )
		{
			for( character_index = 0;
			     ( ascii_string[ character_index ] != 0 ) && ( character_index < 259 );
			     character_index++ )
			{
				buffer[ 4 + character_index ] = (uint8_t) ascii_string[ character_index ];
			}
		}
	}
	else
	{
		memory_set(
		 &( buffer[ 4 ] ),
		 'A',
		 260 );
	}
	if( terminate_unicode != 0 )
	{
		if( unicode_string != NULL )
		{
			for( character_index = 0;
			     ( unicode_string[ character_index ] != 0 ) && ( character_index < 259 );
			     character_index++ )
			{
				buffer[ 264 + ( character_index * 2 ) ]     = (uint8_t) unicode_string[ character_index ];
				buffer[ 264 + ( character_index * 2 ) + 1 ] = 0;
			}
		}
	}
	else
	{
		memory_set(
		 &( buffer[ 264 ] ),
		 'U',
		 520 );
	}
}

/* Helper to create a parsed strings data block
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_create(
     liblnk_data_block_t **data_block,
     uint32_t signature,
     const char *ascii_string,
     int terminate_ascii,
     const char *unicode_string,
     int terminate_unicode,
     libcerror_error_t **error )
{
	uint8_t buffer[ 784 ];

	int result = 0;

	lnk_test_strings_data_block_init_buffer(
	 buffer,
	 signature,
	 ascii_string,
	 terminate_ascii,
	 unicode_string,
	 terminate_unicode );

	result = liblnk_data_block_initialize(
	          data_block,
	          error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = liblnk_data_block_set_data(
	          *data_block,
	          buffer,
	          784,
	          error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = liblnk_data_block_read_data(
	          *data_block,
	          buffer,
	          784,
	          error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (liblnk_internal_data_block_t *) *data_block )->ascii_codepage = LIBLNK_CODEPAGE_WINDOWS_1252;

	result = liblnk_strings_data_block_read(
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

/* Tests the liblnk_strings_data_block_read function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_read(
     void )
{
	uint8_t buffer[ 784 ];

	libcerror_error_t *error        = NULL;
	liblnk_data_block_t *data_block = NULL;
	int result                      = 0;

#if defined( HAVE_LNK_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memcpy_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = liblnk_strings_data_block_read(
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

	result = liblnk_strings_data_block_read(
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

	result = liblnk_data_block_set_data(
	          data_block,
	          buffer,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_strings_data_block_read(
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

	/* Test regular case where both ASCII and Unicode strings are terminated
	 */
	result = lnk_test_strings_data_block_create(
	          &data_block,
	          LIBLNK_DATA_BLOCK_SIGNATURE_ENVIRONMENT_VARIABLES_LOCATION,
	          "%SystemRoot%\\notepad.exe",
	          1,
	          "%SystemRoot%\\notepad.exe",
	          1,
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

	/* Test error case where value is already set
	 */
	result = liblnk_strings_data_block_read(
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

	/* Test unterminated Unicode string with terminated ASCII string
	 */
	result = lnk_test_strings_data_block_create(
	          &data_block,
	          LIBLNK_DATA_BLOCK_SIGNATURE_ICON_LOCATION,
	          "C:\\icon.ico",
	          1,
	          NULL,
	          0,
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

	/* Test unterminated ASCII string with terminated Unicode string
	 */
	result = lnk_test_strings_data_block_create(
	          &data_block,
	          LIBLNK_DATA_BLOCK_SIGNATURE_DARWIN_PROPERTIES,
	          NULL,
	          0,
	          "DarwinAppId",
	          1,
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

	/* Test both strings unterminated
	 */
	result = lnk_test_strings_data_block_create(
	          &data_block,
	          LIBLNK_DATA_BLOCK_SIGNATURE_ENVIRONMENT_VARIABLES_LOCATION,
	          NULL,
	          0,
	          NULL,
	          0,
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

	lnk_test_strings_data_block_init_buffer(
	 buffer,
	 LIBLNK_DATA_BLOCK_SIGNATURE_ENVIRONMENT_VARIABLES_LOCATION,
	 "test",
	 1,
	 "test",
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test liblnk_strings_data_block_read with malloc failing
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
		          buffer,
		          784,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		lnk_test_malloc_attempts_before_fail = test_number;

		result = liblnk_strings_data_block_read(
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
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test liblnk_strings_data_block_read with memcpy failing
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
		          buffer,
		          784,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		lnk_test_memcpy_attempts_before_fail = test_number;

		result = liblnk_strings_data_block_read(
		          data_block,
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

/* Helper to test a string size getter function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_string_size(
     liblnk_data_block_t *data_block,
     int (*get_size_function)( liblnk_data_block_t *, size_t *, libcerror_error_t ** ),
     size_t expected_size,
     int allow_darwin )
{
	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	size_t string_size                    = 0;
	uint32_t original_signature           = 0;
	int result                            = 0;

	original_signature = ( (liblnk_internal_data_block_t *) data_block )->signature;

	/* Test regular cases across supported signatures
	 */
	result = get_size_function(
	          data_block,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 expected_size );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_ICON_LOCATION;

	result = get_size_function(
	          data_block,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DARWIN_PROPERTIES;

	result = get_size_function(
	          data_block,
	          &string_size,
	          &error );

	if( allow_darwin != 0 )
	{
		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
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
	( (liblnk_internal_data_block_t *) data_block )->signature = original_signature;

	/* Test error cases
	 */
	result = get_size_function(
	          NULL,
	          &string_size,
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

	result = get_size_function(
	          empty_data_block,
	          &string_size,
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

	result = get_size_function(
	          data_block,
	          &string_size,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 784;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	result = get_size_function(
	          data_block,
	          &string_size,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = original_signature;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = get_size_function(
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

/* Helper to test a UTF-8 string getter function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf8_string_helper(
     liblnk_data_block_t *data_block,
     int (*get_string_function)( liblnk_data_block_t *, uint8_t *, size_t, libcerror_error_t ** ),
     const char *expected_string,
     size_t expected_size,
     int allow_darwin )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	uint32_t original_signature           = 0;
	int result                            = 0;

	original_signature = ( (liblnk_internal_data_block_t *) data_block )->signature;

	result = get_string_function(
	          data_block,
	          utf8_string,
	          64,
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
	          expected_string,
	          expected_size );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_ICON_LOCATION;

	result = get_string_function(
	          data_block,
	          utf8_string,
	          64,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DARWIN_PROPERTIES;

	result = get_string_function(
	          data_block,
	          utf8_string,
	          64,
	          &error );

	if( allow_darwin != 0 )
	{
		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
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
	( (liblnk_internal_data_block_t *) data_block )->signature = original_signature;

	/* Test error cases
	 */
	result = get_string_function(
	          NULL,
	          utf8_string,
	          64,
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

	result = get_string_function(
	          empty_data_block,
	          utf8_string,
	          64,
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

	result = get_string_function(
	          data_block,
	          utf8_string,
	          64,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 784;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	result = get_string_function(
	          data_block,
	          utf8_string,
	          64,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = original_signature;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = get_string_function(
	          data_block,
	          NULL,
	          64,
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

/* Helper to test a UTF-16 string getter function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf16_string_helper(
     liblnk_data_block_t *data_block,
     int (*get_string_function)( liblnk_data_block_t *, uint16_t *, size_t, libcerror_error_t ** ),
     int allow_darwin )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error              = NULL;
	liblnk_data_block_t *empty_data_block = NULL;
	uint32_t original_signature           = 0;
	int result                            = 0;

	original_signature = ( (liblnk_internal_data_block_t *) data_block )->signature;

	result = get_string_function(
	          data_block,
	          utf16_string,
	          64,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_ICON_LOCATION;

	result = get_string_function(
	          data_block,
	          utf16_string,
	          64,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DARWIN_PROPERTIES;

	result = get_string_function(
	          data_block,
	          utf16_string,
	          64,
	          &error );

	if( allow_darwin != 0 )
	{
		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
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
	( (liblnk_internal_data_block_t *) data_block )->signature = original_signature;

	/* Test error cases
	 */
	result = get_string_function(
	          NULL,
	          utf16_string,
	          64,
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

	result = get_string_function(
	          empty_data_block,
	          utf16_string,
	          64,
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

	result = get_string_function(
	          data_block,
	          utf16_string,
	          64,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->data_size = 784;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES;

	result = get_string_function(
	          data_block,
	          utf16_string,
	          64,
	          &error );

	( (liblnk_internal_data_block_t *) data_block )->signature = original_signature;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = get_string_function(
	          data_block,
	          NULL,
	          64,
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

/* Tests the liblnk_strings_data_block_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf8_string_size(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_string_size(
	         data_block,
	         &liblnk_strings_data_block_get_utf8_string_size,
	         25,
	         1 ) );
}

/* Tests the liblnk_strings_data_block_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf8_string(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_utf8_string_helper(
	         data_block,
	         &liblnk_strings_data_block_get_utf8_string,
	         "%SystemRoot%\\notepad.exe",
	         25,
	         1 ) );
}

/* Tests the liblnk_strings_data_block_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf16_string_size(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_string_size(
	         data_block,
	         &liblnk_strings_data_block_get_utf16_string_size,
	         25,
	         1 ) );
}

/* Tests the liblnk_strings_data_block_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf16_string(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_utf16_string_helper(
	         data_block,
	         &liblnk_strings_data_block_get_utf16_string,
	         1 ) );
}

/* Tests the liblnk_strings_data_block_get_utf8_path_string_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf8_path_string_size(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_string_size(
	         data_block,
	         &liblnk_strings_data_block_get_utf8_path_string_size,
	         25,
	         0 ) );
}

/* Tests the liblnk_strings_data_block_get_utf8_path_string function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf8_path_string(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_utf8_string_helper(
	         data_block,
	         &liblnk_strings_data_block_get_utf8_path_string,
	         "%SystemRoot%\\notepad.exe",
	         25,
	         0 ) );
}

/* Tests the liblnk_strings_data_block_get_utf16_path_string_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf16_path_string_size(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_string_size(
	         data_block,
	         &liblnk_strings_data_block_get_utf16_path_string_size,
	         25,
	         0 ) );
}

/* Tests the liblnk_strings_data_block_get_utf16_path_string function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_strings_data_block_get_utf16_path_string(
     liblnk_data_block_t *data_block )
{
	return( lnk_test_strings_data_block_get_utf16_string_helper(
	         data_block,
	         &liblnk_strings_data_block_get_utf16_path_string,
	         0 ) );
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
	 "liblnk_strings_data_block_read",
	 lnk_test_strings_data_block_read );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize data_block for tests
	 */
	result = lnk_test_strings_data_block_create(
	          &data_block,
	          LIBLNK_DATA_BLOCK_SIGNATURE_ENVIRONMENT_VARIABLES_LOCATION,
	          "%SystemRoot%\\notepad.exe",
	          1,
	          "%SystemRoot%\\notepad.exe",
	          1,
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
	 "liblnk_strings_data_block_get_utf8_string_size",
	 lnk_test_strings_data_block_get_utf8_string_size,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_strings_data_block_get_utf8_string",
	 lnk_test_strings_data_block_get_utf8_string,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_strings_data_block_get_utf16_string_size",
	 lnk_test_strings_data_block_get_utf16_string_size,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_strings_data_block_get_utf16_string",
	 lnk_test_strings_data_block_get_utf16_string,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_strings_data_block_get_utf8_path_string_size",
	 lnk_test_strings_data_block_get_utf8_path_string_size,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_strings_data_block_get_utf8_path_string",
	 lnk_test_strings_data_block_get_utf8_path_string,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_strings_data_block_get_utf16_path_string_size",
	 lnk_test_strings_data_block_get_utf16_path_string_size,
	 data_block );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_strings_data_block_get_utf16_path_string",
	 lnk_test_strings_data_block_get_utf16_path_string,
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

