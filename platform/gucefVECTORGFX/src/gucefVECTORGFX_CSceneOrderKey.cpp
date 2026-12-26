/*
 *  gucefVECTORGFX: the order of siblings as fractional keys
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefVECTORGFX_CSceneOrderKey.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char OrderDigits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
const Int32 OrderBase = 62;

/*-------------------------------------------------------------------------*/

Int32
DigitValue( char c )
{
    if ( c >= '0' && c <= '9' )
        return c - '0';
    if ( c >= 'A' && c <= 'Z' )
        return c - 'A' + 10;
    if ( c >= 'a' && c <= 'z' )
        return c - 'a' + 36;
    return -1;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** A key behind 'before' that is short also after many calls: the first digit that is not the last one goes up by one */
void
KeyAfter( const char* before, GUCEF::vector< char >& key )
{
    for ( ; '\0' != *before; ++before )
    {
        const Int32 value = DigitValue( *before );
        if ( value < OrderBase - 1 )
        {
            key.push_back( OrderDigits[ value + 1 ] );
            return;
        }
        key.push_back( *before );
    }
    key.push_back( '1' );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** A key before 'after', which does not end with the digit 0 */
void
KeyBefore( const char* after, GUCEF::vector< char >& key )
{
    for ( ; '0' == *after; ++after )
        key.push_back( '0' );
    const Int32 value = DigitValue( *after );
    if ( value > 1 )
    {
        key.push_back( OrderDigits[ value - 1 ] );
        return;
    }
    key.push_back( '0' );
    key.push_back( OrderDigits[ OrderBase - 1 ] );
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneOrderKey::Between( const CORE::CString& before, const CORE::CString& after )
{GUCEF_TRACE;

    const bool hasBefore = IsValid( before );
    const bool hasAfter = IsValid( after );
    GUCEF::vector< char > key;
    if ( !hasBefore && !hasAfter )
    {
        key.push_back( OrderDigits[ OrderBase / 2 ] );
    }
    else
    if ( !hasAfter || ( hasBefore && Compare( before, 0, after, 0 ) >= 0 ) )
    {
        // nothing lies between equal keys: the callers give the later ones a new key
        KeyAfter( before.C_String(), key );
    }
    else
    if ( !hasBefore )
    {
        KeyBefore( after.C_String(), key );
    }
    else
    {
        const char* a = before.C_String();
        const char* b = after.C_String();
        // the digits that both have, with zeros behind the end of the first
        while ( ( '\0' == *a ? '0' : *a ) == *b )
        {
            key.push_back( *b );
            if ( '\0' != *a )
                ++a;
            ++b;
        }
        const Int32 low = '\0' == *a ? 0 : DigitValue( *a );
        const Int32 high = DigitValue( *b );
        if ( high - low > 1 )
        {
            key.push_back( OrderDigits[ ( low + high ) / 2 ] );
        }
        else
        if ( '\0' != b[ 1 ] )
        {
            key.push_back( *b );
        }
        else
        {
            key.push_back( OrderDigits[ low ] );
            KeyAfter( '\0' == *a ? a : a + 1, key );
        }
    }
    CORE::CString result;
    result.Set( &key[ 0 ], (UInt32) key.size() );
    return result;
}

/*-------------------------------------------------------------------------*/

Int32
CSceneOrderKey::Compare( const CORE::CString& a, UInt64 idA, const CORE::CString& b, UInt64 idB )
{GUCEF_TRACE;

    const unsigned char* textA = reinterpret_cast< const unsigned char* >( a.IsNULLOrEmpty() ? "" : a.C_String() );
    const unsigned char* textB = reinterpret_cast< const unsigned char* >( b.IsNULLOrEmpty() ? "" : b.C_String() );
    while ( *textA == *textB && 0 != *textA )
    {
        ++textA;
        ++textB;
    }
    if ( *textA != *textB )
        return *textA < *textB ? -1 : 1;
    return idA < idB ? -1 : ( idA > idB ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

bool
CSceneOrderKey::IsValid( const CORE::CString& key )
{GUCEF_TRACE;

    if ( key.IsNULLOrEmpty() )
        return false;
    const char* text = key.C_String();
    char last = '0';
    for ( ; '\0' != *text; ++text )
    {
        if ( DigitValue( *text ) < 0 )
            return false;
        last = *text;
    }
    return '0' != last;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
