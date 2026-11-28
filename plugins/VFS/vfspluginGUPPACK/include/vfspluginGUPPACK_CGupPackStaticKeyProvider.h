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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H

#ifndef GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKKEYPROVIDER_H
#include "vfspluginGUPPACK_IGupPackKeyProvider.h"
#define GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKKEYPROVIDER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKKEYPROVIDER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */


namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/**
 *  A key provider that holds keys given to it. For development, tests and tools, with keys that come from a file or
 *  from the command line. A product ships a provider of its own that protects its keys.
 *  The keys are wiped when the provider is destroyed.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackStaticKeyProvider : public IGupPackKeyProvider
{
    public:

    CGupPackStaticKeyProvider( void );
    virtual ~CGupPackStaticKeyProvider() GUCEF_VIRTUAL_OVERRIDE;

    void AddKey( const UInt8* keyId16, const UInt8* contentDomainId16, UInt32 keyGeneration, const UInt8* contentKey32 );
    void Clear( void );

    virtual bool GetContentKey( const UInt8* keyId16           ,
                                const UInt8* contentDomainId16 ,
                                UInt32 keyGeneration           ,
                                UInt8* contentKey32            ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackStaticKeyProvider( const CGupPackStaticKeyProvider& src );
    CGupPackStaticKeyProvider& operator=( const CGupPackStaticKeyProvider& src );

    struct SKey
    {
        UInt8 keyId[ 16 ];
        UInt8 domainId[ 16 ];
        UInt32 generation;
        UInt8 key[ 32 ];
    };
    GUCEF::vector< SKey > m_keys;
};

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H ? */
