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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefWEB_CSseEventReader.h"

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

/** a stream may start with this, which is not part of its text */
static const UInt8 Utf8ByteOrderMark[ 3 ] = { 0xEF, 0xBB, 0xBF };

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

ISseEventHandler::~ISseEventHandler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSseEventReader::CSseEventReader( ISseEventHandler* handler, UInt32 maxEventBytes )
    : m_handler( handler )
    , m_maxEventBytes( maxEventBytes )
    , m_line()
    , m_data()
    , m_eventName()
    , m_hasData( false )
    , m_afterCarriageReturn( false )
    , m_stopped( false )
    , m_overLimit( false )
    , m_atStart( true )
{GUCEF_TRACE;

    m_line.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
    m_data.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
}

/*-------------------------------------------------------------------------*/

CSseEventReader::~CSseEventReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** The line that is complete in m_line: a field of the event, a comment, or the empty line that ends it */
bool
CSseEventReader::ProcessLine( void )
{GUCEF_TRACE;

    const UInt32 size = m_line.GetDataSize();
    const char* text = (const char*) m_line.GetConstBufferPtr();

    if ( 0 == size )
    {
        // the empty line that ends an event: its name and data are given to the handler, and both are dropped either way
        if ( m_hasData && GUCEF_NULL != m_handler )
        {
            const CORE::CString data( (const char*) m_data.GetConstBufferPtr(), m_data.GetDataSize() );
            if ( !m_handler->OnSseEvent( m_eventName, data ) )
                m_stopped = true;
        }

        m_eventName.Clear();
        m_data.Clear();
        m_hasData = false;
        return !m_stopped;
    }

    if ( ':' != text[ 0 ] )     // a line that starts with a colon is a comment
    {
        UInt32 colon = 0;
        while ( colon < size && ':' != text[ colon ] )
            ++colon;

        // the value is what follows the colon, without one space directly behind it; a line without a colon is a
        // field name with an empty value
        UInt32 valueOffset = colon;
        if ( colon < size )
        {
            ++valueOffset;
            if ( valueOffset < size && ' ' == text[ valueOffset ] )
                ++valueOffset;
        }
        const UInt32 valueSize = size - valueOffset;

        if ( 4 == colon && 0 == memcmp( text, "data", 4 ) )
        {
            if ( m_hasData )
                m_data.Append( "\n", 1 );
            if ( valueSize > 0 )
                m_data.Append( text + valueOffset, valueSize );
            m_hasData = true;

            if ( m_data.GetDataSize() > m_maxEventBytes )
            {
                m_overLimit = true;
                m_stopped = true;
                return false;
            }
        }
        else
        if ( 5 == colon && 0 == memcmp( text, "event", 5 ) )
            m_eventName = CORE::CString( text + valueOffset, valueSize );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSseEventReader::Feed( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( m_stopped )
        return false;
    if ( GUCEF_NULL == data || 0 == size )
        return true;

    const char* bytes = (const char*) data;
    UInt32 offset = 0;
    while ( offset < size )
    {
        if ( m_atStart )
        {
            // the byte order mark of the stream, which can arrive in pieces: it is kept until it can be told from
            // the start of the first line
            const UInt32 markBytes = m_line.GetDataSize();
            if ( markBytes < 3 && (UInt8) bytes[ offset ] == Utf8ByteOrderMark[ markBytes ] )
            {
                m_line.Append( bytes + offset, 1 );
                ++offset;
                if ( 3 == m_line.GetDataSize() )
                {
                    m_atStart = false;
                    m_line.Clear();
                }
                continue;
            }
            m_atStart = false;
        }

        // up to the next line end, then the line end itself
        UInt32 lineEnd = offset;
        while ( lineEnd < size && '\r' != bytes[ lineEnd ] && '\n' != bytes[ lineEnd ] )
            ++lineEnd;

        if ( lineEnd > offset )
        {
            m_afterCarriageReturn = false;
            m_line.Append( bytes + offset, lineEnd - offset );
            offset = lineEnd;

            if ( m_line.GetDataSize() > m_maxEventBytes )
            {
                m_overLimit = true;
                m_stopped = true;
                return false;
            }
        }

        if ( offset < size )
        {
            const char endChar = bytes[ offset ];
            ++offset;

            if ( '\n' == endChar && m_afterCarriageReturn )
            {
                // the line feed that belongs to the carriage return that ended this line a block earlier
                m_afterCarriageReturn = false;
                continue;
            }

            m_afterCarriageReturn = ( '\r' == endChar );
            if ( !ProcessLine() )
                return false;
            m_line.Clear();
        }
    }

    return !m_stopped;
}

/*-------------------------------------------------------------------------*/

void
CSseEventReader::Reset( void )
{GUCEF_TRACE;

    m_line.Clear( false );
    m_data.Clear( false );
    m_eventName.Clear();
    m_hasData = false;
    m_afterCarriageReturn = false;
    m_stopped = false;
    m_overLimit = false;
    m_atStart = true;
}

/*-------------------------------------------------------------------------*/

bool
CSseEventReader::IsOverLimit( void ) const
{GUCEF_TRACE;

    return m_overLimit;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
