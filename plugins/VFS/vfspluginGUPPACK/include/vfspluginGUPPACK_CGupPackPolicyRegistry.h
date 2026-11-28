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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "vfspluginGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */


namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/**
 *  The policies of an application, by the VFS path they apply to. A pack that is mounted gets the policy of the
 *  longest prefix of its mount path; when there is none, the pack is treated as profile 0 and a pack that is signed
 *  or protected is refused, since there is nothing to check it against.
 *  The application sets its policies before it mounts packs, and from compiled in or otherwise protected data.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackPolicyRegistry
{
    public:

    static CGupPackPolicyRegistry& Instance( void );

    /** the policy for every pack that is mounted below the path; the path is a VFS path such as "/game/data" */
    void SetPolicy( const CORE::CString& mountPrefix, const CGupPackTrustPolicy& policy );
    bool RemovePolicy( const CORE::CString& mountPrefix );
    void Clear( void );

    /** the policy that applies to a mount path, false when none does */
    bool FindPolicy( const CORE::CString& mountPath, CGupPackTrustPolicy& policy ) const;

    private:

    CGupPackPolicyRegistry( void );
    CGupPackPolicyRegistry( const CGupPackPolicyRegistry& src );
    CGupPackPolicyRegistry& operator=( const CGupPackPolicyRegistry& src );

    static CORE::CString Normalize( const CORE::CString& path );

    struct SEntry
    {
        CORE::CString prefix;
        CGupPackTrustPolicy policy;
    };
    mutable MT::CMutex m_lock;
    GUCEF::vector< SEntry > m_entries;
};

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */
