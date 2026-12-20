/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <stdint.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVSTRUTILS_H
#include "dvstrutils.h"         /* C string utils */
#define GUCEF_CORE_DVSTRUTILS_H
#endif /* GUCEF_CORE_DVSTRUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#include "dvcppstringutils.h"   /* function prototypes of the functions implemented here */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_NO_MD5_SUPPORT
  #ifndef GUCEF_CORE_DVMD5UTILS_H
  #include "dvmd5utils.h"
  #define GUCEF_CORE_DVMD5UTILS_H
  #endif /* GUCEF_CORE_DVMD5UTILS_H ? */
#endif /* GUCEF_CORE_NO_MD5_SUPPORT ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>		/* WIN32 API */
  #undef min
  #undef max
  #define MAX_DIR_LENGTH MAX_PATH
#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
  #include <unistd.h>             /* POSIX utilities */
  #include <limits.h>             /* Linux OS limits */
  #define MAX_DIR_LENGTH PATH_MAX
  #include <linux/kernel.h>
  #include <linux/string.h>
#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #include <unistd.h>             /* POSIX utilities */
  #include <limits.h>             /* OS limits */
  #define MAX_DIR_LENGTH PATH_MAX
#else
  #error Unsupported OS
#endif

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"        /* all kinds of file utils */
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"        /* all kinds of file utils */
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

#undef DeleteFile

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
IsANumber( const CString& strToTest )
{GUCEF_TRACE;

    if ( strToTest.IsNULLOrEmpty() )
        return false;

    UInt32 codePoint = 0;
    
    // Check for a leading sign
    UInt32 startPos = 0;
    codePoint = strToTest[ 0 ];
    if ( codePoint == '-' || codePoint == '+' )
        ++startPos;

    // Check for a decimal point
    bool decimalPointFound = false;
    for ( UInt32 i=startPos; i<strToTest.Length(); ++i )
    {
        UInt32 codePoint = strToTest[ i ];
        if ( codePoint == '.' )
        {
            if ( decimalPointFound )
                return false;
            else
                decimalPointFound = true;
        }
        else
        {
            if ( codePoint < 48 || codePoint > 57 )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CString
TempDir( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    #if ( GUCEF_DEFAULT_STRING_FORMAT == GUCEF_DATATYPE_ASCII_STRING )
    char buffer[ MAX_DIR_LENGTH+1 ];
    if ( 0 != ::GetTempPathA( MAX_DIR_LENGTH+1, buffer ) )
        return CString( buffer, MAX_DIR_LENGTH, true );
    #else
    wchar_t buffer[ MAX_DIR_LENGTH+1 ];
    if ( 0 != ::GetTempPathW( MAX_DIR_LENGTH+1, buffer ) )
        return CString( buffer, MAX_DIR_LENGTH, true );
    #endif
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    // Per POSIX the TMPDIR environment variable takes precedence, /tmp is the standard fallback
    CString tmpDir = GetEnv( "TMPDIR" );
    if ( !tmpDir.IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
        // the TMPDIR that macOS gives every user ends with a slash (/var/folders/xx/yyyy/T/): the directory is the directory without it,
        // which is how it is joined to other path elements and compared to paths
        while ( tmpDir.Length() > 1 && '/' == tmpDir[ tmpDir.Length()-1 ] )
            tmpDir = tmpDir.CutChars( 1, false );
        #endif
        return tmpDir;
    }
    return CString( "/tmp" );
    #endif
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
ModuleDir( void )
{GUCEF_TRACE;

    char buffer[ MAX_DIR_LENGTH ];
    Module_Path( buffer, MAX_DIR_LENGTH );
    Strip_Filename( buffer );
    return CString( buffer, MAX_DIR_LENGTH, true );
}

/*-------------------------------------------------------------------------*/

CString
CurrentWorkingDir( void )
{GUCEF_TRACE;

    char buffer[ MAX_DIR_LENGTH ];
    Get_Current_Dir( buffer, MAX_DIR_LENGTH );
    return CString( buffer, MAX_DIR_LENGTH, true );
}

/*-------------------------------------------------------------------------*/

static inline void
DivisionRemainder( Int32 dividend   ,
                   Int32 divisor    ,
                   Int32& remainder ,
                   Int32& quotient  )
{GUCEF_TRACE;

    //remainder = dividend % divisor;
    //quotient = (dividend / divisor);

    quotient = dividend / divisor;
    remainder = dividend - divisor * quotient;
}

/*-------------------------------------------------------------------------*/

static const char* g_hexDigits = "0123456789ABCDEF";
static const char* g_lowerHexDigits = "0123456789abcdef";

/*-------------------------------------------------------------------------*/

void
ConvertHexCharsToByte( const char hexCharA  ,
                       const char hexCharB  ,
                       char& byte           )
{GUCEF_TRACE;

    char hexStr[ 3 ] = { hexCharA, hexCharB, 0 };
    int result = sscanf( hexStr, "%2hhx", &byte );
    if ( 1 != result )
        byte = 0;
}

/*-------------------------------------------------------------------------*/

void
ConvertByteToHexChars( const char byte ,
                       char& hexCharA  ,
                       char& hexCharB  )
{GUCEF_TRACE;

    // The byte is a value from 0 to 255, also when char is signed on this platform: the bytes from 0x80 on are those of UTF-8
    const UInt8 value = (UInt8) byte;
    hexCharA = g_hexDigits[ value >> 4 ];
    hexCharB = g_hexDigits[ value & 0x0F ];
}

/*-------------------------------------------------------------------------*/

CString
ConvertBytesToHexString( const void* byteBuffer ,
                         UInt32 bufferSize      ,
                         bool addSpaces         ,
                         bool addHexPrefix      )
{GUCEF_TRACE;

    const char* charByteBuffer = (const char*) byteBuffer;

    // Each byte is expressed as a 2 char hex value
    UInt32 hexStrSize = bufferSize * 2 + 1;
    if ( addSpaces ) hexStrSize += bufferSize;
    if ( addHexPrefix ) hexStrSize += 2*bufferSize;

    CAsciiString hexString;
    char* digits = hexString.Reserve( hexStrSize );

    Int32 digitIndex1 = 0;
    Int32 digitIndex2 = 0;
    UInt32 digitOffset = 0;
    UInt32 lastDigit = 0;

    for ( UInt32 i=0; i<bufferSize; ++i )
    {
        // A byte is a value from 0 to 255, also when char is signed on this platform
        const UInt8 value = (UInt8) charByteBuffer[ i ];
        digitIndex2 = value >> 4;
        digitIndex1 = value & 0x0F;

        if ( addSpaces )
        {
            if ( addHexPrefix )
            {
                digitOffset = 5 * i;
                digits[ digitOffset ] = '0';
                digits[ digitOffset + 1 ] = 'x';
                digits[ digitOffset + 2 ] = g_hexDigits[ digitIndex2 ];
                digits[ digitOffset + 3 ] = g_hexDigits[ digitIndex1 ];
                digits[ digitOffset + 4 ] = ' ';
                lastDigit = digitOffset + 4;
            }
            else
            {
                digitOffset = 3 * i;
                digits[ digitOffset ] = g_hexDigits[ digitIndex2 ];
                digits[ digitOffset + 1 ] = g_hexDigits[ digitIndex1 ];
                digits[ digitOffset + 2 ] = ' ';
                lastDigit = digitOffset + 2;
            }
        }
        else
        {
            if ( addHexPrefix )
            {
                digitOffset = 4 * i;
                digits[ digitOffset ] = '0';
                digits[ digitOffset + 1 ] = 'x';
                digits[ digitOffset + 2 ] = g_hexDigits[ digitIndex2 ];
                digits[ digitOffset + 3 ] = g_hexDigits[ digitIndex1 ];
                lastDigit = digitOffset + 3;
            }
            else
            {
                digitOffset = 2 * i;
                digits[ digitOffset ] = g_hexDigits[ digitIndex2 ];
                digits[ digitOffset + 1 ] = g_hexDigits[ digitIndex1 ];
                lastDigit = digitOffset + 1;
            }
        }
    }
    if ( 0 < lastDigit )
    {
        ++lastDigit;
        digits[ lastDigit ] = '\0';
        hexString.SetLength( lastDigit );
        return ToString( hexString );
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
Base16Encode( const void* byteBuffer, UInt32 bufferSize )
{GUCEF_TRACE;

    return ConvertBytesToHexString( byteBuffer, bufferSize, false, false );
}

/*-------------------------------------------------------------------------*/

CString
ConvertBytesToLowerHexString( const void* byteBuffer, UInt32 bufferSize )
{GUCEF_TRACE;

    CString result;
    const UInt8* bytes = static_cast< const UInt8* >( byteBuffer );
    if ( GUCEF_NULL == bytes )
        return result;

    // in blocks, a string appends faster than it grows by single characters
    char block[ 129 ];
    UInt32 done = 0;
    while ( done < bufferSize )
    {
        const UInt32 count = bufferSize - done > 64 ? 64 : bufferSize - done;
        for ( UInt32 i=0; i<count; ++i )
        {
            block[ i*2 ] = g_lowerHexDigits[ bytes[ done + i ] >> 4 ];
            block[ i*2 + 1 ] = g_lowerHexDigits[ bytes[ done + i ] & 0x0F ];
        }
        block[ count * 2 ] = 0;
        result.Append( block, count * 2 );
        done += count;
    }

    // the bytes can be a key: the block on the stack does not keep them
    SecureWipe( block, sizeof( block ) );
    return result;
}

/*-------------------------------------------------------------------------*/

CString
UInt64ToLowerHexString( UInt64 value, UInt32 digits )
{GUCEF_TRACE;

    if ( digits > 16 )
        digits = 16;
    else
    if ( 0 == digits )
        digits = 1;

    char text[ 17 ];
    for ( UInt32 i=digits; i>0; --i )
    {
        text[ i-1 ] = g_lowerHexDigits[ static_cast< UInt32 >( value & 15 ) ];
        value >>= 4;
    }
    text[ digits ] = 0;
    return CString( text );
}

/*-------------------------------------------------------------------------*/

bool
IsLowerHexDigest( const CString& text, UInt32 expectedLength )
{GUCEF_TRACE;

    // Length() counts code points: the digits are counted as bytes
    const UInt32 byteLength = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( byteLength != expectedLength )
        return false;
    const char* chars = text.C_String();
    for ( UInt32 i=0; i<byteLength; ++i )
        if ( !( ( chars[ i ] >= '0' && chars[ i ] <= '9' ) || ( chars[ i ] >= 'a' && chars[ i ] <= 'f' ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Base16Decode( const CString& base16Str, bool hasHexPrefix, void* byteBuffer, UInt32 bufferSize, UInt32& bytesUsed )
{GUCEF_TRACE;

    char* charByteBuffer = static_cast< char* >( byteBuffer );
    CAsciiString asciiBase16Str = CORE::ToAsciiString( base16Str );
    if ( hasHexPrefix )
        asciiBase16Str = asciiBase16Str.ReplaceSubstr( "0x", "" );  // @TODO: case sensitive
    if ( asciiBase16Str.IsNULLOrEmpty() )
    {
        bytesUsed = 0;
        return true;
    }

    UInt32 byteCount = asciiBase16Str.Length() / 2;
    bool prefixZero = false;
    if ( byteCount * 2 < asciiBase16Str.Length() )
    {
        prefixZero = true;
        ++byteCount;
    }

    if ( bufferSize < byteCount )
        return false; // not enough space

    UInt32 base16Index = 0;
    UInt32 byteIndex = 0;
    if ( prefixZero )
    {
        char hexCharA = '0';
        char hexCharB = asciiBase16Str[ base16Index ];
        char byte = 0;
        ConvertHexCharsToByte( hexCharA, hexCharB, byte );
        charByteBuffer[ byteIndex ] = byte;
        ++base16Index; ++byteIndex;
    }

    for ( base16Index; base16Index < asciiBase16Str.Length(); ++base16Index )
    {
        char byte = 0;
        ConvertHexCharsToByte( asciiBase16Str[ base16Index ], asciiBase16Str[ base16Index+1 ], byte );
        charByteBuffer[ byteIndex ] = byte;
        ++base16Index; ++byteIndex;
    }

    bytesUsed = byteIndex;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
Base64Encode( const CString& toBeEncodedStr )
{GUCEF_TRACE;

    return Base64Encode( toBeEncodedStr.C_String(), toBeEncodedStr.ByteSize()-1 );
}

/*-------------------------------------------------------------------------*/

static const char* base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char* base64url_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

static const int base64_table[ 256 ] =
{
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  62, 63, 62, 62, 63,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 0,  0,  0,  0,  0,  0,
    0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0,  0,  0,  0,  63,
    0,  26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51
};

/*-------------------------------------------------------------------------*/

/**
 *  The base64 encoder behind Base64Encode() and Base64UrlEncode(): one allocation for the result, no work per character
 *  beyond the table lookups. False when the result cannot be allocated
 */
static bool
EncodeBase64( const void* byteBuffer, UInt32 bufferSize, const char* alphabet, bool pad, CString& result )
{GUCEF_TRACE;

    // The text must fit in 32 bits
    if ( bufferSize > ( GUCEF_UINT32MAX / 4 ) * 3 - 3 )
        return false;

    const UInt32 groupCount = bufferSize / 3;
    const UInt32 remainder = bufferSize % 3;
    const UInt32 base64StrLength = groupCount * 4 + ( 0 == remainder ? 0 : ( pad ? 4 : remainder + 1 ) );
    if ( 0 == base64StrLength )
    {
        result = CString::Empty;
        return true;
    }

    // Base64 encoding can really add up wrt size requirements
    // We need to sanity check that we were able to allocate enough memory
    char* str = result.Reserve( base64StrLength+1, (Int32) base64StrLength );
    if ( GUCEF_NULL == str || base64StrLength+1 != result.ByteSize() )
        return false;
    char* base64StringBuffer = str;

    const unsigned char* bytes = static_cast< const unsigned char* >( byteBuffer );
    for ( UInt32 group=0; group<groupCount; ++group )
    {
        const UInt32 triple = ( (UInt32) bytes[ 0 ] << 16 ) | ( (UInt32) bytes[ 1 ] << 8 ) | (UInt32) bytes[ 2 ];
        str[ 0 ] = alphabet[ ( triple >> 18 ) & 0x3F ];
        str[ 1 ] = alphabet[ ( triple >> 12 ) & 0x3F ];
        str[ 2 ] = alphabet[ ( triple >> 6 ) & 0x3F ];
        str[ 3 ] = alphabet[ triple & 0x3F ];
        bytes += 3;
        str += 4;
    }

    if ( 1 == remainder )
    {
        const UInt32 single = (UInt32) bytes[ 0 ];
        str[ 0 ] = alphabet[ single >> 2 ];
        str[ 1 ] = alphabet[ ( single & 0x03 ) << 4 ];
        if ( pad )
        {
            str[ 2 ] = '=';
            str[ 3 ] = '=';
        }
    }
    else
    if ( 2 == remainder )
    {
        const UInt32 pair = ( (UInt32) bytes[ 0 ] << 8 ) | (UInt32) bytes[ 1 ];
        str[ 0 ] = alphabet[ pair >> 10 ];
        str[ 1 ] = alphabet[ ( pair >> 4 ) & 0x3F ];
        str[ 2 ] = alphabet[ ( pair & 0x0F ) << 2 ];
        if ( pad )
            str[ 3 ] = '=';
    }

    base64StringBuffer[ base64StrLength ] = '\0';
    result.DetermineLength();
    return true;
}

/*-------------------------------------------------------------------------*/

CString
Base64Encode( const void* byteBuffer, UInt32 bufferSize )
{GUCEF_TRACE;

    CString result;
    if ( !EncodeBase64( byteBuffer, bufferSize, base64_chars, true, result ) )
        return CString::Empty;
    return result;
}

/*-------------------------------------------------------------------------*/

bool
Base64UrlEncode( const void* data, UInt32 length, CString& result, bool pad )
{GUCEF_TRACE;

    result = CString::Empty;
    if ( GUCEF_NULL == data && length > 0 )
        return false;
    if ( !EncodeBase64( data, length, base64url_chars, pad, result ) )
    {
        result = CString::Empty;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The value of a base64url character, 0x80 for any character that is not in the alphabet */
static inline UInt32
Base64UrlValue( unsigned char c )
{
    if ( c >= 'A' && c <= 'Z' )
        return (UInt32) ( c - 'A' );
    if ( c >= 'a' && c <= 'z' )
        return (UInt32) ( c - 'a' ) + 26;
    if ( c >= '0' && c <= '9' )
        return (UInt32) ( c - '0' ) + 52;
    if ( '-' == c )
        return 62;
    if ( '_' == c )
        return 63;
    return 0x80;
}

/*-------------------------------------------------------------------------*/

bool
Base64UrlDecode( const CString& text, CDynamicBuffer& result )
{GUCEF_TRACE;

    result.Clear( true );
    if ( text.IsNULLOrEmpty() )
        return true;

    const unsigned char* p = (const unsigned char*) text.C_String();
    UInt32 length = text.ByteSize() - 1;

    // padding is optional, but when it is there the text must be a whole number of groups
    UInt32 padCount = 0;
    while ( padCount < length && '=' == p[ length - 1 - padCount ] )
        ++padCount;
    if ( padCount > 0 && ( padCount > 2 || 0 != length % 4 ) )
        return false;
    length -= padCount;

    const UInt32 remainder = length % 4;
    if ( 1 == remainder )
        return false;

    const UInt32 groupCount = length / 4;
    const UInt32 byteCount = groupCount * 3 + ( 0 == remainder ? 0 : remainder - 1 );
    if ( 0 == byteCount )
        return false;
    if ( result.GetBufferSize() < byteCount && !result.SetBufferSize( byteCount, false, true ) )
        return false;

    UInt8* out = static_cast< UInt8* >( result.GetBufferPtr() );
    UInt32 invalid = 0;                 // 0x80 once a character is not in the alphabet
    bool nonCanonical = false;          // bits that belong to no byte are set
    for ( UInt32 group=0; group<groupCount; ++group )
    {
        const UInt32 a = Base64UrlValue( p[ 0 ] );
        const UInt32 b = Base64UrlValue( p[ 1 ] );
        const UInt32 c = Base64UrlValue( p[ 2 ] );
        const UInt32 d = Base64UrlValue( p[ 3 ] );
        invalid |= a | b | c | d;
        const UInt32 triple = ( a << 18 ) | ( b << 12 ) | ( c << 6 ) | d;
        out[ 0 ] = (UInt8) ( triple >> 16 );
        out[ 1 ] = (UInt8) ( triple >> 8 );
        out[ 2 ] = (UInt8) triple;
        p += 4;
        out += 3;
    }

    if ( 2 == remainder )
    {
        const UInt32 a = Base64UrlValue( p[ 0 ] );
        const UInt32 b = Base64UrlValue( p[ 1 ] );
        invalid |= a | b;

        // the bits that do not belong to a byte must be zero, else two texts would decode to the same bytes
        nonCanonical = 0 != ( b & 0x0F );
        out[ 0 ] = (UInt8) ( ( a << 2 ) | ( b >> 4 ) );
    }
    else
    if ( 3 == remainder )
    {
        const UInt32 a = Base64UrlValue( p[ 0 ] );
        const UInt32 b = Base64UrlValue( p[ 1 ] );
        const UInt32 c = Base64UrlValue( p[ 2 ] );
        invalid |= a | b | c;
        nonCanonical = 0 != ( c & 0x03 );
        out[ 0 ] = (UInt8) ( ( a << 2 ) | ( b >> 4 ) );
        out[ 1 ] = (UInt8) ( ( b << 4 ) | ( c >> 2 ) );
    }

    if ( 0 != ( invalid & 0x80 ) || nonCanonical )
        return false;

    result.SetDataSize( byteCount );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Base64Decode( const CString& base64Str, void* byteBuffer, UInt32 bufferSize, UInt32& bytesUsed )
{GUCEF_TRACE;

    bytesUsed = 0;
    if ( bufferSize == 0 || base64Str.IsNULLOrEmpty() )
        return false;

    UInt32 base64StrLen = base64Str.ByteSize()-1;
    const unsigned char* p = (const unsigned char*) base64Str.C_String();

    // One character more than whole groups cannot be the end of any data: the last group would hold no byte, and decoding it
    // would read past the end of the text
    if ( 1 == base64StrLen % 4 )
        return false;

    UInt32 j = 0,
        pad1 = base64StrLen % 4 || p[ base64StrLen-1 ] == '=',
        pad2 = pad1 && ( base64StrLen % 4 > 2 || p[ base64StrLen-2 ] != '=' );
    const UInt32 last = ( base64StrLen - pad1 ) / 4 << 2;

    UInt32 bufferSizeNeeded = ( last / 4 ) * 3 + pad1 + pad2;
    if ( bufferSize < bufferSizeNeeded )
        return false;

    unsigned char* currentByte = (unsigned char*) byteBuffer;

    for ( UInt32 i=0; i<last; i+=4 )
    {
        int n = base64_table[ p[ i ] ] << 18 | base64_table[ p[ i+1 ] ] << 12 | base64_table[ p[ i+2 ] ] << 6 | base64_table[ p[ i+3 ] ];
        currentByte[ j++ ] = n >> 16;
        currentByte[ j++ ] = n >> 8 & 0xFF;
        currentByte[ j++ ] = n & 0xFF;
    }

    if ( pad1 > 0 )
    {
        int n = base64_table[ p[ last ] ] << 18 | base64_table[ p[ last+1 ] ] << 12;
        currentByte[ j++ ] = n >> 16;
        if ( pad2 > 0 )
        {
            n |= base64_table[ p[ last+2 ] ] << 6;
            currentByte[ j++ ] = n >> 8 & 0xFF;
        }
    }

    bytesUsed = bufferSizeNeeded;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
ResolveVars( const CString& strWithVars )
{GUCEF_TRACE;

    // every variable is enclosed in '$': a path without one, the common case of file access, is returned as it is
    // without looking up the values (the host name, the module and working directories cost system calls)
    if ( strWithVars.HasChar( '$', true ) < 0 )
        return strWithVars;

    // First resolve any environment variables which in turn could contain other variables
    CString resultStr = strWithVars;
    Int32 idx = 0;
    do
    {
        idx = resultStr.HasSubstr( "$ENVVAR:", idx, true );
        if ( idx > -1 )
        {
            Int32 endIndex = resultStr.HasChar( '$', idx+8, true );

            // Break out if there is no closing char, this is invalid
            if ( endIndex < 0 ) break;

            CString varName = resultStr.SubstrFromRange( idx+8, endIndex );
            CString varValue = ::GUCEF::CORE::GetEnv( varName );
            resultStr = resultStr.ReplaceSubStr( idx, endIndex-idx, varValue );
        }
    }
    while ( idx > -1 );

    // a value is only looked up when its variable is in the text (by then)
    if ( resultStr.HasSubstr( "$HOSTNAME$", true ) >= 0 )
        resultStr = resultStr.ReplaceSubstr( "$HOSTNAME$", GetHostname() );
    if ( resultStr.HasSubstr( "$PID$", true ) >= 0 )
        resultStr = resultStr.ReplaceSubstr( "$PID$", UInt32ToString( MT::GetProcessID() ) );
    if ( resultStr.HasSubstr( "$TEMPDIR$", true ) >= 0 )
        resultStr = resultStr.ReplaceSubstr( "$TEMPDIR$", TempDir() );
    if ( resultStr.HasSubstr( "$MODULEDIR$", true ) >= 0 )
        resultStr = resultStr.ReplaceSubstr( "$MODULEDIR$", ModuleDir() );
    if ( resultStr.HasSubstr( "$APPRESOURCEDIR$", true ) >= 0 )
    {
        // the resources shipped with the application, the module dir unless a platform layer says otherwise
        CString appResourceDir;
        if ( !TryResolveSpecialDir( SPECIALDIR_APP_RESOURCE_DIR, appResourceDir ) )
            appResourceDir = ModuleDir();
        resultStr = resultStr.ReplaceSubstr( "$APPRESOURCEDIR$", appResourceDir );
    }
    if ( resultStr.HasSubstr( "$CURWORKDIR$", true ) >= 0 )
        resultStr = resultStr.ReplaceSubstr( "$CURWORKDIR$", CurrentWorkingDir() );
    if ( resultStr.HasSubstr( "$CACHEDIR$", true ) >= 0 )
    {
        CString cacheDir;
        if ( !TryResolveSpecialDir( SPECIALDIR_CACHE_DIR, cacheDir ) )
            cacheDir = TempDir();
        resultStr = resultStr.ReplaceSubstr( "$CACHEDIR$", cacheDir );
    }
    if ( resultStr.HasSubstr( "$APPCONFIGDIR$", true ) >= 0 )
    {
        // the settings of applications of the user
        CString appConfigDir;
        if ( !TryResolveSpecialDir( SPECIALDIR_APP_CONFIG_DIR, appConfigDir ) && !TryResolveSpecialDir( SPECIALDIR_LOCAL_APPDATA_DIR, appConfigDir ) )
            appConfigDir = TempDir();
        resultStr = resultStr.ReplaceSubstr( "$APPCONFIGDIR$", appConfigDir );
    }
    if ( resultStr.HasSubstr( "$APPDATADIR$", true ) >= 0 )
    {
        // the data of the user for this machine: saves, settings and such that should stay
        CString appDataDir;
        if ( !TryResolveSpecialDir( SPECIALDIR_LOCAL_APPDATA_DIR, appDataDir ) )
            appDataDir = TempDir();
        resultStr = resultStr.ReplaceSubstr( "$APPDATADIR$", appDataDir );
    }

    return resultStr;
}

/*-------------------------------------------------------------------------*/

CString
UnresolveVars( const CString& path )
{GUCEF_TRACE;

    static const char* const variables[] = { "$APPCONFIGDIR$", "$APPDATADIR$", "$APPRESOURCEDIR$", "$CACHEDIR$", "$MODULEDIR$", "$TEMPDIR$" };

    CString normalized = path.ReplaceChar( '\\', '/' );
    CString bestVariable;
    UInt32 bestLength = 0;
    for ( UInt32 i=0; i<sizeof( variables ) / sizeof( variables[ 0 ] ); ++i )
    {
        CString directory = ResolveVars( variables[ i ] ).ReplaceChar( '\\', '/' );
        while ( directory.Length() > 1 && '/' == directory[ directory.Length()-1 ] )
            directory = directory.CutChars( 1, false );
        if ( directory.IsNULLOrEmpty() || directory.Length() <= bestLength )
            continue;

        // the directory itself or something in it, not a directory whose name only starts the same
        if ( normalized == directory || ( normalized.StartsWith( directory ) && '/' == normalized[ directory.Length() ] ) )
        {
            bestVariable = variables[ i ];
            bestLength = directory.Length();
        }
    }
    if ( bestVariable.IsNULLOrEmpty() )
        return path;
    return bestVariable + normalized.CutChars( bestLength, true );
}

/*-------------------------------------------------------------------------*/

CString
RelativePath( const CString& relpath ,
              bool resolveVars       )
{GUCEF_TRACE;

    CString resultStr;

    if ( resolveVars )
    {
        // First resolve any environment variables which in turn could contain other variables
        resultStr = ResolveVars( relpath );
    }
    else
    {
        resultStr = relpath;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // For Ms Windows we will also support resolving volume paths to their
    // 'regular' path which will work with the rest of the filesystem related functions
    if ( resultStr.HasSubstr( "\\\\?\\Volume{" ) == 0 )
    {
        // This is a volume path, resolve it to a regular path
        Int32 closingCurly = resultStr.HasChar( '}', 11, true );
        if ( closingCurly > 0 )
        {
            CString volumeGuid = resultStr.SubstrToIndex( (UInt32) closingCurly + 2, true );

            CString::StringSet volumePaths;
            if ( GetAllFileSystemPathNamesForVolume( volumeGuid, volumePaths ) )
            {
                if ( !volumePaths.empty() )
                {
                    CString pathOnVolume = *volumePaths.begin();
                    CString remnant = resultStr.SubstrToIndex( (UInt32) closingCurly+2, false );
                    resultStr = CombinePath( pathOnVolume, remnant );
                }
            }
            else
            {
                if ( GetAllFileSystemMountPointsForVolume( volumeGuid, volumePaths ) )
                {
                    if ( !volumePaths.empty() )
                    {
                        CString pathOnVolume = *volumePaths.begin();
                        CString remnant = resultStr.SubstrToIndex( (UInt32) closingCurly+2, false );
                        resultStr = CombinePath( pathOnVolume, remnant );
                    }
                }
            }
        }
    }

    #endif

    // Now the up dir segments,...
    // First make sure we use the same seperator char in both string across
    // the entire strings uniformly. This simplyfies the algoritm
    resultStr = resultStr.ReplaceChar( GUCEF_DIRSEPCHAROPPOSITE, GUCEF_DIRSEPCHAR );

    // Now make sure there are no multiple repeating seperators
    // Not that unlikely if the string was human generated
    resultStr = resultStr.CompactRepeatingChar( GUCEF_DIRSEPCHAR );

    // Now keep chopping away up dir segments until we run out of segments
    // that meet our criterea.
    CString upDirSeg = CString( ".." ) + GUCEF_DIRSEPCHAR;
    Int32 upDirIdx = resultStr.HasSubstr( upDirSeg, false );
    if ( upDirIdx > 0 )
    {
        // Split the relative path into segments
        CString::StringVector relSegments( resultStr.ParseElements( GUCEF_DIRSEPCHAR, true ) );
        CString::StringVector resolvedSegments;

        // Process the relative path segments
        for ( CString::StringVector::iterator it = relSegments.begin(); it != relSegments.end(); ++it )
        {
            if ( *it == ".." )
            {
                if ( !resolvedSegments.empty() )
                {
                    if ( resolvedSegments.back() != ".." )
                        resolvedSegments.pop_back();
                    else
                        resolvedSegments.push_back( *it );
                }
                else
                {
                    resolvedSegments.push_back( *it );
                }
            }
            else
            {
                resolvedSegments.push_back( *it );
            }
        }

        // Join the segments back into a single path, an absolute path keeps its leading separator
        CString result;
        bool first = true;
        for ( CString::StringVector::iterator it = resolvedSegments.begin(); it != resolvedSegments.end(); ++it )
        {
            if ( !first )
            {
                result += GUCEF_DIRSEPCHAR;
            }
            result += *it;
            first = false;
        }

        resultStr = result;
    }

    return resultStr;
}

/*---------------------------------------------------------------------------*/

CString
GetRelativePathToOtherPathRoot( const CString& fromPath ,
                                const CString& toPath   ,
                                bool resolveVars        )
{GUCEF_TRACE;

    typedef CString::StringVector  TStringVector;

    // First resolve any variables in the paths,.. normalize
    // This includes getting rid of any redundant foo/../bar segments
    CString absFromPath = RelativePath( fromPath, resolveVars );
    CString absToPath = RelativePath( toPath, resolveVars );

    CString fromPathRemainder = absFromPath.ReplaceChar( '\\', '/' );
    CString toPathRemainder = absToPath.ReplaceChar( '\\', '/' );

    #if GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN

    // For MS Win we need to take into account that paths are
    // the same even if the case doesn't match. Paths are
    // case-insensitive. We will make sure this doesnt affect
    // us by checking the equality in a case-insensitive manner.
    // This principle also applies to drive letters.

    // Now just check for the overlap in paths and based on the overlap
    // we will make a relative path
    UInt32 pathEquality = fromPathRemainder.FindMaxSegmentEquality( toPathRemainder, '/', true, false );

    #else

    // Now just check for the overlap in paths and based on the overlap
    // we will make a relative path
    UInt32 pathEquality = fromPathRemainder.FindMaxSegmentEquality( toPathRemainder, '/', true, true );

    #endif

    // If there is overlap we will need to determine how to get to the other path
    // If there is no overlap then there is nothing to do
    if ( pathEquality > 0 )
    {
        // fromPathRemainder
        //     foo/bar/example
        //   -->
        // toPathRemainder
        //     foo/lol
        //   =
        //     ../../lol

        CString relativePath;

        // We use the 'from' path to determine how many up dir segments we need
        fromPathRemainder = fromPathRemainder.CutChars( pathEquality, true, 0 );
        TStringVector upDirElements = fromPathRemainder.ParseElements( '/', false );        
        for ( UInt32 i=0; i<upDirElements.size(); ++i )
        {
            relativePath += "../";
        }

        toPathRemainder = toPathRemainder.CutChars( pathEquality, true, 0 );
        relativePath = CombinePath( relativePath, toPathRemainder );
        if ( !relativePath.IsNULLOrEmpty() && '/' == relativePath[ 0 ] )
            relativePath = relativePath.CutChars( 1, true, 0 );
        return RelativePath( relativePath, resolveVars );
    }

    // No overlap so we return the entire absolute path to the 'to' location
    return absToPath;
}

/*-------------------------------------------------------------------------*/

void
AppendToPath( CString& path           ,
              const CString& addition )
{GUCEF_TRACE;

    if ( addition.Length() == 0 ) return;

    if ( path.Length() == 0 )
    {
        path = addition;
        return;
    }

    Int32 pathLastChar = path[ path.Length()-1 ];
    if ( pathLastChar == '/' || pathLastChar == '\\' )
    {
        if ( addition[ 0 ] == '/' || addition[ 0 ] == '\\' )
        {
            path += (addition.C_String()+1);
            return;
        }
        path += addition;
        return;
    }
    else
    {
        if ( addition[ 0 ] == '/' || addition[ 0 ] == '\\' )
        {
            path += addition;
            return;
        }
        path += GUCEF_DIRSEPCHAR + addition;
    }
}

/*-------------------------------------------------------------------------*/

CString
CombinePath( const CString& path     ,
             const CString& addition )
{
    CString newPath( path );
    AppendToPath( newPath, addition );
    return newPath;
}

/*-------------------------------------------------------------------------*/

const TVersion
StringToVersion( const CString& versionStr )
{GUCEF_TRACE;

    TVersion version = { 0, 0, 0, 0 };
    CString::StringVector elements = versionStr.ParseElements( '.' );
    if ( elements.size() > 0 )
    {
        version.major = StringToUInt16( elements[ 0 ] );
        if ( elements.size() > 1 )
        {
            version.minor = StringToUInt16( elements[ 1 ] );
            if ( elements.size() > 2 )
            {
                version.patch = StringToUInt16( elements[ 2 ] );
                if ( elements.size() > 3 )
                {
                    version.release = StringToUInt16( elements[ 3 ] );
                }
            }
        }
    }
    return version;
}

/*-------------------------------------------------------------------------*/

CString
VersionToString( const TVersion& version ,
                 bool includeMinor       ,
                 bool includePatch       ,
                 bool includeRelease     )
{GUCEF_TRACE;

    char verstr[ 25 ];

    if ( includeRelease )
        snprintf( verstr, 25, "%d.%d.%d.%d", version.major, version.minor, version.patch, version.release );
    else
    if ( includePatch )
        snprintf( verstr, 25, "%d.%d.%d", version.major, version.minor, version.patch );
    else
    if ( includeMinor )
        snprintf( verstr, 25, "%d.%d", version.major, version.minor );
    else
        snprintf( verstr, 25, "%d", version.major );

    return verstr;
}

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP CString
BoolToString( const bool value )
{GUCEF_TRACE;

    return Boolint_To_String( value ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

bool
StringToBool( const CString& str, bool defaultIfNeeded )
{GUCEF_TRACE;

    UInt32 boolint = String_To_Boolint_WithDefault( str.C_String(), defaultIfNeeded ? 1 : 0 );
    return boolint > 0;
}

/*-------------------------------------------------------------------------*/

Int64
StringToInt64( const CString& str, Int64 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        Int64 value = defaultIfNeeded;
        #ifdef GUCEF_MSWIN_BUILD
        if ( 1 == sscanf( str.C_String(), "%I64d", &value ) )
        #else
        if ( 1 == sscanf( str.C_String(), "%lld", &value ) )
        #endif

            return value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
Int64ToString( const Int64 value )
{GUCEF_TRACE;

    char intBuffer[ 21 ];
    #ifdef GUCEF_MSWIN_BUILD
    snprintf( intBuffer, 21, "%I64d", value );
    #else
    snprintf( intBuffer, 21, "%lld", value );
    #endif

    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

std::size_t
StringToSizeT( const CString& str, std::size_t defaultIfNeeded )
{GUCEF_TRACE;

    return (std::size_t) StringToUInt64( str, defaultIfNeeded );
}

/*-------------------------------------------------------------------------*/

CString
SizeTToString( const std::size_t value )
{GUCEF_TRACE;

    return UInt64ToString( value );
}

/*-------------------------------------------------------------------------*/

UInt64
StringToUInt64( const CString& str, UInt64 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        UInt64 value = defaultIfNeeded;
        #ifdef GUCEF_MSWIN_BUILD
        if ( 1 == sscanf( str.C_String(), "%I64u", &value ) )
        #else
        if ( 1 == sscanf( str.C_String(), "%llu", &value ) )
        #endif

            return value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
UInt64ToString( const UInt64 value )
{GUCEF_TRACE;

    char intBuffer[ 21 ];
    #ifdef GUCEF_MSWIN_BUILD
    snprintf( intBuffer, 21, "%I64u", value );
    #else
    snprintf( intBuffer, 21, "%llu", value );
    #endif

    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

Int32
StringToInt32( const CString& str, Int32 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        Int32 value = defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%d", &value ) )
            return value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
Int32ToString( const Int32 value )
{GUCEF_TRACE;

    char intBuffer[ 12 ];
    snprintf( intBuffer, 12, "%d", value );
    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

UInt32
StringToUInt32( const CString& str, UInt32 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        UInt32 value = defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%u", &value ) )
            return value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
UInt32ToString( const UInt32 value )
{GUCEF_TRACE;

    char intBuffer[ 12 ];
    snprintf( intBuffer, 12, "%u", value );
    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

UInt16
StringToUInt16( const CString& str, UInt16 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        UInt32 value = (UInt32) defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%u", &value ) )
            return (UInt16) value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
UInt16ToString( const UInt16 value )
{GUCEF_TRACE;

    char intBuffer[ 12 ];
    snprintf( intBuffer, 12, "%u", (UInt32) value );
    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

Int16
StringToInt16( const CString& str, Int16 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        Int32 value = (Int16) defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%d", &value ) )
            return (Int16) value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
Int16ToString( const Int16 value )
{GUCEF_TRACE;

    char intBuffer[ 12 ];
    snprintf( intBuffer, 12, "%d", (Int32) value );
    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

Int8
StringToInt8( const CString& str, Int8 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        Int32 value = (Int8) defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%d", &value ) )
            return (Int8) value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
Int8ToString( const Int8 value )
{GUCEF_TRACE;

    char intBuffer[ 12 ];
    snprintf( intBuffer, 12, "%d", (Int32) value );
    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

UInt8
StringToUInt8( const CString& str, UInt8 defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        UInt32 value = (UInt8) defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%u", &value ) )
            return (UInt8) value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
UInt8ToString( const UInt8 value )
{GUCEF_TRACE;

    char intBuffer[ 12 ];
    snprintf( intBuffer, 12, "%u", (UInt32) value );
    return CString( intBuffer );
}

/*-------------------------------------------------------------------------*/

CString
PointerToString( const void* value )
{GUCEF_TRACE;

    char addrBuffer[ 64 ];
    snprintf( addrBuffer, 64, "%p", value );
    return CString( addrBuffer );
}

/*-------------------------------------------------------------------------*/

void*
StringToPointer( const CString& str, void* defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        void* ptr = defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%p", &ptr ) )
            return ptr;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_NO_MD5_SUPPORT

CString
StringToMD5String( const CString& str )
{GUCEF_TRACE;

    UInt8 md5digest[ 16 ];

    md5fromstring( str.C_String() ,
                   md5digest      );

    return MD5ToString( md5digest );
}

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PUBLIC_CPP CString
MD5ToString( const UInt8 md5Digest[ 16 ] )
{GUCEF_TRACE;

    char md5string[ 48 ];

    md5tostring( md5Digest ,
                 md5string );

    CString md5str;
    md5str.Set( md5string, 48 );

    return md5str;
}

#endif /* GUCEF_CORE_NO_MD5_SUPPORT ? */

/*-------------------------------------------------------------------------*/

CString
FloatToString( const float value )
{GUCEF_TRACE;

    // "%f" of the largest float has 39 digits before the point
    char floatChars[ 64 ];
    snprintf( floatChars, sizeof( floatChars ), "%f", value );

    return floatChars;
}

/*-------------------------------------------------------------------------*/

float
StringToFloat( const CString& str, float defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        float value = defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%f", &value ) )
            return value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
DoubleToString( const double value )
{GUCEF_TRACE;

    // "%lf" of the largest double has 309 digits before the point
    char doubleChars[ 400 ];
    snprintf( doubleChars, sizeof( doubleChars ), "%lf", value );

    return doubleChars;
}

/*-------------------------------------------------------------------------*/

/** Replaces the decimal point of the locale of the C library by '.' */
static void
ReplaceLocalePointByDot( char* buffer, UInt32 length )
{
    const struct lconv* conv = localeconv();
    if ( GUCEF_NULL != conv && GUCEF_NULL != conv->decimal_point && '\0' != conv->decimal_point[ 0 ] &&
         '\0' == conv->decimal_point[ 1 ] && '.' != conv->decimal_point[ 0 ] )
    {
        for ( UInt32 i=0; i<length; ++i )
            if ( buffer[ i ] == conv->decimal_point[ 0 ] )
                buffer[ i ] = '.';
    }
}

/*-------------------------------------------------------------------------*/

CString
Float64ToRoundTripString( const Float64 value )
{GUCEF_TRACE;

    if ( value != value || value - value != 0.0 )
        return CString::Empty;

    char buffer[ 64 ];
    int length = 0;
    for ( int precision = 15; precision <= 17; ++precision )
    {
        length = snprintf( buffer, sizeof( buffer ), "%.*g", precision, value );
        if ( length <= 0 || length >= (int) sizeof( buffer ) )
            return CString::Empty;
        ReplaceLocalePointByDot( buffer, (UInt32) length );
        if ( 17 == precision )
            break;

        // read back with the same locale rules: put the locale point back for the C library
        char readBuffer[ 64 ];
        memcpy( readBuffer, buffer, (size_t) length + 1 );
        const struct lconv* conv = localeconv();
        if ( GUCEF_NULL != conv && GUCEF_NULL != conv->decimal_point && '\0' != conv->decimal_point[ 0 ] && '\0' == conv->decimal_point[ 1 ] )
            for ( int i=0; i<length; ++i )
                if ( '.' == readBuffer[ i ] )
                    readBuffer[ i ] = conv->decimal_point[ 0 ];
        if ( strtod( readBuffer, GUCEF_NULL ) == value )
            break;
    }
    return CString( buffer );
}

/*-------------------------------------------------------------------------*/

CString
Float32ToRoundTripString( const Float32 value )
{GUCEF_TRACE;

    if ( value != value || value - value != 0.0f )
        return CString::Empty;

    char buffer[ 64 ];
    int length = 0;
    for ( int precision = 6; precision <= 9; ++precision )
    {
        length = snprintf( buffer, sizeof( buffer ), "%.*g", precision, (double) value );
        if ( length <= 0 || length >= (int) sizeof( buffer ) )
            return CString::Empty;
        ReplaceLocalePointByDot( buffer, (UInt32) length );
        if ( 9 == precision )
            break;

        // read back with the same locale rules: put the locale point back for the C library
        char readBuffer[ 64 ];
        memcpy( readBuffer, buffer, (size_t) length + 1 );
        const struct lconv* conv = localeconv();
        if ( GUCEF_NULL != conv && GUCEF_NULL != conv->decimal_point && '\0' != conv->decimal_point[ 0 ] && '\0' == conv->decimal_point[ 1 ] )
            for ( int i=0; i<length; ++i )
                if ( '.' == readBuffer[ i ] )
                    readBuffer[ i ] = conv->decimal_point[ 0 ];
        if ( strtof( readBuffer, GUCEF_NULL ) == value )
            break;
    }
    return CString( buffer );
}

/*-------------------------------------------------------------------------*/

CString
Float64ToSignificantDigitsString( const Float64 value, UInt32 significantDigits )
{GUCEF_TRACE;

    if ( value != value || value - value != 0.0 )
        return CString::Empty;

    const int precision = significantDigits < 1 ? 1 : ( significantDigits > 17 ? 17 : (int) significantDigits );
    char buffer[ 64 ];
    const int length = snprintf( buffer, sizeof( buffer ), "%.*g", precision, value );
    if ( length <= 0 || length >= (int) sizeof( buffer ) )
        return CString::Empty;
    ReplaceLocalePointByDot( buffer, (UInt32) length );
    return CString( buffer );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFloat64Invariant( const CString& text, Float64& value )
{GUCEF_TRACE;

    const char* data = text.C_String();
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( GUCEF_NULL == data || 0 == length || length >= 64 )
        return false;

    // only the characters of a plain decimal number: this rejects whitespace, hexadecimal, "inf" and "nan"
    bool hasDigit = false;
    char buffer[ 64 ];
    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = data[ i ];
        if ( ( c >= '0' && c <= '9' ) )
            hasDigit = true;
        else
        if ( '+' != c && '-' != c && '.' != c && 'e' != c && 'E' != c )
            return false;
        buffer[ i ] = c;
    }
    buffer[ length ] = '\0';
    if ( !hasDigit )
        return false;

    // strtod reads the decimal point of the locale
    const struct lconv* conv = localeconv();
    if ( GUCEF_NULL != conv && GUCEF_NULL != conv->decimal_point && '\0' != conv->decimal_point[ 0 ] &&
         '\0' == conv->decimal_point[ 1 ] && '.' != conv->decimal_point[ 0 ] )
    {
        for ( UInt32 i=0; i<length; ++i )
            if ( '.' == buffer[ i ] )
                buffer[ i ] = conv->decimal_point[ 0 ];
    }

    char* end = GUCEF_NULL;
    const Float64 result = strtod( buffer, &end );
    if ( GUCEF_NULL == end || end == buffer || '\0' != *end || result != result || result - result != 0.0 )
        return false;
    value = result;
    return true;
}

/*-------------------------------------------------------------------------*/

double
StringToDouble( const CString& str, double defaultIfNeeded )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        double value = defaultIfNeeded;
        if ( 1 == sscanf( str.C_String(), "%lf", &value ) )
            return value;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString::StringVector
StringToStringVector( const CString& str                           ,
                      const CString::StringVector& defaultIfNeeded ,
                      char seperator                               )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        return str.ParseElements( seperator, true );
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
StringVectorToString( const CString::StringVector& strVector ,
                      const CString& defaultIfNeeded         ,
                      char seperator                         )
{GUCEF_TRACE;

    if ( !strVector.empty() )
    {
        CString result;
        CString::StringVector::const_iterator i = strVector.begin();
        while ( i != strVector.end() )
        {
            if ( result.IsNULLOrEmpty() )
                result = (*i);
            else
                result += seperator + (*i);
            ++i;
        }
        return result;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString::StringSet
StringToStringSet( const CString& str                        ,
                   const CString::StringSet& defaultIfNeeded ,
                   char seperator                            )
{GUCEF_TRACE;

    if ( !str.IsNULLOrEmpty() )
    {
        return str.ParseUniqueElements( seperator, true );
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

CString
StringSetToString( const CString::StringSet& strSet ,
                   const CString& defaultIfNeeded   ,
                   char seperator                   )
{GUCEF_TRACE;

    if ( !strSet.empty() )
    {
        CString result;
        CString::StringSet::const_iterator i = strSet.begin();
        while ( i != strSet.end() )
        {
            if ( result.IsNULLOrEmpty() )
                result = (*i);
            else
                result += seperator + (*i);
            ++i;
        }
        return result;
    }
    return defaultIfNeeded;
}

/*-------------------------------------------------------------------------*/

void
StringSetToStringVector( const CString::StringSet& strSet ,
                         CString::StringVector& strVector )
{GUCEF_TRACE;

    strVector.reserve( strSet.size() );
    CString::StringSet::const_iterator i = strSet.begin();
    while ( i != strSet.end() )
    {
        strVector.push_back( (*i) );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CString
LastSubDir( const CString& path, UInt32 dirSepCp )
{GUCEF_TRACE;

    if ( !path.IsNULLOrEmpty() )
    {
        Int32 lastSepCpIndex = path.HasChar( dirSepCp, false );
        if ( lastSepCpIndex < 0 )
            return path; // assume the entire thing is the last sub-dir

        if ( lastSepCpIndex+1 == path.Length() && lastSepCpIndex > 0 )
        {
            // We have a trailing separator
            // for a directory that means we want the section until the next separator minus the trailing separator
            Int32 nextSepCpIndex = path.HasChar( dirSepCp, (UInt32) lastSepCpIndex-1, false );
            if ( nextSepCpIndex < 0 )
                return path.SubstrToIndex( lastSepCpIndex+1, false );// assume the entire thing minus seperator is the last sub-dir
            else
                return path.SubstrFromRange( nextSepCpIndex+1, lastSepCpIndex ); // extract the sub-section we need
        }
        else
        {
            // We dont have a trailing separator
            // for a directory that means we want the section until the next separator
            return path.SubstrToIndex( lastSepCpIndex+1, false );
        }
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
StripLastSubDir( const CString& completePath )
{GUCEF_TRACE;

    if ( 0 != completePath.Length() )
    {
        CString path = completePath.ReplaceChar( GUCEF_DIRSEPCHAROPPOSITE, GUCEF_DIRSEPCHAR );
        if ( path[ path.Length()-1 ] == GUCEF_DIRSEPCHAR )
        {
            path = path.CutChars( 1, false );
        }

        CString remnamt = path.SubstrToChar( GUCEF_DIRSEPCHAR, false );
        if ( remnamt.Length() > 0 )
        {
            return path.CutChars( remnamt.Length()+1, false );
        }
        return completePath;
    }
    return CString();
}

/*-------------------------------------------------------------------------*/

CString
StripFilename( const CString& pathPlusFilename )
{GUCEF_TRACE;

    Int32 sepCharIndex1 = pathPlusFilename.HasChar( GUCEF_DIRSEPCHAR, false );
    Int32 sepCharIndex2 = pathPlusFilename.HasChar( GUCEF_DIRSEPCHAROPPOSITE, false );
    Int32 sepCharIndex = sepCharIndex1 > sepCharIndex2 ? sepCharIndex1 : sepCharIndex2;

    if ( sepCharIndex > 0 )
    {
        return pathPlusFilename.SubstrToIndex( sepCharIndex, true );
    }
    if ( 0 == sepCharIndex )
    {
        // The file is directly in the root dir, the path is the root dir
        return pathPlusFilename.SubstrToIndex( 1, true );
    }
    // There is no path, only a filename
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
StripFileExtention( const CString& path )
{GUCEF_TRACE;

    Int32 dotIndex = path.HasChar( '.', false );
    if ( dotIndex >= 0 )
    {
        return path.SubstrToIndex( dotIndex, true );
    }
    return path;
}

/*-------------------------------------------------------------------------*/

CString
ExtractFilename( const CString& pathPlusFilename )
{GUCEF_TRACE;

    Int32 sepCharIndex1 = pathPlusFilename.HasChar( GUCEF_DIRSEPCHAR, false );
    Int32 sepCharIndex2 = pathPlusFilename.HasChar( GUCEF_DIRSEPCHAROPPOSITE, false );
    Int32 sepCharIndex = sepCharIndex1 > sepCharIndex2 ? sepCharIndex1 : sepCharIndex2;

    if ( sepCharIndex > 0 )
    {
            // @TODO: this is inconsistent !!!
            //   frontToBack is exclusive of index while the reverse is not
            // hence for now +1 to sepCharIndex

        return pathPlusFilename.SubstrToIndex( sepCharIndex+1, false );
    }
    return pathPlusFilename;
}

/*-------------------------------------------------------------------------*/

bool
IsPathValid( const CString& path  )
{GUCEF_TRACE;

    return 0 != Is_Path_Valid( path.C_String() );
}

/*-------------------------------------------------------------------------*/

CString
ExtractFileExtention( const CString& path )
{GUCEF_TRACE;

    return Extract_File_Ext( path.C_String() );
}

/*-------------------------------------------------------------------------*/

bool
IsFileInDir( const CString& dirPath  ,
             const CString& filePath )
{GUCEF_TRACE;

    // must contain the dir path as a starting string
    if ( 0 == filePath.HasSubstr( dirPath, true ) )
    {
        // now we check for deeper nesting
        CString pathRemainder = filePath.CutChars( dirPath.Length(), true );
        CString filename = ExtractFilename( pathRemainder );
        UInt32 remnantSize = pathRemainder.Length() - filename.Length();
        if ( remnantSize == 1 )
        {
            // if the remainder is just a prefixed dir seperator then we don't count
            // the file as being in the dir, otherwise it isnt
            char testChar = *(pathRemainder.C_String());
            return testChar == '\\' || testChar == '/';
        }
        else
        if ( remnantSize == 0 )
        {
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

GUCEF_CORE_PRIVATE_CPP void
UnifyStringEol( const char* eolString ,
                CString& textStr      )
{GUCEF_TRACE;

    // If no desired eol format is given then use the platform
    // native format
    const char* eolStrToUse = eolString;
    if ( GUCEF_NULL == eolStrToUse || *eolStrToUse == '\0' )
    {
        eolStrToUse = GUCEF_EOL;
    }

    // Turn everything into "\n" in case of a mixed EOL char string
    textStr = textStr.ReplaceSubstr( "\r\n", "\n" ).ReplaceSubstr( "\r", "\n" );
    // Now we unified the EOL segments into \n.

    if ( 0 != strcmp( eolStrToUse, "\n" ) )
    {
        // Convert into whatever is given as the desired format
        textStr = textStr.ReplaceSubstr( "\n", eolStrToUse );
    }
}

/*-------------------------------------------------------------------------*/

bool
WriteStringAsTextFile( const CString& filePath              ,
                       const CString& fileContent           ,
                       const bool unifyEol                  ,
                       const char* eolString                ,
                       const bool onlyWriteIfContentDiffers )
{GUCEF_TRACE;

    if ( filePath.IsNULLOrEmpty() ) 
        return false;

    CString unifiedContent;
    const CString* contentToWrite = &fileContent;
    if ( unifyEol )
    {
        unifiedContent = fileContent;
        UnifyStringEol( eolString, unifiedContent );
        contentToWrite = &unifiedContent;
    }

    if ( onlyWriteIfContentDiffers )
    {
        CString originalFileContent;
        if ( LoadTextFileAsString( filePath, originalFileContent, false, GUCEF_NULL ) )
        {
            if ( (*contentToWrite) == originalFileContent )
            {
                // Skip actually writing to disk since the file content is identical and the flag
                // onlyWriteIfContentDiffers = true
                return true;
            }
        }
    }

    FILE* fptr = OpenFileStream( filePath, "wb" );
    if ( GUCEF_NULL != fptr )
    {
        if ( !contentToWrite->IsNULLOrEmpty() )
            fwrite( contentToWrite->C_String(), contentToWrite->ByteSize()-1, 1, fptr );
        fclose( fptr );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
LoadTextFileAsString( const CString& filePath ,
                      CString& fileContent    ,
                      const bool unifyEol     ,
                      const char* eolString   )
{GUCEF_TRACE;

    fileContent.Clear();

    FILE* fptr = OpenFileStream( filePath, "rb" );
    if ( GUCEF_NULL != fptr )
    {
        char charBuffer[ 1024 ];

        size_t bytesRead = 0;
        do
        {
            // read a block
            bytesRead = fread( charBuffer, 1, 1024, fptr );

            // Look for a null terminator
            size_t delimter = bytesRead;
            for ( size_t i=0; i<bytesRead; ++i )
            {
                if ( 0 == charBuffer[ i ] )
                {
                    delimter = (int) i;
                }
            }

            if ( delimter+1 < bytesRead )
            {
                // This is not a text file
                // The only valid location for a zero terminator (if any)
                // is at the end of the file
                fclose( fptr );
                return false;
            }

            // Append what we can
            fileContent.Append( charBuffer, (UInt32)delimter );
        }
        while ( bytesRead == 1024 );

        fclose( fptr );

        if ( unifyEol )
        {
            UnifyStringEol( eolString, fileContent );
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
IsAbsolutePath( const CString& path )
{GUCEF_TRACE;

    // Check for MS Windows drive letter segment or MS Windows UNC path
    if ( 1 == path.HasSubstr( ":\\", true ) || 0 == path.HasSubstr( "\\", true ) )
        return true;

    // Check for Linux Root designator
    if ( !path.IsNULLOrEmpty() && path[ 0 ] == '/' )
        return true;

    // Check for
    if ( 1 == path.HasSubstr( ":\\", true ) )
        return true;

    return false;
}

/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

// function to calculate UTF8 buffer size with handling for invalid UTF16 sequences
size_t
CalculateUtf8BufferSizeForUtf16( const uint16_t* utf16, size_t utf16_length )
{GUCEF_TRACE;

    size_t utf8_buffer_size = 0;
    for (size_t i = 0; i < utf16_length; ++i) {
        if (utf16[i] >= 0xD800 && utf16[i] <= 0xDBFF) {
            // Check for a valid low surrogate following the high surrogate
            if (i + 1 < utf16_length && utf16[i + 1] >= 0xDC00 && utf16[i + 1] <= 0xDFFF) {
                utf8_buffer_size += 4; // Valid surrogate pair
                i++; // Skip the next unit as it's part of the surrogate pair
            } else {
                // Handle invalid surrogate pair (e.g., missing low surrogate)
                utf8_buffer_size += 3; // Allocate space as if it were a BMP character
                // Note: Actual handling might vary based on requirements (e.g., error reporting)
            }
        } else if (utf16[i] >= 0xDC00 && utf16[i] <= 0xDFFF) {
            // Handle a low surrogate without a preceding high surrogate
            utf8_buffer_size += 3; // Allocate space as if it were a BMP character
            // Note: Actual handling might vary based on requirements
        } else {
            utf8_buffer_size += 3; // BMP character
        }
    }
    return utf8_buffer_size;
}

#endif

/*-------------------------------------------------------------------------*/

bool
Utf16toUtf8( const std::wstring& wstr ,
             std::string& str         )
{GUCEF_TRACE;

    if ( wstr.empty() )
    {
        str = std::string();
        return true;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    size_t charsNeeded = ::WideCharToMultiByte( CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), 0, 0, 0, 0 );
    if ( charsNeeded == 0 )
        return false; // Failed converting UTF-16 string to UTF-8

    str.resize( charsNeeded, '\0' );
    int charsConverted = ::WideCharToMultiByte( CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), (LPSTR)str.c_str(), (int)charsNeeded, 0, 0 );
    if ( charsConverted == 0 )
        return false; // Failed converting UTF-16 string to UTF-8

    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    // Note that wchar_t is 4 bytes on Linux making std::wstring UTF-32 but we also handle a 2 byte wchar_t as UTF-16
    str.clear();
    str.reserve( wstr.size() );
    size_t i = 0;
    while ( i < wstr.size() )
    {
        UInt32 codepoint = static_cast< UInt32 >( wstr[ i ] );
        ++i;

        if ( 2 == sizeof( wchar_t ) && codepoint >= 0xD800 && codepoint <= 0xDBFF )
        {
            // UTF-16 surrogate pair
            if ( i >= wstr.size() )
                return false;
            UInt32 lowSurrogate = static_cast< UInt32 >( wstr[ i ] );
            if ( lowSurrogate < 0xDC00 || lowSurrogate > 0xDFFF )
                return false;
            codepoint = 0x10000 + ( ( codepoint - 0xD800 ) << 10 ) + ( lowSurrogate - 0xDC00 );
            ++i;
        }

        if ( codepoint <= 0x7F )
        {
            str.push_back( static_cast< char >( codepoint ) );
        }
        else
        if ( codepoint <= 0x7FF )
        {
            str.push_back( static_cast< char >( 0xC0 | ( codepoint >> 6 ) ) );
            str.push_back( static_cast< char >( 0x80 | ( codepoint & 0x3F ) ) );
        }
        else
        if ( codepoint <= 0xFFFF )
        {
            str.push_back( static_cast< char >( 0xE0 | ( codepoint >> 12 ) ) );
            str.push_back( static_cast< char >( 0x80 | ( ( codepoint >> 6 ) & 0x3F ) ) );
            str.push_back( static_cast< char >( 0x80 | ( codepoint & 0x3F ) ) );
        }
        else
        if ( codepoint <= 0x10FFFF )
        {
            str.push_back( static_cast< char >( 0xF0 | ( codepoint >> 18 ) ) );
            str.push_back( static_cast< char >( 0x80 | ( ( codepoint >> 12 ) & 0x3F ) ) );
            str.push_back( static_cast< char >( 0x80 | ( ( codepoint >> 6 ) & 0x3F ) ) );
            str.push_back( static_cast< char >( 0x80 | ( codepoint & 0x3F ) ) );
        }
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Utf16toUtf8: Invalid code point" );
            return false;
        }
    }
    return true;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    // Emscripten uses UTF-8 internally for std::string and std::wstring is UTF-32.
    // A proper conversion would be needed here if std::wstring is used with non-ASCII.
    // For now, we assume ASCII or that the caller handles UTF-8 in std::string directly.
    str = std::string( wstr.begin(), wstr.end() );
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
Utf8toUtf16( const std::string& str ,
             std::wstring& wstr     )
{GUCEF_TRACE;

    if ( str.empty() )
    {
        wstr = std::wstring();
        return true;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    size_t charsNeeded = ::MultiByteToWideChar( CP_UTF8, 0, str.data(), (int)str.size(), GUCEF_NULL, 0 );
    if ( charsNeeded == 0 )
        return false; // Failed converting UTF-8 string to UTF-16

    wstr.resize( charsNeeded );
    int charsConverted = ::MultiByteToWideChar( CP_UTF8, 0, str.data(), (int)str.size(), (LPWSTR)wstr.c_str(), (int)charsNeeded );
    if ( charsConverted == 0 )
        return false; // Failed converting UTF-8 string to UTF-16

    return true;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    // Emscripten uses UTF-8 internally for std::string and std::wstring is UTF-32.
    // A proper conversion would be needed here if std::wstring is used with non-ASCII.
    // For now, we assume ASCII or that the caller handles UTF-8 in std::string directly.
    wstr = std::wstring( str.begin(), str.end() );
    return true;

    #else

    GUCEF::vector<wchar_t> utf16_str;
    size_t i = 0;
    while ( i < str.size() )
    {
        uint32_t codepoint = 0;
        unsigned char ch = str[ i ];
        if ( ch <= 0x7F )
        {
            codepoint = ch;
            i += 1;
        }
        else if ( ch <= 0xBF )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Utf8toUtf16: Invalid UTF-8 sequence" );
            return false;
        }
        else if ( ch <= 0xDF )
        {
            if ( i + 1 >= str.size() )
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Utf8toUtf16: Invalid UTF-8 sequence" );
                return false;
            }

            codepoint = ((ch & 0x1F) << 6) | (str[i + 1] & 0x3F);
            i += 2;
        }
        else if ( ch <= 0xEF )
        {
            if ( i + 2 >= str.size() )
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Utf8toUtf16: Invalid UTF-8 sequence" );
                return false;
            }

            codepoint = ((ch & 0x0F) << 12) | ((str[i + 1] & 0x3F) << 6) | (str[i + 2] & 0x3F);
            i += 3;
        }
        else if ( ch <= 0xF7 )
        {
            if ( i + 3 >= str.size() )
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Utf8toUtf16: Invalid UTF-8 sequence" );
                return false;
            }

            codepoint = ((ch & 0x07) << 18) | ((str[i + 1] & 0x3F) << 12) | ((str[i + 2] & 0x3F) << 6) | (str[i + 3] & 0x3F);
            i += 4;
        }
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Utf8toUtf16: Invalid UTF-8 sequence" );
            return false;
        }

        if ( 4 == sizeof( wchar_t ) )
        {
            // On this platform std::wstring is UTF-32: no surrogate pairs are needed
            utf16_str.push_back( static_cast< wchar_t >( codepoint ) );
        }
        else
        if ( codepoint <= 0xFFFF )
        {
            utf16_str.push_back( static_cast< UInt16 >( codepoint ) );
        } else
        {
            codepoint -= 0x10000;
            utf16_str.push_back( static_cast< UInt16 >( (codepoint >> 10) + 0xD800) );
            utf16_str.push_back( static_cast< UInt16 >( (codepoint & 0x3FF) + 0xDC00) );
        }
    }

    wstr = std::wstring( utf16_str.begin(), utf16_str.end() );
    return true;

    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
