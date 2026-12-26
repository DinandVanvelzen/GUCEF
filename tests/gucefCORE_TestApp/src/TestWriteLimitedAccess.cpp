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

#include "TestWriteLimitedAccess.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestWriteLimitedAccess::CTestWriteLimitedAccess( CORE::CDynamicBuffer& buffer, UInt32 capacity, bool failsAtClose )
    : CORE::CDynamicBufferAccess( buffer )
    , m_capacity( capacity )
    , m_given( 0 )
    , m_failsAtClose( failsAtClose )
    , m_hasWriteError( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestWriteLimitedAccess::~CTestWriteLimitedAccess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CTestWriteLimitedAccess::Write( const void* srcdata ,
                                UInt32 esize        ,
                                UInt32 elements     )
{GUCEF_TRACE;

    const UInt64 size = (UInt64) esize * elements;
    if ( m_given + size > m_capacity )
    {
        m_given += size;
        return m_failsAtClose ? elements : 0;
    }
    m_given += size;
    return CORE::CDynamicBufferAccess::Write( srcdata, esize, elements );
}

/*-------------------------------------------------------------------------*/

void
CTestWriteLimitedAccess::Close( void )
{GUCEF_TRACE;

    Flush();
    CORE::CDynamicBufferAccess::Close();
}

/*-------------------------------------------------------------------------*/

void
CTestWriteLimitedAccess::Flush( void )
{GUCEF_TRACE;

    if ( m_failsAtClose && m_given > m_capacity )
        m_hasWriteError = true;
}

/*-------------------------------------------------------------------------*/

bool
CTestWriteLimitedAccess::HasWriteError( void ) const
{GUCEF_TRACE;

    return m_hasWriteError;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

