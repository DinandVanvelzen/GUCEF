/*
 *  AssetConverterLib: the references of CSV files with a header line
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

#include "AssetConverterLib_CPackBuildCsvReferenceCodec.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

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

/** where a field of a CSV file stands */
class CCsvField
{
    public:

    /** With the quotes */
    UInt32 GetStart( void ) const { return m_start; }
    void SetStart( UInt32 value ) { m_start = value; }

    UInt32 GetEnd( void ) const { return m_end; }
    void SetEnd( UInt32 value ) { m_end = value; }

    /** Decoded */
    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    CCsvField( void )
        : m_start( 0 ), m_end( 0 ), m_text()
    {
    }

    private:

    UInt32 m_start;
    UInt32 m_end;
    CORE::CString m_text;
};

/** where a line of a CSV file stands */
class CCsvRow
{
    public:

    UInt32 GetStart( void ) const { return m_start; }
    void SetStart( UInt32 value ) { m_start = value; }

    UInt32 GetContentEnd( void ) const { return m_contentEnd; }
    void SetContentEnd( UInt32 value ) { m_contentEnd = value; }

    /** Behind the line terminator */
    UInt32 GetEnd( void ) const { return m_end; }
    void SetEnd( UInt32 value ) { m_end = value; }

    /** Counted from 1 */
    UInt32 GetLine( void ) const { return m_line; }
    void SetLine( UInt32 value ) { m_line = value; }

    const GUCEF::vector< CCsvField >& GetFields( void ) const { return m_fields; }
    GUCEF::vector< CCsvField >& GetFields( void ) { return m_fields; }

    CCsvRow( void )
        : m_start( 0 ), m_contentEnd( 0 ), m_end( 0 ), m_line( 0 ), m_fields()
    {
    }

    private:

    UInt32 m_start;
    UInt32 m_contentEnd;
    UInt32 m_end;
    UInt32 m_line;
    GUCEF::vector< CCsvField > m_fields;
};

typedef GUCEF::vector< CCsvRow > TCsvRowVector;

/*-------------------------------------------------------------------------*/

/** RFC 4180 with "," as the separator; empty lines are no rows */
bool
ReadCsvRows( const CORE::CDynamicBuffer& file, const char*& text, TCsvRowVector& rows, CORE::CString& reason )
{GUCEF_TRACE;

    UInt32 size = 0;
    UInt32 pos = 0;
    if ( !CIPackBuildReferenceCodec::GetFileText( file, text, size, pos, reason ) )
        return false;

    UInt32 line = 1;
    while ( pos < size )
    {
        CCsvRow row;
        row.SetStart( pos );
        row.SetLine( line );
        for ( ;; )
        {
            CCsvField field;
            field.SetStart( pos );
            GUCEF::vector< char > out;
            if ( pos < size && '"' == text[ pos ] )
            {
                ++pos;
                bool closed = false;
                while ( pos < size && !closed )
                {
                    if ( '"' != text[ pos ] )
                    {
                        if ( '\n' == text[ pos ] )
                            ++line;
                        out.push_back( text[ pos++ ] );
                    }
                    else if ( pos + 1 < size && '"' == text[ pos+1 ] )
                    {
                        out.push_back( '"' );
                        pos += 2;
                    }
                    else
                    {
                        ++pos;
                        closed = true;
                    }
                }
                if ( !closed || ( pos < size && ',' != text[ pos ] && '\r' != text[ pos ] && '\n' != text[ pos ] ) )
                {
                    reason = "The quoted cell at line " + CORE::ToString( row.GetLine() ) + " is not closed properly";
                    return false;
                }
            }
            else
            {
                while ( pos < size && ',' != text[ pos ] && '\r' != text[ pos ] && '\n' != text[ pos ] )
                    out.push_back( text[ pos++ ] );
            }
            field.SetEnd( pos );
            field.SetText( out.empty() ? CORE::CString::Empty : CIPackBuildReferenceCodec::ToText( &out[ 0 ], out.size() ) );
            row.GetFields().push_back( field );
            if ( pos < size && ',' == text[ pos ] )
            {
                ++pos;
                continue;
            }
            break;
        }
        row.SetContentEnd( pos );
        if ( pos < size && '\r' == text[ pos ] )
            ++pos;
        if ( pos < size && '\n' == text[ pos ] )
            ++pos;
        row.SetEnd( pos );
        ++line;
        if ( row.GetContentEnd() > row.GetStart() )
            rows.push_back( row );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
FindCsvColumn( const TCsvRowVector& rows, const CORE::CString& name )
{GUCEF_TRACE;

    if ( !rows.empty() )
        for ( size_t i=0; i<rows[ 0 ].GetFields().size(); ++i )
            if ( rows[ 0 ].GetFields()[ i ].GetText() == name )
                return (Int32) i;
    return -1;
}

}

/*-------------------------------------------------------------------------*/

CPackBuildCsvReferenceCodec::CPackBuildCsvReferenceCodec( void )
    : CIPackBuildReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildCsvReferenceCodec::~CPackBuildCsvReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildCsvReferenceCodec::GetName( void ) const
{GUCEF_TRACE;

    return "csv";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCsvReferenceCodec::FindReferences( const CORE::CDynamicBuffer& file, const TPackProjectIndexReferenceVector& declarations, TPackBuildReferenceVector& references, CORE::CString& reason ) const
{GUCEF_TRACE;

    references.clear();
    const char* text = GUCEF_NULL;
    TCsvRowVector rows;
    if ( !ReadCsvRows( file, text, rows, reason ) )
        return false;

    GUCEF::vector< Int32 > columns( declarations.size(), -1 );
    for ( size_t d=0; d<declarations.size(); ++d )
        columns[ d ] = FindCsvColumn( rows, declarations[ d ].GetSelect() );

    for ( size_t r=1; r<rows.size(); ++r )
    {
        const CCsvRow& row = rows[ r ];
        for ( size_t c=0; c<row.GetFields().size(); ++c )
        {
            for ( size_t d=0; d<declarations.size(); ++d )
            {
                if ( columns[ d ] != (Int32) c || row.GetFields()[ c ].GetText().IsNULLOrEmpty() )
                    continue;
                CPackBuildReference reference;
                reference.SetValue( row.GetFields()[ c ].GetText() );
                reference.SetPlace( "line " + CORE::ToString( row.GetLine() ) + ", column " + declarations[ d ].GetSelect() );
                reference.SetOffset( row.GetFields()[ c ].GetStart() );
                reference.SetLength( row.GetFields()[ c ].GetEnd() - row.GetFields()[ c ].GetStart() );
                reference.SetEntryOffset( row.GetStart() );
                reference.SetEntryLength( row.GetEnd() - row.GetStart() );
                reference.SetDeclaration( (UInt32) d );
                references.push_back( reference );
                break;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildCsvReferenceCodec::EncodeValue( const CORE::CString& value ) const
{GUCEF_TRACE;

    const char* text = value.C_String();
    const size_t length = value.ByteSize() > 0 ? value.ByteSize() - 1 : 0;
    const bool quote = length > 0 && ( GUCEF_NULL != strpbrk( text, ",\"\r\n" ) || ' ' == text[ 0 ] || ' ' == text[ length-1 ] );
    if ( !quote )
        return value;
    return "\"" + value.ReplaceSubstr( "\"", "\"\"" ) + "\"";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCsvReferenceCodec::MakeRemoveEdits( const CORE::CDynamicBuffer& file, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    const char* text = GUCEF_NULL;
    TCsvRowVector rows;
    if ( !ReadCsvRows( file, text, rows, reason ) )
        return false;

    GUCEF::vector< bool > isRemoved( rows.size(), false );
    for ( size_t r=0; r<rows.size(); ++r )
        for ( size_t i=0; i<removed.size(); ++i )
            if ( removed[ i ].GetEntryOffset() == rows[ r ].GetStart() )
                isRemoved[ r ] = true;

    size_t r = 0;
    while ( r < rows.size() )
    {
        if ( !isRemoved[ r ] )
        {
            ++r;
            continue;
        }
        size_t last = r;
        while ( last + 1 < rows.size() && isRemoved[ last+1 ] )
            ++last;

        UInt32 from = rows[ r ].GetStart();
        // without a terminator behind the last line, the one before the removed lines goes
        if ( last + 1 == rows.size() && rows[ last ].GetEnd() == rows[ last ].GetContentEnd() && r > 0 )
            from = rows[ r-1 ].GetContentEnd();

        CPackBuildReferenceEdit edit;
        edit.SetOffset( from );
        edit.SetLength( rows[ last ].GetEnd() - from );
        edits.push_back( edit );
        r = last + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCsvReferenceCodec::MakeAlsoEdits( const CORE::CDynamicBuffer& file, const CPackBuildReference& reference, const CORE::CDataNode& values, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    const char* text = GUCEF_NULL;
    TCsvRowVector rows;
    if ( !ReadCsvRows( file, text, rows, reason ) )
        return false;

    const CCsvRow* row = GUCEF_NULL;
    for ( size_t r=1; r<rows.size(); ++r )
        if ( rows[ r ].GetStart() == reference.GetEntryOffset() )
            row = &rows[ r ];
    if ( GUCEF_NULL == row )
    {
        reason = "There is no line at " + reference.GetPlace();
        return false;
    }

    for ( UInt32 a=0; a<values.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = values.GetAttribute( a );
        if ( GUCEF_NULL == attribute )
            continue;
        const Int32 column = FindCsvColumn( rows, attribute->first );
        if ( column < 0 || column >= (Int32) row->GetFields().size() )
        {
            reason = "The line at " + reference.GetPlace() + " has no column " + attribute->first;
            return false;
        }
        const CCsvField& field = row->GetFields()[ column ];
        const CORE::CString value = attribute->second.AsString();
        if ( field.GetText() == value )
            continue;
        CPackBuildReferenceEdit edit;
        edit.SetOffset( field.GetStart() );
        edit.SetLength( field.GetEnd() - field.GetStart() );
        edit.SetText( EncodeValue( value ) );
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
