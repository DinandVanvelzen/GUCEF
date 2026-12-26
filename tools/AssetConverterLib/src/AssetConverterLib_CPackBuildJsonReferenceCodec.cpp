/*
 *  AssetConverterLib: the references of JSON files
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

#include "AssetConverterLib_CPackBuildJsonReferenceCodec.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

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

const UInt32 MaxJsonDepth = 200;

enum EJsonSpanType
{
    JSONSPAN_OBJECT ,
    JSONSPAN_ARRAY ,
    JSONSPAN_STRING ,
    JSONSPAN_NUMBER ,
    JSONSPAN_NULL ,
    JSONSPAN_BOOLEAN
};

/** where a value of a JSON file stands */
class CJsonSpan
{
    public:

    EJsonSpanType GetType( void ) const { return m_type; }
    void SetType( EJsonSpanType value ) { m_type = value; }

    /** Of the key in an object, else of the value */
    UInt32 GetMemberStart( void ) const { return m_memberStart; }
    void SetMemberStart( UInt32 value ) { m_memberStart = value; }

    /** Behind the closing quote of the key */
    UInt32 GetKeyEnd( void ) const { return m_keyEnd; }
    void SetKeyEnd( UInt32 value ) { m_keyEnd = value; }

    UInt32 GetStart( void ) const { return m_start; }
    void SetStart( UInt32 value ) { m_start = value; }

    UInt32 GetEnd( void ) const { return m_end; }
    void SetEnd( UInt32 value ) { m_end = value; }

    Int32 GetParent( void ) const { return m_parent; }
    void SetParent( Int32 value ) { m_parent = value; }

    /** Decoded; the index for an element of an array */
    const CORE::CString& GetKey( void ) const { return m_key; }
    void SetKey( const CORE::CString& value ) { m_key = value; }

    /** Decoded, of a string */
    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    const GUCEF::vector< UInt32 >& GetChildren( void ) const { return m_children; }
    GUCEF::vector< UInt32 >& GetChildren( void ) { return m_children; }

    CJsonSpan( void )
        : m_type( JSONSPAN_NULL ), m_memberStart( 0 ), m_keyEnd( 0 ), m_start( 0 ), m_end( 0 ), m_parent( -1 ), m_key(), m_text(), m_children()
    {
    }

    private:

    EJsonSpanType m_type;
    UInt32 m_memberStart;
    UInt32 m_keyEnd;
    UInt32 m_start;
    UInt32 m_end;
    Int32 m_parent;
    CORE::CString m_key;
    CORE::CString m_text;
    GUCEF::vector< UInt32 > m_children;
};

typedef GUCEF::vector< CJsonSpan > TJsonSpanVector;

/*-------------------------------------------------------------------------*/

/** strict JSON, read with the place of every value */
class CJsonSpanReader
{
    public:

    CJsonSpanReader( const char* text, UInt32 size, TJsonSpanVector& spans )
        : m_text( text ), m_size( size ), m_pos( 0 ), m_spans( spans )
    {
    }

    bool Read( UInt32 start, CORE::CString& reason )
    {
        m_pos = start;
        SkipSpace();
        bool ok = ReadValue( -1, CORE::CString::Empty, m_pos, 0, 0 );
        if ( ok )
        {
            SkipSpace();
            ok = m_pos == m_size;
        }
        if ( !ok )
            reason = "The file is not valid JSON at byte " + CORE::ToString( m_pos );
        return ok;
    }

    private:

    void SkipSpace( void )
    {
        while ( m_pos < m_size && ( ' ' == m_text[ m_pos ] || '\t' == m_text[ m_pos ] || '\r' == m_text[ m_pos ] || '\n' == m_text[ m_pos ] ) )
            ++m_pos;
    }

    bool ReadHex( UInt32& value )
    {
        if ( m_pos + 4 > m_size )
            return false;
        value = 0;
        for ( UInt32 i=0; i<4; ++i, ++m_pos )
        {
            const char c = m_text[ m_pos ];
            if ( c >= '0' && c <= '9' )
                value = value * 16 + (UInt32) ( c - '0' );
            else if ( c >= 'a' && c <= 'f' )
                value = value * 16 + (UInt32) ( c - 'a' + 10 );
            else if ( c >= 'A' && c <= 'F' )
                value = value * 16 + (UInt32) ( c - 'A' + 10 );
            else
                return false;
        }
        return true;
    }

    bool ReadString( CORE::CString& decoded )
    {
        if ( m_pos >= m_size || '"' != m_text[ m_pos ] )
            return false;
        ++m_pos;
        GUCEF::vector< char > out;
        while ( m_pos < m_size )
        {
            const char c = m_text[ m_pos++ ];
            if ( '"' == c )
            {
                decoded = out.empty() ? CORE::CString::Empty : CIPackBuildReferenceCodec::ToText( &out[ 0 ], out.size() );
                return true;
            }
            if ( (unsigned char) c < 0x20 )
                return false;
            if ( '\\' != c )
            {
                out.push_back( c );
                continue;
            }
            if ( m_pos >= m_size )
                return false;
            const char escaped = m_text[ m_pos++ ];
            switch ( escaped )
            {
                case '"': case '\\': case '/': out.push_back( escaped ); break;
                case 'b': out.push_back( '\b' ); break;
                case 'f': out.push_back( '\f' ); break;
                case 'n': out.push_back( '\n' ); break;
                case 'r': out.push_back( '\r' ); break;
                case 't': out.push_back( '\t' ); break;
                case 'u':
                {
                    UInt32 cp = 0;
                    if ( !ReadHex( cp ) )
                        return false;
                    if ( cp >= 0xD800 && cp < 0xDC00 )
                    {
                        UInt32 low = 0;
                        if ( m_pos + 2 > m_size || '\\' != m_text[ m_pos ] || 'u' != m_text[ m_pos+1 ] )
                            return false;
                        m_pos += 2;
                        if ( !ReadHex( low ) || low < 0xDC00 || low > 0xDFFF )
                            return false;
                        cp = 0x10000 + ( ( cp - 0xD800 ) << 10 ) + ( low - 0xDC00 );
                    }
                    if ( 0 == cp )
                        return false;
                    CORE::CUtf8String::AppendCodepointTo( cp, out );
                    break;
                }
                default: return false;
            }
        }
        return false;
    }

    bool ReadLiteral( const char* literal )
    {
        const UInt32 length = (UInt32) strlen( literal );
        if ( m_pos + length > m_size || 0 != memcmp( m_text + m_pos, literal, length ) )
            return false;
        m_pos += length;
        return true;
    }

    bool ReadValue( Int32 parent, const CORE::CString& key, UInt32 memberStart, UInt32 keyEnd, UInt32 depth )
    {
        if ( depth > MaxJsonDepth || m_pos >= m_size )
            return false;

        const UInt32 self = (UInt32) m_spans.size();
        m_spans.push_back( CJsonSpan() );
        m_spans[ self ].SetParent( parent );
        m_spans[ self ].SetKey( key );
        m_spans[ self ].SetMemberStart( memberStart );
        m_spans[ self ].SetKeyEnd( keyEnd );
        m_spans[ self ].SetStart( m_pos );
        if ( parent >= 0 )
            m_spans[ parent ].GetChildren().push_back( self );

        const char c = m_text[ m_pos ];
        if ( '{' == c || '[' == c )
        {
            const bool isObject = '{' == c;
            const char closer = isObject ? '}' : ']';
            m_spans[ self ].SetType( isObject ? JSONSPAN_OBJECT : JSONSPAN_ARRAY );
            ++m_pos;
            SkipSpace();
            UInt32 index = 0;
            while ( m_pos < m_size && closer != m_text[ m_pos ] )
            {
                if ( index > 0 )
                {
                    if ( ',' != m_text[ m_pos ] )
                        return false;
                    ++m_pos;
                    SkipSpace();
                }
                const UInt32 start = m_pos;
                UInt32 childKeyEnd = 0;
                CORE::CString childKey;
                if ( isObject )
                {
                    if ( !ReadString( childKey ) )
                        return false;
                    childKeyEnd = m_pos;
                    SkipSpace();
                    if ( m_pos >= m_size || ':' != m_text[ m_pos ] )
                        return false;
                    ++m_pos;
                    SkipSpace();
                }
                else
                    childKey = CORE::ToString( index );
                if ( !ReadValue( (Int32) self, childKey, start, childKeyEnd, depth+1 ) )
                    return false;
                SkipSpace();
                ++index;
            }
            if ( m_pos >= m_size )
                return false;
            ++m_pos;
        }
        else if ( '"' == c )
        {
            CORE::CString text;
            if ( !ReadString( text ) )
                return false;
            m_spans[ self ].SetType( JSONSPAN_STRING );
            m_spans[ self ].SetText( text );
        }
        else if ( ReadLiteral( "null" ) )
            m_spans[ self ].SetType( JSONSPAN_NULL );
        else if ( ReadLiteral( "true" ) || ReadLiteral( "false" ) )
            m_spans[ self ].SetType( JSONSPAN_BOOLEAN );
        else
        {
            const UInt32 start = m_pos;
            while ( m_pos < m_size && GUCEF_NULL != strchr( "+-.0123456789eE", m_text[ m_pos ] ) )
                ++m_pos;
            if ( start == m_pos )
                return false;
            m_spans[ self ].SetType( JSONSPAN_NUMBER );
        }
        m_spans[ self ].SetEnd( m_pos );
        return true;
    }

    const char* m_text;
    UInt32 m_size;
    UInt32 m_pos;
    TJsonSpanVector& m_spans;
};

/*-------------------------------------------------------------------------*/

bool
ReadJsonSpans( const CORE::CDynamicBuffer& file, const char*& text, TJsonSpanVector& spans, CORE::CString& reason )
{GUCEF_TRACE;

    UInt32 size = 0;
    UInt32 start = 0;
    if ( !CIPackBuildReferenceCodec::GetFileText( file, text, size, start, reason ) )
        return false;
    CJsonSpanReader reader( text, size, spans );
    return reader.Read( start, reason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeJsonPointer( const TJsonSpanVector& spans, UInt32 span )
{GUCEF_TRACE;

    CORE::CString pointer;
    for ( Int32 i=(Int32) span; i >= 0 && spans[ i ].GetParent() >= 0; i = spans[ i ].GetParent() )
        pointer = "/" + spans[ i ].GetKey().ReplaceSubstr( "~", "~0" ).ReplaceSubstr( "/", "~1" ) + pointer;
    return pointer;
}

/*-------------------------------------------------------------------------*/

/** 'path' holds the keys down to the span, 'chain' the spans */
bool
CollectJsonReferences( const TJsonSpanVector& spans, UInt32 span, CORE::CString::StringVector& path, GUCEF::vector< UInt32 >& chain,
                       const GUCEF::vector< CPackBuildReferenceSelector >& selectors, TPackBuildReferenceVector& references, CORE::CString& reason )
{GUCEF_TRACE;

    const CJsonSpan& value = spans[ span ];
    for ( size_t d=0; d<selectors.size(); ++d )
    {
        if ( path.empty() || !selectors[ d ].Matches( path ) )
            continue;
        if ( JSONSPAN_NULL == value.GetType() || ( JSONSPAN_STRING == value.GetType() && value.GetText().IsNULLOrEmpty() ) )
            break;
        if ( JSONSPAN_STRING != value.GetType() )
        {
            reason = "The value at " + MakeJsonPointer( spans, span ) + " is not a text";
            return false;
        }

        // the entry is the child at the level of the last "*", or the member itself
        const CORE::CString::StringVector& segments = selectors[ d ].GetSegments();
        size_t level = segments.size() - 1;
        for ( size_t s=0; s<segments.size(); ++s )
            if ( segments[ s ] == "*" )
                level = s;
        const CJsonSpan& entry = spans[ chain[ level ] ];

        CPackBuildReference reference;
        reference.SetValue( value.GetText() );
        reference.SetPlace( MakeJsonPointer( spans, span ) );
        reference.SetOffset( value.GetStart() );
        reference.SetLength( value.GetEnd() - value.GetStart() );
        reference.SetEntryOffset( entry.GetMemberStart() );
        reference.SetEntryLength( entry.GetEnd() - entry.GetMemberStart() );
        reference.SetDeclaration( (UInt32) d );
        references.push_back( reference );
        break;
    }

    for ( size_t c=0; c<value.GetChildren().size(); ++c )
    {
        const UInt32 child = value.GetChildren()[ c ];
        path.push_back( spans[ child ].GetKey() );
        chain.push_back( child );
        const bool ok = CollectJsonReferences( spans, child, path, chain, selectors, references, reason );
        path.pop_back();
        chain.pop_back();
        if ( !ok )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsRemovedSpan( const CJsonSpan& span, const TPackBuildReferenceVector& removed )
{GUCEF_TRACE;

    for ( size_t i=0; i<removed.size(); ++i )
        if ( removed[ i ].GetEntryOffset() == span.GetMemberStart() && removed[ i ].GetEntryLength() == span.GetEnd() - span.GetMemberStart() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** a run of removed children takes one separator with it: the one behind it, or for the last ones the one before it */
void
MakeJsonRemoveEdits( const TJsonSpanVector& spans, UInt32 span, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits )
{GUCEF_TRACE;

    const GUCEF::vector< UInt32 >& children = spans[ span ].GetChildren();
    size_t i = 0;
    while ( i < children.size() )
    {
        if ( !IsRemovedSpan( spans[ children[ i ] ], removed ) )
        {
            MakeJsonRemoveEdits( spans, children[ i ], removed, edits );
            ++i;
            continue;
        }
        size_t last = i;
        while ( last + 1 < children.size() && IsRemovedSpan( spans[ children[ last+1 ] ], removed ) )
            ++last;

        UInt32 from = spans[ children[ i ] ].GetMemberStart();
        UInt32 to = spans[ children[ last ] ].GetEnd();
        if ( last + 1 < children.size() )
            to = spans[ children[ last+1 ] ].GetMemberStart();
        else if ( i > 0 )
            from = spans[ children[ i-1 ] ].GetEnd();

        CPackBuildReferenceEdit edit;
        edit.SetOffset( from );
        edit.SetLength( to - from );
        edits.push_back( edit );
        i = last + 1;
    }
}

}

/*-------------------------------------------------------------------------*/

CPackBuildJsonReferenceCodec::CPackBuildJsonReferenceCodec( void )
    : CIPackBuildReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildJsonReferenceCodec::~CPackBuildJsonReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildJsonReferenceCodec::GetName( void ) const
{GUCEF_TRACE;

    return "json";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildJsonReferenceCodec::FindReferences( const CORE::CDynamicBuffer& file, const TPackProjectIndexReferenceVector& declarations, TPackBuildReferenceVector& references, CORE::CString& reason ) const
{GUCEF_TRACE;

    references.clear();
    GUCEF::vector< CPackBuildReferenceSelector > selectors( declarations.size() );
    for ( size_t i=0; i<declarations.size(); ++i )
        if ( !selectors[ i ].Parse( declarations[ i ].GetSelect(), reason ) )
            return false;

    const char* text = GUCEF_NULL;
    TJsonSpanVector spans;
    if ( !ReadJsonSpans( file, text, spans, reason ) )
        return false;

    CORE::CString::StringVector path;
    GUCEF::vector< UInt32 > chain;
    return CollectJsonReferences( spans, 0, path, chain, selectors, references, reason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildJsonReferenceCodec::EncodeValue( const CORE::CString& value ) const
{GUCEF_TRACE;

    return CCanonicalJson::QuoteString( value );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildJsonReferenceCodec::MakeRemoveEdits( const CORE::CDynamicBuffer& file, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    const char* text = GUCEF_NULL;
    TJsonSpanVector spans;
    if ( !ReadJsonSpans( file, text, spans, reason ) )
        return false;
    MakeJsonRemoveEdits( spans, 0, removed, edits );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildJsonReferenceCodec::MakeAlsoEdits( const CORE::CDynamicBuffer& file, const CPackBuildReference& reference, const CORE::CDataNode& values, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    const char* text = GUCEF_NULL;
    TJsonSpanVector spans;
    if ( !ReadJsonSpans( file, text, spans, reason ) )
        return false;

    Int32 holder = -1;
    for ( size_t i=0; i<spans.size(); ++i )
        if ( spans[ i ].GetStart() == reference.GetOffset() && JSONSPAN_STRING == spans[ i ].GetType() )
            holder = spans[ i ].GetParent();
    while ( holder >= 0 && JSONSPAN_OBJECT != spans[ holder ].GetType() )
        holder = spans[ holder ].GetParent();
    if ( holder < 0 )
    {
        reason = "No object holds the reference at " + reference.GetPlace();
        return false;
    }

    const CJsonSpan& object = spans[ holder ];
    for ( UInt32 a=0; a<values.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = values.GetAttribute( a );
        if ( GUCEF_NULL == attribute )
            continue;

        const CJsonSpan* member = GUCEF_NULL;
        for ( size_t c=0; c<object.GetChildren().size(); ++c )
            if ( spans[ object.GetChildren()[ c ] ].GetKey() == attribute->first )
                member = &spans[ object.GetChildren()[ c ] ];

        const bool isNumber = attribute->second.IsNumber() && ( GUCEF_NULL == member || JSONSPAN_NUMBER == member->GetType() );
        const CORE::CString encoded = isNumber ? attribute->second.AsString() : CCanonicalJson::QuoteString( attribute->second.AsString() );

        CPackBuildReferenceEdit edit;
        if ( GUCEF_NULL != member )
        {
            if ( encoded == ToText( text + member->GetStart(), member->GetEnd() - member->GetStart() ) )
                continue;
            edit.SetOffset( member->GetStart() );
            edit.SetLength( member->GetEnd() - member->GetStart() );
            edit.SetText( encoded );
        }
        else
        {
            // a new member, laid out as the first one of the object is
            const CJsonSpan& first = spans[ object.GetChildren().front() ];
            const CJsonSpan& last = spans[ object.GetChildren().back() ];
            edit.SetOffset( last.GetEnd() );
            edit.SetText( "," + ToText( text + object.GetStart() + 1, first.GetMemberStart() - object.GetStart() - 1 ) +
                        CCanonicalJson::QuoteString( attribute->first ) +
                        ToText( text + first.GetKeyEnd(), first.GetStart() - first.GetKeyEnd() ) + encoded );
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
