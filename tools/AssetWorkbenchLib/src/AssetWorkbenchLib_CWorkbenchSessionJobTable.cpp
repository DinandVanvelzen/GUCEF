/*
 *  AssetWorkbenchLib: the progress and the results of the session jobs of the workbench tools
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

#include "AssetWorkbenchLib_CWorkbenchSessionJobTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CWorkbenchSessionJobTable::MaxEntries = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchSessionJobTable::SEntry::SEntry( void )
    : jobId()
    , hasProgress( false )
    , done( 0 )
    , total( 0 )
    , note()
    , hasResult( false )
    , result()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTable::CWorkbenchSessionJobTable( void )
    : m_entries()
    , m_keyOfJob()
    , m_order()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTable::~CWorkbenchSessionJobTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTable::SEntry&
CWorkbenchSessionJobTable::Touch( const CORE::CString& resultKey )
{GUCEF_TRACE;

    TEntryMap::iterator i = m_entries.find( resultKey );
    if ( i != m_entries.end() )
        return (*i).second;
    while ( !m_order.empty() && m_order.size() >= (size_t) MaxEntries )
    {
        TEntryMap::iterator oldest = m_entries.find( m_order.front() );
        if ( oldest != m_entries.end() )
        {
            if ( !(*oldest).second.jobId.IsNULLOrEmpty() )
                m_keyOfJob.erase( (*oldest).second.jobId );
            m_entries.erase( oldest );
        }
        m_order.erase( m_order.begin() );
    }
    m_order.push_back( resultKey );
    return m_entries[ resultKey ];
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTable::Bind( const CORE::CString& jobId, const CORE::CString& resultKey )
{GUCEF_TRACE;

    if ( jobId.IsNULLOrEmpty() || resultKey.IsNULLOrEmpty() )
        return;
    MT::CScopeMutex lock( m_lock );
    SEntry& entry = Touch( resultKey );
    entry.jobId = jobId;
    m_keyOfJob[ jobId ] = resultKey;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTable::SetProgress( const CORE::CString& resultKey, UInt64 done, UInt64 total, const CORE::CString& note )
{GUCEF_TRACE;

    if ( resultKey.IsNULLOrEmpty() )
        return;
    MT::CScopeMutex lock( m_lock );
    SEntry& entry = Touch( resultKey );
    entry.hasProgress = true;
    entry.done = done;
    entry.total = total;
    entry.note = note;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTable::GetProgress( const CORE::CString& resultKey, UInt64& done, UInt64& total, CORE::CString& note ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::const_iterator i = m_entries.find( resultKey );
    if ( i == m_entries.end() || !(*i).second.hasProgress )
        return false;
    done = (*i).second.done;
    total = (*i).second.total;
    note = (*i).second.note;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTable::SetResult( const CORE::CString& resultKey, const COM::CMcpToolResult& result )
{GUCEF_TRACE;

    if ( resultKey.IsNULLOrEmpty() )
        return;
    MT::CScopeMutex lock( m_lock );
    SEntry& entry = Touch( resultKey );
    entry.hasResult = true;
    entry.result = result;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTable::GetResultOfJob( const CORE::CString& jobId, COM::CMcpToolResult& result ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TKeyMap::const_iterator k = m_keyOfJob.find( jobId );
    if ( k == m_keyOfJob.end() )
        return false;
    TEntryMap::const_iterator i = m_entries.find( (*k).second );
    if ( i == m_entries.end() || !(*i).second.hasResult )
        return false;
    result = (*i).second.result;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchSessionJobTable::GetCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTable::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_entries.clear();
    m_keyOfJob.clear();
    m_order.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
