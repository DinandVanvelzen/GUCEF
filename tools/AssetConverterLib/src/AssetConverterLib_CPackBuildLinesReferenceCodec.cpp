/*
 *  AssetConverterLib: the references of text files with a path per line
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

#include "AssetConverterLib_CPackBuildLinesReferenceCodec.h"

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

CPackBuildLinesReferenceCodec::CPackBuildLinesReferenceCodec( void )
    : CIPackBuildReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildLinesReferenceCodec::~CPackBuildLinesReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildLinesReferenceCodec::GetName( void ) const
{GUCEF_TRACE;

    return "lines";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildLinesReferenceCodec::FindReferences( const CORE::CDynamicBuffer& file, const TPackProjectIndexReferenceVector& declarations, TPackBuildReferenceVector& references, CORE::CString& reason ) const
{GUCEF_TRACE;

    references.clear();
    const char* text = GUCEF_NULL;
    UInt32 size = 0;
    UInt32 pos = 0;
    if ( !GetFileText( file, text, size, pos, reason ) )
        return false;
    if ( declarations.empty() )
        return true;

    UInt32 line = 1;
    while ( pos < size )
    {
        const UInt32 start = pos;
        while ( pos < size && '\r' != text[ pos ] && '\n' != text[ pos ] )
            ++pos;
        const UInt32 contentEnd = pos;
        if ( pos < size && '\r' == text[ pos ] )
            ++pos;
        if ( pos < size && '\n' == text[ pos ] )
            ++pos;
        if ( contentEnd > start )
        {
            CPackBuildReference reference;
            reference.SetValue( ToText( text + start, contentEnd - start ) );
            reference.SetPlace( "line " + CORE::ToString( line ) );
            reference.SetOffset( start );
            reference.SetLength( contentEnd - start );
            reference.SetEntryOffset( start );
            reference.SetEntryLength( pos - start );
            references.push_back( reference );
        }
        ++line;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildLinesReferenceCodec::EncodeValue( const CORE::CString& value ) const
{GUCEF_TRACE;

    return value;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildLinesReferenceCodec::MakeRemoveEdits( const CORE::CDynamicBuffer& file, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    const char* text = GUCEF_NULL;
    UInt32 size = 0;
    UInt32 textStart = 0;
    if ( !GetFileText( file, text, size, textStart, reason ) )
        return false;

    // the lines in the order of the file, with neighbours joined
    for ( size_t i=0; i<removed.size(); ++i )
    {
        const UInt32 end = removed[ i ].GetEntryOffset() + removed[ i ].GetEntryLength();
        if ( !edits.empty() && edits.back().GetOffset() + edits.back().GetLength() >= removed[ i ].GetEntryOffset() )
        {
            edits.back().SetLength( end - edits.back().GetOffset() );
            continue;
        }
        CPackBuildReferenceEdit edit;
        edit.SetOffset( removed[ i ].GetEntryOffset() );
        edit.SetLength( removed[ i ].GetEntryLength() );
        edits.push_back( edit );
    }

    // without a terminator behind the last line, the one before the removed lines goes
    if ( !edits.empty() && size > 0 && edits.back().GetOffset() + edits.back().GetLength() == size && '\n' != text[ size-1 ] && '\r' != text[ size-1 ] )
    {
        UInt32 from = edits.back().GetOffset();
        if ( from > textStart && '\n' == text[ from-1 ] )
            --from;
        if ( from > textStart && '\r' == text[ from-1 ] )
            --from;
        edits.back().SetLength( edits.back().GetLength() + ( edits.back().GetOffset() - from ) );
        edits.back().SetOffset( from );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildLinesReferenceCodec::MakeAlsoEdits( const CORE::CDynamicBuffer& file, const CPackBuildReference& reference, const CORE::CDataNode& values, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( 0 == values.GetAttCount() )
        return true;
    reason = "A list of lines has no other members that could follow from a file";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
