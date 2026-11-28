/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#define GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_PRODMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODMAN_MACROS_H
#endif /* GUCEF_PRODMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One repository of an update service (GUPPatchingService design section 3, "Repositories"): a release view that is
 *  mounted in the VFS and that targets read their releases from.
 *
 *  The type is the VFS archive type of the mount. For the type "patcher" (vfspluginPATCHER) the mount settings are
 *  those of the plugin (pointerUri or manifestUri, trustedKeys and/or trustedKeysFile, blobBase, product, channel,
 *  minimumSequence and the cache and fetch settings of its README); they are checked here so that a typing error is
 *  found when the settings are read, not when the mount refuses them. Another type takes its mount settings as they
 *  are.
 *
 *  Configuration: the attributes "id", "type", "source", "share", "mountPath", "retryInitialMs", "retryMaxMs" and
 *  "refreshIntervalMs" are this class's; every other attribute (or child value) is a mount setting and goes to the
 *  archive as an archive specific setting. The mount path defaults to "repositories/<id>"; the actual archive path of
 *  the mount is the pointer URI, else the manifest URI.
 *
 *  The source says where the releases come from:
 *  - "uri" (the default): the pointerUri or manifestUri of the mount settings.
 *  - "hubShare": the share "share" (default "releases") of the fleet hub the node is linked to, mounted over the
 *    session of the link (CFleetHubShareMounts) at GetHubShareMountPath() of the share. The pointer URI is that mount
 *    ("vfs:///hub-shares/<share>/"), so the settings name no pointerUri or manifestUri, and they name the product and
 *    the channel (the pointer is found in the repository by them). The repository is mounted while the share is
 *    online and taken away when it goes offline (CUpdateServiceMounts with a CIRepositoryShareSource), so a target
 *    that lists it first and a mirror after it fails over to the mirror while the hub is away.
 *
 *  A repository that cannot be mounted is tried again after retryInitialMs, doubling to retryMaxMs; one that is
 *  mounted is checked for a newer release every refreshIntervalMs (0: never). See CUpdateServiceMounts.
 *
 *  Plain data, no locks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateRepositorySettings : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString PatcherType;                 /**< "patcher" */
    static const CORE::CString DefaultMountRoot;            /**< "repositories" */
    static const CORE::CString UriSource;                   /**< "uri": the source is the pointerUri or manifestUri */
    static const CORE::CString HubShareSource;              /**< "hubShare": the source is a share of the fleet hub */
    static const CORE::CString DefaultHubShare;             /**< "releases": the share a fleet hub shares its repository as */
    static const CORE::CString HubShareMountRoot;           /**< "hub-shares": the VFS path below which the shares of the hub are mounted */
    static const UInt32 MaxIdLength = 128;
    static const UInt32 MaxMountSettings = 64;
    static const UInt32 DefaultRetryInitialMs = 5000;
    static const UInt32 DefaultRetryMaxMs = 300000;
    static const UInt32 DefaultRefreshIntervalMs = 300000;
    static const UInt32 MaxIntervalMs = 86400000;           /**< one day: no interval of the settings is longer */

    CORE::CString id;                                       /**< unique among the repositories; no spaces, control characters or slashes; UTF-8 */
    CORE::CString type;                                     /**< the VFS archive type; default "patcher" */
    CORE::CString source;                                   /**< UriSource or HubShareSource; default UriSource */
    CORE::CString share;                                    /**< HubShareSource: the name of the share at the hub; empty: DefaultHubShare */
    CORE::CString mountPath;                                /**< the VFS mount path; empty: "repositories/<id>" */
    CORE::CString::StringMap mountSettings;                 /**< the archive specific settings */
    UInt32 retryInitialMs;
    UInt32 retryMaxMs;
    UInt32 refreshIntervalMs;                               /**< 0: a mounted repository is not checked again */

    CUpdateRepositorySettings( void );

    CUpdateRepositorySettings( const CUpdateRepositorySettings& src );

    virtual ~CUpdateRepositorySettings();

    CUpdateRepositorySettings& operator=( const CUpdateRepositorySettings& src );

    /**
     *  Whether the settings can be used: an id of a plain form, a type, intervals in range, a known source (hubShare:
     *  a share name of a plain form, no pointerUri or manifestUri, the product and the channel; uri: no share), and
     *  for the type "patcher" known mount settings with exactly one of pointerUri and manifestUri (the source uri), at
     *  least one trusted key or key file, the product and the channel given together and a minimumSequence that is a
     *  number
     *
     *  @param reason receives why not, empty when the settings are valid
     */
    bool IsValid( CORE::CString& reason ) const;

    /** The VFS path of the mount: mountPath, else "repositories/<id>" */
    CORE::CString GetEffectiveMountPath( void ) const;

    /** The name of the mount in the VFS: "gup-repository-<id>" */
    CORE::CString GetArchiveName( void ) const;

    /** A mount setting, empty when it is not given */
    CORE::CString GetMountSetting( const CORE::CString& key ) const;

    /** The URI the mount reads: for the source hubShare the mount of the share, else the pointer URI, else the manifest URI, else the setting "uri" */
    CORE::CString GetSourceUri( void ) const;

    /** Whether the source is a share of the fleet hub */
    bool IsHubShareSource( void ) const;

    /** The share of the hub the repository reads (the source hubShare): the setting, else DefaultHubShare */
    CORE::CString GetHubShare( void ) const;

    /** The VFS path a share of the hub is mounted at: "hub-shares/<share>" */
    static CORE::CString GetHubShareMountPath( const CORE::CString& share );

    /** The product and channel of a "patcher" mount, empty when not given */
    CORE::CString GetProduct( void ) const;
    CORE::CString GetChannel( void ) const;

    /** The settings of the VFS mount of this repository: read only, with the mount settings as archive specific settings */
    VFS::CArchiveSettings GetArchiveSettings( void ) const;

    /** Whether the key is a mount setting the type "patcher" knows */
    static bool IsKnownPatcherSetting( const CORE::CString& key );

    /** Whether the text is a repository id of a plain form */
    static bool IsValidId( const CORE::CString& text );

    /** The configuration form; same as Serialize() */
    bool SaveConfig( CORE::CDataNode& config ) const;

    /** The configuration form; same as Deserialize(). Values that are not given keep what they had */
    bool LoadConfig( const CORE::CDataNode& config );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

typedef GUCEF::vector< CUpdateRepositorySettings > TUpdateRepositorySettingsVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H ? */
