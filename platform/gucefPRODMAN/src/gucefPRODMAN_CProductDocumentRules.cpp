/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CProductDocumentRules.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CProductDocumentRules::MaxTextBytes;
const UInt32 CProductDocumentRules::MaxDescriptionBytes;
const UInt32 CProductDocumentRules::MaxUrlBytes;
const UInt32 CProductDocumentRules::MaxIdentifierBytes;
const UInt32 CProductDocumentRules::MaxLanguageTagBytes;
const UInt32 CProductDocumentRules::MaxVersionBytes;
const UInt32 CProductDocumentRules::MaxApplicationIdBytes;
const UInt32 CProductDocumentRules::MaxProducts;
const UInt32 CProductDocumentRules::MaxChannelsPerProduct;
const UInt32 CProductDocumentRules::MaxComponentsPerProduct;
const UInt32 CProductDocumentRules::MaxStoresPerProduct;
const UInt32 CProductDocumentRules::MaxRepositoriesPerProduct;
const UInt32 CProductDocumentRules::MaxPlatformsPerProduct;
const UInt32 CProductDocumentRules::MaxParentDepth;
const UInt32 CProductDocumentRules::MaxHeroImagesPerProduct;
const UInt32 CProductDocumentRules::MaxNewsItems;
const UInt32 CProductDocumentRules::MaxLanguagesPerText;
const UInt32 CProductDocumentRules::MaxFiltersPerItem;
const UInt32 CProductDocumentRules::MaxRegisteredInstalls;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CProductDocumentRules::ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsIdentifier( const CORE::CString& text )
{GUCEF_TRACE;

    return PATCHER::CReleaseDocumentRules::IsIdentifier( text, MaxIdentifierBytes );
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsText( const CORE::CString& text, UInt32 maxBytes, bool allowEmpty )
{GUCEF_TRACE;

    return PATCHER::CReleaseDocumentRules::IsDisplayText( text, maxBytes, allowEmpty );
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsMultilineText( const CORE::CString& text, UInt32 maxBytes, bool allowEmpty )
{GUCEF_TRACE;

    const UInt32 length = ByteLength( text );
    if ( 0 == length )
        return allowEmpty;
    if ( length > maxBytes || !text.IsFormattingValid() )
        return false;
    const unsigned char* chars = reinterpret_cast< const unsigned char* >( text.C_String() );
    for ( UInt32 i=0; i<length; ++i )
    {
        const unsigned char c = chars[ i ];
        if ( 0 == c || 0x7F == c || ( c < 0x20 && '\n' != c && '\r' != c && '\t' != c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsWebUrl( const CORE::CString& text, bool allowEmpty )
{GUCEF_TRACE;

    const UInt32 length = ByteLength( text );
    if ( 0 == length )
        return allowEmpty;
    if ( length > MaxUrlBytes || !text.IsFormattingValid() )
        return false;
    const CORE::CString lower = text.Lowercase();
    const UInt32 prefix = lower.StartsWith( "https://" ) ? 8 : ( lower.StartsWith( "http://" ) ? 7 : 0 );
    if ( 0 == prefix || length <= prefix )
        return false;
    const unsigned char* chars = reinterpret_cast< const unsigned char* >( text.C_String() );
    for ( UInt32 i=0; i<length; ++i )
        if ( chars[ i ] <= 0x20 || 0x7F == chars[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsRelativePath( const CORE::CString& text, bool allowEmpty )
{GUCEF_TRACE;

    if ( 0 == ByteLength( text ) )
        return allowEmpty;
    return PATCHER::CReleaseValidationReport::ISSUE_NONE == PATCHER::CReleaseDocumentRules::CheckRelativePath( text );
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsLanguageTag( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 length = ByteLength( text );
    if ( 0 == length || length > MaxLanguageTagBytes )
        return false;
    const char* chars = text.C_String();
    if ( !( ( chars[ 0 ] >= 'a' && chars[ 0 ] <= 'z' ) || ( chars[ 0 ] >= 'A' && chars[ 0 ] <= 'Z' ) ) )
        return false;
    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = chars[ i ];
        const bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c;
        if ( !ok )
            return false;
    }
    return '-' != chars[ length - 1 ];
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsColour( const CORE::CString& text, bool allowEmpty )
{GUCEF_TRACE;

    const UInt32 length = ByteLength( text );
    if ( 0 == length )
        return allowEmpty;
    if ( ( 7 != length && 9 != length ) || '#' != text.C_String()[ 0 ] )
        return false;
    const char* chars = text.C_String();
    for ( UInt32 i=1; i<length; ++i )
    {
        const char c = chars[ i ];
        const bool ok = ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) || ( c >= 'A' && c <= 'F' );
        if ( !ok )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Splits a version into up to four numbers; false when it is not one */
static bool
ParseVersion( const CORE::CString& text, UInt64* numbers )
{GUCEF_TRACE;

    for ( UInt32 n=0; n<4; ++n )
        numbers[ n ] = 0;
    const UInt32 length = CProductDocumentRules::ByteLength( text );
    if ( 0 == length || length > CProductDocumentRules::MaxVersionBytes )
        return false;
    const char* chars = text.C_String();
    UInt32 index = 0;
    UInt32 digits = 0;
    for ( UInt32 i=0; i<=length; ++i )
    {
        const char c = i < length ? chars[ i ] : '.';
        if ( c >= '0' && c <= '9' )
        {
            if ( ++digits > 9 )
                return false;
            numbers[ index ] = numbers[ index ] * 10 + (UInt64) ( c - '0' );
        }
        else
        if ( '.' == c && digits > 0 )
        {
            digits = 0;
            if ( i < length && ++index > 3 )
                return false;
        }
        else
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsVersion( const CORE::CString& text, bool allowEmpty )
{GUCEF_TRACE;

    if ( 0 == ByteLength( text ) )
        return allowEmpty;
    UInt64 numbers[ 4 ];
    return ParseVersion( text, numbers );
}

/*-------------------------------------------------------------------------*/

Int32
CProductDocumentRules::CompareVersions( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    UInt64 left[ 4 ];
    UInt64 right[ 4 ];
    ParseVersion( a, left );
    ParseVersion( b, right );
    for ( UInt32 n=0; n<4; ++n )
    {
        if ( left[ n ] < right[ n ] )
            return -1;
        if ( left[ n ] > right[ n ] )
            return 1;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsPlatformKey( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 length = ByteLength( text );
    if ( 0 == length || length > 64 )
        return false;
    const char* chars = text.C_String();
    bool dash = false;
    UInt32 partLength = 0;
    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = chars[ i ];
        if ( '-' == c )
        {
            if ( dash || 0 == partLength )
                return false;
            dash = true;
            partLength = 0;
        }
        else
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '_' == c )
            ++partLength;
        else
            return false;
    }
    return partLength > 0;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::Contains( const CORE::CString::StringVector& values, const CORE::CString& text )
{GUCEF_TRACE;

    for ( size_t i=0; i<values.size(); ++i )
        if ( values[ i ] == text )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::IsIdentifierList( const CORE::CString::StringVector& values, UInt32 maxCount )
{GUCEF_TRACE;

    if ( values.size() > maxCount )
        return false;
    for ( size_t i=0; i<values.size(); ++i )
    {
        if ( !IsIdentifier( values[ i ] ) )
            return false;
        for ( size_t j=0; j<i; ++j )
            if ( values[ j ] == values[ i ] )
                return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::ReadList( const CORE::CDataNode& node, const CORE::CString& name, UInt32 maxCount, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    values.clear();
    node.GetStringListByName( name, values );
    if ( values.size() > maxCount )
    {
        values.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::WriteList( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return true;
    return node.SetValuesOfChildByName( name, values );
}

/*-------------------------------------------------------------------------*/

bool
CProductDocumentRules::ReadBoundedUInt32( const CORE::CDataNode& node, const CORE::CString& name, UInt32 defaultValue, UInt32 maxValue, UInt32& value )
{GUCEF_TRACE;

    UInt64 wide = defaultValue;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( node, name, false, defaultValue, wide ) || wide > maxValue )
        return false;
    value = (UInt32) wide;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductDocumentRules::AddProblem( CORE::CString::StringVector& problems, const CORE::CString& where, const CORE::CString& what )
{GUCEF_TRACE;

    problems.push_back( where + ": " + what );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductDocumentRules::JoinProblems( const CORE::CString::StringVector& problems, UInt32 maxProblems )
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<problems.size() && i<maxProblems; ++i )
        text += ( 0 == i ? "" : "; " ) + problems[ i ];
    if ( problems.size() > maxProblems )
        text += "; and " + CORE::ToString( (UInt32) ( problems.size() - maxProblems ) ) + " more";
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
