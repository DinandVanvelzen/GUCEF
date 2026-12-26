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

#ifndef GUCEF_CORE_TESTAPP_TESTWRITELIMITEDACCESS_H
#define GUCEF_CORE_TESTAPP_TESTWRITELIMITEDACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** An output in memory that holds a limited number of bytes, as a medium that gets full */
class CTestWriteLimitedAccess : public GUCEF::CORE::CDynamicBufferAccess
{
    public:

    /** @param failsAtClose true when writes claim to succeed and the loss is only known at Close(), as with a buffered file */
    CTestWriteLimitedAccess( GUCEF::CORE::CDynamicBuffer& buffer, GUCEF::UInt32 capacity, bool failsAtClose );

    virtual ~CTestWriteLimitedAccess() GUCEF_VIRTUAL_OVERRIDE;

    virtual GUCEF::UInt32 Write( const void* srcdata    ,
                                 GUCEF::UInt32 esize    ,
                                 GUCEF::UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasWriteError( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CTestWriteLimitedAccess( const CTestWriteLimitedAccess& src );            /**< not implemented */
    CTestWriteLimitedAccess& operator=( const CTestWriteLimitedAccess& src ); /**< not implemented */

    GUCEF::UInt64 m_capacity;
    GUCEF::UInt64 m_given;
    bool m_failsAtClose;
    bool m_hasWriteError;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTWRITELIMITEDACCESS_H ? */
