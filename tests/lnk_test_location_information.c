/*
 * Library location_information type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "lnk_test_functions.h"
#include "lnk_test_libbfio.h"
#include "lnk_test_libcerror.h"
#include "lnk_test_liblnk.h"
#include "lnk_test_macros.h"
#include "lnk_test_memory.h"
#include "lnk_test_unused.h"

#include "../liblnk/liblnk_definitions.h"
#include "../liblnk/liblnk_io_handle.h"
#include "../liblnk/liblnk_location_information.h"

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

/* Helper to write an ASCII string as UTF-16LE with end-of-string character
 * Returns the number of bytes written
 */
size_t lnk_test_location_information_write_utf16le(
        uint8_t *destination,
        const char *source )
{
	size_t character_index = 0;

	while( source[ character_index ] != 0 )
	{
		destination[ character_index * 2 ]           = (uint8_t) source[ character_index ];
		destination[ ( character_index * 2 ) + 1 ]   = 0;

		character_index++;
	}
	destination[ character_index * 2 ]         = 0;
	destination[ ( character_index * 2 ) + 1 ] = 0;

	return( ( character_index + 1 ) * 2 );
}

/* Builds an ASCII location_information payload (without leading 4-byte total size)
 * Returns the payload size
 */
size_t lnk_test_location_information_build_ascii(
        uint8_t *data,
        uint32_t flags,
        const char *volume_label,
        const char *local_path,
        const char *network_share_name,
        const char *device_name,
        const char *common_path )
{
	size_t common_path_offset               = 0;
	size_t data_offset                      = 0;
	size_t device_name_length               = 0;
	size_t device_name_offset               = 0;
	size_t local_path_offset                = 0;
	size_t network_share_information_offset = 0;
	size_t network_share_information_size   = 0;
	size_t network_share_name_length        = 0;
	size_t network_share_name_offset        = 0;
	size_t string_length                    = 0;
	size_t volume_information_offset        = 0;
	size_t volume_information_size          = 0;

	memory_set(
	 data,
	 0,
	 512 );

	/* Note: sizeof( lnk_location_information_t ) == 32, header_size == 28 (24 bytes after 4-byte size)
	 * Leave 32 bytes at start so data is always >= sizeof( lnk_location_information_t )
	 */
	data_offset = 32;

	if( ( flags & LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION ) != 0 )
	{
		volume_information_offset = data_offset;

		if( volume_label != NULL )
		{
			string_length = narrow_string_length(
			                 volume_label ) + 1;
		}
		else
		{
			string_length = 0;
		}
		volume_information_size = 16 + string_length;

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset ] ),
		 (uint32_t) volume_information_size );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 4 ] ),
		 LIBLNK_DRIVE_TYPE_FIXED );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 8 ] ),
		 0x12345678UL );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 12 ] ),
		 ( volume_label != NULL ) ? 16UL : 0UL );

		if( volume_label != NULL )
		{
			memory_copy(
			 &( data[ data_offset + 16 ] ),
			 volume_label,
			 string_length );
		}
		data_offset += volume_information_size;

		if( local_path != NULL )
		{
			local_path_offset = data_offset;
			string_length     = narrow_string_length(
			                     local_path ) + 1;

			memory_copy(
			 &( data[ data_offset ] ),
			 local_path,
			 string_length );

			data_offset += string_length;
		}
	}
	if( ( flags & LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION ) != 0 )
	{
		network_share_information_offset = data_offset;
		network_share_information_size   = 20;

		if( network_share_name != NULL )
		{
			network_share_name_length = narrow_string_length(
			                             network_share_name ) + 1;
			network_share_name_offset = network_share_information_size;

			memory_copy(
			 &( data[ data_offset + network_share_information_size ] ),
			 network_share_name,
			 network_share_name_length );

			network_share_information_size += network_share_name_length;
		}
		if( device_name != NULL )
		{
			device_name_length = narrow_string_length(
			                      device_name ) + 1;
			device_name_offset = network_share_information_size;

			memory_copy(
			 &( data[ data_offset + network_share_information_size ] ),
			 device_name,
			 device_name_length );

			network_share_information_size += device_name_length;
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset ] ),
		 (uint32_t) network_share_information_size );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 4 ] ),
		 0x00000002UL );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 8 ] ),
		 (uint32_t) network_share_name_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 12 ] ),
		 (uint32_t) device_name_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 16 ] ),
		 0x00020000UL );

		data_offset += network_share_information_size;
	}
	if( common_path != NULL )
	{
		common_path_offset = data_offset;
		string_length      = narrow_string_length(
		                      common_path ) + 1;

		memory_copy(
		 &( data[ data_offset ] ),
		 common_path,
		 string_length );

		data_offset += string_length;
	}
	/* Header fields (offsets are relative to start of total_size field, i.e. +4)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 flags );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 ( volume_information_offset > 0 ) ? (uint32_t) ( volume_information_offset + 4 ) : 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 12 ] ),
	 ( local_path_offset > 0 ) ? (uint32_t) ( local_path_offset + 4 ) : 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 16 ] ),
	 ( network_share_information_offset > 0 ) ? (uint32_t) ( network_share_information_offset + 4 ) : 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 ( common_path_offset > 0 ) ? (uint32_t) ( common_path_offset + 4 ) : 0UL );

	return( data_offset );
}

/* Builds a Unicode location_information payload (header_size = 32 or 36)
 * Returns the payload size
 */
size_t lnk_test_location_information_build_unicode(
        uint8_t *data,
        uint32_t header_size,
        uint32_t flags,
        const char *volume_label,
        const char *local_path,
        const char *network_share_name,
        const char *device_name,
        const char *common_path )
{
	size_t ascii_volume_label_length        = 0;
	size_t ascii_volume_label_offset        = 0;
	size_t common_path_offset               = 0;
	size_t data_offset                      = 36;
	size_t device_name_offset               = 0;
	size_t local_path_offset                = 0;
	size_t network_share_information_offset = 0;
	size_t network_share_information_size   = 0;
	size_t network_share_name_offset        = 0;
	size_t string_length                    = 0;
	size_t unicode_common_path_offset       = 0;
	size_t unicode_device_name_offset       = 0;
	size_t unicode_local_path_offset        = 0;
	size_t unicode_network_share_offset     = 0;
	size_t unicode_volume_label_offset      = 0;
	size_t volume_information_offset        = 0;
	size_t volume_information_size          = 0;

	memory_set(
	 data,
	 0,
	 1024 );

	if( ( flags & LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION ) != 0 )
	{
		volume_information_offset = data_offset;
		volume_information_size   = 20;

		if( volume_label != NULL )
		{
			ascii_volume_label_length = narrow_string_length(
			                             volume_label ) + 1;
			ascii_volume_label_offset = volume_information_size;

			memory_copy(
			 &( data[ data_offset + volume_information_size ] ),
			 volume_label,
			 ascii_volume_label_length );

			volume_information_size += ascii_volume_label_length;

			unicode_volume_label_offset = volume_information_size;
			volume_information_size    += lnk_test_location_information_write_utf16le(
			                               &( data[ data_offset + volume_information_size ] ),
			                               volume_label );
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset ] ),
		 (uint32_t) volume_information_size );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 4 ] ),
		 LIBLNK_DRIVE_TYPE_FIXED );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 8 ] ),
		 0xabcdef01UL );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 12 ] ),
		 (uint32_t) ascii_volume_label_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 16 ] ),
		 (uint32_t) unicode_volume_label_offset );

		data_offset += volume_information_size;

		if( local_path != NULL )
		{
			local_path_offset = data_offset;
			string_length     = narrow_string_length(
			                     local_path ) + 1;

			memory_copy(
			 &( data[ data_offset ] ),
			 local_path,
			 string_length );

			data_offset += string_length;

			if( header_size > 28 )
			{
				unicode_local_path_offset = data_offset;
				data_offset              += lnk_test_location_information_write_utf16le(
				                             &( data[ data_offset ] ),
				                             local_path );
			}
		}
	}
	if( ( flags & LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION ) != 0 )
	{
		network_share_information_offset = data_offset;
		network_share_information_size   = 28;

		if( network_share_name != NULL )
		{
			network_share_name_offset = network_share_information_size;
			string_length             = narrow_string_length(
			                             network_share_name ) + 1;

			memory_copy(
			 &( data[ data_offset + network_share_information_size ] ),
			 network_share_name,
			 string_length );

			network_share_information_size += string_length;

			unicode_network_share_offset    = network_share_information_size;
			network_share_information_size += lnk_test_location_information_write_utf16le(
			                                   &( data[ data_offset + network_share_information_size ] ),
			                                   network_share_name );
		}
		if( device_name != NULL )
		{
			device_name_offset = network_share_information_size;
			string_length      = narrow_string_length(
			                      device_name ) + 1;

			memory_copy(
			 &( data[ data_offset + network_share_information_size ] ),
			 device_name,
			 string_length );

			network_share_information_size += string_length;

			unicode_device_name_offset      = network_share_information_size;
			network_share_information_size += lnk_test_location_information_write_utf16le(
			                                   &( data[ data_offset + network_share_information_size ] ),
			                                   device_name );
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset ] ),
		 (uint32_t) network_share_information_size );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 4 ] ),
		 0x00000002UL );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 8 ] ),
		 (uint32_t) network_share_name_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 12 ] ),
		 (uint32_t) device_name_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 16 ] ),
		 0x00020000UL );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 20 ] ),
		 (uint32_t) unicode_network_share_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ data_offset + 24 ] ),
		 (uint32_t) unicode_device_name_offset );

		data_offset += network_share_information_size;
	}
	if( common_path != NULL )
	{
		common_path_offset = data_offset;
		string_length      = narrow_string_length(
		                      common_path ) + 1;

		memory_copy(
		 &( data[ data_offset ] ),
		 common_path,
		 string_length );

		data_offset += string_length;

		if( header_size > 32 )
		{
			unicode_common_path_offset = data_offset;
			data_offset               += lnk_test_location_information_write_utf16le(
			                              &( data[ data_offset ] ),
			                              common_path );
		}
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 header_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 flags );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 ( volume_information_offset > 0 ) ? (uint32_t) ( volume_information_offset + 4 ) : 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 12 ] ),
	 ( local_path_offset > 0 ) ? (uint32_t) ( local_path_offset + 4 ) : 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 16 ] ),
	 ( network_share_information_offset > 0 ) ? (uint32_t) ( network_share_information_offset + 4 ) : 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 ( common_path_offset > 0 ) ? (uint32_t) ( common_path_offset + 4 ) : 0UL );

	if( header_size > 28 )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ 24 ] ),
		 ( unicode_local_path_offset > 0 ) ? (uint32_t) ( unicode_local_path_offset + 4 ) : 0UL );
	}
	if( header_size > 32 )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ 28 ] ),
		 ( unicode_common_path_offset > 0 ) ? (uint32_t) ( unicode_common_path_offset + 4 ) : 0UL );
	}
	return( data_offset );
}

/* Tests the liblnk_location_information_initialize function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_initialize(
     void )
{
	libcerror_error_t *error                            = NULL;
	liblnk_location_information_t *location_information = NULL;
	int result                                          = 0;

#if defined( HAVE_LNK_TEST_MEMORY )
	int number_of_malloc_fail_tests                     = 1;
	int number_of_memset_fail_tests                     = 1;
	int test_number                                     = 0;
#endif

	/* Test regular cases
	 */
	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_location_information_initialize(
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

	location_information = (liblnk_location_information_t *) 0x12345678UL;

	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	location_information = NULL;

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
		/* Test liblnk_location_information_initialize with malloc failing
		 */
		lnk_test_malloc_attempts_before_fail = test_number;

		result = liblnk_location_information_initialize(
		          &location_information,
		          &error );

		if( lnk_test_malloc_attempts_before_fail != -1 )
		{
			lnk_test_malloc_attempts_before_fail = -1;

			if( location_information != NULL )
			{
				liblnk_location_information_free(
				 &location_information,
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
			 "location_information",
			 location_information );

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
		/* Test liblnk_location_information_initialize with memset failing
		 */
		lnk_test_memset_attempts_before_fail = test_number;

		result = liblnk_location_information_initialize(
		          &location_information,
		          &error );

		if( lnk_test_memset_attempts_before_fail != -1 )
		{
			lnk_test_memset_attempts_before_fail = -1;

			if( location_information != NULL )
			{
				liblnk_location_information_free(
				 &location_information,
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
			 "location_information",
			 location_information );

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
	if( location_information != NULL )
	{
		liblnk_location_information_free(
		 &location_information,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_location_information_free function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = liblnk_location_information_free(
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

/* Tests the liblnk_location_information_read_data function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_read_data(
     void )
{
	uint8_t data[ 1024 ];

	libcerror_error_t *error                            = NULL;
	liblnk_io_handle_t *io_handle                       = NULL;
	liblnk_location_information_t *location_information = NULL;
	size_t data_size                                    = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = liblnk_io_handle_initialize(
	          &io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular ASCII case
	 */
	data_size = lnk_test_location_information_build_ascii(
	             data,
	             LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION | LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION,
	             "OSDisk",
	             "C:\\Users",
	             "\\\\server\\share",
	             "Z:",
	             "test.txt" );

	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular Unicode case with header_size == 36
	 */
	data_size = lnk_test_location_information_build_unicode(
	             data,
	             36,
	             LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION | LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION,
	             "UniVol",
	             "D:\\Work",
	             "\\\\nas\\docs",
	             "Y:",
	             "file.doc" );

	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test header_size == 32 (Unicode local path, ASCII common path)
	 */
	data_size = lnk_test_location_information_build_unicode(
	             data,
	             32,
	             LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION,
	             "Vol32",
	             "E:\\Dir",
	             NULL,
	             NULL,
	             "sub.txt" );

	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test header_size == 0 (marks corrupted and returns 4)
	 */
	memory_set(
	 data,
	 0,
	 32 );

	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 4 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->flags = 0;

	/* Test error cases
	 */
	result = liblnk_location_information_read_data(
	          NULL,
	          io_handle,
	          data,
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

	result = liblnk_location_information_read_data(
	          location_information,
	          NULL,
	          data,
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

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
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

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	/* Test error case where header size is unsupported
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 24UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	/* Test volume information bounds error cases
	 */
	memory_set(
	 data,
	 0,
	 64 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 16UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 100UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 8 ] ),
	 36UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 100UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 8UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 16UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 12 ] ),
	 20UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 20UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 12 ] ),
	 30UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 20UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 12 ] ),
	 18UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 16 ] ),
	 30UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	/* Test local path bounds error cases
	 */
	memory_set(
	 data,
	 0,
	 64 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 36UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 12 ] ),
	 20UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 12 ] ),
	 100UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 12 ] ),
	 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 20UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 100UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	/* Test network share information bounds error cases
	 */
	memory_set(
	 data,
	 0,
	 96 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 16 ] ),
	 20UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 16 ] ),
	 200UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 16 ] ),
	 36UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 200UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 12UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 24UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 8 ] ),
	 24UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 8 ] ),
	 40UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 8 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 20 ] ),
	 40UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 8 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 12 ] ),
	 40UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 20 ] ),
	 0UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 8 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 12 ] ),
	 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 20 ] ),
	 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 + 24 ] ),
	 40UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
	          96,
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

	/* Test common path bounds error cases
	 */
	memory_set(
	 data,
	 0,
	 64 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 36UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 20UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 100UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 0UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 20UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 100UL );

	result = liblnk_location_information_read_data(
	          location_information,
	          io_handle,
	          data,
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

	/* Clean up
	 */
	result = liblnk_location_information_free(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_io_handle_free(
	          &io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( location_information != NULL )
	{
		liblnk_location_information_free(
		 &location_information,
		 NULL );
	}
	if( io_handle != NULL )
	{
		liblnk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_location_information_read function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_read(
     void )
{
	uint8_t file_data[ 1028 ];

	libbfio_handle_t *file_io_handle                    = NULL;
	libcerror_error_t *error                            = NULL;
	liblnk_io_handle_t *io_handle                       = NULL;
	liblnk_location_information_t *location_information = NULL;
	size_t payload_size                                 = 0;
	ssize_t read_count                                  = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = liblnk_io_handle_initialize(
	          &io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	payload_size = lnk_test_location_information_build_ascii(
	                &( file_data[ 4 ] ),
	                LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION,
	                "VOL",
	                "C:\\file.exe",
	                NULL,
	                NULL,
	                "" );

	byte_stream_copy_from_uint32_little_endian(
	 file_data,
	 (uint32_t) ( payload_size + 4 ) );

	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          payload_size + 4,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = liblnk_location_information_read(
	              location_information,
	              io_handle,
	              file_io_handle,
	              0,
	              &error );

	LNK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) ( payload_size + 4 ) );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = lnk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_initialize(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test empty location information (size <= 4)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 file_data,
	 4UL );

	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          4,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = liblnk_location_information_read(
	              location_information,
	              io_handle,
	              file_io_handle,
	              0,
	              &error );

	LNK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = lnk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = liblnk_location_information_read(
	              NULL,
	              io_handle,
	              NULL,
	              0,
	              &error );

	LNK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = liblnk_location_information_read(
	              location_information,
	              io_handle,
	              NULL,
	              0,
	              &error );

	LNK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case where size data is truncated
	 */
	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          2,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = liblnk_location_information_read(
	              location_information,
	              io_handle,
	              file_io_handle,
	              0,
	              &error );

	LNK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = lnk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where payload data is truncated
	 */
	byte_stream_copy_from_uint32_little_endian(
	 file_data,
	 100UL );

	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          8,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = liblnk_location_information_read(
	              location_information,
	              io_handle,
	              file_io_handle,
	              0,
	              &error );

	LNK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = lnk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where payload data is invalid
	 */
	byte_stream_copy_from_uint32_little_endian(
	 file_data,
	 12UL );

	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          12,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = liblnk_location_information_read(
	              location_information,
	              io_handle,
	              file_io_handle,
	              0,
	              &error );

	LNK_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = lnk_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = liblnk_location_information_free(
	          &location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "location_information",
	 location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_io_handle_free(
	          &io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( location_information != NULL )
	{
		liblnk_location_information_free(
		 &location_information,
		 NULL );
	}
	if( io_handle != NULL )
	{
		liblnk_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Helper to test a string size getter on location_information
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_string_size_helper(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information,
     int (*get_size_function)( liblnk_location_information_t *, int, size_t *, libcerror_error_t ** ),
     size_t expected_ascii_size,
     size_t expected_unicode_size,
     int test_mixed )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test empty location_information
	 */
	result = get_size_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular ASCII case
	 */
	result = get_size_function(
	          ascii_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 expected_ascii_size );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular Unicode case
	 */
	result = get_size_function(
	          unicode_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 expected_unicode_size );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( test_mixed != 0 )
	{
		/* Test mixed Unicode base and ASCII common path
		 */
		result = get_size_function(
		          mixed_unicode_ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          &string_size,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test invalid codepage with ASCII common path
		 */
		result = get_size_function(
		          mixed_unicode_ascii_location_information,
		          -1,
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

		/* Test mixed ASCII base and Unicode common path
		 */
		result = get_size_function(
		          mixed_ascii_unicode_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          &string_size,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = get_size_function(
	          NULL,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	result = get_size_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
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

	result = get_size_function(
	          ascii_location_information,
	          -1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Helper to test a UTF-8 string getter on location_information
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf8_string_helper(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information,
     int (*get_string_function)( liblnk_location_information_t *, int, uint8_t *, size_t, libcerror_error_t ** ),
     const char *expected_ascii_string,
     size_t expected_ascii_size,
     const char *expected_unicode_string,
     size_t expected_unicode_size,
     size_t small_size1,
     size_t small_size2,
     size_t small_size3,
     int test_zero_size,
     int test_mixed )
{
	uint8_t utf8_string[ 128 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test empty location_information
	 */
	result = get_string_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf8_string,
	          128,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular ASCII case
	 */
	result = get_string_function(
	          ascii_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf8_string,
	          128,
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
	          expected_ascii_string,
	          expected_ascii_size );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular Unicode case
	 */
	result = get_string_function(
	          unicode_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf8_string,
	          128,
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
	          expected_unicode_string,
	          expected_unicode_size );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	if( test_mixed != 0 )
	{
		/* Test mixed Unicode base and ASCII common path
		 */
		result = get_string_function(
		          mixed_unicode_ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf8_string,
		          128,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test mixed ASCII base and Unicode common path
		 */
		result = get_string_function(
		          mixed_ascii_unicode_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf8_string,
		          128,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = get_string_function(
	          NULL,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf8_string,
	          128,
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

	result = get_string_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          NULL,
	          128,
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

	if( test_zero_size != 0 )
	{
		result = get_string_function(
		          empty_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf8_string,
		          0,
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
	}
	result = get_string_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf8_string,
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

	/* Test small buffer failures
	 */
	if( small_size1 > 0 )
	{
		result = get_string_function(
		          ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf8_string,
		          small_size1,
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
	}
	if( small_size2 > 0 )
	{
		result = get_string_function(
		          ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf8_string,
		          small_size2,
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
	}
	if( small_size3 > 0 )
	{
		result = get_string_function(
		          ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf8_string,
		          small_size3,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Helper to test a UTF-16 string getter on location_information
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf16_string_helper(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information,
     int (*get_string_function)( liblnk_location_information_t *, int, uint16_t *, size_t, libcerror_error_t ** ),
     size_t small_size1,
     size_t small_size2,
     size_t small_size3,
     int test_zero_size,
     int test_mixed )
{
	uint16_t utf16_string[ 128 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test empty location_information
	 */
	result = get_string_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf16_string,
	          128,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular ASCII case
	 */
	result = get_string_function(
	          ascii_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf16_string,
	          128,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular Unicode case
	 */
	result = get_string_function(
	          unicode_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf16_string,
	          128,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( test_mixed != 0 )
	{
		/* Test mixed Unicode base and ASCII common path
		 */
		result = get_string_function(
		          mixed_unicode_ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf16_string,
		          128,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test mixed ASCII base and Unicode common path
		 */
		result = get_string_function(
		          mixed_ascii_unicode_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf16_string,
		          128,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = get_string_function(
	          NULL,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf16_string,
	          128,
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

	result = get_string_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          NULL,
	          128,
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

	if( test_zero_size != 0 )
	{
		result = get_string_function(
		          empty_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf16_string,
		          0,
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
	}
	result = get_string_function(
	          empty_location_information,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          utf16_string,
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

	/* Test small buffer failures
	 */
	if( small_size1 > 0 )
	{
		result = get_string_function(
		          ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf16_string,
		          small_size1,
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
	}
	if( small_size2 > 0 )
	{
		result = get_string_function(
		          ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf16_string,
		          small_size2,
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
	}
	if( small_size3 > 0 )
	{
		result = get_string_function(
		          ascii_location_information,
		          LIBLNK_CODEPAGE_WINDOWS_1252,
		          utf16_string,
		          small_size3,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the liblnk_location_information_get_utf8_volume_label_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf8_volume_label_size(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_string_size_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf8_volume_label_size,
	         6,
	         7,
	         0 ) );
}

/* Tests the liblnk_location_information_get_utf8_volume_label function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf8_volume_label(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_utf8_string_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf8_volume_label,
	         "DiskA",
	         6,
	         "UniVol",
	         7,
	         2,
	         0,
	         0,
	         1,
	         0 ) );
}

/* Tests the liblnk_location_information_get_utf16_volume_label_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf16_volume_label_size(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_string_size_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf16_volume_label_size,
	         6,
	         7,
	         0 ) );
}

/* Tests the liblnk_location_information_get_utf16_volume_label function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf16_volume_label(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_utf16_string_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf16_volume_label,
	         2,
	         0,
	         0,
	         1,
	         0 ) );
}

/* Tests the liblnk_location_information_get_utf8_local_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf8_local_path_size(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_string_size_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf8_local_path_size,
	         15,
	         17,
	         1 ) );
}

/* Tests the liblnk_location_information_get_utf8_local_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf8_local_path(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_utf8_string_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf8_local_path,
	         "C:\\Dir\\sub.txt",
	         15,
	         "D:\\Dir\\ufile.txt",
	         17,
	         2,
	         7,
	         10,
	         0,
	         1 ) );
}

/* Tests the liblnk_location_information_get_utf16_local_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf16_local_path_size(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_string_size_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf16_local_path_size,
	         15,
	         17,
	         1 ) );
}

/* Tests the liblnk_location_information_get_utf16_local_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf16_local_path(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_utf16_string_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf16_local_path,
	         2,
	         7,
	         10,
	         0,
	         1 ) );
}

/* Tests the liblnk_location_information_get_utf8_network_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf8_network_path_size(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_string_size_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf8_network_path_size,
	         18,
	         20,
	         1 ) );
}

/* Tests the liblnk_location_information_get_utf8_network_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf8_network_path(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_utf8_string_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf8_network_path,
	         "\\\\srv\\shr\\sub.txt",
	         18,
	         "\\\\nas\\shr\\ufile.txt",
	         20,
	         2,
	         9,
	         12,
	         0,
	         1 ) );
}

/* Tests the liblnk_location_information_get_utf16_network_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf16_network_path_size(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_string_size_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf16_network_path_size,
	         18,
	         20,
	         1 ) );
}

/* Tests the liblnk_location_information_get_utf16_network_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_location_information_get_utf16_network_path(
     liblnk_location_information_t *empty_location_information,
     liblnk_location_information_t *ascii_location_information,
     liblnk_location_information_t *unicode_location_information,
     liblnk_location_information_t *mixed_unicode_ascii_location_information,
     liblnk_location_information_t *mixed_ascii_unicode_location_information )
{
	return( lnk_test_location_information_get_utf16_string_helper(
	         empty_location_information,
	         ascii_location_information,
	         unicode_location_information,
	         mixed_unicode_ascii_location_information,
	         mixed_ascii_unicode_location_information,
	         &liblnk_location_information_get_utf16_network_path,
	         2,
	         9,
	         12,
	         0,
	         1 ) );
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
	uint8_t data[ 1024 ];

	libcerror_error_t *error                                               = NULL;
	liblnk_io_handle_t *io_handle                                          = NULL;
	liblnk_location_information_t *ascii_location_information              = NULL;
	liblnk_location_information_t *empty_location_information              = NULL;
	liblnk_location_information_t *mixed_ascii_unicode_location_information = NULL;
	liblnk_location_information_t *mixed_unicode_ascii_location_information = NULL;
	liblnk_location_information_t *unicode_location_information            = NULL;
	size_t data_size                                                       = 0;
	int result                                                             = 0;
#endif

	LNK_TEST_UNREFERENCED_PARAMETER( argc )
	LNK_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

	LNK_TEST_RUN(
	 "liblnk_location_information_initialize",
	 lnk_test_location_information_initialize );

	LNK_TEST_RUN(
	 "liblnk_location_information_free",
	 lnk_test_location_information_free );

	LNK_TEST_RUN(
	 "liblnk_location_information_read_data",
	 lnk_test_location_information_read_data );

	LNK_TEST_RUN(
	 "liblnk_location_information_read",
	 lnk_test_location_information_read );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize location_information fixtures for getter tests
	 */
	result = liblnk_io_handle_initialize(
	          &io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_initialize(
	          &empty_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "empty_location_information",
	 empty_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_size = lnk_test_location_information_build_ascii(
	             data,
	             LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION | LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION,
	             "DiskA",
	             "C:\\Dir",
	             "\\\\srv\\shr",
	             "Z:",
	             "sub.txt" );

	result = liblnk_location_information_initialize(
	          &ascii_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "ascii_location_information",
	 ascii_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          ascii_location_information,
	          io_handle,
	          data,
	          data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_size = lnk_test_location_information_build_unicode(
	             data,
	             36,
	             LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION | LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION,
	             "UniVol",
	             "D:\\Dir",
	             "\\\\nas\\shr",
	             "Y:",
	             "ufile.txt" );

	result = liblnk_location_information_initialize(
	          &unicode_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "unicode_location_information",
	 unicode_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          unicode_location_information,
	          io_handle,
	          data,
	          data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_size = lnk_test_location_information_build_unicode(
	             data,
	             32,
	             LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION | LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION,
	             "MixVol",
	             "E:\\Mix",
	             "\\\\mix\\shr",
	             "X:",
	             "afile.txt" );

	result = liblnk_location_information_initialize(
	          &mixed_unicode_ascii_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "mixed_unicode_ascii_location_information",
	 mixed_unicode_ascii_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          mixed_unicode_ascii_location_information,
	          io_handle,
	          data,
	          data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_size = lnk_test_location_information_build_unicode(
	             data,
	             36,
	             LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION | LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION,
	             "V",
	             "F:\\A",
	             "\\\\a\\b",
	             NULL,
	             "uc.txt" );

	/* Zero out unicode_local_path_offset so local_path stays ASCII while common_path is Unicode
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 0UL );

	result = liblnk_location_information_initialize(
	          &mixed_ascii_unicode_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "mixed_ascii_unicode_location_information",
	 mixed_ascii_unicode_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_read_data(
	          mixed_ascii_unicode_location_information,
	          io_handle,
	          data,
	          data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	mixed_ascii_unicode_location_information->string_flags            &= ~LIBLNK_LOCATION_INFORMATION_STRING_FLAG_NETWORK_SHARE_NAME_IS_UNICODE;
	mixed_ascii_unicode_location_information->network_share_name[ 0 ]  = '\\';
	mixed_ascii_unicode_location_information->network_share_name[ 1 ]  = '\\';
	mixed_ascii_unicode_location_information->network_share_name[ 2 ]  = 's';
	mixed_ascii_unicode_location_information->network_share_name[ 3 ]  = 0;
	mixed_ascii_unicode_location_information->network_share_name_size  = 4;

	/* Run tests
	 */
	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf8_volume_label_size",
	 lnk_test_location_information_get_utf8_volume_label_size,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf8_volume_label",
	 lnk_test_location_information_get_utf8_volume_label,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf16_volume_label_size",
	 lnk_test_location_information_get_utf16_volume_label_size,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf16_volume_label",
	 lnk_test_location_information_get_utf16_volume_label,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf8_local_path_size",
	 lnk_test_location_information_get_utf8_local_path_size,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf8_local_path",
	 lnk_test_location_information_get_utf8_local_path,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf16_local_path_size",
	 lnk_test_location_information_get_utf16_local_path_size,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf16_local_path",
	 lnk_test_location_information_get_utf16_local_path,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf8_network_path_size",
	 lnk_test_location_information_get_utf8_network_path_size,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf8_network_path",
	 lnk_test_location_information_get_utf8_network_path,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf16_network_path_size",
	 lnk_test_location_information_get_utf16_network_path_size,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	LNK_TEST_RUN_WITH_ARGS(
	 "liblnk_location_information_get_utf16_network_path",
	 lnk_test_location_information_get_utf16_network_path,
	 empty_location_information,
	 ascii_location_information,
	 unicode_location_information,
	 mixed_unicode_ascii_location_information,
	 mixed_ascii_unicode_location_information );

	/* Clean up
	 */
	result = liblnk_location_information_free(
	          &mixed_ascii_unicode_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "mixed_ascii_unicode_location_information",
	 mixed_ascii_unicode_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &mixed_unicode_ascii_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "mixed_unicode_ascii_location_information",
	 mixed_unicode_ascii_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &unicode_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "unicode_location_information",
	 unicode_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &ascii_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "ascii_location_information",
	 ascii_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_location_information_free(
	          &empty_location_information,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "empty_location_information",
	 empty_location_information );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_io_handle_free(
	          &io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( mixed_ascii_unicode_location_information != NULL )
	{
		liblnk_location_information_free(
		 &mixed_ascii_unicode_location_information,
		 NULL );
	}
	if( mixed_unicode_ascii_location_information != NULL )
	{
		liblnk_location_information_free(
		 &mixed_unicode_ascii_location_information,
		 NULL );
	}
	if( unicode_location_information != NULL )
	{
		liblnk_location_information_free(
		 &unicode_location_information,
		 NULL );
	}
	if( ascii_location_information != NULL )
	{
		liblnk_location_information_free(
		 &ascii_location_information,
		 NULL );
	}
	if( empty_location_information != NULL )
	{
		liblnk_location_information_free(
		 &empty_location_information,
		 NULL );
	}
	if( io_handle != NULL )
	{
		liblnk_io_handle_free(
		 &io_handle,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */
}
