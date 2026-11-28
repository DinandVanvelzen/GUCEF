/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CReleaseDocumentRules.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CReleaseDocumentRules::MaxPathBytes;
const UInt32 CReleaseDocumentRules::MaxSegmentBytes;
const UInt32 CReleaseDocumentRules::MaxIdentifierBytes;
const UInt32 CReleaseDocumentRules::MaxTextBytes;
const UInt32 CReleaseDocumentRules::DigestHexDigits;
const UInt32 CReleaseDocumentRules::MaxFiles;
const UInt32 CReleaseDocumentRules::MaxComponents;
const UInt32 CReleaseDocumentRules::MaxPlatforms;
const UInt64 CReleaseDocumentRules::MaxTotalSize = ( (UInt64) 1 ) << 46;

const CORE::CString CReleaseDocumentRules::ReservedTopLevelSegment = ".patch";
const CORE::CString CReleaseDocumentRules::EmptySha256Hex = "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";

static const UInt32 MaxAttributeNameBytes = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The number of bytes of the UTF-8, without the terminator */
static UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** Whether a NUL hides inside the text: the C string ends before the bytes do */
static bool
HasEmbeddedNul( const CORE::CString& text )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    if ( GUCEF_NULL == chars )
        return false;
    return strlen( chars ) != ByteLength( text );
}

/*-------------------------------------------------------------------------*/

static bool
IsIdentifierChar( char c )
{GUCEF_TRACE;

    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c;
}

/*-------------------------------------------------------------------------*/

/** Whether a segment, without its extension, is one of the device names of Windows */
static bool
IsWindowsDeviceName( const char* segment, UInt32 length )
{GUCEF_TRACE;

    UInt32 stem = 0;
    while ( stem < length && '.' != segment[ stem ] )
        ++stem;
    char upper[ 5 ] = { 0, 0, 0, 0, 0 };
    if ( stem < 3 || stem > 4 )
        return false;
    for ( UInt32 i=0; i<stem; ++i )
        upper[ i ] = ( segment[ i ] >= 'a' && segment[ i ] <= 'z' ) ? (char) ( segment[ i ] - 'a' + 'A' ) : segment[ i ];
    if ( 3 == stem )
        return 0 == strcmp( upper, "CON" ) || 0 == strcmp( upper, "PRN" ) || 0 == strcmp( upper, "AUX" ) || 0 == strcmp( upper, "NUL" );
    return ( 0 == strncmp( upper, "COM", 3 ) || 0 == strncmp( upper, "LPT", 3 ) ) && upper[ 3 ] >= '1' && upper[ 3 ] <= '9';
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseDocumentRules::SLimits::SLimits( void )
    : maxFiles( MaxFiles )
    , maxComponents( MaxComponents )
    , maxPlatforms( MaxPlatforms )
    , maxTotalSize( MaxTotalSize )
    , maxFileSize( MaxTotalSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::SPathLess::operator()( const CORE::CString& a, const CORE::CString& b ) const
{GUCEF_TRACE;

    return ComparePaths( a, b ) < 0;
}

/*-------------------------------------------------------------------------*/

Int32
CReleaseDocumentRules::ComparePaths( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    const char* aChars = a.C_String();
    const char* bChars = b.C_String();
    return strcmp( GUCEF_NULL != aChars ? aChars : "", GUCEF_NULL != bChars ? bChars : "" );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::IsIdentifier( const CORE::CString& text, UInt32 maxBytes )
{GUCEF_TRACE;

    UInt32 length = ByteLength( text );
    if ( 0 == length || length > maxBytes || HasEmbeddedNul( text ) )
        return false;
    const char* chars = text.C_String();
    bool onlyDots = true;
    for ( UInt32 i=0; i<length; ++i )
    {
        if ( !IsIdentifierChar( chars[ i ] ) )
            return false;
        if ( '.' != chars[ i ] )
            onlyDots = false;
    }

    // "." and ".." name directories, not products or channels: an identifier ends up as a path segment of a repository
    return !onlyDots;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::IsDisplayText( const CORE::CString& text, UInt32 maxBytes, bool allowEmpty )
{GUCEF_TRACE;

    UInt32 length = ByteLength( text );
    if ( 0 == length )
        return allowEmpty;
    if ( length > maxBytes || HasEmbeddedNul( text ) || !text.IsFormattingValid() )
        return false;
    const unsigned char* chars = reinterpret_cast< const unsigned char* >( text.C_String() );
    for ( UInt32 i=0; i<length; ++i )
        if ( chars[ i ] < 0x20 || 0x7F == chars[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CReleaseValidationReport::TIssueCode
CReleaseDocumentRules::CheckRelativePath( const CORE::CString& path )
{GUCEF_TRACE;

    UInt32 length = ByteLength( path );
    if ( 0 == length )
        return CReleaseValidationReport::ISSUE_PATH_EMPTY;
    if ( length > MaxPathBytes )
        return CReleaseValidationReport::ISSUE_PATH_TOO_LONG;

    const unsigned char* chars = reinterpret_cast< const unsigned char* >( path.C_String() );
    for ( UInt32 i=0; i<length; ++i )
    {
        if ( chars[ i ] < 0x20 || 0x7F == chars[ i ] )
            return CReleaseValidationReport::ISSUE_PATH_CONTROL_CHARACTER;
    }
    if ( !path.IsFormattingValid() )
        return CReleaseValidationReport::ISSUE_PATH_INVALID_UTF8;
    if ( '/' == chars[ 0 ] )
        return CReleaseValidationReport::ISSUE_PATH_ABSOLUTE;
    if ( length >= 2 && ':' == chars[ 1 ] && ( ( chars[ 0 ] >= 'a' && chars[ 0 ] <= 'z' ) || ( chars[ 0 ] >= 'A' && chars[ 0 ] <= 'Z' ) ) )
        return CReleaseValidationReport::ISSUE_PATH_DRIVE_LETTER;
    for ( UInt32 i=0; i<length; ++i )
    {
        if ( '\\' == chars[ i ] )
            return CReleaseValidationReport::ISSUE_PATH_BACKSLASH;
        if ( ':' == chars[ i ] )
            return CReleaseValidationReport::ISSUE_PATH_INVALID_CHARACTER;
    }

    // the segments
    UInt32 segmentStart = 0;
    for ( UInt32 i=0; i<=length; ++i )
    {
        if ( i < length && '/' != chars[ i ] )
            continue;
        UInt32 segmentLength = i - segmentStart;
        const char* segment = reinterpret_cast< const char* >( chars + segmentStart );
        if ( 0 == segmentLength )
            return CReleaseValidationReport::ISSUE_PATH_EMPTY_SEGMENT;
        if ( segmentLength > MaxSegmentBytes )
            return CReleaseValidationReport::ISSUE_PATH_SEGMENT_TOO_LONG;
        if ( ( 1 == segmentLength && '.' == segment[ 0 ] ) || ( 2 == segmentLength && '.' == segment[ 0 ] && '.' == segment[ 1 ] ) )
            return CReleaseValidationReport::ISSUE_PATH_DOT_SEGMENT;
        if ( 0 == segmentStart && segmentLength == ByteLength( ReservedTopLevelSegment ) &&
             0 == strncmp( segment, ReservedTopLevelSegment.C_String(), segmentLength ) )
            return CReleaseValidationReport::ISSUE_PATH_RESERVED;
        segmentStart = i + 1;
    }
    return CReleaseValidationReport::ISSUE_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::IsPortablePath( const CORE::CString& path )
{GUCEF_TRACE;

    UInt32 length = ByteLength( path );
    const char* chars = path.C_String();
    if ( GUCEF_NULL == chars )
        return true;
    UInt32 segmentStart = 0;
    for ( UInt32 i=0; i<=length; ++i )
    {
        if ( i < length )
        {
            char c = chars[ i ];
            if ( '<' == c || '>' == c || '"' == c || '|' == c || '?' == c || '*' == c )
                return false;
            if ( '/' != c )
                continue;
        }
        UInt32 segmentLength = i - segmentStart;
        if ( segmentLength > 0 )
        {
            char last = chars[ i - 1 ];
            if ( '.' == last || ' ' == last )
                return false;
            if ( IsWindowsDeviceName( chars + segmentStart, segmentLength ) )
                return false;
        }
        segmentStart = i + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseDocumentRules::FoldCase( const CORE::CString& path )
{GUCEF_TRACE;

    return path.Lowercase();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseDocumentRules::GetParentPath( const CORE::CString& path )
{GUCEF_TRACE;

    const char* chars = path.C_String();
    UInt32 length = ByteLength( path );
    if ( GUCEF_NULL == chars )
        return CORE::CString::Empty;
    for ( UInt32 i=length; i>0; --i )
    {
        if ( '/' == chars[ i - 1 ] )
        {
            CORE::CString parent;
            parent.Set( chars, i - 1 );
            return parent;
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::ParseDecimalUInt64( const CORE::CString& text, UInt64& value )
{GUCEF_TRACE;

    UInt32 length = ByteLength( text );
    if ( 0 == length || length > 20 || HasEmbeddedNul( text ) )
        return false;
    const char* chars = text.C_String();
    UInt64 result = 0;
    for ( UInt32 i=0; i<length; ++i )
    {
        if ( chars[ i ] < '0' || chars[ i ] > '9' )
            return false;
        UInt64 digit = (UInt64) ( chars[ i ] - '0' );
        if ( result > ( GUCEF_UINT64MAX - digit ) / 10 )
            return false;
        result = result * 10 + digit;
    }
    value = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::AddWithLimit( UInt64& total, UInt64 amount, UInt64 limit )
{GUCEF_TRACE;

    if ( total > limit || amount > limit - total )
        return false;
    total += amount;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::ReadUInt64( const CORE::CDataNode& node, const CORE::CString& name, bool required, UInt64 defaultValue, UInt64& value )
{GUCEF_TRACE;

    const CORE::CVariant& field = node.GetAttributeValueOrChildValueByName( name );
    if ( field.IsNULLOrEmpty() )
    {
        if ( required )
            return false;
        value = defaultValue;
        return true;
    }
    if ( field.IsBoolean() )
        return false;
    return ParseDecimalUInt64( field.AsString( CORE::CString::Empty, false ), value );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::ReadBool( const CORE::CDataNode& node, const CORE::CString& name, bool defaultValue, bool& value )
{GUCEF_TRACE;

    const CORE::CVariant& field = node.GetAttributeValueOrChildValueByName( name );
    if ( field.IsNULLOrEmpty() )
    {
        value = defaultValue;
        return true;
    }
    if ( field.IsBoolean() )
    {
        value = field.AsBool( defaultValue, false );
        return true;
    }
    CORE::CString text = field.AsString( CORE::CString::Empty, false );
    if ( "true" == text )
    {
        value = true;
        return true;
    }
    if ( "false" == text )
    {
        value = false;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseDocumentRules::ReadString( const CORE::CDataNode& node, const CORE::CString& name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, false );
}

/*-------------------------------------------------------------------------*/

void
CReleaseDocumentRules::WriteUInt64( CORE::CDataNode& node, const CORE::CString& name, UInt64 value )
{GUCEF_TRACE;

    node.SetAttribute( name, CORE::CString( CORE::UInt64ToString( value ) ) );
}

/*-------------------------------------------------------------------------*/

void
CReleaseDocumentRules::WriteStringMap( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringMap& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return;
    CORE::CDataNode* mapNode = node.AddChild( name, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == mapNode )
        return;
    CORE::CString::StringMap::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        mapNode->SetAttribute( (*i).first, (*i).second );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::ReadStringMap( const CORE::CDataNode& node, const CORE::CString& name, UInt32 maxEntries, CORE::CString::StringMap& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* mapNode = node.FindChild( name );
    if ( GUCEF_NULL == mapNode )
    {
        // a map written as text, or a stray value under the name, is not a map
        return node.GetAttributeValueOrChildValueByName( name ).IsNULLOrEmpty();
    }
    if ( mapNode->GetAttCount() + mapNode->GetNrOfDirectChildNodes() > maxEntries )
        return false;
    for ( UInt32 a=0; a<mapNode->GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = mapNode->GetAttribute( a );
        if ( GUCEF_NULL == attribute )
            return false;
        values[ attribute->first ] = attribute->second.AsString( CORE::CString::Empty, false );
    }
    CORE::CDataNode::const_iterator c = mapNode->ConstBegin();
    while ( c != mapNode->ConstEnd() )
    {
        const CORE::CDataNode* child = (*c);
        if ( GUCEF_NULL == child || child->GetNrOfDirectChildNodes() > 0 || child->GetAttCount() > 0 || child->GetName().IsNULLOrEmpty() )
            return false;
        values[ child->GetName() ] = child->GetValue().AsString( CORE::CString::Empty, false );
        ++c;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseDocumentRules::AreValidAttributes( const CORE::CString::StringMap& attributes, UInt32 maxEntries )
{GUCEF_TRACE;

    if ( attributes.size() > maxEntries )
        return false;
    CORE::CString::StringMap::const_iterator i = attributes.begin();
    while ( i != attributes.end() )
    {
        if ( !IsIdentifier( (*i).first, MaxAttributeNameBytes ) || !IsDisplayText( (*i).second, MaxTextBytes, true ) )
            return false;
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
