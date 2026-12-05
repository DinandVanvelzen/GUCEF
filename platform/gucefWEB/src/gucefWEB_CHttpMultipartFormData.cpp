/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefWEB_CHttpMultipartFormData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** what a boundary starts with, before its random hex digits */
static const char* const BoundaryPrefix = "gucef";

/** 16 random bytes give the 32 hex digits of a boundary */
static const UInt32 BoundaryRandomBytes = 16;

static const char* const HexDigits = "0123456789abcdef";

/** the mime type of a file that comes without one */
static const char* const DefaultFileMimeType = "application/octet-stream";

/*-------------------------------------------------------------------------*/

/** appends the bytes of the text, its null terminator left out */
static void
AppendText( CORE::CDynamicBuffer& out, const char* text )
{GUCEF_TRACE;

    const UInt32 size = (UInt32) strlen( text );
    if ( size > 0 )
        out.Append( text, size );
}

/*-------------------------------------------------------------------------*/

/** appends the bytes of the text, its null terminator left out */
static void
AppendText( CORE::CDynamicBuffer& out, const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 size = ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    if ( size > 0 )
        out.Append( text.C_String(), size );
}

/*-------------------------------------------------------------------------*/

/** the text without the characters that would end a header line or close its quotes */
static CORE::CString
WithoutHeaderBreaks( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 size = ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    const char* source = text.C_String();

    CORE::CString clean;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = source[ i ];
        if ( '\r' != c && '\n' != c && '"' != c )
            clean += c;
    }
    return clean;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHttpMultipartFormData::CHttpMultipartFormData( void )
    : m_boundary()
    , m_parts()
{GUCEF_TRACE;

    UInt8 random[ BoundaryRandomBytes ];
    if ( !CORE::CRandom::GetRandomBytes( random, BoundaryRandomBytes ) )
    {
        // the system has no random source: a time based value is not secret but it keeps boundaries unique enough
        const UInt64 ticks = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<BoundaryRandomBytes; ++i )
            random[ i ] = (UInt8) ( ( ticks >> ( ( i % 8 ) * 8 ) ) ^ ( i * 31 ) );
    }

    m_boundary = BoundaryPrefix;
    for ( UInt32 i=0; i<BoundaryRandomBytes; ++i )
    {
        m_boundary += HexDigits[ random[ i ] >> 4 ];
        m_boundary += HexDigits[ random[ i ] & 15 ];
    }
}

/*-------------------------------------------------------------------------*/

CHttpMultipartFormData::~CHttpMultipartFormData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CHttpMultipartFormData::AddField( const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    AppendText( m_parts, "--" );
    AppendText( m_parts, m_boundary );
    AppendText( m_parts, "\r\n" );
    AppendText( m_parts, "Content-Disposition: form-data; name=\"" );
    AppendText( m_parts, WithoutHeaderBreaks( name ) );
    AppendText( m_parts, "\"\r\n" );
    AppendText( m_parts, "\r\n" );
    AppendText( m_parts, value );
    AppendText( m_parts, "\r\n" );
}

/*-------------------------------------------------------------------------*/

void
CHttpMultipartFormData::AddFile( const CORE::CString& name                ,
                                 const CORE::CString& fileName            ,
                                 const CORE::CString& mimeType            ,
                                 const CORE::CDynamicBuffer& content      )
{GUCEF_TRACE;

    AppendText( m_parts, "--" );
    AppendText( m_parts, m_boundary );
    AppendText( m_parts, "\r\n" );
    AppendText( m_parts, "Content-Disposition: form-data; name=\"" );
    AppendText( m_parts, WithoutHeaderBreaks( name ) );
    AppendText( m_parts, "\"; filename=\"" );
    AppendText( m_parts, WithoutHeaderBreaks( fileName ) );
    AppendText( m_parts, "\"\r\n" );
    AppendText( m_parts, "Content-Type: " );
    if ( mimeType.IsNULLOrEmpty() )
        AppendText( m_parts, DefaultFileMimeType );
    else
        AppendText( m_parts, WithoutHeaderBreaks( mimeType ) );
    AppendText( m_parts, "\r\n" );
    AppendText( m_parts, "\r\n" );

    const UInt32 contentSize = content.GetDataSize();
    if ( contentSize > 0 )
        m_parts.Append( content.GetConstBufferPtr(), contentSize );

    AppendText( m_parts, "\r\n" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHttpMultipartFormData::GetContentType( void ) const
{GUCEF_TRACE;

    return "multipart/form-data; boundary=" + m_boundary;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHttpMultipartFormData::GetBoundary( void ) const
{GUCEF_TRACE;

    return m_boundary;
}

/*-------------------------------------------------------------------------*/

void
CHttpMultipartFormData::Build( CORE::CDynamicBuffer& body ) const
{GUCEF_TRACE;

    CORE::CString closing = "--";
    closing += m_boundary;
    closing += "--\r\n";
    const UInt32 closingSize = ( closing.ByteSize() > 0 ? closing.ByteSize() - 1 : 0 );

    body.Clear();
    body.Append( m_parts );
    AppendText( body, closing );
    body.SetDataSize( m_parts.GetDataSize() + closingSize );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
