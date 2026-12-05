/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKWORKERS_H
#include "gucefGUPPACK_CGupPackWorkers.h"
#define GUCEF_GUPPACK_CGUPPACKWORKERS_H
#endif /* GUCEF_GUPPACK_CGUPPACKWORKERS_H ? */

#include "gucefGUPPACK_CGupPackWorkGroup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackWorkGroup::CGupPackWorkGroup( void )
    : m_outstanding( 0 )
    , m_done( 0 )
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


CGupPackWorkGroup::~CGupPackWorkGroup()
{GUCEF_TRACE;

    Wait();
}


/*-------------------------------------------------------------------------*/


void
CGupPackWorkGroup::Run( IGupPackWorkItem* item )
{GUCEF_TRACE;

    m_outstanding.FetchAdd( 1 );
    CGupPackWorkers& workers = CGupPackWorkers::Instance();
    if ( workers.GetWorkerCount() == 0 || !workers.SubmitItem( item, this ) )
    {
        item->Execute();
        ItemDone();
    }
}


/*-------------------------------------------------------------------------*/


void
CGupPackWorkGroup::ItemDone( void )
{GUCEF_TRACE;

    if ( 1 == m_outstanding.FetchSub( 1 ) )
        m_done.Post();
}


/*-------------------------------------------------------------------------*/


void
CGupPackWorkGroup::Wait( void )
{GUCEF_TRACE;

    // the last item posts once; a post that nobody waits for is left in the count and does no harm
    while ( m_outstanding.Load() > 0 )
        m_done.WaitOrTimeout( 100 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
