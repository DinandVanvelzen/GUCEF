/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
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

#include <string.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H
#include "gucefWEB_CHttpMultipartFormData.h"
#define GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H
#endif /* GUCEF_WEB_CHTTPMULTIPARTFORMDATA_H ? */

#ifndef GUCEF_WEB_CSSEEVENTREADER_H
#include "gucefWEB_CSseEventReader.h"
#define GUCEF_WEB_CSSEEVENTREADER_H
#endif /* GUCEF_WEB_CSSEEVENTREADER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** what the boundary of a form starts with, before its random hex digits */
const char* const BoundaryPrefix = "gucef";

/** the field value of the form under test: a two byte character in UTF-8 */
const char* const FieldValue = "caf\xC3\xA9";

/** the bytes of the file added to the form under test, zero bytes included */
const UInt8 FileBytes[ 4 ] = { 0x00, 0x41, 0x00, 0xFF };

/*-------------------------------------------------------------------------*/

/** appends the bytes of the text, its null terminator left out */
void
Append( CORE::CDynamicBuffer& out, const char* text )
{
    out.Append( text, (UInt32) strlen( text ) );
}

/*-------------------------------------------------------------------------*/

/** appends the bytes of the text, its null terminator left out */
void
Append( CORE::CDynamicBuffer& out, const CORE::CString& text )
{
    const UInt32 size = ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    if ( size > 0 )
        out.Append( text.C_String(), size );
}

/*-------------------------------------------------------------------------*/

/** The body a form with one field and one binary file without a mime type should be, byte for byte */
CORE::CDynamicBuffer
ExpectedFormBody( const CORE::CString& boundary )
{
    CORE::CDynamicBuffer expected;
    Append( expected, "--" + boundary + "\r\nContent-Disposition: form-data; name=\"greeting\"\r\n\r\n" );
    Append( expected, FieldValue );
    Append( expected, "\r\n--" + boundary + "\r\nContent-Disposition: form-data; name=\"upload\"; filename=\"blob.bin\""
                      "\r\nContent-Type: application/octet-stream\r\n\r\n" );
    expected.Append( FileBytes, sizeof( FileBytes ) );
    Append( expected, "\r\n--" + boundary + "--\r\n" );
    return expected;
}

/*-------------------------------------------------------------------------*/

/** Whether the bytes built are the bytes expected, logged when they are not */
bool
SameBody( const CORE::CDynamicBuffer& body, const CORE::CDynamicBuffer& expected )
{
    const UInt32 size = body.GetDataSize();
    if ( size != expected.GetDataSize() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: the body is " << size << " bytes, "
                         << expected.GetDataSize() << " were expected" );
        return false;
    }
    if ( size > 0 && 0 != memcmp( body.GetConstBufferPtr(), expected.GetConstBufferPtr(), size ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: the body bytes differ from what was expected" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the built body holds the bytes given */
bool
BodyHas( const CORE::CDynamicBuffer& body, const char* bytes )
{
    return body.Find( bytes, (UInt32) strlen( bytes ) ) >= 0;
}

/*-------------------------------------------------------------------------*/

/** Whether the boundary is the prefix and 32 lowercase hex digits */
bool
BoundaryIsWellFormed( const CORE::CString& boundary )
{
    const UInt32 size = ( boundary.ByteSize() > 0 ? boundary.ByteSize() - 1 : 0 );
    const UInt32 prefixSize = (UInt32) strlen( BoundaryPrefix );
    if ( size != prefixSize + 32 || 0 != memcmp( boundary.C_String(), BoundaryPrefix, prefixSize ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: the boundary is \"" << boundary << "\"" );
        return false;
    }
    for ( UInt32 i=prefixSize; i<size; ++i )
    {
        const char c = boundary.C_String()[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: the boundary is \"" << boundary << "\"" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The events a reader dispatched, and after how many of them it is told to stop (0: never) */
class CEventRecorder : public WEB::ISseEventHandler
{
    public:

    CEventRecorder( UInt32 stopAfter = 0 )
        : m_stopAfter( stopAfter )
        , m_names()
        , m_data()
    {
    }

    virtual bool OnSseEvent( const CORE::CString& eventName, const CORE::CString& data ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_names.push_back( eventName );
        m_data.push_back( data );
        return ( 0 == m_stopAfter || Count() < m_stopAfter );
    }

    UInt32 Count( void ) const { return (UInt32) m_names.size(); }

    bool HasEvent( UInt32 index ) const { return index < Count() && index < (UInt32) m_data.size(); }

    const CORE::CString& Name( UInt32 index ) const { return m_names[ index ]; }

    const CORE::CString& Data( UInt32 index ) const { return m_data[ index ]; }

    private:

    UInt32 m_stopAfter;
    CORE::CString::StringVector m_names;
    CORE::CString::StringVector m_data;
};

/*-------------------------------------------------------------------------*/

/** Whether the index-th event is the one expected, logged when it is not */
bool
EventIs( const CEventRecorder& recorder, UInt32 index, const CORE::CString& name, const CORE::CString& data )
{
    if ( !recorder.HasEvent( index ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: event " << index << " was not dispatched" );
        return false;
    }
    if ( recorder.Name( index ) != name || recorder.Data( index ) != data )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: event " << index << " is \"" << recorder.Name( index )
                         << "\" with data \"" << recorder.Data( index ) << "\", expected \"" << name
                         << "\" with data \"" << data << "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether two recordings dispatched the same events in the same order */
bool
SameEvents( const CEventRecorder& first, const CEventRecorder& second )
{
    if ( first.Count() != second.Count() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: " << first.Count() << " events were dispatched, "
                         << second.Count() << " were expected" );
        return false;
    }
    for ( UInt32 i=0; i<first.Count(); ++i )
    {
        if ( first.Name( i ) != second.Name( i ) || first.Data( i ) != second.Data( i ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HttpFormAndEvents: event " << i << " is \"" << first.Name( i )
                             << "\" with data \"" << first.Data( i ) << "\", the other reading gave \""
                             << second.Name( i ) << "\" with data \"" << second.Data( i ) << "\"" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The next block of the stream, as text */
bool
FeedBlock( WEB::CSseEventReader& reader, const char* block )
{
    return reader.Feed( block, (UInt32) strlen( block ) );
}

/*-------------------------------------------------------------------------*/

/** The next block of the stream, as text */
bool
FeedBlock( WEB::CSseEventReader& reader, const CORE::CString& block )
{
    return reader.Feed( block.C_String(), ( block.ByteSize() > 0 ? block.ByteSize() - 1 : 0 ) );
}

/*-------------------------------------------------------------------------*/

/** The block given, one byte at a time */
bool
FeedBlockOneByteAtATime( WEB::CSseEventReader& reader, const char* block )
{
    const UInt32 size = (UInt32) strlen( block );
    for ( UInt32 i=0; i<size; ++i )
    {
        if ( !reader.Feed( block + i, 1 ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FillText( UInt32 size, char c )
{
    CORE::CString text;
    for ( UInt32 i=0; i<size; ++i )
        text += c;
    return text;
}

/*-------------------------------------------------------------------------*/

/** A data line with a value of the given size, its line end included */
CORE::CString
DataLine( UInt32 valueSize, char c )
{
    return "data: " + FillText( valueSize, c ) + "\n";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestFormBoundary( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpForm: a form makes a boundary of random hex digits, and no two forms make the same one" )
        try
        {
            WEB::CHttpMultipartFormData form;
            ASSERT_TRUE( BoundaryIsWellFormed( form.GetBoundary() ) );
            ASSERT_TRUE( form.GetContentType() == "multipart/form-data; boundary=" + form.GetBoundary() );

            WEB::CHttpMultipartFormData other;
            ASSERT_TRUE( BoundaryIsWellFormed( other.GetBoundary() ) );
            ASSERT_TRUE( form.GetBoundary() != other.GetBoundary() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestFormBody( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpForm: a field and a binary file with zero bytes build the body a server expects, byte for byte" )
        try
        {
            WEB::CHttpMultipartFormData form;
            form.AddField( "greeting", FieldValue );
            CORE::CDynamicBuffer content;
            content.Append( FileBytes, sizeof( FileBytes ) );
            form.AddFile( "upload", "blob.bin", CORE::CString::Empty, content );

            CORE::CDynamicBuffer body;
            form.Build( body );
            ASSERT_TRUE( SameBody( body, ExpectedFormBody( form.GetBoundary() ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HttpForm: building a body twice gives the same bytes, and a body that is built again replaces what the buffer held" )
        try
        {
            WEB::CHttpMultipartFormData form;
            form.AddField( "greeting", FieldValue );
            CORE::CDynamicBuffer content;
            content.Append( FileBytes, sizeof( FileBytes ) );
            form.AddFile( "upload", "blob.bin", "application/octet-stream", content );

            CORE::CDynamicBuffer first;
            form.Build( first );
            CORE::CDynamicBuffer second;
            form.Build( second );
            ASSERT_TRUE( SameBody( first, second ) );

            CORE::CDynamicBuffer reused;
            Append( reused, "bytes of a body that was built before and is longer than this one" );
            form.Build( reused );
            ASSERT_TRUE( SameBody( reused, first ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestFormFieldNames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpForm: CR, LF and the double quote are left out of names, file names and mime types" )
        try
        {
            WEB::CHttpMultipartFormData form;
            form.AddField( "greet\r\ring\"name", "value" );
            CORE::CDynamicBuffer content;
            content.Append( FileBytes, sizeof( FileBytes ) );
            form.AddFile( "up\nload", "blob\r\n\"bin\"", "text\r\n/plain", content );

            CORE::CDynamicBuffer body;
            form.Build( body );
            ASSERT_TRUE( BodyHas( body, "Content-Disposition: form-data; name=\"greetingname\"\r\n" ) );
            ASSERT_TRUE( BodyHas( body, "Content-Disposition: form-data; name=\"upload\"; filename=\"blobbin\"\r\n" ) );
            ASSERT_TRUE( BodyHas( body, "Content-Type: text/plain\r\n" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSseReading( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpSse: events read in one block and one byte at a time are the same events, with multi line data, comments and unknown fields" )
        try
        {
            const char* const stream = "event: greet\ndata: caf\xC3\xA9\n\n"
                                       ": keep alive\n"
                                       ": data: not a field\n"
                                       "event: multi\ndata: one\ndata: two\ndata:\n\n"
                                       "retry: 100\nid: 7\ndata: end\n\n";

            CEventRecorder whole;
            WEB::CSseEventReader wholeReader( &whole );
            ASSERT_TRUE( FeedBlock( wholeReader, stream ) );

            CEventRecorder byteByByte;
            WEB::CSseEventReader byteByByteReader( &byteByByte );
            ASSERT_TRUE( FeedBlockOneByteAtATime( byteByByteReader, stream ) );

            ASSERT_TRUE( 3 == whole.Count() );
            ASSERT_TRUE( SameEvents( whole, byteByByte ) );
            ASSERT_TRUE( EventIs( whole, 0, "greet", "caf\xC3\xA9" ) );
            ASSERT_TRUE( EventIs( whole, 1, "multi", "one\ntwo\n" ) );
            ASSERT_TRUE( EventIs( whole, 2, "", "end" ) );

            // blocks of any size give the same events as well
            CEventRecorder inBlocks;
            WEB::CSseEventReader inBlocksReader( &inBlocks );
            const CORE::CString text( stream, (UInt32) strlen( stream ) );
            const UInt32 textSize = text.ByteSize() - 1;
            for ( UInt32 offset=0; offset<textSize; offset += 5 )
            {
                const UInt32 chunkSize = ( offset + 5 < textSize ) ? 5 : textSize - offset;
                ASSERT_TRUE( inBlocksReader.Feed( text.C_String() + offset, chunkSize ) );
            }
            ASSERT_TRUE( SameEvents( whole, inBlocks ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HttpSse: an event without data is not dispatched and its name does not reach the next event" )
        try
        {
            CEventRecorder recorder;
            WEB::CSseEventReader reader( &recorder );
            ASSERT_TRUE( FeedBlock( reader, "event: dropped\n\nevent: kept\ndata: hi\n\n" ) );
            ASSERT_TRUE( 1 == recorder.Count() );
            ASSERT_TRUE( EventIs( recorder, 0, "kept", "hi" ) );

            // an event that the stream ends without an empty line is dropped
            CEventRecorder unclosed;
            WEB::CSseEventReader unclosedReader( &unclosed );
            ASSERT_TRUE( FeedBlock( unclosedReader, "data: half\n" ) );
            ASSERT_TRUE( 0 == unclosed.Count() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSseLineEnds( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpSse: CR, LF and CRLF end a line, a CRLF over two blocks ends one line, a CR that is not followed by a LF does not swallow a line end" )
        try
        {
            CEventRecorder cr, lf, crlf, split, loneCr;
            WEB::CSseEventReader crReader( &cr ), lfReader( &lf ), crlfReader( &crlf ), splitReader( &split ), loneCrReader( &loneCr );

            ASSERT_TRUE( FeedBlock( crReader, "data: a\rdata: b\r\r" ) );
            ASSERT_TRUE( FeedBlock( lfReader, "data: a\ndata: b\n\n" ) );
            ASSERT_TRUE( FeedBlock( crlfReader, "data: a\r\ndata: b\r\n\r\n" ) );
            ASSERT_TRUE( FeedBlock( splitReader, "data: a\r" ) );
            ASSERT_TRUE( FeedBlock( splitReader, "\ndata: b\n\n" ) );
            ASSERT_TRUE( FeedBlock( loneCrReader, "data: a\rx\ndata: b\n\n" ) );

            ASSERT_TRUE( 1 == cr.Count() && 1 == lf.Count() && 1 == crlf.Count() && 1 == split.Count() );
            ASSERT_TRUE( EventIs( cr, 0, "", "a\nb" ) );
            ASSERT_TRUE( EventIs( lf, 0, "", "a\nb" ) );
            ASSERT_TRUE( EventIs( crlf, 0, "", "a\nb" ) );
            ASSERT_TRUE( EventIs( split, 0, "", "a\nb" ) );
            ASSERT_TRUE( EventIs( loneCr, 0, "", "a\nb" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSseByteOrderMark( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpSse: the byte order mark of a stream is skipped, whole or over blocks, and bytes that only look like its start stay part of the stream" )
        try
        {
            CEventRecorder whole, split, lookAlike;
            WEB::CSseEventReader wholeReader( &whole ), splitReader( &split ), lookAlikeReader( &lookAlike );

            ASSERT_TRUE( FeedBlock( wholeReader, "\xEF\xBB\xBF" "data: whole\n\ndata: next\n\n" ) );
            ASSERT_TRUE( 2 == whole.Count() );
            ASSERT_TRUE( EventIs( whole, 0, "", "whole" ) );

            ASSERT_TRUE( splitReader.Feed( "\xEF", 1 ) );
            ASSERT_TRUE( splitReader.Feed( "\xBB\xBF", 2 ) );
            ASSERT_TRUE( FeedBlock( splitReader, "data: split\n\n" ) );
            ASSERT_TRUE( 1 == split.Count() );
            ASSERT_TRUE( EventIs( split, 0, "", "split" ) );

            // a stream that starts with the first bytes of a mark but is not one: its first line is no field of an event
            ASSERT_TRUE( FeedBlock( lookAlikeReader, "\xEF\xBB" "data: x\n\ndata: y\n\n" ) );
            ASSERT_TRUE( 1 == lookAlike.Count() );
            ASSERT_TRUE( EventIs( lookAlike, 0, "", "y" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSseHandlerStop( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpSse: a handler that says stop ends the reading in the middle of a block, and nothing is read after it" )
        try
        {
            CEventRecorder recorder( 1 );
            WEB::CSseEventReader reader( &recorder );

            ASSERT_TRUE( reader.Feed( GUCEF_NULL, 0 ) );
            ASSERT_FALSE( FeedBlock( reader, "data: one\n\ndata: two\n\ndata: three\n\n" ) );
            ASSERT_TRUE( 1 == recorder.Count() );
            ASSERT_FALSE( reader.IsOverLimit() );
            ASSERT_FALSE( FeedBlock( reader, "data: four\n\n" ) );
            ASSERT_FALSE( reader.Feed( GUCEF_NULL, 0 ) );
            ASSERT_TRUE( 1 == recorder.Count() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSseLimits( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpSse: a line larger than the limit ends the reading, a line of exactly the limit is read" )
        try
        {
            CEventRecorder over, exact;
            WEB::CSseEventReader overReader( &over, 32 ), exactReader( &exact, 32 );

            ASSERT_FALSE( FeedBlock( overReader, DataLine( 30, 'a' ) + "\n" ) );
            ASSERT_TRUE( overReader.IsOverLimit() );
            ASSERT_TRUE( 0 == over.Count() );
            ASSERT_FALSE( FeedBlock( overReader, "data: after\n\n" ) );

            ASSERT_TRUE( FeedBlock( exactReader, DataLine( 26, 'a' ) + "\n" ) );
            ASSERT_FALSE( exactReader.IsOverLimit() );
            ASSERT_TRUE( 1 == exact.Count() );
            ASSERT_TRUE( EventIs( exact, 0, "", FillText( 26, 'a' ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HttpSse: data that grows past the limit ends the reading" )
        try
        {
            CEventRecorder recorder;
            WEB::CSseEventReader reader( &recorder, 32 );
            ASSERT_FALSE( FeedBlock( reader, DataLine( 20, 'b' ) + DataLine( 20, 'c' ) + "\n" ) );
            ASSERT_TRUE( reader.IsOverLimit() );
            ASSERT_TRUE( 0 == recorder.Count() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSseReset( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HttpSse: Reset lets a reader read a new stream, after a limit as well as after a stop" )
        try
        {
            CEventRecorder overRecorder;
            WEB::CSseEventReader overReader( &overRecorder, 32 );
            ASSERT_FALSE( FeedBlock( overReader, DataLine( 40, 'a' ) + "\n" ) );
            ASSERT_TRUE( overReader.IsOverLimit() );
            ASSERT_FALSE( FeedBlock( overReader, "data: before reset\n\n" ) );
            overReader.Reset();
            ASSERT_FALSE( overReader.IsOverLimit() );
            ASSERT_TRUE( FeedBlock( overReader, "data: after reset\n\n" ) );
            ASSERT_TRUE( 1 == overRecorder.Count() );
            ASSERT_TRUE( EventIs( overRecorder, 0, "", "after reset" ) );

            CEventRecorder stoppedRecorder( 1 );
            WEB::CSseEventReader stoppedReader( &stoppedRecorder );
            ASSERT_FALSE( FeedBlock( stoppedReader, "data: one\n\ndata: two\n\n" ) );
            ASSERT_FALSE( stoppedReader.Feed( GUCEF_NULL, 0 ) );
            stoppedReader.Reset();
            ASSERT_TRUE( stoppedReader.Feed( GUCEF_NULL, 0 ) );

            // an event that an empty line never closed is dropped by Reset
            CEventRecorder droppedRecorder;
            WEB::CSseEventReader droppedReader( &droppedRecorder );
            ASSERT_TRUE( FeedBlock( droppedReader, "event: half\ndata: dropped\n" ) );
            droppedReader.Reset();
            ASSERT_TRUE( FeedBlock( droppedReader, "\n" ) );
            ASSERT_TRUE( 0 == droppedRecorder.Count() );

            ASSERT_TRUE( FeedBlock( droppedReader, "event: new\ndata: second stream\n\n" ) );
            ASSERT_TRUE( 1 == droppedRecorder.Count() );
            ASSERT_TRUE( EventIs( droppedRecorder, 0, "new", "second stream" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHttpFormAndEventsTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING HTTP FORM AND EVENT TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "HttpFormAndEvents" );

    TestFormBoundary();
    TestFormBody();
    TestFormFieldNames();
    TestSseReading();
    TestSseLineEnds();
    TestSseByteOrderMark();
    TestSseHandlerStop();
    TestSseLimits();
    TestSseReset();

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL HTTP FORM AND EVENT TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
