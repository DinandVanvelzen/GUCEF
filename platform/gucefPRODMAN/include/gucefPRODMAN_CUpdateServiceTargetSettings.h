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

#ifndef GUCEF_PRODMAN_CUPDATESERVICETARGETSETTINGS_H
#define GUCEF_PRODMAN_CUPDATESERVICETARGETSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#include "gucefPRODMAN_CUpdateTargetSettings.h"
#define GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H ? */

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
 *  One target of an update service: the target of the coordinator (CUpdateTargetSettings) plus what the service needs
 *  to give it its mounts:
 *  - installPath: the directory of the file system that holds the install. The service mounts it writeable in the
 *    VFS at the target's installRoot, which defaults to "installs/<id>" (CUpdateServiceMounts); the directory is made
 *    when it is not there.
 *  - repositories: the ids of the repositories (CUpdateRepositorySettings) the target reads its releases from, in
 *    order of preference. Their mount paths become the target's sources when it names none of its own.
 *  - updateOnStart: the service runs what the policy of the target says (check, prepare or update) right after its
 *    recovery at start-up, as a run of its schedule would.
 *  - installLock: the apply takes the lock file <installPath>/.update.lock (CInstallUpdateLock) unless the target names
 *    a lock path of its own; a package upgrade of the same product takes it too, so the two never change the install
 *    together.
 *
 *  Configuration: the form of CUpdateTargetSettings with the additional attributes "installPath", "updateOnStart" and "installLock"
 *  and the value list "repositories".
 *
 *  Plain data, no locks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateServiceTargetSettings : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString DefaultInstallMountRoot;     /**< "installs" */

    CUpdateTargetSettings target;
    CORE::CString installPath;                              /**< a directory of the file system */
    CORE::CString::StringVector repositories;               /**< repository ids, in order of preference */
    bool updateOnStart;
    bool installLock;                                       /**< the apply takes the advisory lock <installPath>/.update.lock (CInstallUpdateLock), which an install script of a package takes too; default true */

    CUpdateServiceTargetSettings( void );

    CUpdateServiceTargetSettings( const CUpdateServiceTargetSettings& src );

    virtual ~CUpdateServiceTargetSettings();

    CUpdateServiceTargetSettings& operator=( const CUpdateServiceTargetSettings& src );

    /** The VFS path of the install mount: the installRoot of the target, else "installs/<id>" */
    CORE::CString GetEffectiveInstallRoot( void ) const;

    /** The name of the install mount in the VFS: "gup-install-<id>" */
    CORE::CString GetInstallArchiveName( void ) const;

    /** The configuration form; same as Serialize() */
    bool SaveConfig( CORE::CDataNode& config ) const;

    /** The configuration form; same as Deserialize(). False for a target whose settings CUpdateTargetSettings refuses */
    bool LoadConfig( const CORE::CDataNode& config );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

typedef GUCEF::vector< CUpdateServiceTargetSettings > TUpdateServiceTargetSettingsVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATESERVICETARGETSETTINGS_H ? */
