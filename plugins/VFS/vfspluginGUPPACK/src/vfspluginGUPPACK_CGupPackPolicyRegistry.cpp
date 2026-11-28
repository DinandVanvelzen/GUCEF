/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "vfspluginGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

CGupPackPolicyRegistry::CGupPackPolicyRegistry( void )
    : m_lock()
    , m_entries()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackPolicyRegistry&
CGupPackPolicyRegistry::Instance( void )
{GUCEF_TRACE;

    // made on first use and kept for the life of the process: the plugin makes sure that this first use is its own load
    static CGupPackPolicyRegistry* instance = GUCEF_NEW CGupPackPolicyRegistry();
    return *instance;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackPolicyRegistry::Normalize( const CORE::CString& path )
{GUCEF_TRACE;

    // a leading and a trailing separator, so that "/game" does not match "/gamedata"
    CORE::CString result = path.ReplaceChar( '\\', '/' );
    if ( result.Length() == 0 || result.C_String()[ 0 ] != '/' )
        result = "/" + result;
    if ( result.C_String()[ ( result.ByteSize() > 0 ? result.ByteSize() - 1 : 0 ) - 1 ] != '/' )
        result += '/';
    return result;
}

/*-------------------------------------------------------------------------*/

void
CGupPackPolicyRegistry::SetPolicy( const CORE::CString& mountPrefix, const CGupPackTrustPolicy& policy )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString prefix = Normalize( mountPrefix );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        if ( m_entries[ i ].prefix == prefix )
        {
            m_entries[ i ].policy = policy;
            return;
        }
    }
    SEntry entry;
    entry.prefix = prefix;
    entry.policy = policy;
    m_entries.push_back( entry );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPolicyRegistry::RemovePolicy( const CORE::CString& mountPrefix )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString prefix = Normalize( mountPrefix );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        if ( m_entries[ i ].prefix == prefix )
        {
            m_entries.erase( m_entries.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGupPackPolicyRegistry::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPolicyRegistry::FindPolicy( const CORE::CString& mountPath, CGupPackTrustPolicy& policy ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString path = Normalize( mountPath );
    const SEntry* best = GUCEF_NULL;
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const CORE::CString& prefix = m_entries[ i ].prefix;
        if ( ( path.ByteSize() > 0 ? path.ByteSize() - 1 : 0 ) >= ( prefix.ByteSize() > 0 ? prefix.ByteSize() - 1 : 0 ) && 0 == strncmp( path.C_String(), prefix.C_String(), ( prefix.ByteSize() > 0 ? prefix.ByteSize() - 1 : 0 ) ) )
            if ( GUCEF_NULL == best || prefix.Length() > best->prefix.Length() )
                best = &m_entries[ i ];
    }
    if ( GUCEF_NULL == best )
        return false;
    policy = best->policy;
    return true;
}

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
