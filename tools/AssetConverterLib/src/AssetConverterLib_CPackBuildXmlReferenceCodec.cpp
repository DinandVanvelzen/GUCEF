/*
 *  AssetConverterLib: the references of XML files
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

#include "AssetConverterLib_CPackBuildXmlReferenceCodec.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCESELECTOR_H
#include "AssetConverterLib_CPackBuildReferenceSelector.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCESELECTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCESELECTOR_H ? */

/*-------------------------------------------------------------------------//

//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxXmlDepth = 200;

/** an attribute of an element of an XML file */
class CXmlAttributeSpan
{
    public:

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    /** Decoded */
    const CORE::CString& GetText( void ) const { return m_text; }
    CORE::CString& GetText( void ) { return m_text; }

    /** Between the quotes */
    UInt32 GetValueStart( void ) const { return m_valueStart; }
    void SetValueStart( UInt32 value ) { m_valueStart = value; }

    UInt32 GetValueEnd( void ) const { return m_valueEnd; }
    void SetValueEnd( UInt32 value ) { m_valueEnd = value; }

    CXmlAttributeSpan( void )
        : m_name(), m_text(), m_valueStart( 0 ), m_valueEnd( 0 )
    {
    }

    private:

    CORE::CString m_name;
    CORE::CString m_text;
    UInt32 m_valueStart;
    UInt32 m_valueEnd;
};

/** where an element of an XML file stands */
class CXmlElementSpan
{
    public:

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    /** Decoded, of an element with text only */
    const CORE::CString& GetText( void ) const { return m_text; }
    CORE::CString& GetText( void ) { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    UInt32 GetStart( void ) const { return m_start; }
    void SetStart( UInt32 value ) { m_start = value; }

    UInt32 GetEnd( void ) const { return m_end; }
    void SetEnd( UInt32 value ) { m_end = value; }

    /** The "/>" or ">" of the start tag */
    UInt32 GetTagEnd( void ) const { return m_tagEnd; }
    void SetTagEnd( UInt32 value ) { m_tagEnd = value; }

    UInt32 GetTextStart( void ) const { return m_textStart; }
    void SetTextStart( UInt32 value ) { m_textStart = value; }

    UInt32 GetTextEnd( void ) const { return m_textEnd; }
    void SetTextEnd( UInt32 value ) { m_textEnd = value; }

    /** No child elements and no mix of text and markup */
    bool HasText( void ) const { return m_hasText; }
    void SetHasText( bool value ) { m_hasText = value; }

    /** Text split up by markup */
    bool IsMixed( void ) const { return m_isMixed; }
    void SetIsMixed( bool value ) { m_isMixed = value; }

    Int32 GetParent( void ) const { return m_parent; }
    void SetParent( Int32 value ) { m_parent = value; }

    const GUCEF::vector< CXmlAttributeSpan >& GetAttributes( void ) const { return m_attributes; }
    GUCEF::vector< CXmlAttributeSpan >& GetAttributes( void ) { return m_attributes; }

    const GUCEF::vector< UInt32 >& GetChildren( void ) const { return m_children; }
    GUCEF::vector< UInt32 >& GetChildren( void ) { return m_children; }

    CXmlElementSpan( void )
        : m_name(), m_text(), m_start( 0 ), m_end( 0 ), m_tagEnd( 0 ), m_textStart( 0 ), m_textEnd( 0 ), m_hasText( false ), m_isMixed( false ), m_parent( -1 ), m_attributes(), m_children()
    {
    }

    const CXmlAttributeSpan* FindAttribute( const CORE::CString& attributeName ) const
    {
        for ( size_t i=0; i<m_attributes.size(); ++i )
            if ( m_attributes[ i ].GetName() == attributeName )
                return &m_attributes[ i ];
        return GUCEF_NULL;
    }

    private:

    CORE::CString m_name;
    CORE::CString m_text;
    UInt32 m_start;
    UInt32 m_end;
    UInt32 m_tagEnd;
    UInt32 m_textStart;
    UInt32 m_textEnd;
    bool m_hasText;
    bool m_isMixed;
    Int32 m_parent;
    GUCEF::vector< CXmlAttributeSpan > m_attributes;
    GUCEF::vector< UInt32 > m_children;
};

typedef GUCEF::vector< CXmlElementSpan > TXmlElementSpanVector;

/*-------------------------------------------------------------------------*/

bool
IsXmlSpace( char c )
{GUCEF_TRACE;

    return ' ' == c || '\t' == c || '\r' == c || '\n' == c;
}

/*-------------------------------------------------------------------------*/

bool
DecodeXmlText( const char* text, UInt32 length, CORE::CString& decoded )
{GUCEF_TRACE;

    GUCEF::vector< char > out;
    UInt32 i = 0;
    while ( i < length )
    {
        if ( '&' != text[ i ] )
        {
            out.push_back( text[ i++ ] );
            continue;
        }
        UInt32 end = i + 1;
        while ( end < length && ';' != text[ end ] )
            ++end;
        if ( end >= length )
            return false;
        const CORE::CString entity = CIPackBuildReferenceCodec::ToText( text + i + 1, end - i - 1 );
        if ( entity == "amp" )
            out.push_back( '&' );
        else if ( entity == "lt" )
            out.push_back( '<' );
        else if ( entity == "gt" )
            out.push_back( '>' );
        else if ( entity == "quot" )
            out.push_back( '"' );
        else if ( entity == "apos" )
            out.push_back( '\'' );
        else
        {
            const char* digits = entity.C_String();
            if ( '#' != digits[ 0 ] )
                return false;
            const bool isHex = 'x' == digits[ 1 ];
            char* stop = GUCEF_NULL;
            const unsigned long cp = strtoul( digits + ( isHex ? 2 : 1 ), &stop, isHex ? 16 : 10 );
            if ( GUCEF_NULL == stop || '\0' != *stop || 0 == cp || cp > 0x10FFFF )
                return false;
            CORE::CUtf8String::AppendCodepointTo( (UInt32) cp, out );
        }
        i = end + 1;
    }
    decoded = out.empty() ? CORE::CString::Empty : CIPackBuildReferenceCodec::ToText( &out[ 0 ], out.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** reads the elements of an XML file with their places */
class CXmlSpanReader
{
    public:

    CXmlSpanReader( const char* text, UInt32 size, TXmlElementSpanVector& elements )
        : m_text( text ), m_size( size ), m_pos( 0 ), m_elements( elements )
    {
    }

    bool Read( UInt32 start, CORE::CString& reason )
    {
        m_pos = start;
        bool ok = SkipMisc() && ReadElement( -1, 0 ) && SkipMisc() && m_pos == m_size;
        if ( !ok )
            reason = "The file is not valid XML at byte " + CORE::ToString( m_pos );
        return ok;
    }

    private:

    bool StartsWith( const char* literal ) const
    {
        const UInt32 length = (UInt32) strlen( literal );
        return m_pos + length <= m_size && 0 == memcmp( m_text + m_pos, literal, length );
    }

    bool SkipPast( const char* literal )
    {
        while ( m_pos < m_size )
        {
            if ( StartsWith( literal ) )
            {
                m_pos += (UInt32) strlen( literal );
                return true;
            }
            ++m_pos;
        }
        return false;
    }

    /** space, comments, processing instructions and a document type without an internal subset */
    bool SkipMisc( void )
    {
        for ( ;; )
        {
            while ( m_pos < m_size && IsXmlSpace( m_text[ m_pos ] ) )
                ++m_pos;
            if ( StartsWith( "<!--" ) )
            {
                if ( !SkipPast( "-->" ) )
                    return false;
            }
            else if ( StartsWith( "<?" ) )
            {
                if ( !SkipPast( "?>" ) )
                    return false;
            }
            else if ( StartsWith( "<!DOCTYPE" ) )
            {
                if ( !SkipPast( ">" ) )
                    return false;
            }
            else
                return true;
        }
    }

    CORE::CString ReadName( void )
    {
        const UInt32 start = m_pos;
        while ( m_pos < m_size && !IsXmlSpace( m_text[ m_pos ] ) && GUCEF_NULL == strchr( "<>/=\"'", m_text[ m_pos ] ) )
            ++m_pos;
        return CIPackBuildReferenceCodec::ToText( m_text + start, m_pos - start );
    }

    void SkipSpace( void )
    {
        while ( m_pos < m_size && IsXmlSpace( m_text[ m_pos ] ) )
            ++m_pos;
    }

    bool ReadElement( Int32 parent, UInt32 depth )
    {
        if ( depth > MaxXmlDepth || m_pos >= m_size || '<' != m_text[ m_pos ] )
            return false;

        const UInt32 self = (UInt32) m_elements.size();
        m_elements.push_back( CXmlElementSpan() );
        m_elements[ self ].SetParent( parent );
        m_elements[ self ].SetStart( m_pos );
        if ( parent >= 0 )
            m_elements[ parent ].GetChildren().push_back( self );

        ++m_pos;
        const CORE::CString name = ReadName();
        if ( name.IsNULLOrEmpty() )
            return false;
        m_elements[ self ].SetName( name );

        for ( ;; )
        {
            const UInt32 beforeSpace = m_pos;
            SkipSpace();
            if ( StartsWith( "/>" ) )
            {
                m_elements[ self ].SetTagEnd( beforeSpace );
                m_pos += 2;
                m_elements[ self ].SetEnd( m_pos );
                return true;
            }
            if ( StartsWith( ">" ) )
            {
                m_elements[ self ].SetTagEnd( beforeSpace );
                ++m_pos;
                break;
            }
            CXmlAttributeSpan attribute;
            attribute.SetName( ReadName() );
            SkipSpace();
            if ( attribute.GetName().IsNULLOrEmpty() || m_pos >= m_size || '=' != m_text[ m_pos ] )
                return false;
            ++m_pos;
            SkipSpace();
            if ( m_pos >= m_size || ( '"' != m_text[ m_pos ] && '\'' != m_text[ m_pos ] ) )
                return false;
            const char quote = m_text[ m_pos++ ];
            attribute.SetValueStart( m_pos );
            while ( m_pos < m_size && quote != m_text[ m_pos ] )
                ++m_pos;
            if ( m_pos >= m_size )
                return false;
            attribute.SetValueEnd( m_pos++ );
            if ( !DecodeXmlText( m_text + attribute.GetValueStart(), attribute.GetValueEnd() - attribute.GetValueStart(), attribute.GetText() ) )
                return false;
            m_elements[ self ].GetAttributes().push_back( attribute );
        }

        // the content: what stands between the tags, apart from space
        const UInt32 contentStart = m_pos;
        UInt32 markup = 0;
        UInt32 textRuns = 0;
        UInt32 cdataStart = 0;
        UInt32 cdataEnd = 0;
        UInt32 first = 0;
        UInt32 last = 0;
        for ( ;; )
        {
            if ( m_pos >= m_size )
                return false;
            if ( StartsWith( "</" ) )
                break;
            if ( StartsWith( "<![CDATA[" ) )
            {
                cdataStart = m_pos;
                if ( !SkipPast( "]]>" ) )
                    return false;
                cdataEnd = m_pos;
                ++textRuns;
                ++markup;
            }
            else if ( StartsWith( "<!--" ) )
            {
                if ( !SkipPast( "-->" ) )
                    return false;
                markup += 2;
            }
            else if ( StartsWith( "<?" ) )
            {
                if ( !SkipPast( "?>" ) )
                    return false;
                markup += 2;
            }
            else if ( '<' == m_text[ m_pos ] )
            {
                if ( !ReadElement( (Int32) self, depth+1 ) )
                    return false;
                markup += 2;
            }
            else
            {
                if ( !IsXmlSpace( m_text[ m_pos ] ) )
                {
                    if ( 0 == last || last < cdataEnd )
                        ++textRuns;
                    if ( 0 == first )
                        first = m_pos;
                    last = m_pos + 1;
                }
                ++m_pos;
            }
        }
        const UInt32 contentEnd = m_pos;
        m_pos += 2;
        if ( ReadName() != name )
            return false;
        SkipSpace();
        if ( !StartsWith( ">" ) )
            return false;
        ++m_pos;
        m_elements[ self ].SetEnd( m_pos );

        CXmlElementSpan& element = m_elements[ self ];
        if ( 0 == markup && 1 == textRuns )
        {
            element.SetTextStart( first );
            element.SetTextEnd( last );
            element.SetHasText( DecodeXmlText( m_text + first, last - first, element.GetText() ) );
            return element.HasText();
        }
        if ( 1 == markup && 1 == textRuns && 0 == first )
        {
            element.SetTextStart( cdataStart );
            element.SetTextEnd( cdataEnd );
            element.SetText( CIPackBuildReferenceCodec::ToText( m_text + cdataStart + 9, cdataEnd - cdataStart - 12 ) );
            element.SetHasText( true );
            return true;
        }
        element.SetIsMixed( textRuns > 0 && element.GetChildren().empty() );
        if ( 0 == markup && 0 == textRuns )
        {
            element.SetTextStart( contentStart );
            element.SetTextEnd( contentEnd );
        }
        return true;
    }

    const char* m_text;
    UInt32 m_size;
    UInt32 m_pos;
    TXmlElementSpanVector& m_elements;
};

/*-------------------------------------------------------------------------*/

bool
ReadXmlSpans( const CORE::CDynamicBuffer& file, const char*& text, TXmlElementSpanVector& elements, CORE::CString& reason )
{GUCEF_TRACE;

    UInt32 size = 0;
    UInt32 start = 0;
    if ( !CIPackBuildReferenceCodec::GetFileText( file, text, size, start, reason ) )
        return false;
    CXmlSpanReader reader( text, size, elements );
    return reader.Read( start, reason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeXmlPlace( const TXmlElementSpanVector& elements, UInt32 element )
{GUCEF_TRACE;

    CORE::CString place;
    for ( Int32 i=(Int32) element; i >= 0; i = elements[ i ].GetParent() )
    {
        CORE::CString step( "/" + elements[ i ].GetName() );
        const Int32 parent = elements[ i ].GetParent();
        if ( parent >= 0 )
        {
            UInt32 position = 0;
            UInt32 count = 0;
            for ( size_t c=0; c<elements[ parent ].GetChildren().size(); ++c )
            {
                const UInt32 sibling = elements[ parent ].GetChildren()[ c ];
                if ( elements[ sibling ].GetName() != elements[ i ].GetName() )
                    continue;
                ++count;
                if ( sibling == (UInt32) i )
                    position = count;
            }
            if ( count > 1 )
                step += "[" + CORE::ToString( position ) + "]";
        }
        place = step + place;
    }
    return place;
}

/*-------------------------------------------------------------------------*/

bool
CollectXmlReferences( const TXmlElementSpanVector& elements, UInt32 element, CORE::CString::StringVector& path, GUCEF::vector< UInt32 >& chain,
                      const GUCEF::vector< CPackBuildReferenceSelector >& selectors, TPackBuildReferenceVector& references, CORE::CString& reason )
{GUCEF_TRACE;

    const CXmlElementSpan& span = elements[ element ];
    for ( size_t d=0; d<selectors.size(); ++d )
    {
        const CORE::CString::StringVector& segments = selectors[ d ].GetSegments();
        const bool isAttribute = !segments.empty() && '@' == segments.back().C_String()[ 0 ];

        CPackBuildReference reference;
        if ( isAttribute )
        {
            const CORE::CString name = CIPackBuildReferenceCodec::ToText( segments.back().C_String() + 1, segments.back().ByteSize() - 2 );
            const CXmlAttributeSpan* attribute = span.FindAttribute( name );
            if ( GUCEF_NULL == attribute || attribute->GetText().IsNULLOrEmpty() )
                continue;
            path.push_back( segments.back() );
            const bool matches = selectors[ d ].Matches( path );
            path.pop_back();
            if ( !matches )
                continue;
            reference.SetValue( attribute->GetText() );
            reference.SetPlace( MakeXmlPlace( elements, element ) + "/" + segments.back() );
            reference.SetOffset( attribute->GetValueStart() );
            reference.SetLength( attribute->GetValueEnd() - attribute->GetValueStart() );
        }
        else
        {
            if ( span.IsMixed() && selectors[ d ].Matches( path ) )
            {
                reason = "The value at " + MakeXmlPlace( elements, element ) + " is split up by markup";
                return false;
            }
            if ( !span.HasText() || span.GetText().IsNULLOrEmpty() || !selectors[ d ].Matches( path ) )
                continue;
            reference.SetValue( span.GetText() );
            reference.SetPlace( MakeXmlPlace( elements, element ) );
            reference.SetOffset( span.GetTextStart() );
            reference.SetLength( span.GetTextEnd() - span.GetTextStart() );
        }

        // the entry is the element at the level of the last "*", or the one that holds the reference
        size_t level = chain.size() - 1;
        for ( size_t s=0; s<segments.size() && s<chain.size(); ++s )
            if ( segments[ s ] == "*" )
                level = s;
        const CXmlElementSpan& entry = elements[ chain[ level ] ];
        reference.SetEntryOffset( entry.GetStart() );
        reference.SetEntryLength( entry.GetParent() >= 0 ? entry.GetEnd() - entry.GetStart() : 0 );
        reference.SetDeclaration( (UInt32) d );
        references.push_back( reference );
    }

    for ( size_t c=0; c<span.GetChildren().size(); ++c )
    {
        const UInt32 child = span.GetChildren()[ c ];
        path.push_back( elements[ child ].GetName() );
        chain.push_back( child );
        const bool ok = CollectXmlReferences( elements, child, path, chain, selectors, references, reason );
        path.pop_back();
        chain.pop_back();
        if ( !ok )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

CPackBuildXmlReferenceCodec::CPackBuildXmlReferenceCodec( void )
    : CIPackBuildReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildXmlReferenceCodec::~CPackBuildXmlReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildXmlReferenceCodec::GetName( void ) const
{GUCEF_TRACE;

    return "xml";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildXmlReferenceCodec::FindReferences( const CORE::CDynamicBuffer& file, const TPackProjectIndexReferenceVector& declarations, TPackBuildReferenceVector& references, CORE::CString& reason ) const
{GUCEF_TRACE;

    references.clear();
    GUCEF::vector< CPackBuildReferenceSelector > selectors( declarations.size() );
    for ( size_t i=0; i<declarations.size(); ++i )
        if ( !selectors[ i ].Parse( declarations[ i ].GetSelect(), reason ) )
            return false;

    const char* text = GUCEF_NULL;
    TXmlElementSpanVector elements;
    if ( !ReadXmlSpans( file, text, elements, reason ) )
        return false;

    // the names of a selector start with the one of the document element
    CORE::CString::StringVector path( 1, elements[ 0 ].GetName() );
    GUCEF::vector< UInt32 > chain( 1, 0 );
    if ( !CollectXmlReferences( elements, 0, path, chain, selectors, references, reason ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildXmlReferenceCodec::EncodeValue( const CORE::CString& value ) const
{GUCEF_TRACE;

    return value.ReplaceSubstr( "&", "&amp;" ).ReplaceSubstr( "<", "&lt;" ).ReplaceSubstr( ">", "&gt;" ).ReplaceSubstr( "\"", "&quot;" ).ReplaceSubstr( "'", "&apos;" );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildXmlReferenceCodec::MakeRemoveEdits( const CORE::CDynamicBuffer& file, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    const char* text = GUCEF_NULL;
    TXmlElementSpanVector elements;
    if ( !ReadXmlSpans( file, text, elements, reason ) )
        return false;

    UInt32 covered = 0;
    for ( size_t e=1; e<elements.size(); ++e )
    {
        const CXmlElementSpan& element = elements[ e ];
        if ( element.GetStart() < covered )
            continue;
        bool isRemoved = false;
        for ( size_t i=0; i<removed.size(); ++i )
            isRemoved = isRemoved || removed[ i ].GetEntryOffset() == element.GetStart();
        if ( !isRemoved )
            continue;

        // with the indentation and the line break before it
        UInt32 from = element.GetStart();
        while ( from > 0 && ( ' ' == text[ from-1 ] || '\t' == text[ from-1 ] ) )
            --from;
        if ( from > 0 && '\n' == text[ from-1 ] )
            --from;
        if ( from > 0 && '\r' == text[ from-1 ] )
            --from;

        CPackBuildReferenceEdit edit;
        edit.SetOffset( from );
        edit.SetLength( element.GetEnd() - from );
        edits.push_back( edit );
        covered = element.GetEnd();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildXmlReferenceCodec::MakeAlsoEdits( const CORE::CDynamicBuffer& file, const CPackBuildReference& reference, const CORE::CDataNode& values, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    const char* text = GUCEF_NULL;
    TXmlElementSpanVector elements;
    if ( !ReadXmlSpans( file, text, elements, reason ) )
        return false;

    // the element of the reference, and the one that holds the other members of the entry
    Int32 own = -1;
    Int32 holder = -1;
    for ( size_t e=0; e<elements.size(); ++e )
    {
        for ( size_t a=0; a<elements[ e ].GetAttributes().size(); ++a )
        {
            if ( elements[ e ].GetAttributes()[ a ].GetValueStart() == reference.GetOffset() )
            {
                own = (Int32) e;
                holder = (Int32) e;
            }
        }
        if ( elements[ e ].HasText() && elements[ e ].GetTextStart() == reference.GetOffset() )
        {
            own = (Int32) e;
            holder = elements[ e ].GetParent() >= 0 ? elements[ e ].GetParent() : (Int32) e;
        }
    }
    if ( own < 0 )
    {
        reason = "There is no reference at " + reference.GetPlace();
        return false;
    }

    for ( UInt32 a=0; a<values.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = values.GetAttribute( a );
        if ( GUCEF_NULL == attribute )
            continue;

        CORE::CString name = attribute->first;
        UInt32 target = (UInt32) holder;
        const bool onlyAttribute = '@' == name.C_String()[ 0 ];
        if ( onlyAttribute )
        {
            name = ToText( attribute->first.C_String() + 1, attribute->first.ByteSize() - 2 );
            target = (UInt32) own;
        }

        const CORE::CString value = attribute->second.AsString();
        const CXmlAttributeSpan* existing = elements[ target ].FindAttribute( name );
        const CXmlElementSpan* child = GUCEF_NULL;
        for ( size_t c=0; !onlyAttribute && c<elements[ target ].GetChildren().size(); ++c )
            if ( elements[ elements[ target ].GetChildren()[ c ] ].GetName() == name )
                child = &elements[ elements[ target ].GetChildren()[ c ] ];

        CPackBuildReferenceEdit edit;
        if ( GUCEF_NULL != existing )
        {
            if ( existing->GetText() == value )
                continue;
            edit.SetOffset( existing->GetValueStart() );
            edit.SetLength( existing->GetValueEnd() - existing->GetValueStart() );
            edit.SetText( EncodeValue( value ) );
        }
        else if ( GUCEF_NULL != child )
        {
            if ( !child->HasText() )
            {
                reason = "The element " + name + " at " + reference.GetPlace() + " holds no text that could be set";
                return false;
            }
            if ( child->GetText() == value )
                continue;
            edit.SetOffset( child->GetTextStart() );
            edit.SetLength( child->GetTextEnd() - child->GetTextStart() );
            edit.SetText( EncodeValue( value ) );
        }
        else
        {
            edit.SetOffset( elements[ target ].GetTagEnd() );
            edit.SetText( " " + name + "=\"" + EncodeValue( value ) + "\"" );
        }
        edits.push_back( edit );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
