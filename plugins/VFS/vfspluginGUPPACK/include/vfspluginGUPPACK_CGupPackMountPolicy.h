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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/** the guppack library, which holds the format and everything that does not need the VFS */
namespace PACKLIB = ::GUCEF::GUPPACK;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The trust and key information in the archive specific settings of a mount:
 *    guppack.requiredProfile     the least protection that is accepted: open, signed, protected or protectedHidden; without
 *                                it trust anchors ask for a signed pack
 *    guppack.trustAnchors        the public keys whose signatures are accepted, in hexadecimal and comma separated, each
 *                                with "@" and its channel when it is trusted for one channel only
 *    guppack.titleId             accept only packs of this title
 *    guppack.packId              accept only the packs with these ids, comma separated
 *    guppack.minimumGeneration   refuse packs of an older generation
 *    guppack.keyProvider         the name of a key provider in the registry of the guppack library
 *
 *  The settings never hold a secret key. They add demands to the policy that the application set for the mount path and
 *  never take one away (CGupPackTrustPolicy::Restrict()). A setting that is not valid makes the mount fail.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackMountPolicy
{
    public:

    static const char* const SettingRequiredProfile;
    static const char* const SettingTrustAnchors;
    static const char* const SettingTitleId;
    static const char* const SettingPackId;
    static const char* const SettingMinimumGeneration;
    static const char* const SettingKeyProvider;

    /** true when the settings of a mount hold any of the settings above */
    static bool HasSettings( const CORE::CValueList& archiveSpecificSettings );

    /**
     *  Combines the settings of a mount with a policy.
     *  @param codePolicy the policy that the application set for the mount path, NULL when there is none
     *  @param policy receives the policy to load the pack with
     *  @param error receives the reason when a setting is not valid or names a key provider that is not registered
     */
    static bool Combine( const CORE::CValueList& archiveSpecificSettings ,
                         const PACKLIB::CGupPackTrustPolicy* codePolicy  ,
                         PACKLIB::CGupPackTrustPolicy& policy            ,
                         CORE::CString& error                            );

    /**
     *  The policy for a mount: that of the application for its mount path, with the settings of the mount.
     *  @param settings the settings of the mount, NULL for a mount that has none; the path is then the archive name
     *  @param havePolicy receives whether there is a policy at all, from the application or from the settings
     *  @return false with the reason in 'error' when the pack cannot be mounted with these settings
     */
    static bool Resolve( const VFS::CString& archiveName      ,
                         const VFS::CArchiveSettings* settings ,
                         PACKLIB::CGupPackTrustPolicy& policy  ,
                         bool& havePolicy                      ,
                         CORE::CString& error                  );

    /** The path that the policy of the application is looked up with: the mount path, or the archive name without one */
    static CORE::CString GetPolicyPath( const VFS::CString& archiveName, const VFS::CArchiveSettings* settings );

    /**
     *  Gives the mount of a pack inside a pack the demands of the outer mount: the required profile, the trust anchors, the
     *  title and the key provider. The pack ids and the least generation are about the outer pack itself.
     */
    static void Inherit( const CORE::CValueList& outerSettings, CORE::CValueList& nestedSettings );

    private:

    CGupPackMountPolicy( void );                                        /**< not implemented */
    CGupPackMountPolicy( const CGupPackMountPolicy& src );              /**< not implemented */
    CGupPackMountPolicy& operator=( const CGupPackMountPolicy& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H ? */
