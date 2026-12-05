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

#ifndef GUCEF_WEB_CSSEEVENTREADER_H
#define GUCEF_WEB_CSSEEVENTREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_WEB_MACROS_H
#include "gucefWEB_macros.h"
#define GUCEF_WEB_MACROS_H
#endif /* GUCEF_WEB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Receives the events a CSseEventReader reads */
class GUCEF_WEB_PUBLIC_CPP ISseEventHandler
{
    public:

    virtual ~ISseEventHandler();

    /** @param eventName empty when the event has no "event:" line. False: stop reading */
    virtual bool OnSseEvent( const CORE::CString& eventName, const CORE::CString& data ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Reads Server-Sent Events (the text/event-stream format of the HTML living standard) from a stream that arrives in
 *  blocks of any size: the counterpart of CSseEventWriter. Lines end in CR LF, LF or CR; the "data:" lines of an event
 *  are joined with LF; comments and other fields are skipped; an event without a "data:" line is not dispatched.
 */
class GUCEF_WEB_PUBLIC_CPP CSseEventReader
{
    public:

    /** @param maxEventBytes  an event, or a line, larger than this ends the reading */
    CSseEventReader( ISseEventHandler* handler, UInt32 maxEventBytes = 1048576 );

    ~CSseEventReader();

    /** The next block. False once the handler said stop or the limit was passed: nothing more is read then */
    bool Feed( const void* data, UInt32 size );

    /** The stream ended: an event that was not closed by an empty line is dropped */
    void Reset( void );

    /** Whether reading stopped because of the size limit */
    bool IsOverLimit( void ) const;

    private:

    CSseEventReader( const CSseEventReader& src );              /**< not implemented */
    CSseEventReader& operator=( const CSseEventReader& src );   /**< not implemented */

    bool ProcessLine( void );

    ISseEventHandler* m_handler;
    UInt32 m_maxEventBytes;
    CORE::CDynamicBuffer m_line;
    CORE::CDynamicBuffer m_data;
    CORE::CString m_eventName;
    bool m_hasData;
    bool m_afterCarriageReturn;
    bool m_stopped;
    bool m_overLimit;
    bool m_atStart;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CSSEEVENTREADER_H ? */
