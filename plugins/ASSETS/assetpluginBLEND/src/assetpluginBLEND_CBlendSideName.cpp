/*
 *  assetpluginBLEND: The name of the other side of a left or right name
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

#include <string.h>

#include "assetpluginBLEND_CBlendSideName.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsSeparator( char c )
{
    return '.' == c || '_' == c || '-' == c || ' ' == c;
}

/** The side words with their casings: the other side is at the same index xor 1 */
static const char* const Words[] = { "left", "right", "Left", "Right", "LEFT", "RIGHT" };
static const char Letters[] = { 'l', 'r', 'L', 'R' };

/** The number of characters of a numbering suffix (".001") at the end */
UInt32
NumberSuffixLength( const char* text, UInt32 size )
{
    UInt32 digits = 0;
    while ( digits < size && text[ size - 1 - digits ] >= '0' && text[ size - 1 - digits ] <= '9' )
        ++digits;
    if ( digits > 0 && digits < size && '.' == text[ size - 1 - digits ] )
        return digits + 1;
    return 0;
}

/** The text of 'text' up to 'size' bytes, with the 'replacementSize' bytes at 'from' replaced by 'replacement', and 'suffix' behind it */
CORE::CString
Replaced( const char* text, UInt32 size, UInt32 from, UInt32 replacedSize, const char* replacement, const char* suffix, UInt32 suffixSize )
{
    CORE::CString result;
    result.Append( text, from );
    result.Append( replacement );
    result.Append( text + from + replacedSize, size - from - replacedSize );
    result.Append( suffix, suffixSize );
    return result;
}

}

/*-------------------------------------------------------------------------*/

bool
CBlendSideName::Flip( const CORE::CString& name, CORE::CString& flipped )
{GUCEF_TRACE;

    flipped = name;
    const char* text = name.C_String();
    const UInt32 fullSize = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    const UInt32 suffixSize = NumberSuffixLength( text, fullSize );
    const UInt32 size = fullSize - suffixSize;
    const char* suffix = text + size;

    // the words: at the end, or at the start
    for ( UInt32 w=0; w<6; ++w )
    {
        const UInt32 wordSize = (UInt32) strlen( Words[ w ] );
        if ( size > wordSize && 0 == memcmp( text + size - wordSize, Words[ w ], wordSize ) )
        {
            flipped = Replaced( text, size, size - wordSize, wordSize, Words[ w ^ 1 ], suffix, suffixSize );
            return true;
        }
        if ( size > wordSize && 0 == memcmp( text, Words[ w ], wordSize ) )
        {
            flipped = Replaced( text, size, 0, wordSize, Words[ w ^ 1 ], suffix, suffixSize );
            return true;
        }
    }

    // a single letter behind a separator at the end, or before a separator at the start
    for ( UInt32 l=0; l<4; ++l )
    {
        const char other[ 2 ] = { Letters[ l ^ 1 ], 0 };
        if ( size > 1 && text[ size - 1 ] == Letters[ l ] && IsSeparator( text[ size - 2 ] ) )
        {
            flipped = Replaced( text, size, size - 1, 1, other, suffix, suffixSize );
            return true;
        }
        if ( size > 1 && text[ 0 ] == Letters[ l ] && IsSeparator( text[ 1 ] ) )
        {
            flipped = Replaced( text, size, 0, 1, other, suffix, suffixSize );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendSideName::Flipped( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString flipped;
    Flip( name, flipped );
    return flipped;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
