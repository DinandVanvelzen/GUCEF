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

#include "gucefDRN_CDRNPathMemory.h"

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

CDRNPathMemory::CEntry::CEntry( void )
    : time( 0 )
    , bytesPerSecond( 0 )
    , baseDelayUs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPathMemory::CDRNPathMemory( void )
    : m_entries()
    , m_maxEntries( DefaultMaxEntries )
    , m_maxAgeMs( DefaultMaxAgeMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPathMemory::~CDRNPathMemory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNPathMemory::SetLimits( UInt32 maxEntries, UInt32 maxAgeMs )
{GUCEF_TRACE;

    m_maxEntries = maxEntries;
    m_maxAgeMs = maxAgeMs;
    MakeRoom( maxEntries );
}

/*-------------------------------------------------------------------------*/

/** The oldest ones go until so many are left */
void
CDRNPathMemory::MakeRoom( UInt32 entries )
{GUCEF_TRACE;

    while ( m_entries.size() > entries )
    {
        TEntryMap::iterator oldest = m_entries.begin();
        for ( TEntryMap::iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
            if ( (*i).second.time < (*oldest).second.time )
                oldest = i;
        m_entries.erase( oldest );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMemory::Clear( void )
{GUCEF_TRACE;

    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNPathMemory::Remember( UInt64 now, const CORE::CString& address, UInt64 bytesPerSecond, UInt32 baseDelayUs )
{GUCEF_TRACE;

    if ( 0 == bytesPerSecond || 0 == m_maxEntries )
        return;
    if ( m_entries.find( address ) == m_entries.end() )
        MakeRoom( m_maxEntries - 1 );
    CEntry& entry = m_entries[ address ];
    entry.time = now;
    entry.bytesPerSecond = bytesPerSecond;
    entry.baseDelayUs = baseDelayUs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPathMemory::Recall( UInt64 now, const CORE::CString& address, UInt64& startBytesPerSecond, UInt32& baseDelayUs ) const
{GUCEF_TRACE;

    TEntryMap::const_iterator i = m_entries.find( address );
    if ( i == m_entries.end() || now > (*i).second.time + (UInt64) m_maxAgeMs * 1000 )
        return false;
    startBytesPerSecond = (*i).second.bytesPerSecond / 2;
    baseDelayUs = (*i).second.baseDelayUs;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPathMemory::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
