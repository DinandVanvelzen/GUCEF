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

#include <string.h>

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#include "vfspluginGUPPACK_CGupPackStaticKeyProvider.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H ? */

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

CGupPackStaticKeyProvider::CGupPackStaticKeyProvider( void )
    : IGupPackKeyProvider()
    , m_keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackStaticKeyProvider::~CGupPackStaticKeyProvider()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CGupPackStaticKeyProvider::AddKey( const UInt8* keyId16, const UInt8* contentDomainId16, UInt32 keyGeneration, const UInt8* contentKey32 )
{GUCEF_TRACE;

    SKey key;
    memcpy( key.keyId, keyId16, 16 );
    memcpy( key.domainId, contentDomainId16, 16 );
    key.generation = keyGeneration;
    memcpy( key.key, contentKey32, 32 );
    m_keys.push_back( key );
}

/*-------------------------------------------------------------------------*/

void
CGupPackStaticKeyProvider::Clear( void )
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_keys.size(); ++i )
        CORE::SecureWipe( m_keys[ i ].key, sizeof( m_keys[ i ].key ) );
    m_keys.clear();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackStaticKeyProvider::GetContentKey( const UInt8* keyId16, const UInt8* contentDomainId16, UInt32 keyGeneration, UInt8* contentKey32 )
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_keys.size(); ++i )
    {
        if ( m_keys[ i ].generation == keyGeneration && 0 == memcmp( m_keys[ i ].keyId, keyId16, 16 ) && 0 == memcmp( m_keys[ i ].domainId, contentDomainId16, 16 ) )
        {
            memcpy( contentKey32, m_keys[ i ].key, 32 );
            return true;
        }
    }
    return false;
}

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
