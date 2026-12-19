/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetConverterLib_CEncodedTextureLedger.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEncodedTextureLedger::CEncodedTextureLedger( void )
    : m_lock()
    , m_entries()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CEncodedTextureLedger::~CEncodedTextureLedger()
{GUCEF_TRACE;

    for ( TEntryMap::iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_entries.clear();
}
/*-------------------------------------------------------------------------*/

void
CEncodedTextureLedger::DropIdleEntries( void )
{GUCEF_TRACE;

    TEntryMap::iterator i = m_entries.begin();
    while ( i != m_entries.end() )
    {
        if ( 0 == (*i).second->users )
        {
            GUCEF_DELETE (*i).second;
            m_entries.erase( i++ );
        }
        else
        {
            ++i;
        }
    }
}
/*-------------------------------------------------------------------------*/

bool
CEncodedTextureLedger::Begin( const CORE::CString& vfsPath, const CORE::CString& key )
{GUCEF_TRACE;

    CEntry* entry = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator i = m_entries.find( vfsPath );
        if ( i != m_entries.end() )
        {
            entry = (*i).second;
        }
        else
        {
            if ( m_entries.size() >= MaxEntries )
                DropIdleEntries();
            entry = GUCEF_NEW CEntry();
            entry->users = 0;
            m_entries[ vfsPath ] = entry;
        }
        ++entry->users;
    }
    // an encode can take long: waited for without a time limit
    entry->busy.Lock( GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    const bool isThere = !key.IsNULLOrEmpty() && entry->key == key && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath );
    entry->key = key;
    return isThere;
}
/*-------------------------------------------------------------------------*/

void
CEncodedTextureLedger::End( const CORE::CString& vfsPath, bool isWritten )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::iterator i = m_entries.find( vfsPath );
    if ( i == m_entries.end() )
        return;
    CEntry* entry = (*i).second;
    if ( !isWritten )
        entry->key.Clear();
    --entry->users;
    entry->busy.Unlock();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
