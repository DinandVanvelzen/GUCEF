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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKKEYPROVIDER_H
#define GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKKEYPROVIDER_H

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#include "vfspluginGUPPACK_CGupPackFormat.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H ? */


namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/**
 *  Where the content keys of a pack come from. The application owns the provider and the way it stores or fetches keys:
 *  a key file in development, a key that is released after an entitlement check, a key that a private plugin
 *  protects. The pack only names the key (a key id, a content domain and a generation); it never holds key material.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP IGupPackKeyProvider
{
    public:

    virtual ~IGupPackKeyProvider() {}

    /**
     *  Gives the 32 byte content key of the named key.
     *  @return false when the key is not available (not entitled, not released, unknown)
     */
    virtual bool GetContentKey( const UInt8* keyId16        ,
                                const UInt8* contentDomainId16 ,
                                UInt32 keyGeneration        ,
                                UInt8* contentKey32         ) = 0;
};

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKKEYPROVIDER_H ? */
