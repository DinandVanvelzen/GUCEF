/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include <exception>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefLIGHTBAKE_CBakeWorkShare.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakeWorkShare::CBakeWorkShare( CIBakeWorkProcessor& processor, UInt32 itemCount, const MT::CTAtomic< bool >* cancelFlag )
    : m_processor( &processor )
    , m_nextItem( 0 )
    , m_processedItemCount( 0 )
    , m_itemCount( itemCount )
    , m_cancelFlag( cancelFlag )
    , m_workerCount( 0 )
    , m_isClosed( false )
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CBakeWorkShare::~CBakeWorkShare()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CBakeWorkShare::Enter( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_isClosed )
        return false;
    ++m_workerCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBakeWorkShare::Leave( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    --m_workerCount;
}

/*-------------------------------------------------------------------------*/

void
CBakeWorkShare::Work( void )
{GUCEF_TRACE;

    if ( !Enter() )
        return;
    for ( ; ; )
    {
        if ( GUCEF_NULL != m_cancelFlag && m_cancelFlag->Load() )
            break;
        const UInt32 item = m_nextItem.FetchAdd( 1 );
        if ( item >= m_itemCount )
            break;
        try
        {
            m_processor->ProcessItem( item );
            m_processedItemCount.FetchAdd( 1 );
        }
        catch ( const std::exception& e )
        {
            GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "BakeWorkShare: An exception ended work item " << item << ": " << e.what() );
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BakeWorkShare: An unknown exception ended work item " << item );
        }
    }
    Leave();
}

/*-------------------------------------------------------------------------*/

void
CBakeWorkShare::Close( void )
{GUCEF_TRACE;

    for ( ; ; )
    {
        {
            MT::CScopeMutex lock( m_lock );
            m_isClosed = true;
            if ( 0 == m_workerCount )
                return;
        }
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CBakeWorkShare::GetProcessedItemCount( void ) const
{GUCEF_TRACE;

    return m_processedItemCount.Load();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
