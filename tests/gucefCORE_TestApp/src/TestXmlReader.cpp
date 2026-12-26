/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#include <algorithm>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestCanonicalText.h"
#include "TestXmlReader.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

CTestXmlReader::CTestXmlReader( const char* bytes, UInt32 byteCount )
    : m_bytes( bytes )
    , m_byteCount( byteCount )
    , m_position( 0 )
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::GetCanonicalForm( const char* bytes, UInt32 byteCount, CORE::CString& result )
{GUCEF_TRACE;

    CTestXmlReader reader( bytes, byteCount );
    CORE::CString canonical;
    reader.Take( "\xEF\xBB\xBF" );
    const bool isValid = reader.ReadDeclaration() && reader.SkipMisc() && reader.ReadElement( canonical ) && reader.SkipMisc() &&
                         ( reader.m_position == byteCount || reader.Fail( "text after the root element" ) );
    result = isValid ? canonical : reader.m_error;
    return isValid;
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::Fail( const char* reason )
{GUCEF_TRACE;

    m_error = CORE::CString( "at byte " ) + CORE::ToString( m_position ) + ": " + reason;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::IsAt( const char* text ) const
{GUCEF_TRACE;

    const UInt32 size = (UInt32) strlen( text );
    return m_byteCount - m_position >= size && 0 == memcmp( m_bytes+m_position, text, size );
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::Take( const char* text )
{GUCEF_TRACE;

    if ( !IsAt( text ) )
        return false;
    m_position += (UInt32) strlen( text );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::SkipWhiteSpace( void )
{GUCEF_TRACE;

    const UInt32 start = m_position;
    while ( IsAt( " " ) || IsAt( "\t" ) || IsAt( "\n" ) || IsAt( "\r" ) )
        ++m_position;
    return m_position > start;
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::ReadDeclarationItem( const char* name, CORE::CString& value )
{GUCEF_TRACE;

    if ( !Take( name ) )
        return false;
    SkipWhiteSpace();
    if ( !Take( "=" ) )
        return false;
    SkipWhiteSpace();
    const char* quote = IsAt( "'" ) ? "'" : "\"";
    if ( !Take( quote ) )
        return false;
    const UInt32 start = m_position;
    while ( m_position < m_byteCount && !IsAt( quote ) )
        ++m_position;
    value = CORE::CString( m_bytes+start, m_position-start );
    return Take( quote );
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::ReadDeclaration( void )
{GUCEF_TRACE;

    if ( !IsAt( "<?xml " ) && !IsAt( "<?xml\t" ) && !IsAt( "<?xml\r" ) && !IsAt( "<?xml\n" ) )
        return true;
    m_position += 5;
    CORE::CString value;
    SkipWhiteSpace();
    if ( !ReadDeclarationItem( "version", value ) || value != "1.0" )
        return Fail( "version 1.0 expected" );
    bool hasSpace = SkipWhiteSpace();
    if ( IsAt( "encoding" ) )
    {
        if ( !hasSpace || !ReadDeclarationItem( "encoding", value ) || !value.Equals( "UTF-8", false ) )
            return Fail( "encoding UTF-8 expected" );
        hasSpace = SkipWhiteSpace();
    }
    if ( IsAt( "standalone" ) )
    {
        if ( !hasSpace || !ReadDeclarationItem( "standalone", value ) || ( value != "yes" && value != "no" ) )
            return Fail( "standalone yes or no expected" );
        SkipWhiteSpace();
    }
    return Take( "?>" ) || Fail( "'?>' expected" );
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::SkipMisc( void )
{GUCEF_TRACE;

    while ( true )
    {
        SkipWhiteSpace();
        if ( IsAt( "<!--" ) )
        {
            if ( !SkipComment() )
                return false;
        }
        else
        if ( IsAt( "<?" ) )
        {
            if ( !SkipProcessingInstruction() )
                return false;
        }
        else
            return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::SkipComment( void )
{GUCEF_TRACE;

    TBytes ignored;
    Take( "<!--" );
    while ( !IsAt( "--" ) )
    {
        if ( !ReadCharacter( ignored ) )
            return false;
    }
    return Take( "-->" ) || Fail( "'--' in a comment" );
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::SkipProcessingInstruction( void )
{GUCEF_TRACE;

    TBytes target;
    TBytes ignored;
    Take( "<?" );
    if ( !ReadName( target ) )
        return false;
    if ( 3 == target.size() && 'x' == ( target[ 0 ] | 0x20 ) && 'm' == ( target[ 1 ] | 0x20 ) && 'l' == ( target[ 2 ] | 0x20 ) )
        return Fail( "an XML declaration that is not at the start" );
    if ( !IsAt( "?>" ) && !SkipWhiteSpace() )
        return Fail( "white space expected after the target" );
    while ( !Take( "?>" ) )
    {
        if ( !ReadCharacter( ignored ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::ReadCharacter( TBytes& out )
{GUCEF_TRACE;

    UInt32 codePoint = 0;
    if ( m_position >= m_byteCount )
        return Fail( "the document ends too early" );
    const UInt32 size = Utf8SequenceAt( m_bytes+m_position, m_byteCount-m_position, codePoint );
    if ( 0 == size )
        return Fail( "bytes that are not UTF-8" );
    if ( ( codePoint < 0x20 && '\t' != codePoint && '\n' != codePoint && '\r' != codePoint ) || 0xFFFE == codePoint || 0xFFFF == codePoint )
        return Fail( "a character XML does not allow" );
    if ( '\r' == codePoint )
    {
        // every line end is a line feed
        out.push_back( '\n' );
        if ( !Take( "\r\n" ) )
            ++m_position;
        return true;
    }
    out.insert( out.end(), m_bytes+m_position, m_bytes+m_position+size );
    m_position += size;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::ReadReference( TBytes& out )
{GUCEF_TRACE;

    if ( Take( "&amp;" ) )       { out.push_back( '&' );  return true; }
    if ( Take( "&lt;" ) )        { out.push_back( '<' );  return true; }
    if ( Take( "&gt;" ) )        { out.push_back( '>' );  return true; }
    if ( Take( "&quot;" ) )      { out.push_back( '"' );  return true; }
    if ( Take( "&apos;" ) )      { out.push_back( '\'' ); return true; }
    if ( !Take( "&#" ) )
        return Fail( "an entity that is not declared" );

    const UInt32 base = Take( "x" ) ? 16 : 10;
    UInt32 codePoint = 0;
    UInt32 digits = 0;
    while ( m_position < m_byteCount && !IsAt( ";" ) )
    {
        const char c = m_bytes[ m_position ];
        UInt32 digit = 16;
        if ( c >= '0' && c <= '9' )
            digit = c - '0';
        else if ( c >= 'a' && c <= 'f' )
            digit = c - 'a' + 10;
        else if ( c >= 'A' && c <= 'F' )
            digit = c - 'A' + 10;
        if ( digit >= base )
            return Fail( "a digit expected in a character reference" );
        codePoint = codePoint * base + digit;
        if ( codePoint > 0x10FFFF )
            return Fail( "a character reference above U+10FFFF" );
        ++digits;
        ++m_position;
    }
    if ( 0 == digits || !Take( ";" ) )
        return Fail( "a character reference that is not complete" );
    if ( ( codePoint < 0x20 && '\t' != codePoint && '\n' != codePoint && '\r' != codePoint ) ||
         ( codePoint >= 0xD800 && codePoint <= 0xDFFF ) || 0xFFFE == codePoint || 0xFFFF == codePoint )
        return Fail( "a reference to a character XML does not allow" );

    if ( codePoint < 0x80 )
        out.push_back( (char) codePoint );
    else
    {
        if ( codePoint < 0x800 )
            out.push_back( (char) ( 0xC0 | ( codePoint >> 6 ) ) );
        else
        {
            if ( codePoint < 0x10000 )
                out.push_back( (char) ( 0xE0 | ( codePoint >> 12 ) ) );
            else
            {
                out.push_back( (char) ( 0xF0 | ( codePoint >> 18 ) ) );
                out.push_back( (char) ( 0x80 | ( ( codePoint >> 12 ) & 0x3F ) ) );
            }
            out.push_back( (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) ) );
        }
        out.push_back( (char) ( 0x80 | ( codePoint & 0x3F ) ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::IsNameCharacter( UInt32 c, bool isFirst )
{GUCEF_TRACE;

    // the productions NameStartChar and NameChar of XML 1.0, fifth edition
    if ( ':' == c || '_' == c || ( c >= 'A' && c <= 'Z' ) || ( c >= 'a' && c <= 'z' ) || ( c >= 0xC0 && c <= 0x2FF && 0xD7 != c && 0xF7 != c ) ||
         ( c >= 0x370 && c <= 0x1FFF && 0x37E != c ) || 0x200C == c || 0x200D == c || ( c >= 0x2070 && c <= 0x218F ) || ( c >= 0x2C00 && c <= 0x2FEF ) ||
         ( c >= 0x3001 && c <= 0xD7FF ) || ( c >= 0xF900 && c <= 0xFDCF ) || ( c >= 0xFDF0 && c <= 0xFFFD ) || ( c >= 0x10000 && c <= 0xEFFFF ) )
        return true;
    return !isFirst && ( '-' == c || '.' == c || ( c >= '0' && c <= '9' ) || 0xB7 == c || ( c >= 0x300 && c <= 0x36F ) || 0x203F == c || 0x2040 == c );
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::ReadName( TBytes& name )
{GUCEF_TRACE;

    while ( true )
    {
        UInt32 codePoint = 0;
        const UInt32 size = Utf8SequenceAt( m_bytes+m_position, m_byteCount-m_position, codePoint );
        if ( 0 == size || !IsNameCharacter( codePoint, name.empty() ) )
            return !name.empty() || Fail( "a name expected" );
        name.insert( name.end(), m_bytes+m_position, m_bytes+m_position+size );
        m_position += size;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::ReadAttributes( GUCEF::vector< CORE::CString >& attributes, bool& isEmptyElement )
{GUCEF_TRACE;

    GUCEF::vector< CORE::CString > names;
    while ( true )
    {
        const bool hasSpace = SkipWhiteSpace();
        isEmptyElement = Take( "/>" );
        if ( isEmptyElement || Take( ">" ) )
            return true;
        if ( !hasSpace )
            return Fail( "white space expected between attributes" );

        TBytes name;
        TBytes value;
        if ( !ReadName( name ) )
            return false;
        SkipWhiteSpace();
        if ( !Take( "=" ) )
            return Fail( "'=' expected" );
        SkipWhiteSpace();
        const char* quote = IsAt( "'" ) ? "'" : "\"";
        if ( !Take( quote ) )
            return Fail( "a quoted attribute value expected" );
        while ( !Take( quote ) )
        {
            if ( IsAt( "<" ) )
                return Fail( "'<' in an attribute value" );
            if ( IsAt( "&" ) )
            {
                if ( !ReadReference( value ) )
                    return false;
                continue;
            }
            if ( !ReadCharacter( value ) )
                return false;
            // white space that is not written as a reference is a space
            if ( '\t' == value.back() || '\n' == value.back() )
                value.back() = ' ';
        }

        const CORE::CString canonicalName = CanonicalBytes( name );
        if ( std::find( names.begin(), names.end(), canonicalName ) != names.end() )
            return Fail( "an attribute given twice" );
        names.push_back( canonicalName );
        attributes.push_back( canonicalName + "=" + CanonicalBytes( value ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestXmlReader::ReadElement( CORE::CString& canonical )
{GUCEF_TRACE;

    TBytes name;
    TBytes text;
    GUCEF::vector< CORE::CString > attributes;
    CORE::CString children;
    bool isEmptyElement = false;
    if ( !Take( "<" ) )
        return Fail( "an element expected" );
    if ( !ReadName( name ) || !ReadAttributes( attributes, isEmptyElement ) )
        return false;

    while ( !isEmptyElement && !Take( "</" ) )
    {
        if ( IsAt( "]]>" ) )
            return Fail( "']]>' in text" );
        if ( Take( "<![CDATA[" ) )
        {
            while ( !Take( "]]>" ) )
            {
                if ( !ReadCharacter( text ) )
                    return false;
            }
        }
        else
        if ( IsAt( "<!--" ) )
        {
            if ( !SkipComment() )
                return false;
        }
        else
        if ( IsAt( "<?" ) )
        {
            if ( !SkipProcessingInstruction() )
                return false;
        }
        else
        if ( IsAt( "<" ) )
        {
            CORE::CString child;
            if ( !ReadElement( child ) )
                return false;
            children += child;
        }
        else
        if ( IsAt( "&" ) )
        {
            if ( !ReadReference( text ) )
                return false;
        }
        else
        if ( !ReadCharacter( text ) )
            return false;
    }
    if ( !isEmptyElement )
    {
        TBytes endName;
        if ( !ReadName( endName ) )
            return false;
        SkipWhiteSpace();
        if ( endName != name || !Take( ">" ) )
            return Fail( "an end tag that does not match the start tag" );
    }
    canonical = CanonicalElement( CanonicalBytes( name ), attributes, text, children );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestXmlReader::CanonicalBytes( const TBytes& bytes )
{GUCEF_TRACE;

    return bytes.empty() ? CORE::CString() : CanonicalText( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestXmlReader::CanonicalElement( const CORE::CString& name                  ,
                                  GUCEF::vector< CORE::CString >& attributes ,
                                  const TBytes& text                         ,
                                  const CORE::CString& children              )
{GUCEF_TRACE;

    // the white space that lays out the tags is left out
    const bool hasChildren = '<' == children.C_String()[ 0 ];
    TBytes ownText;
    size_t i = 0;
    while ( i < text.size() )
    {
        size_t end = i;
        bool hasLineBreak = false;
        while ( end < text.size() && ( ' ' == text[ end ] || '\t' == text[ end ] || '\n' == text[ end ] || '\r' == text[ end ] ) )
        {
            hasLineBreak = hasLineBreak || '\n' == text[ end ] || '\r' == text[ end ];
            ++end;
        }
        const bool isWholeText = 0 == i && text.size() == end;
        if ( end == i )
            ++end;
        else
        if ( hasLineBreak && ( hasChildren || isWholeText ) )
            i = end;
        ownText.insert( ownText.end(), text.begin()+i, text.begin()+end );
        i = end;
    }

    std::sort( attributes.begin(), attributes.end() );
    CORE::CString canonical = CORE::CString( "<" ) + name;
    for ( size_t a=0; a<attributes.size(); ++a )
        canonical += CORE::CString( "," ) + attributes[ a ];
    return canonical + ":" + CanonicalBytes( ownText ) + children + ">";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestXmlReader::GetCanonicalForm( const CORE::CDataNode& tree )
{GUCEF_TRACE;

    GUCEF::vector< CORE::CString > attributes;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a=tree.AttributeBegin(); a!=tree.AttributeEnd(); ++a )
        attributes.push_back( CanonicalText( (*a).first ) + "=" + CanonicalText( (*a).second.AsString() ) );

    TBytes text;
    if ( tree.HasValue() )
    {
        const CORE::CString value = tree.GetValue().AsString();
        if ( value.ByteSize() > 1 )
            text.assign( value.C_String(), value.C_String()+value.ByteSize()-1 );
    }

    CORE::CString children;
    for ( CORE::CDataNode::const_iterator i=tree.ConstBegin(); i!=tree.ConstEnd(); ++i )
        children += GetCanonicalForm( *(*i) );
    return CanonicalElement( CanonicalText( tree.GetName() ), attributes, text, children );
}

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

