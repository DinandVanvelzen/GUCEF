/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <algorithm>

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H
#include "pluginglueOGRENEXT_COgreNextUploadQueue.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

COgreNextUploadQueue::COgreNextUploadQueue( void )
    : m_uploads()
    , m_budget( DefaultBudget )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextUploadQueue::~COgreNextUploadQueue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextUploadQueue::SetBudget( UInt64 bytesPerFrame )
{GUCEF_TRACE;

    m_budget = bytesPerFrame;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextUploadQueue::GetBudget( void ) const
{GUCEF_TRACE;

    return m_budget;
}

/*-------------------------------------------------------------------------*/

void
COgreNextUploadQueue::Add( CIOgreNextUpload& upload )
{GUCEF_TRACE;

    if ( m_uploads.end() == std::find( m_uploads.begin(), m_uploads.end(), &upload ) )
        m_uploads.push_back( &upload );
}

/*-------------------------------------------------------------------------*/

void
COgreNextUploadQueue::Remove( CIOgreNextUpload& upload )
{GUCEF_TRACE;

    const TUploadVector::iterator i = std::find( m_uploads.begin(), m_uploads.end(), &upload );
    if ( i != m_uploads.end() )
        m_uploads.erase( i );
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextUploadQueue::Update( void )
{GUCEF_TRACE;

    UInt64 sent = 0;
    for ( size_t i=0; i<m_uploads.size() && sent < m_budget; ++i )
    {
        if ( m_uploads[ i ]->GetPendingSize() > 0 )
            sent += m_uploads[ i ]->UploadPieces( m_budget - sent, 0 == sent );
    }
    return sent;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextUploadQueue::Finish( void )
{GUCEF_TRACE;

    UInt64 sent = 0;
    for ( size_t i=0; i<m_uploads.size(); ++i )
    {
        UInt64 pending = m_uploads[ i ]->GetPendingSize();
        while ( pending > 0 )
        {
            const UInt64 now = m_uploads[ i ]->Upload( pending );
            if ( 0 == now )
                break;      // the render system refuses it: the entry has logged why
            sent += now;
            pending = m_uploads[ i ]->GetPendingSize();
        }
    }
    return sent;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextUploadQueue::GetPendingSize( void ) const
{GUCEF_TRACE;

    UInt64 pending = 0;
    for ( size_t i=0; i<m_uploads.size(); ++i )
        pending += m_uploads[ i ]->GetPendingSize();
    return pending;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
