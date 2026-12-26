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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepInboxItem.h"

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

CDRNLockstepInboxItem::CDRNLockstepInboxItem( void )
    : m_kind( KIND_MESSAGE )
    , m_peerId( 0 )
    , m_id( 0 )
    , m_message()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepInboxItem::CDRNLockstepInboxItem( const CDRNLockstepInboxItem& src )
    : m_kind( src.m_kind )
    , m_peerId( src.m_peerId )
    , m_id( src.m_id )
    , m_message( src.m_message )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepInboxItem&
CDRNLockstepInboxItem::operator=( const CDRNLockstepInboxItem& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_kind = src.m_kind;
        m_peerId = src.m_peerId;
        m_id = src.m_id;
        m_message = src.m_message;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

#ifdef GUCEF_RVALUE_REFERENCES_SUPPORTED

CDRNLockstepInboxItem::CDRNLockstepInboxItem( CDRNLockstepInboxItem&& src ) GUCEF_NOEXCEPT
    : m_kind( src.m_kind )
    , m_peerId( src.m_peerId )
    , m_id( src.m_id )
    , m_message()
{GUCEF_TRACE;

    m_message.Swap( src.m_message );
}

/*-------------------------------------------------------------------------*/

CDRNLockstepInboxItem&
CDRNLockstepInboxItem::operator=( CDRNLockstepInboxItem&& src ) GUCEF_NOEXCEPT
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_kind = src.m_kind;
        m_peerId = src.m_peerId;
        m_id = src.m_id;
        m_message.Swap( src.m_message );
    }
    return *this;
}

#endif

/*-------------------------------------------------------------------------*/

void
CDRNLockstepInboxItem::Swap( CDRNLockstepInboxItem& other ) GUCEF_NOEXCEPT
{GUCEF_TRACE;

    const TKind kind = m_kind;
    m_kind = other.m_kind;
    other.m_kind = kind;

    const UInt32 peerId = m_peerId;
    m_peerId = other.m_peerId;
    other.m_peerId = peerId;

    const UInt32 id = m_id;
    m_id = other.m_id;
    other.m_id = id;

    m_message.Swap( other.m_message );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
