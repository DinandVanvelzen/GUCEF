/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNSessionLifetime.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNSessionLifetime::CDRNSessionLifetime( CDRNSession& session )
    : m_lock()
    , m_released( 0 )
    , m_session( &session )
    , m_holds( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSessionLifetime::~CDRNSessionLifetime()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSession*
CDRNSessionLifetime::Hold( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( GUCEF_NULL != m_session )
        ++m_holds;
    return m_session;
}

/*-------------------------------------------------------------------------*/

void
CDRNSessionLifetime::Release( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    --m_holds;
    if ( 0 == m_holds && GUCEF_NULL == m_session )
        m_released.Post();
}

/*-------------------------------------------------------------------------*/

void
CDRNSessionLifetime::End( void )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_session = GUCEF_NULL;
        if ( 0 == m_holds )
            return;
    }
    m_released.Wait();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
