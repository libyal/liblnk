/*
 * Library file type test program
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "lnk_test_functions.h"
#include "lnk_test_getopt.h"
#include "lnk_test_libbfio.h"
#include "lnk_test_libcerror.h"
#include "lnk_test_liblnk.h"
#include "lnk_test_macros.h"
#include "lnk_test_memory.h"

#include "../liblnk/liblnk_data_block.h"
#include "../liblnk/liblnk_data_string.h"
#include "../liblnk/liblnk_definitions.h"
#include "../liblnk/liblnk_file.h"
#include "../liblnk/liblnk_file_header.h"
#include "../liblnk/liblnk_io_handle.h"
#include "../liblnk/liblnk_known_folder_location.h"
#include "../liblnk/liblnk_link_target_identifier.h"
#include "../liblnk/liblnk_location_information.h"
#include "../liblnk/liblnk_special_folder_location.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make lnk_test_file generate verbose output
#define LNK_TEST_FILE_VERBOSE
 */

#if !defined( LIBLNK_HAVE_BFIO )

LIBLNK_EXTERN \
int liblnk_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBLNK_EXTERN \
int liblnk_file_open_file_io_handle(
     liblnk_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     liblnk_error_t **error );

#endif /* !defined( LIBLNK_HAVE_BFIO ) */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int lnk_test_file_open_source(
     liblnk_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "lnk_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( liblnk_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = liblnk_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBLNK_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		liblnk_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int lnk_test_file_close_source(
     liblnk_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "lnk_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( liblnk_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( liblnk_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the liblnk_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	liblnk_file_t *file             = NULL;
	int result                      = 0;

#if defined( HAVE_LNK_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_initialize(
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

	file = (liblnk_file_t *) 0x12345678UL;

	result = liblnk_file_initialize(
	          &file,
	          &error );

	file = NULL;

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
		/* Test liblnk_file_initialize with malloc failing
		 */
		lnk_test_malloc_attempts_before_fail = test_number;

		result = liblnk_file_initialize(
		          &file,
		          &error );

		if( lnk_test_malloc_attempts_before_fail != -1 )
		{
			lnk_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				liblnk_file_free(
				 &file,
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
			 "file",
			 file );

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
		/* Test liblnk_file_initialize with memset failing
		 */
		lnk_test_memset_attempts_before_fail = test_number;

		result = liblnk_file_initialize(
		          &file,
		          &error );

		if( lnk_test_memset_attempts_before_fail != -1 )
		{
			lnk_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				liblnk_file_free(
				 &file,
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
			 "file",
			 file );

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
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_file_free function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = liblnk_file_free(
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

/* Tests the liblnk_file_open function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	liblnk_file_t *file      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = lnk_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = liblnk_file_open(
	          file,
	          narrow_source,
	          LIBLNK_OPEN_READ,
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
	result = liblnk_file_open(
	          NULL,
	          narrow_source,
	          LIBLNK_OPEN_READ,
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

	result = liblnk_file_open(
	          file,
	          NULL,
	          LIBLNK_OPEN_READ,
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

	result = liblnk_file_open(
	          file,
	          narrow_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = liblnk_file_open(
	          file,
	          narrow_source,
	          LIBLNK_OPEN_READ,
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
	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the liblnk_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	liblnk_file_t *file      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = lnk_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = liblnk_file_open_wide(
	          file,
	          wide_source,
	          LIBLNK_OPEN_READ,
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
	result = liblnk_file_open_wide(
	          NULL,
	          wide_source,
	          LIBLNK_OPEN_READ,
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

	result = liblnk_file_open_wide(
	          file,
	          NULL,
	          LIBLNK_OPEN_READ,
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

	result = liblnk_file_open_wide(
	          file,
	          wide_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = liblnk_file_open_wide(
	          file,
	          wide_source,
	          LIBLNK_OPEN_READ,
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
	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the liblnk_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	liblnk_file_t *file              = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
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

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = liblnk_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBLNK_OPEN_READ,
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
	result = liblnk_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBLNK_OPEN_READ,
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

	result = liblnk_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBLNK_OPEN_READ,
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

	result = liblnk_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = liblnk_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBLNK_OPEN_READ,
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
	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_file_close function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = liblnk_file_close(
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

/* Tests the liblnk_file_open and liblnk_file_close functions
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	liblnk_file_t *file      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = liblnk_file_open_wide(
	          file,
	          source,
	          LIBLNK_OPEN_READ,
	          &error );
#else
	result = liblnk_file_open(
	          file,
	          source,
	          LIBLNK_OPEN_READ,
	          &error );
#endif

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_close(
	          file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = liblnk_file_open_wide(
	          file,
	          source,
	          LIBLNK_OPEN_READ,
	          &error );
#else
	result = liblnk_file_open(
	          file,
	          source,
	          LIBLNK_OPEN_READ,
	          &error );
#endif

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_close(
	          file,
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
	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_signal_abort(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_signal_abort(
	          file,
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
	result = liblnk_file_signal_abort(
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

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

/* TODO: add tests for liblnk_internal_file_open_read */

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */

/* Tests the liblnk_file_get_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_ascii_codepage(
     liblnk_file_t *file )
{
	libcerror_error_t *error  = NULL;
	int ascii_codepage        = 0;
	int ascii_codepage_is_set = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_ascii_codepage(
	          file,
	          &ascii_codepage,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ascii_codepage_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	if( ascii_codepage_is_set != 0 )
	{
		result = liblnk_file_get_ascii_codepage(
		          file,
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

/* Tests the liblnk_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_set_ascii_codepage(
     liblnk_file_t *file )
{
	int supported_codepages[ 15 ] = {
		LIBLNK_CODEPAGE_ASCII,
		LIBLNK_CODEPAGE_WINDOWS_874,
		LIBLNK_CODEPAGE_WINDOWS_932,
		LIBLNK_CODEPAGE_WINDOWS_936,
		LIBLNK_CODEPAGE_WINDOWS_949,
		LIBLNK_CODEPAGE_WINDOWS_950,
		LIBLNK_CODEPAGE_WINDOWS_1250,
		LIBLNK_CODEPAGE_WINDOWS_1251,
		LIBLNK_CODEPAGE_WINDOWS_1252,
		LIBLNK_CODEPAGE_WINDOWS_1253,
		LIBLNK_CODEPAGE_WINDOWS_1254,
		LIBLNK_CODEPAGE_WINDOWS_1255,
		LIBLNK_CODEPAGE_WINDOWS_1256,
		LIBLNK_CODEPAGE_WINDOWS_1257,
		LIBLNK_CODEPAGE_WINDOWS_1258 };

	int unsupported_codepages[ 17 ] = {
		LIBLNK_CODEPAGE_ISO_8859_1,
		LIBLNK_CODEPAGE_ISO_8859_2,
		LIBLNK_CODEPAGE_ISO_8859_3,
		LIBLNK_CODEPAGE_ISO_8859_4,
		LIBLNK_CODEPAGE_ISO_8859_5,
		LIBLNK_CODEPAGE_ISO_8859_6,
		LIBLNK_CODEPAGE_ISO_8859_7,
		LIBLNK_CODEPAGE_ISO_8859_8,
		LIBLNK_CODEPAGE_ISO_8859_9,
		LIBLNK_CODEPAGE_ISO_8859_10,
		LIBLNK_CODEPAGE_ISO_8859_11,
		LIBLNK_CODEPAGE_ISO_8859_13,
		LIBLNK_CODEPAGE_ISO_8859_14,
		LIBLNK_CODEPAGE_ISO_8859_15,
		LIBLNK_CODEPAGE_ISO_8859_16,
		LIBLNK_CODEPAGE_KOI8_R,
		LIBLNK_CODEPAGE_KOI8_U };

	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int index                = 0;
	int result               = 0;

	/* Test set ASCII codepage
	 */
	for( index = 0;
	     index < 15;
	     index++ )
	{
		codepage = supported_codepages[ index ];

		result = liblnk_file_set_ascii_codepage(
		          file,
		          codepage,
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
	result = liblnk_file_set_ascii_codepage(
	          NULL,
	          LIBLNK_CODEPAGE_ASCII,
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

	for( index = 0;
	     index < 17;
	     index++ )
	{
		codepage = unsupported_codepages[ index ];

		result = liblnk_file_set_ascii_codepage(
		          file,
		          codepage,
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
	/* Clean up
	 */
	result = liblnk_file_set_ascii_codepage(
	          file,
	          LIBLNK_CODEPAGE_WINDOWS_1252,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the liblnk_file_get_data_flags function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_data_flags(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t data_flags      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_data_flags(
	          file,
	          &data_flags,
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
	result = liblnk_file_get_data_flags(
	          NULL,
	          &data_flags,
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

	result = liblnk_file_get_data_flags(
	          file,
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

/* Tests the liblnk_file_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_data_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	size64_t data_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_data_size(
	          file,
	          &data_size,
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
	result = liblnk_file_get_data_size(
	          NULL,
	          &data_size,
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

	result = liblnk_file_get_data_size(
	          file,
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

/* Tests the liblnk_file_link_refers_to_file function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_link_refers_to_file(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_link_refers_to_file(
	          file,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_link_refers_to_file(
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

/* Tests the liblnk_file_get_file_creation_time function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_file_creation_time(
     liblnk_file_t *file )
{
	libcerror_error_t *error    = NULL;
	uint64_t file_creation_time = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_file_creation_time(
	          file,
	          &file_creation_time,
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
	result = liblnk_file_get_file_creation_time(
	          NULL,
	          &file_creation_time,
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

	result = liblnk_file_get_file_creation_time(
	          file,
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

/* Tests the liblnk_file_get_file_modification_time function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_file_modification_time(
     liblnk_file_t *file )
{
	libcerror_error_t *error        = NULL;
	uint64_t file_modification_time = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_file_modification_time(
	          file,
	          &file_modification_time,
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
	result = liblnk_file_get_file_modification_time(
	          NULL,
	          &file_modification_time,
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

	result = liblnk_file_get_file_modification_time(
	          file,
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

/* Tests the liblnk_file_get_file_access_time function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_file_access_time(
     liblnk_file_t *file )
{
	libcerror_error_t *error  = NULL;
	uint64_t file_access_time = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_file_access_time(
	          file,
	          &file_access_time,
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
	result = liblnk_file_get_file_access_time(
	          NULL,
	          &file_access_time,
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

	result = liblnk_file_get_file_access_time(
	          file,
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

/* Tests the liblnk_file_get_file_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_file_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t file_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_file_size(
	          file,
	          &file_size,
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
	result = liblnk_file_get_file_size(
	          NULL,
	          &file_size,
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

	result = liblnk_file_get_file_size(
	          file,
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

/* Tests the liblnk_file_get_icon_index function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_icon_index(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t icon_index      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_icon_index(
	          file,
	          &icon_index,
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
	result = liblnk_file_get_icon_index(
	          NULL,
	          &icon_index,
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

	result = liblnk_file_get_icon_index(
	          file,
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

/* Tests the liblnk_file_get_show_window_value function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_show_window_value(
     liblnk_file_t *file )
{
	libcerror_error_t *error   = NULL;
	uint32_t show_window_value = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_show_window_value(
	          file,
	          &show_window_value,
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
	result = liblnk_file_get_show_window_value(
	          NULL,
	          &show_window_value,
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

	result = liblnk_file_get_show_window_value(
	          file,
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

/* Tests the liblnk_file_get_hot_key_value function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_hot_key_value(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint16_t hot_key_value   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_hot_key_value(
	          file,
	          &hot_key_value,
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
	result = liblnk_file_get_hot_key_value(
	          NULL,
	          &hot_key_value,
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

	result = liblnk_file_get_hot_key_value(
	          file,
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

/* Tests the liblnk_file_get_file_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_file_attribute_flags(
     liblnk_file_t *file )
{
	libcerror_error_t *error      = NULL;
	uint32_t file_attribute_flags = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_file_attribute_flags(
	          file,
	          &file_attribute_flags,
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
	result = liblnk_file_get_file_attribute_flags(
	          NULL,
	          &file_attribute_flags,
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

	result = liblnk_file_get_file_attribute_flags(
	          file,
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

/* Tests the liblnk_file_get_drive_type function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_drive_type(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t drive_type      = 0;
	int drive_type_is_set    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_drive_type(
	          file,
	          &drive_type,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	drive_type_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_drive_type(
	          NULL,
	          &drive_type,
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

	if( drive_type_is_set != 0 )
	{
		result = liblnk_file_get_drive_type(
		          file,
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

/* Tests the liblnk_file_get_drive_serial_number function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_drive_serial_number(
     liblnk_file_t *file )
{
	libcerror_error_t *error       = NULL;
	uint32_t drive_serial_number   = 0;
	int drive_serial_number_is_set = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_drive_serial_number(
	          file,
	          &drive_serial_number,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	drive_serial_number_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_drive_serial_number(
	          NULL,
	          &drive_serial_number,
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

	if( drive_serial_number_is_set != 0 )
	{
		result = liblnk_file_get_drive_serial_number(
		          file,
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

/* Tests the liblnk_file_get_utf8_volume_label_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_volume_label_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error          = NULL;
	size_t utf8_volume_label_size     = 0;
	int result                        = 0;
	int utf8_volume_label_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_volume_label_size(
	          file,
	          &utf8_volume_label_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_volume_label_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_volume_label_size(
	          NULL,
	          &utf8_volume_label_size,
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

	if( utf8_volume_label_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_volume_label_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_volume_label function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_volume_label(
     liblnk_file_t *file )
{
	uint8_t utf8_volume_label[ 512 ];

	libcerror_error_t *error     = NULL;
	int result                   = 0;
	int utf8_volume_label_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_volume_label(
	          file,
	          utf8_volume_label,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_volume_label_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_volume_label(
	          NULL,
	          utf8_volume_label,
	          512,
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

	if( utf8_volume_label_is_set != 0 )
	{
		result = liblnk_file_get_utf8_volume_label(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_volume_label(
		          file,
		          utf8_volume_label,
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

		result = liblnk_file_get_utf8_volume_label(
		          file,
		          utf8_volume_label,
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

/* Tests the liblnk_file_get_utf16_volume_label_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_volume_label_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error           = NULL;
	size_t utf16_volume_label_size     = 0;
	int result                         = 0;
	int utf16_volume_label_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_volume_label_size(
	          file,
	          &utf16_volume_label_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_volume_label_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_volume_label_size(
	          NULL,
	          &utf16_volume_label_size,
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

	if( utf16_volume_label_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_volume_label_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_volume_label function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_volume_label(
     liblnk_file_t *file )
{
	uint16_t utf16_volume_label[ 512 ];

	libcerror_error_t *error      = NULL;
	int result                    = 0;
	int utf16_volume_label_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_volume_label(
	          file,
	          utf16_volume_label,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_volume_label_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_volume_label(
	          NULL,
	          utf16_volume_label,
	          512,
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

	if( utf16_volume_label_is_set != 0 )
	{
		result = liblnk_file_get_utf16_volume_label(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_volume_label(
		          file,
		          utf16_volume_label,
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

		result = liblnk_file_get_utf16_volume_label(
		          file,
		          utf16_volume_label,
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

/* Tests the liblnk_file_get_utf8_local_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_local_path_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error        = NULL;
	size_t utf8_local_path_size     = 0;
	int result                      = 0;
	int utf8_local_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_local_path_size(
	          file,
	          &utf8_local_path_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_local_path_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_local_path_size(
	          NULL,
	          &utf8_local_path_size,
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

	if( utf8_local_path_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_local_path_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_local_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_local_path(
     liblnk_file_t *file )
{
	uint8_t utf8_local_path[ 512 ];

	libcerror_error_t *error   = NULL;
	int result                 = 0;
	int utf8_local_path_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_local_path(
	          file,
	          utf8_local_path,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_local_path_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_local_path(
	          NULL,
	          utf8_local_path,
	          512,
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

	if( utf8_local_path_is_set != 0 )
	{
		result = liblnk_file_get_utf8_local_path(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_local_path(
		          file,
		          utf8_local_path,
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

		result = liblnk_file_get_utf8_local_path(
		          file,
		          utf8_local_path,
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

/* Tests the liblnk_file_get_utf16_local_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_local_path_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error         = NULL;
	size_t utf16_local_path_size     = 0;
	int result                       = 0;
	int utf16_local_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_local_path_size(
	          file,
	          &utf16_local_path_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_local_path_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_local_path_size(
	          NULL,
	          &utf16_local_path_size,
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

	if( utf16_local_path_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_local_path_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_local_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_local_path(
     liblnk_file_t *file )
{
	uint16_t utf16_local_path[ 512 ];

	libcerror_error_t *error    = NULL;
	int result                  = 0;
	int utf16_local_path_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_local_path(
	          file,
	          utf16_local_path,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_local_path_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_local_path(
	          NULL,
	          utf16_local_path,
	          512,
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

	if( utf16_local_path_is_set != 0 )
	{
		result = liblnk_file_get_utf16_local_path(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_local_path(
		          file,
		          utf16_local_path,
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

		result = liblnk_file_get_utf16_local_path(
		          file,
		          utf16_local_path,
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

/* Tests the liblnk_file_get_utf8_network_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_network_path_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error          = NULL;
	size_t utf8_network_path_size     = 0;
	int result                        = 0;
	int utf8_network_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_network_path_size(
	          file,
	          &utf8_network_path_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_network_path_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_network_path_size(
	          NULL,
	          &utf8_network_path_size,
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

	if( utf8_network_path_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_network_path_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_network_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_network_path(
     liblnk_file_t *file )
{
	uint8_t utf8_network_path[ 512 ];

	libcerror_error_t *error     = NULL;
	int result                   = 0;
	int utf8_network_path_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_network_path(
	          file,
	          utf8_network_path,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_network_path_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_network_path(
	          NULL,
	          utf8_network_path,
	          512,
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

	if( utf8_network_path_is_set != 0 )
	{
		result = liblnk_file_get_utf8_network_path(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_network_path(
		          file,
		          utf8_network_path,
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

		result = liblnk_file_get_utf8_network_path(
		          file,
		          utf8_network_path,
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

/* Tests the liblnk_file_get_utf16_network_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_network_path_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error           = NULL;
	size_t utf16_network_path_size     = 0;
	int result                         = 0;
	int utf16_network_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_network_path_size(
	          file,
	          &utf16_network_path_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_network_path_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_network_path_size(
	          NULL,
	          &utf16_network_path_size,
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

	if( utf16_network_path_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_network_path_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_network_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_network_path(
     liblnk_file_t *file )
{
	uint16_t utf16_network_path[ 512 ];

	libcerror_error_t *error      = NULL;
	int result                    = 0;
	int utf16_network_path_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_network_path(
	          file,
	          utf16_network_path,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_network_path_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_network_path(
	          NULL,
	          utf16_network_path,
	          512,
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

	if( utf16_network_path_is_set != 0 )
	{
		result = liblnk_file_get_utf16_network_path(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_network_path(
		          file,
		          utf16_network_path,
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

		result = liblnk_file_get_utf16_network_path(
		          file,
		          utf16_network_path,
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

/* Tests the liblnk_file_get_utf8_description_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_description_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error         = NULL;
	size_t utf8_description_size     = 0;
	int result                       = 0;
	int utf8_description_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_description_size(
	          file,
	          &utf8_description_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_description_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_description_size(
	          NULL,
	          &utf8_description_size,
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

	if( utf8_description_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_description_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_description function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_description(
     liblnk_file_t *file )
{
	uint8_t utf8_description[ 512 ];

	libcerror_error_t *error    = NULL;
	int result                  = 0;
	int utf8_description_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_description(
	          file,
	          utf8_description,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_description_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_description(
	          NULL,
	          utf8_description,
	          512,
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

	if( utf8_description_is_set != 0 )
	{
		result = liblnk_file_get_utf8_description(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_description(
		          file,
		          utf8_description,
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

		result = liblnk_file_get_utf8_description(
		          file,
		          utf8_description,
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

/* Tests the liblnk_file_get_utf16_description_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_description_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error          = NULL;
	size_t utf16_description_size     = 0;
	int result                        = 0;
	int utf16_description_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_description_size(
	          file,
	          &utf16_description_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_description_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_description_size(
	          NULL,
	          &utf16_description_size,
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

	if( utf16_description_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_description_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_description function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_description(
     liblnk_file_t *file )
{
	uint16_t utf16_description[ 512 ];

	libcerror_error_t *error     = NULL;
	int result                   = 0;
	int utf16_description_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_description(
	          file,
	          utf16_description,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_description_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_description(
	          NULL,
	          utf16_description,
	          512,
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

	if( utf16_description_is_set != 0 )
	{
		result = liblnk_file_get_utf16_description(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_description(
		          file,
		          utf16_description,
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

		result = liblnk_file_get_utf16_description(
		          file,
		          utf16_description,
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

/* Tests the liblnk_file_get_utf8_relative_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_relative_path_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error           = NULL;
	size_t utf8_relative_path_size     = 0;
	int result                         = 0;
	int utf8_relative_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_relative_path_size(
	          file,
	          &utf8_relative_path_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_relative_path_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_relative_path_size(
	          NULL,
	          &utf8_relative_path_size,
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

	if( utf8_relative_path_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_relative_path_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_relative_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_relative_path(
     liblnk_file_t *file )
{
	uint8_t utf8_relative_path[ 512 ];

	libcerror_error_t *error      = NULL;
	int result                    = 0;
	int utf8_relative_path_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_relative_path(
	          file,
	          utf8_relative_path,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_relative_path_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_relative_path(
	          NULL,
	          utf8_relative_path,
	          512,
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

	if( utf8_relative_path_is_set != 0 )
	{
		result = liblnk_file_get_utf8_relative_path(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_relative_path(
		          file,
		          utf8_relative_path,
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

		result = liblnk_file_get_utf8_relative_path(
		          file,
		          utf8_relative_path,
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

/* Tests the liblnk_file_get_utf16_relative_path_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_relative_path_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error            = NULL;
	size_t utf16_relative_path_size     = 0;
	int result                          = 0;
	int utf16_relative_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_relative_path_size(
	          file,
	          &utf16_relative_path_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_relative_path_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_relative_path_size(
	          NULL,
	          &utf16_relative_path_size,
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

	if( utf16_relative_path_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_relative_path_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_relative_path function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_relative_path(
     liblnk_file_t *file )
{
	uint16_t utf16_relative_path[ 512 ];

	libcerror_error_t *error       = NULL;
	int result                     = 0;
	int utf16_relative_path_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_relative_path(
	          file,
	          utf16_relative_path,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_relative_path_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_relative_path(
	          NULL,
	          utf16_relative_path,
	          512,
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

	if( utf16_relative_path_is_set != 0 )
	{
		result = liblnk_file_get_utf16_relative_path(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_relative_path(
		          file,
		          utf16_relative_path,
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

		result = liblnk_file_get_utf16_relative_path(
		          file,
		          utf16_relative_path,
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

/* Tests the liblnk_file_get_utf8_working_directory_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_working_directory_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error               = NULL;
	size_t utf8_working_directory_size     = 0;
	int result                             = 0;
	int utf8_working_directory_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_working_directory_size(
	          file,
	          &utf8_working_directory_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_working_directory_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_working_directory_size(
	          NULL,
	          &utf8_working_directory_size,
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

	if( utf8_working_directory_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_working_directory_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_working_directory function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_working_directory(
     liblnk_file_t *file )
{
	uint8_t utf8_working_directory[ 512 ];

	libcerror_error_t *error          = NULL;
	int result                        = 0;
	int utf8_working_directory_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_working_directory(
	          file,
	          utf8_working_directory,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_working_directory_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_working_directory(
	          NULL,
	          utf8_working_directory,
	          512,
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

	if( utf8_working_directory_is_set != 0 )
	{
		result = liblnk_file_get_utf8_working_directory(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_working_directory(
		          file,
		          utf8_working_directory,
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

		result = liblnk_file_get_utf8_working_directory(
		          file,
		          utf8_working_directory,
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

/* Tests the liblnk_file_get_utf16_working_directory_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_working_directory_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                = NULL;
	size_t utf16_working_directory_size     = 0;
	int result                              = 0;
	int utf16_working_directory_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_working_directory_size(
	          file,
	          &utf16_working_directory_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_working_directory_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_working_directory_size(
	          NULL,
	          &utf16_working_directory_size,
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

	if( utf16_working_directory_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_working_directory_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_working_directory function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_working_directory(
     liblnk_file_t *file )
{
	uint16_t utf16_working_directory[ 512 ];

	libcerror_error_t *error           = NULL;
	int result                         = 0;
	int utf16_working_directory_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_working_directory(
	          file,
	          utf16_working_directory,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_working_directory_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_working_directory(
	          NULL,
	          utf16_working_directory,
	          512,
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

	if( utf16_working_directory_is_set != 0 )
	{
		result = liblnk_file_get_utf16_working_directory(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_working_directory(
		          file,
		          utf16_working_directory,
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

		result = liblnk_file_get_utf16_working_directory(
		          file,
		          utf16_working_directory,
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

/* Tests the liblnk_file_get_utf8_command_line_arguments_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_command_line_arguments_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                    = NULL;
	size_t utf8_command_line_arguments_size     = 0;
	int result                                  = 0;
	int utf8_command_line_arguments_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_command_line_arguments_size(
	          file,
	          &utf8_command_line_arguments_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_command_line_arguments_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_command_line_arguments_size(
	          NULL,
	          &utf8_command_line_arguments_size,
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

	if( utf8_command_line_arguments_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_command_line_arguments_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_command_line_arguments function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_command_line_arguments(
     liblnk_file_t *file )
{
	uint8_t utf8_command_line_arguments[ 512 ];

	libcerror_error_t *error               = NULL;
	int result                             = 0;
	int utf8_command_line_arguments_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_command_line_arguments(
	          file,
	          utf8_command_line_arguments,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_command_line_arguments_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_command_line_arguments(
	          NULL,
	          utf8_command_line_arguments,
	          512,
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

	if( utf8_command_line_arguments_is_set != 0 )
	{
		result = liblnk_file_get_utf8_command_line_arguments(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_command_line_arguments(
		          file,
		          utf8_command_line_arguments,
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

		result = liblnk_file_get_utf8_command_line_arguments(
		          file,
		          utf8_command_line_arguments,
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

/* Tests the liblnk_file_get_utf16_command_line_arguments_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_command_line_arguments_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                     = NULL;
	size_t utf16_command_line_arguments_size     = 0;
	int result                                   = 0;
	int utf16_command_line_arguments_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_command_line_arguments_size(
	          file,
	          &utf16_command_line_arguments_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_command_line_arguments_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_command_line_arguments_size(
	          NULL,
	          &utf16_command_line_arguments_size,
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

	if( utf16_command_line_arguments_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_command_line_arguments_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_command_line_arguments function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_command_line_arguments(
     liblnk_file_t *file )
{
	uint16_t utf16_command_line_arguments[ 512 ];

	libcerror_error_t *error                = NULL;
	int result                              = 0;
	int utf16_command_line_arguments_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_command_line_arguments(
	          file,
	          utf16_command_line_arguments,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_command_line_arguments_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_command_line_arguments(
	          NULL,
	          utf16_command_line_arguments,
	          512,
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

	if( utf16_command_line_arguments_is_set != 0 )
	{
		result = liblnk_file_get_utf16_command_line_arguments(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_command_line_arguments(
		          file,
		          utf16_command_line_arguments,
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

		result = liblnk_file_get_utf16_command_line_arguments(
		          file,
		          utf16_command_line_arguments,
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

/* Tests the liblnk_file_get_utf8_icon_location_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_icon_location_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error           = NULL;
	size_t utf8_icon_location_size     = 0;
	int result                         = 0;
	int utf8_icon_location_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_icon_location_size(
	          file,
	          &utf8_icon_location_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_icon_location_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_icon_location_size(
	          NULL,
	          &utf8_icon_location_size,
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

	if( utf8_icon_location_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_icon_location_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_icon_location function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_icon_location(
     liblnk_file_t *file )
{
	uint8_t utf8_icon_location[ 512 ];

	libcerror_error_t *error      = NULL;
	int result                    = 0;
	int utf8_icon_location_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_icon_location(
	          file,
	          utf8_icon_location,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_icon_location_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_icon_location(
	          NULL,
	          utf8_icon_location,
	          512,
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

	if( utf8_icon_location_is_set != 0 )
	{
		result = liblnk_file_get_utf8_icon_location(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_icon_location(
		          file,
		          utf8_icon_location,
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

		result = liblnk_file_get_utf8_icon_location(
		          file,
		          utf8_icon_location,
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

/* Tests the liblnk_file_get_utf16_icon_location_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_icon_location_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error            = NULL;
	size_t utf16_icon_location_size     = 0;
	int result                          = 0;
	int utf16_icon_location_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_icon_location_size(
	          file,
	          &utf16_icon_location_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_icon_location_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_icon_location_size(
	          NULL,
	          &utf16_icon_location_size,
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

	if( utf16_icon_location_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_icon_location_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_icon_location function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_icon_location(
     liblnk_file_t *file )
{
	uint16_t utf16_icon_location[ 512 ];

	libcerror_error_t *error       = NULL;
	int result                     = 0;
	int utf16_icon_location_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_icon_location(
	          file,
	          utf16_icon_location,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_icon_location_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_icon_location(
	          NULL,
	          utf16_icon_location,
	          512,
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

	if( utf16_icon_location_is_set != 0 )
	{
		result = liblnk_file_get_utf16_icon_location(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_icon_location(
		          file,
		          utf16_icon_location,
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

		result = liblnk_file_get_utf16_icon_location(
		          file,
		          utf16_icon_location,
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

/* Tests the liblnk_file_get_utf8_environment_variables_location_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_environment_variables_location_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                            = NULL;
	size_t utf8_environment_variables_location_size     = 0;
	int result                                          = 0;
	int utf8_environment_variables_location_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_environment_variables_location_size(
	          file,
	          &utf8_environment_variables_location_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_environment_variables_location_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_environment_variables_location_size(
	          NULL,
	          &utf8_environment_variables_location_size,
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

	if( utf8_environment_variables_location_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_environment_variables_location_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_environment_variables_location function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_environment_variables_location(
     liblnk_file_t *file )
{
	uint8_t utf8_environment_variables_location[ 512 ];

	libcerror_error_t *error                       = NULL;
	int result                                     = 0;
	int utf8_environment_variables_location_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_environment_variables_location(
	          file,
	          utf8_environment_variables_location,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_environment_variables_location_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_environment_variables_location(
	          NULL,
	          utf8_environment_variables_location,
	          512,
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

	if( utf8_environment_variables_location_is_set != 0 )
	{
		result = liblnk_file_get_utf8_environment_variables_location(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_environment_variables_location(
		          file,
		          utf8_environment_variables_location,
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

		result = liblnk_file_get_utf8_environment_variables_location(
		          file,
		          utf8_environment_variables_location,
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

/* Tests the liblnk_file_get_utf16_environment_variables_location_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_environment_variables_location_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                             = NULL;
	size_t utf16_environment_variables_location_size     = 0;
	int result                                           = 0;
	int utf16_environment_variables_location_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_environment_variables_location_size(
	          file,
	          &utf16_environment_variables_location_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_environment_variables_location_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_environment_variables_location_size(
	          NULL,
	          &utf16_environment_variables_location_size,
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

	if( utf16_environment_variables_location_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_environment_variables_location_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_environment_variables_location function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_environment_variables_location(
     liblnk_file_t *file )
{
	uint16_t utf16_environment_variables_location[ 512 ];

	libcerror_error_t *error                        = NULL;
	int result                                      = 0;
	int utf16_environment_variables_location_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_environment_variables_location(
	          file,
	          utf16_environment_variables_location,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_environment_variables_location_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_environment_variables_location(
	          NULL,
	          utf16_environment_variables_location,
	          512,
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

	if( utf16_environment_variables_location_is_set != 0 )
	{
		result = liblnk_file_get_utf16_environment_variables_location(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_environment_variables_location(
		          file,
		          utf16_environment_variables_location,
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

		result = liblnk_file_get_utf16_environment_variables_location(
		          file,
		          utf16_environment_variables_location,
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

/* Tests the liblnk_file_get_link_target_identifier_data_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_link_target_identifier_data_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                    = NULL;
	size_t link_target_identifier_data_size     = 0;
	int link_target_identifier_data_size_is_set = 0;
	int result                                  = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_link_target_identifier_data_size(
	          file,
	          &link_target_identifier_data_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	link_target_identifier_data_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_link_target_identifier_data_size(
	          NULL,
	          &link_target_identifier_data_size,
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

	if( link_target_identifier_data_size_is_set != 0 )
	{
		result = liblnk_file_get_link_target_identifier_data_size(
		          file,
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

/* TODO: add tests for liblnk_file_copy_link_target_identifier_data */

/* Tests the liblnk_file_has_distributed_link_tracking_data function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_has_distributed_link_tracking_data(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_has_distributed_link_tracking_data(
	          file,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_has_distributed_link_tracking_data(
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

/* Tests the liblnk_file_get_utf8_machine_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_machine_identifier_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                = NULL;
	size_t utf8_machine_identifier_size     = 0;
	int result                              = 0;
	int utf8_machine_identifier_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_machine_identifier_size(
	          file,
	          &utf8_machine_identifier_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_machine_identifier_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_machine_identifier_size(
	          NULL,
	          &utf8_machine_identifier_size,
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

	if( utf8_machine_identifier_size_is_set != 0 )
	{
		result = liblnk_file_get_utf8_machine_identifier_size(
		          file,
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

/* Tests the liblnk_file_get_utf8_machine_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf8_machine_identifier(
     liblnk_file_t *file )
{
	uint8_t utf8_machine_identifier[ 512 ];

	libcerror_error_t *error           = NULL;
	int result                         = 0;
	int utf8_machine_identifier_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf8_machine_identifier(
	          file,
	          utf8_machine_identifier,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_machine_identifier_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf8_machine_identifier(
	          NULL,
	          utf8_machine_identifier,
	          512,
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

	if( utf8_machine_identifier_is_set != 0 )
	{
		result = liblnk_file_get_utf8_machine_identifier(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf8_machine_identifier(
		          file,
		          utf8_machine_identifier,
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

		result = liblnk_file_get_utf8_machine_identifier(
		          file,
		          utf8_machine_identifier,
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

/* Tests the liblnk_file_get_utf16_machine_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_machine_identifier_size(
     liblnk_file_t *file )
{
	libcerror_error_t *error                 = NULL;
	size_t utf16_machine_identifier_size     = 0;
	int result                               = 0;
	int utf16_machine_identifier_size_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_machine_identifier_size(
	          file,
	          &utf16_machine_identifier_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_machine_identifier_size_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_machine_identifier_size(
	          NULL,
	          &utf16_machine_identifier_size,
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

	if( utf16_machine_identifier_size_is_set != 0 )
	{
		result = liblnk_file_get_utf16_machine_identifier_size(
		          file,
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

/* Tests the liblnk_file_get_utf16_machine_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_utf16_machine_identifier(
     liblnk_file_t *file )
{
	uint16_t utf16_machine_identifier[ 512 ];

	libcerror_error_t *error            = NULL;
	int result                          = 0;
	int utf16_machine_identifier_is_set = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_utf16_machine_identifier(
	          file,
	          utf16_machine_identifier,
	          512,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_machine_identifier_is_set = result;

	/* Test error cases
	 */
	result = liblnk_file_get_utf16_machine_identifier(
	          NULL,
	          utf16_machine_identifier,
	          512,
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

	if( utf16_machine_identifier_is_set != 0 )
	{
		result = liblnk_file_get_utf16_machine_identifier(
		          file,
		          NULL,
		          512,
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

		result = liblnk_file_get_utf16_machine_identifier(
		          file,
		          utf16_machine_identifier,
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

		result = liblnk_file_get_utf16_machine_identifier(
		          file,
		          utf16_machine_identifier,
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

/* Tests the liblnk_file_get_droid_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_droid_volume_identifier(
     liblnk_file_t *file )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_droid_volume_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_get_droid_volume_identifier(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the liblnk_file_get_droid_file_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_droid_file_identifier(
     liblnk_file_t *file )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_droid_file_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_get_droid_file_identifier(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the liblnk_file_get_birth_droid_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_birth_droid_volume_identifier(
     liblnk_file_t *file )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_birth_droid_volume_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_get_birth_droid_volume_identifier(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the liblnk_file_get_birth_droid_file_identifier function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_birth_droid_file_identifier(
     liblnk_file_t *file )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_birth_droid_file_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_get_birth_droid_file_identifier(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Helper to write a Unicode (UTF-16LE) counted data string
 * Returns the number of bytes written
 */
size_t lnk_test_file_write_unicode_data_string(
        uint8_t *destination,
        const char *source )
{
	size_t character_index = 0;
	size_t string_length   = 0;

	string_length = narrow_string_length(
	                 source );

	byte_stream_copy_from_uint16_little_endian(
	 destination,
	 (uint16_t) string_length );

	for( character_index = 0;
	     character_index < string_length;
	     character_index++ )
	{
		destination[ 2 + ( character_index * 2 ) ]     = (uint8_t) source[ character_index ];
		destination[ 2 + ( character_index * 2 ) + 1 ] = 0;
	}
	return( 2 + ( string_length * 2 ) );
}

/* Helper to write a 788-byte strings extra data block
 * Returns the number of bytes written
 */
size_t lnk_test_file_write_strings_data_block(
        uint8_t *destination,
        uint32_t signature,
        const char *string )
{
	size_t character_index = 0;
	size_t string_length   = 0;

	string_length = narrow_string_length(
	                 string );

	memory_set(
	 destination,
	 0,
	 788 );

	byte_stream_copy_from_uint32_little_endian(
	 &( destination[ 0 ] ),
	 788UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( destination[ 4 ] ),
	 signature );

	memory_copy(
	 &( destination[ 8 ] ),
	 string,
	 string_length );

	for( character_index = 0;
	     character_index < string_length;
	     character_index++ )
	{
		destination[ 268 + ( character_index * 2 ) ]     = (uint8_t) string[ character_index ];
		destination[ 268 + ( character_index * 2 ) + 1 ] = 0;
	}
	return( 788 );
}

/* Builds a comprehensive synthetic LNK file covering all sections and extra data blocks
 * Returns the total byte size
 */
size_t lnk_test_file_build_full_lnk(
        uint8_t *data )
{
	static const uint8_t class_identifier[ 16 ] = {
		0x01, 0x14, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 };

	size_t common_path_offset               = 0;
	size_t data_offset                      = 0;
	size_t local_path_offset                = 0;
	size_t location_information_offset      = 0;
	size_t network_share_information_offset = 0;
	size_t volume_information_offset        = 0;
	uint32_t data_flags                     = 0;

	memory_set(
	 data,
	 0,
	 4096 );

	/* 76-byte file header
	 */
	data_flags = LIBLNK_DATA_FLAG_HAS_LINK_TARGET_IDENTIFIER
	           | LIBLNK_DATA_FLAG_HAS_LOCATION_INFORMATION
	           | LIBLNK_DATA_FLAG_HAS_DESCRIPTION_STRING
	           | LIBLNK_DATA_FLAG_HAS_RELATIVE_PATH_STRING
	           | LIBLNK_DATA_FLAG_HAS_WORKING_DIRECTORY_STRING
	           | LIBLNK_DATA_FLAG_HAS_COMMAND_LINE_ARGUMENTS_STRING
	           | LIBLNK_DATA_FLAG_HAS_ICON_LOCATION_STRING
	           | LIBLNK_DATA_FLAG_IS_UNICODE
	           | LIBLNK_DATA_FLAG_HAS_ENVIRONMENT_VARIABLES_LOCATION_BLOCK
	           | LIBLNK_DATA_FLAG_HAS_ICON_LOCATION_BLOCK
	           | LIBLNK_DATA_FLAG_HAS_DARWIN_IDENTIFIER
	           | LIBLNK_DATA_FLAG_HAS_METADATA_PROPERTY_STORE_DATA_BLOCK;

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 76UL );

	memory_copy(
	 &( data[ 4 ] ),
	 class_identifier,
	 16 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 data_flags );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 0x00000020UL );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 28 ] ),
	 0x01d0000000000001ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 36 ] ),
	 0x01d0000000000002ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 44 ] ),
	 0x01d0000000000003ULL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 52 ] ),
	 12345UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 56 ] ),
	 2UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 60 ] ),
	 1UL );

	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 64 ] ),
	 0x0341 );

	data_offset = 76;

	/* Link target identifier
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ data_offset ] ),
	 6 );

	data[ data_offset + 2 ] = 0x04;
	data[ data_offset + 3 ] = 0x00;
	data[ data_offset + 4 ] = 0x1f;
	data[ data_offset + 5 ] = 0x50;
	data[ data_offset + 6 ] = 0x00;
	data[ data_offset + 7 ] = 0x00;

	data_offset += 8;

	/* Location information (4-byte total size + 32-byte header space)
	 */
	location_information_offset = data_offset;
	data_offset                += 36;

	/* Volume information
	 */
	volume_information_offset = data_offset - location_information_offset;

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 22UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 4 ] ),
	 LIBLNK_DRIVE_TYPE_FIXED );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 8 ] ),
	 0x11223344UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 12 ] ),
	 16UL );

	memory_copy(
	 &( data[ data_offset + 16 ] ),
	 "OSVOL",
	 6 );

	data_offset += 22;

	/* Local path
	 */
	local_path_offset = data_offset - location_information_offset;

	memory_copy(
	 &( data[ data_offset ] ),
	 "C:\\Target",
	 10 );

	data_offset += 10;

	/* Network share information
	 */
	network_share_information_offset = data_offset - location_information_offset;

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 33UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 4 ] ),
	 0x00000002UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 8 ] ),
	 20UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 12 ] ),
	 30UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 16 ] ),
	 0x00020000UL );

	memory_copy(
	 &( data[ data_offset + 20 ] ),
	 "\\\\srv\\shr",
	 10 );

	memory_copy(
	 &( data[ data_offset + 30 ] ),
	 "Z:",
	 3 );

	data_offset += 33;

	/* Common path
	 */
	common_path_offset = data_offset - location_information_offset;

	memory_copy(
	 &( data[ data_offset ] ),
	 "app.exe",
	 8 );

	data_offset += 8;

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ location_information_offset ] ),
	 (uint32_t) ( data_offset - location_information_offset ) );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ location_information_offset + 4 ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ location_information_offset + 8 ] ),
	 LIBLNK_LOCATION_FLAG_HAS_VOLUME_INFORMATION | LIBLNK_LOCATION_FLAG_HAS_NETWORK_SHARE_INFORMATION );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ location_information_offset + 12 ] ),
	 (uint32_t) volume_information_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ location_information_offset + 16 ] ),
	 (uint32_t) local_path_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ location_information_offset + 20 ] ),
	 (uint32_t) network_share_information_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ location_information_offset + 24 ] ),
	 (uint32_t) common_path_offset );

	/* Data strings (Unicode)
	 */
	data_offset += lnk_test_file_write_unicode_data_string(
	                &( data[ data_offset ] ),
	                "Test Description" );

	data_offset += lnk_test_file_write_unicode_data_string(
	                &( data[ data_offset ] ),
	                ".\\app.exe" );

	data_offset += lnk_test_file_write_unicode_data_string(
	                &( data[ data_offset ] ),
	                "C:\\Target" );

	data_offset += lnk_test_file_write_unicode_data_string(
	                &( data[ data_offset ] ),
	                "--arg1" );

	data_offset += lnk_test_file_write_unicode_data_string(
	                &( data[ data_offset ] ),
	                "C:\\icon.ico" );

	/* Extra data blocks: environment variables location (0xa0000001)
	 */
	data_offset += lnk_test_file_write_strings_data_block(
	                &( data[ data_offset ] ),
	                LIBLNK_DATA_BLOCK_SIGNATURE_ENVIRONMENT_VARIABLES_LOCATION,
	                "%SystemRoot%\\app.exe" );

	/* Distributed link tracker properties (0xa0000003, 96 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 96UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 4 ] ),
	 LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 8 ] ),
	 88UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 12 ] ),
	 0UL );

	memory_copy(
	 &( data[ data_offset + 16 ] ),
	 "testhost",
	 9 );

	memory_set(
	 &( data[ data_offset + 32 ] ),
	 0x11,
	 16 );

	memory_set(
	 &( data[ data_offset + 48 ] ),
	 0x22,
	 16 );

	memory_set(
	 &( data[ data_offset + 64 ] ),
	 0x33,
	 16 );

	memory_set(
	 &( data[ data_offset + 80 ] ),
	 0x44,
	 16 );

	data_offset += 96;

	/* Special folder location (0xa0000005, 16 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 16UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 4 ] ),
	 LIBLNK_DATA_BLOCK_SIGNATURE_SPECIAL_FOLDER_LOCATION );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 8 ] ),
	 0x00000024UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 12 ] ),
	 0x00000000UL );

	data_offset += 16;

	/* Darwin properties (0xa0000006, 788 bytes)
	 */
	data_offset += lnk_test_file_write_strings_data_block(
	                &( data[ data_offset ] ),
	                LIBLNK_DATA_BLOCK_SIGNATURE_DARWIN_PROPERTIES,
	                "DarwinApp" );

	/* Icon location block (0xa0000007, 788 bytes)
	 */
	data_offset += lnk_test_file_write_strings_data_block(
	                &( data[ data_offset ] ),
	                LIBLNK_DATA_BLOCK_SIGNATURE_ICON_LOCATION,
	                "%SystemRoot%\\icon.ico" );

	/* Known folder location (0xa000000b, 28 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 28UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 4 ] ),
	 LIBLNK_DATA_BLOCK_SIGNATURE_KNOWN_FOLDER_LOCATION );

	memory_set(
	 &( data[ data_offset + 8 ] ),
	 0x55,
	 16 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 24 ] ),
	 0x00000000UL );

	data_offset += 28;

	/* Metadata property store (0xa0000009, 16 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 16UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 4 ] ),
	 LIBLNK_DATA_BLOCK_SIGNATURE_METADATA_PROPERTY_STORE );

	data_offset += 16;

	/* Unknown data block signature (0xa0000099, 12 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 12UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset + 4 ] ),
	 0xa0000099UL );

	data_offset += 12;

	/* Terminal 4-byte block (size == 0)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ data_offset ] ),
	 0UL );

	data_offset += 4;

	return( data_offset );
}

/* Tests the liblnk_file_is_corrupted function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_is_corrupted(
     liblnk_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_is_corrupted(
	          file,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = liblnk_file_is_corrupted(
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

/* Tests the liblnk_file_copy_link_target_identifier_data function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_copy_link_target_identifier_data(
     liblnk_file_t *file )
{
	uint8_t data[ 256 ];

	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_link_target_identifier_data_size(
	          file,
	          &data_size,
	          &error );

	LNK_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( ( result == 1 )
	 && ( data_size <= 256 ) )
	{
		result = liblnk_file_copy_link_target_identifier_data(
		          file,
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

		if( data_size > 1 )
		{
			result = liblnk_file_copy_link_target_identifier_data(
			          file,
			          data,
			          1,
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
	}
	/* Test error cases
	 */
	result = liblnk_file_copy_link_target_identifier_data(
	          NULL,
	          data,
	          256,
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

	result = liblnk_file_copy_link_target_identifier_data(
	          file,
	          NULL,
	          256,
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

	result = liblnk_file_copy_link_target_identifier_data(
	          file,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the liblnk_file_get_number_of_data_blocks function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_number_of_data_blocks(
     liblnk_file_t *file )
{
	libcerror_error_t *error  = NULL;
	int number_of_data_blocks = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_number_of_data_blocks(
	          file,
	          &number_of_data_blocks,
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
	result = liblnk_file_get_number_of_data_blocks(
	          NULL,
	          &number_of_data_blocks,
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

	result = liblnk_file_get_number_of_data_blocks(
	          file,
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

/* Tests the liblnk_file_get_data_block_by_index function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_get_data_block_by_index(
     liblnk_file_t *file )
{
	libcerror_error_t *error        = NULL;
	liblnk_data_block_t *data_block = NULL;
	int data_block_index            = 0;
	int number_of_data_blocks       = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = liblnk_file_get_number_of_data_blocks(
	          file,
	          &number_of_data_blocks,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_block_index = 0;
	     data_block_index < number_of_data_blocks;
	     data_block_index++ )
	{
		result = liblnk_file_get_data_block_by_index(
		          file,
		          data_block_index,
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

		result = liblnk_data_block_free(
		          &data_block,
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
	/* Test error cases
	 */
	result = liblnk_file_get_data_block_by_index(
	          NULL,
	          0,
	          &data_block,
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

	result = liblnk_file_get_data_block_by_index(
	          file,
	          -1,
	          &data_block,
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

	result = liblnk_file_get_data_block_by_index(
	          file,
	          number_of_data_blocks + 5,
	          &data_block,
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
	if( data_block != NULL )
	{
		liblnk_data_block_free(
		 &data_block,
		 NULL );
	}
	return( 0 );
}

/* Tests minimal and corrupted standalone LNK files
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_open_read_empty(
     void )
{
	static const uint8_t class_identifier[ 16 ] = {
		0x01, 0x14, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 };

	uint8_t data[ 256 ];
	uint8_t guid_data[ 16 ];
	uint8_t utf8_string[ 32 ];
	uint16_t utf16_string[ 32 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	liblnk_file_t *file              = NULL;
	size_t string_size               = 0;
	size64_t data_size               = 0;
	uint64_t value_64bit             = 0;
	uint32_t value_32bit             = 0;
	uint16_t value_16bit             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memory_set(
	 data,
	 0,
	 256 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0 ] ),
	 76UL );

	memory_copy(
	 &( data[ 4 ] ),
	 class_identifier,
	 16 );

	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          76,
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

	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test getters on unopened file
	 */
	result = liblnk_file_get_data_flags(
	          file,
	          &value_32bit,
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

	result = liblnk_file_link_refers_to_file(
	          file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_file_creation_time(
	          file,
	          &value_64bit,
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

	result = liblnk_file_get_file_modification_time(
	          file,
	          &value_64bit,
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

	result = liblnk_file_get_file_access_time(
	          file,
	          &value_64bit,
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

	result = liblnk_file_get_file_size(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_icon_index(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_show_window_value(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_hot_key_value(
	          file,
	          &value_16bit,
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

	result = liblnk_file_get_file_attribute_flags(
	          file,
	          &value_32bit,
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

	/* Open minimal ASCII LNK
	 */
	result = liblnk_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBLNK_OPEN_READ,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_is_corrupted(
	          file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_data_size(
	          file,
	          &data_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (size64_t) 76 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_link_refers_to_file(
	          file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test optional getters when absent
	 */
	result = liblnk_file_get_drive_type(
	          file,
	          &value_32bit,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_drive_serial_number(
	          file,
	          &value_32bit,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_volume_label_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_volume_label(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_volume_label_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_volume_label(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_local_path_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_local_path(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_local_path_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_local_path(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_network_path_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_network_path(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_network_path_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_network_path(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_description_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_description(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_description_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_description(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_relative_path_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_relative_path(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_relative_path_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_relative_path(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_working_directory_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_working_directory(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_working_directory_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_working_directory(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_command_line_arguments_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_command_line_arguments(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_command_line_arguments_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_command_line_arguments(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_icon_location_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_icon_location(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_icon_location_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_icon_location(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_environment_variables_location_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_environment_variables_location(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_environment_variables_location_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_environment_variables_location(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_link_target_identifier_data_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_copy_link_target_identifier_data(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_has_distributed_link_tracking_data(
	          file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_machine_identifier_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf8_machine_identifier(
	          file,
	          utf8_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_machine_identifier_size(
	          file,
	          &string_size,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_utf16_machine_identifier(
	          file,
	          utf16_string,
	          32,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_droid_volume_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_droid_file_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_birth_droid_volume_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_get_birth_droid_file_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_close(
	          file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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

	/* Test corrupted extra data block (size exceeds file size)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 76 ] ),
	 1000UL );

	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          80,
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

	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBLNK_OPEN_READ,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_is_corrupted(
	          file,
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
	result = liblnk_file_close(
	          file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

/* Tests the liblnk_internal_file_open_read function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_internal_file_open_read(
     void )
{
	static const uint8_t class_identifier[ 16 ] = {
		0x01, 0x14, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 };

	uint32_t data_flags_values[ 7 ] = {
		LIBLNK_DATA_FLAG_HAS_LINK_TARGET_IDENTIFIER,
		LIBLNK_DATA_FLAG_HAS_LOCATION_INFORMATION,
		LIBLNK_DATA_FLAG_HAS_DESCRIPTION_STRING,
		LIBLNK_DATA_FLAG_HAS_RELATIVE_PATH_STRING,
		LIBLNK_DATA_FLAG_HAS_WORKING_DIRECTORY_STRING,
		LIBLNK_DATA_FLAG_HAS_COMMAND_LINE_ARGUMENTS_STRING,
		LIBLNK_DATA_FLAG_HAS_ICON_LOCATION_STRING };

	uint8_t data[ 80 ];

	libbfio_handle_t *file_io_handle      = NULL;
	libcerror_error_t *error              = NULL;
	liblnk_file_t *file                   = NULL;
	liblnk_internal_file_t *internal_file = NULL;
	int test_index                        = 0;
	int result                            = 0;

	/* Test error cases
	 */
	result = liblnk_internal_file_open_read(
	          NULL,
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

	/* Test already-set field checks
	 */
	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_file = (liblnk_internal_file_t *) file;

	internal_file->file_information = (liblnk_file_header_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->file_information = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->link_target_identifier = (liblnk_link_target_identifier_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->link_target_identifier = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->location_information = (liblnk_location_information_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->location_information = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->description = (liblnk_data_string_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->description = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->relative_path = (liblnk_data_string_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->relative_path = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->working_directory = (liblnk_data_string_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->working_directory = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->command_line_arguments = (liblnk_data_string_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->command_line_arguments = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->icon_location = (liblnk_data_string_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->icon_location = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->special_folder_location = (liblnk_special_folder_location_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->special_folder_location = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->known_folder_location = (liblnk_known_folder_location_t *) 0x1;

	result = liblnk_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->known_folder_location = NULL;

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases where section data is truncated at end of header
	 */
	for( test_index = 0;
	     test_index < 7;
	     test_index++ )
	{
		memory_set(
		 data,
		 0,
		 80 );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ 0 ] ),
		 76UL );

		memory_copy(
		 &( data[ 4 ] ),
		 class_identifier,
		 16 );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ 20 ] ),
		 data_flags_values[ test_index ] );

		result = lnk_test_open_file_io_handle(
		          &file_io_handle,
		          data,
		          76,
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

		result = liblnk_file_initialize(
		          &file,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = liblnk_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBLNK_OPEN_READ,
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

		result = liblnk_file_free(
		          &file,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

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
	}
	/* Test error case where file header is truncated
	 */
	result = lnk_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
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

	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = liblnk_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBLNK_OPEN_READ,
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

	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the liblnk_internal_file_read_extra_data_blocks function
 * Returns 1 if successful or 0 if not
 */
int lnk_test_internal_file_read_extra_data_blocks(
     void )
{
	static const uint8_t class_identifier[ 16 ] = {
		0x01, 0x14, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 };

	uint32_t data_block_signatures[ 6 ] = {
		LIBLNK_DATA_BLOCK_SIGNATURE_ENVIRONMENT_VARIABLES_LOCATION,
		LIBLNK_DATA_BLOCK_SIGNATURE_DISTRIBUTED_LINK_TRACKER_PROPERTIES,
		LIBLNK_DATA_BLOCK_SIGNATURE_SPECIAL_FOLDER_LOCATION,
		LIBLNK_DATA_BLOCK_SIGNATURE_DARWIN_PROPERTIES,
		LIBLNK_DATA_BLOCK_SIGNATURE_ICON_LOCATION,
		LIBLNK_DATA_BLOCK_SIGNATURE_KNOWN_FOLDER_LOCATION };

	uint8_t data[ 96 ];

	libbfio_handle_t *file_io_handle      = NULL;
	libcerror_error_t *error              = NULL;
	liblnk_file_t *file                   = NULL;
	liblnk_internal_file_t *internal_file = NULL;
	ssize_t read_count                    = 0;
	int test_index                        = 0;
	int result                            = 0;

	/* Test error cases
	 */
	read_count = liblnk_internal_file_read_extra_data_blocks(
	              NULL,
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

	/* Test error case where file_information is missing
	 */
	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_file = (liblnk_internal_file_t *) file;

	read_count = liblnk_internal_file_read_extra_data_blocks(
	              internal_file,
	              NULL,
	              76,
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

	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases where extra data block payload is too small for its signature
	 */
	for( test_index = 0;
	     test_index < 6;
	     test_index++ )
	{
		memory_set(
		 data,
		 0,
		 96 );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ 0 ] ),
		 76UL );

		memory_copy(
		 &( data[ 4 ] ),
		 class_identifier,
		 16 );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ 76 ] ),
		 8UL );

		byte_stream_copy_from_uint32_little_endian(
		 &( data[ 80 ] ),
		 data_block_signatures[ test_index ] );

		result = lnk_test_open_file_io_handle(
		          &file_io_handle,
		          data,
		          84,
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

		result = liblnk_file_initialize(
		          &file,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = liblnk_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBLNK_OPEN_READ,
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

		result = liblnk_file_free(
		          &file,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests file API error paths when internal io_handle is missing
 * Returns 1 if successful or 0 if not
 */
int lnk_test_file_missing_io_handle(
     void )
{
	uint8_t utf8_string[ 32 ];
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error              = NULL;
	liblnk_file_t *file                   = NULL;
	liblnk_internal_file_t *internal_file = NULL;
	liblnk_io_handle_t *saved_io_handle   = NULL;
	size_t string_size                    = 0;
	ssize_t read_count                    = 0;
	uint64_t value_64bit                  = 0;
	uint32_t value_32bit                  = 0;
	uint16_t value_16bit                  = 0;
	int codepage                          = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = liblnk_file_initialize(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	LNK_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_file            = (liblnk_internal_file_t *) file;
	saved_io_handle          = internal_file->io_handle;
	internal_file->io_handle = NULL;

	/* Test error cases
	 */
	result = liblnk_file_signal_abort(
	          file,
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

	result = liblnk_internal_file_open_read(
	          internal_file,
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

	read_count = liblnk_internal_file_read_extra_data_blocks(
	              internal_file,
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

	result = liblnk_file_get_ascii_codepage(
	          file,
	          &codepage,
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

	result = liblnk_file_set_ascii_codepage(
	          file,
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

	result = liblnk_file_is_corrupted(
	          file,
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

	result = liblnk_file_get_data_flags(
	          file,
	          &value_32bit,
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

	result = liblnk_file_link_refers_to_file(
	          file,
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

	result = liblnk_file_get_file_creation_time(
	          file,
	          &value_64bit,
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

	result = liblnk_file_get_file_modification_time(
	          file,
	          &value_64bit,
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

	result = liblnk_file_get_file_access_time(
	          file,
	          &value_64bit,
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

	result = liblnk_file_get_file_size(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_icon_index(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_show_window_value(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_hot_key_value(
	          file,
	          &value_16bit,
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

	result = liblnk_file_get_file_attribute_flags(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_drive_type(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_drive_serial_number(
	          file,
	          &value_32bit,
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

	result = liblnk_file_get_utf8_volume_label_size(
	          file,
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

	result = liblnk_file_get_utf8_volume_label(
	          file,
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

	result = liblnk_file_get_utf16_volume_label_size(
	          file,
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

	result = liblnk_file_get_utf16_volume_label(
	          file,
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

	result = liblnk_file_get_utf8_local_path_size(
	          file,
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

	result = liblnk_file_get_utf8_local_path(
	          file,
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

	result = liblnk_file_get_utf16_local_path_size(
	          file,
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

	result = liblnk_file_get_utf16_local_path(
	          file,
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

	result = liblnk_file_get_utf8_network_path_size(
	          file,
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

	result = liblnk_file_get_utf8_network_path(
	          file,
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

	result = liblnk_file_get_utf16_network_path_size(
	          file,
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

	result = liblnk_file_get_utf16_network_path(
	          file,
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

	result = liblnk_file_get_utf8_description_size(
	          file,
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

	result = liblnk_file_get_utf8_description(
	          file,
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

	result = liblnk_file_get_utf16_description_size(
	          file,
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

	result = liblnk_file_get_utf16_description(
	          file,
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

	result = liblnk_file_get_utf8_relative_path_size(
	          file,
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

	result = liblnk_file_get_utf8_relative_path(
	          file,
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

	result = liblnk_file_get_utf16_relative_path_size(
	          file,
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

	result = liblnk_file_get_utf16_relative_path(
	          file,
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

	result = liblnk_file_get_utf8_working_directory_size(
	          file,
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

	result = liblnk_file_get_utf8_working_directory(
	          file,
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

	result = liblnk_file_get_utf16_working_directory_size(
	          file,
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

	result = liblnk_file_get_utf16_working_directory(
	          file,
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

	result = liblnk_file_get_utf8_command_line_arguments_size(
	          file,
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

	result = liblnk_file_get_utf8_command_line_arguments(
	          file,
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

	result = liblnk_file_get_utf16_command_line_arguments_size(
	          file,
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

	result = liblnk_file_get_utf16_command_line_arguments(
	          file,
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

	result = liblnk_file_get_utf8_icon_location_size(
	          file,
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

	result = liblnk_file_get_utf8_icon_location(
	          file,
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

	result = liblnk_file_get_utf16_icon_location_size(
	          file,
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

	result = liblnk_file_get_utf16_icon_location(
	          file,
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

	result = liblnk_file_get_link_target_identifier_data_size(
	          file,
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

	result = liblnk_file_copy_link_target_identifier_data(
	          file,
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

	/* Clean up
	 */
	internal_file->io_handle = saved_io_handle;
	saved_io_handle          = NULL;

	result = liblnk_file_free(
	          &file,
	          &error );

	LNK_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LNK_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( ( internal_file != NULL )
	 && ( saved_io_handle != NULL ) )
	{
		internal_file->io_handle = saved_io_handle;
	}
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	uint8_t synthetic_lnk_data[ 4096 ];

	FILE *file_stream                = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	liblnk_file_t *file              = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t data_size                 = 0;
	size_t string_length             = 0;
	int created_temp_file            = 0;
	int result                       = 0;

	while( ( option = lnk_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( LNK_TEST_FILE_VERBOSE )
	liblnk_notify_set_verbose(
	 1 );
	liblnk_notify_set_stream(
	 stderr,
	 NULL );
#endif

	LNK_TEST_RUN(
	 "liblnk_file_initialize",
	 lnk_test_file_initialize );

	LNK_TEST_RUN(
	 "liblnk_file_free",
	 lnk_test_file_free );

	LNK_TEST_RUN(
	 "liblnk_file_open_read_empty",
	 lnk_test_file_open_read_empty );

#if defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT )

	LNK_TEST_RUN(
	 "liblnk_internal_file_open_read",
	 lnk_test_internal_file_open_read );

	LNK_TEST_RUN(
	 "liblnk_internal_file_read_extra_data_blocks",
	 lnk_test_internal_file_read_extra_data_blocks );

	LNK_TEST_RUN(
	 "liblnk_file_missing_io_handle",
	 lnk_test_file_missing_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBLNK_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source == NULL )
	{
		data_size = lnk_test_file_build_full_lnk(
		             synthetic_lnk_data );

		file_stream = file_stream_open(
		               "tmp_lnk_test_file.tmp",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		LNK_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		created_temp_file = 1;

		file_stream_write(
		 file_stream,
		 synthetic_lnk_data,
		 data_size );

		file_stream_close(
		 file_stream );

		file_stream = NULL;
		source      = _SYSTEM_STRING( "tmp_lnk_test_file.tmp" );
	}
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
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

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        LNK_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = liblnk_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		LNK_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_open",
		 lnk_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_open_wide",
		 lnk_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_open_file_io_handle",
		 lnk_test_file_open_file_io_handle,
		 source );

		LNK_TEST_RUN(
		 "liblnk_file_close",
		 lnk_test_file_close );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_open_close",
		 lnk_test_file_open_close,
		 source );

		/* Initialize file for tests
		 */
		result = lnk_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_signal_abort",
		 lnk_test_file_signal_abort,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_ascii_codepage",
		 lnk_test_file_get_ascii_codepage,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_set_ascii_codepage",
		 lnk_test_file_set_ascii_codepage,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_is_corrupted",
		 lnk_test_file_is_corrupted,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_data_flags",
		 lnk_test_file_get_data_flags,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_data_size",
		 lnk_test_file_get_data_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_link_refers_to_file",
		 lnk_test_file_link_refers_to_file,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_file_creation_time",
		 lnk_test_file_get_file_creation_time,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_file_modification_time",
		 lnk_test_file_get_file_modification_time,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_file_access_time",
		 lnk_test_file_get_file_access_time,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_file_size",
		 lnk_test_file_get_file_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_icon_index",
		 lnk_test_file_get_icon_index,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_show_window_value",
		 lnk_test_file_get_show_window_value,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_hot_key_value",
		 lnk_test_file_get_hot_key_value,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_file_attribute_flags",
		 lnk_test_file_get_file_attribute_flags,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_drive_type",
		 lnk_test_file_get_drive_type,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_drive_serial_number",
		 lnk_test_file_get_drive_serial_number,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_volume_label_size",
		 lnk_test_file_get_utf8_volume_label_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_volume_label",
		 lnk_test_file_get_utf8_volume_label,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_volume_label_size",
		 lnk_test_file_get_utf16_volume_label_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_volume_label",
		 lnk_test_file_get_utf16_volume_label,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_local_path_size",
		 lnk_test_file_get_utf8_local_path_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_local_path",
		 lnk_test_file_get_utf8_local_path,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_local_path_size",
		 lnk_test_file_get_utf16_local_path_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_local_path",
		 lnk_test_file_get_utf16_local_path,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_network_path_size",
		 lnk_test_file_get_utf8_network_path_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_network_path",
		 lnk_test_file_get_utf8_network_path,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_network_path_size",
		 lnk_test_file_get_utf16_network_path_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_network_path",
		 lnk_test_file_get_utf16_network_path,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_description_size",
		 lnk_test_file_get_utf8_description_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_description",
		 lnk_test_file_get_utf8_description,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_description_size",
		 lnk_test_file_get_utf16_description_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_description",
		 lnk_test_file_get_utf16_description,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_relative_path_size",
		 lnk_test_file_get_utf8_relative_path_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_relative_path",
		 lnk_test_file_get_utf8_relative_path,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_relative_path_size",
		 lnk_test_file_get_utf16_relative_path_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_relative_path",
		 lnk_test_file_get_utf16_relative_path,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_working_directory_size",
		 lnk_test_file_get_utf8_working_directory_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_working_directory",
		 lnk_test_file_get_utf8_working_directory,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_working_directory_size",
		 lnk_test_file_get_utf16_working_directory_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_working_directory",
		 lnk_test_file_get_utf16_working_directory,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_command_line_arguments_size",
		 lnk_test_file_get_utf8_command_line_arguments_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_command_line_arguments",
		 lnk_test_file_get_utf8_command_line_arguments,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_command_line_arguments_size",
		 lnk_test_file_get_utf16_command_line_arguments_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_command_line_arguments",
		 lnk_test_file_get_utf16_command_line_arguments,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_icon_location_size",
		 lnk_test_file_get_utf8_icon_location_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_icon_location",
		 lnk_test_file_get_utf8_icon_location,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_icon_location_size",
		 lnk_test_file_get_utf16_icon_location_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_icon_location",
		 lnk_test_file_get_utf16_icon_location,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_environment_variables_location_size",
		 lnk_test_file_get_utf8_environment_variables_location_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_environment_variables_location",
		 lnk_test_file_get_utf8_environment_variables_location,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_environment_variables_location_size",
		 lnk_test_file_get_utf16_environment_variables_location_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_environment_variables_location",
		 lnk_test_file_get_utf16_environment_variables_location,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_link_target_identifier_data_size",
		 lnk_test_file_get_link_target_identifier_data_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_copy_link_target_identifier_data",
		 lnk_test_file_copy_link_target_identifier_data,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_has_distributed_link_tracking_data",
		 lnk_test_file_has_distributed_link_tracking_data,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_machine_identifier_size",
		 lnk_test_file_get_utf8_machine_identifier_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf8_machine_identifier",
		 lnk_test_file_get_utf8_machine_identifier,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_machine_identifier_size",
		 lnk_test_file_get_utf16_machine_identifier_size,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_utf16_machine_identifier",
		 lnk_test_file_get_utf16_machine_identifier,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_droid_volume_identifier",
		 lnk_test_file_get_droid_volume_identifier,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_droid_file_identifier",
		 lnk_test_file_get_droid_file_identifier,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_birth_droid_volume_identifier",
		 lnk_test_file_get_birth_droid_volume_identifier,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_birth_droid_file_identifier",
		 lnk_test_file_get_birth_droid_file_identifier,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_number_of_data_blocks",
		 lnk_test_file_get_number_of_data_blocks,
		 file );

		LNK_TEST_RUN_WITH_ARGS(
		 "liblnk_file_get_data_block_by_index",
		 lnk_test_file_get_data_block_by_index,
		 file );

		/* Clean up
		 */
		result = lnk_test_file_close_source(
		          &file,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		LNK_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		LNK_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		LNK_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LNK_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        LNK_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	if( created_temp_file != 0 )
	{
		remove(
		 "tmp_lnk_test_file.tmp" );
	}
	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( file != NULL )
	{
		liblnk_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( created_temp_file != 0 )
	{
		remove(
		 "tmp_lnk_test_file.tmp" );
	}
	return( EXIT_FAILURE );
}

