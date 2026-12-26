/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*
 *  Compiled as C: headers that C code includes must work for C code.
 */

#include <string.h>

#include "gucefCORE_EFileSystemAccessResult.h"
#include "gucef_endian.h"

/*-------------------------------------------------------------------------*/

/** 1 when the values and their names are as C sees them */
int
FileSystemAccessResultHeaderWorksInC( void )
{
    TFileSystemAccessResult result = FILESYSTEMACCESS_NOT_FOUND;
    enum EFileSystemAccessResult other = FILESYSTEMACCESS_SUCCESS;
    if ( 10 != (int) result || 0 != (int) other )
        return 0;
    return 0 == strcmp( FileSystemAccessResultToString( result ), "FILESYSTEMACCESS_NOT_FOUND" ) ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** 1 when the floating point byte swaps of gucef_endian.h reverse the bytes of the number */
int
EndianFloatSwapsWorkInC( void )
{
    /* both byte orders of these are ordinary numbers */
    const unsigned char bytes32[ 4 ] = { 0x3F, 0xC0, 0x12, 0x34 };
    const unsigned char bytes64[ 8 ] = { 0x3F, 0xF8, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06 };
    unsigned char swapped32[ 4 ];
    unsigned char swapped64[ 8 ];
    Float32 number32;
    Float64 number64;
    int i;

    memcpy( &number32, bytes32, sizeof( number32 ) );
    memcpy( &number64, bytes64, sizeof( number64 ) );
    number32 = SwapEndianFloat32( number32 );
    number64 = SwapEndianFloat64( number64 );
    memcpy( swapped32, &number32, sizeof( number32 ) );
    memcpy( swapped64, &number64, sizeof( number64 ) );

    for ( i=0; i<4; ++i )
        if ( swapped32[ i ] != bytes32[ 3-i ] )
            return 0;
    for ( i=0; i<8; ++i )
        if ( swapped64[ i ] != bytes64[ 7-i ] )
            return 0;
    return 1;
}

/*-------------------------------------------------------------------------*/
