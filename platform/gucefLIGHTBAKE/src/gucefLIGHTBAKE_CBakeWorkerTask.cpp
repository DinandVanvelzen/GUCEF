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

#include "gucefLIGHTBAKE_CBakeWorkerTask.h"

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

CBakeWorkerTask::CBakeWorkerTask( CIBakeWorkProcessor& processor, MT::CTAtomic< UInt32 >& nextItem, UInt32 itemCount, const MT::CTAtomic< bool >* cancelFlag )
    : CORE::CTaskConsumer()
    , m_processor( &processor )
    , m_nextItem( &nextItem )
    , m_itemCount( itemCount )
    , m_cancelFlag( cancelFlag )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CBakeWorkerTask::~CBakeWorkerTask()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBakeWorkerTask::GetType( void ) const
{GUCEF_TRACE;

    return "GUCEF::LIGHTBAKE::CBakeWorkerTask";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBakeWorkerTask::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LIGHTBAKE::CBakeWorkerTask";
    return typeName;
}

/*-------------------------------------------------------------------------*/

void
CBakeWorkerTask::Work( void )
{GUCEF_TRACE;

    for ( ; ; )
    {
        if ( GUCEF_NULL != m_cancelFlag && m_cancelFlag->Load() )
            return;
        const UInt32 item = m_nextItem->FetchAdd( 1 );
        if ( item >= m_itemCount )
            return;
        m_processor->ProcessItem( item );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBakeWorkerTask::OnTaskCycle( CORE::CTaskPtr )
{GUCEF_TRACE;

    Work();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBakeWorkerTask::OnTaskEnded( CORE::CTaskPtr, bool )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
