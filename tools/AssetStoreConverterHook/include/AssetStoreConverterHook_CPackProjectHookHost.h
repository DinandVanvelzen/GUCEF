/*
 *  AssetStoreConverterHook: the host of the operations on pack projects for the asset store service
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

#ifndef ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKHOST_H
#define ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#include "AssetConverterLib_CIPackProjectHost.h"
#define ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#endif /* ASSETCONVERTERLIB_CIPACKPROJECTHOST_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONSETTINGS_H
#include "AssetStoreConverterHook_CPipelineOperationSettings.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONSETTINGS_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONSETTINGS_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

namespace GUCEF { namespace ASSETCONVERTER { class CPackProject; } }
namespace GUCEF { namespace ASSETSTORE { class CIAssetStoreService; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackProjectHookOperations;

/*-------------------------------------------------------------------------*/

/**
 *  The host of the operations on pack projects for one call of the asset store service. Projects are below the roots of the
 *  kinds "manifests" and "work" of the tools and are written only where the root allows it. The source of the assets is the
 *  store of the service, and the folder mounts of the project below the same roots. A key is used when the key source holds it
 *  as a development key, or when the settings name it as a release key that the tools may use.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CPackProjectHookHost : public ASSETCONVERTER::CIPackProjectHost
{
    public:

    /** Kinds of roots with projects, as CAssetToolRoot::FindHolder() takes them */
    static const CORE::CString ProjectRootKinds;

    /** Neither the service nor the operations are owned; both may be NULL: without a store, without open projects */
    CPackProjectHookHost( ASSETSTORE::CIAssetStoreService* service, const CPipelineOperationSettings& settings, CPackProjectHookOperations* operations );

    virtual ~CPackProjectHookHost() GUCEF_VIRTUAL_OVERRIDE;

    /** What the store is asked for is asked by a machine, or by a caller of a learning role */
    void SetCaller( bool isMachine, bool isForLearning );

    /** Whether the path is below a root for projects that allows writes */
    bool MayWrite( const CORE::CString& vfsPath ) const;

    virtual bool ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder ) GUCEF_VIRTUAL_OVERRIDE;

    /** The folder of the setting "packPublishFolder", else the default location of the store of the service */
    virtual bool GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETCONVERTER::CIPackBuildSourceResolver* GetSourceResolver( const ASSETCONVERTER::CPackProject& project, const CORE::CString& projectVfsPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETCONVERTER::CIPackBuildKeySource* GetKeySource( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MayUseKey( const CORE::CString& name, bool isDevelopment ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadProject( const CORE::CString& vfsPath, ASSETCONVERTER::CPackProject& project, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool StoreProject( const CORE::CString& vfsPath, const ASSETCONVERTER::CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, ASSETCONVERTER::TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackProjectHookHost( const CPackProjectHookHost& src );              /**< not implemented */
    CPackProjectHookHost& operator=( const CPackProjectHookHost& src );   /**< not implemented */

    /** The setting, a folder next to the project, or one below the first root of the kind that allows writes; empty for none */
    CORE::CString GetWorkFolder( const CORE::CString& projectVfsPath, const CORE::CString& setting, const CORE::CString& name, const CORE::CString& rootKind ) const;

    ASSETSTORE::CIAssetStoreService* m_service;
    CPipelineOperationSettings m_settings;
    CPackProjectHookOperations* m_operations;
    ASSETCONVERTER::TIPackBuildSourceResolverPtr m_sourceResolver;
    ASSETCONVERTER::TIPackBuildKeySourcePtr m_keySource;
    bool m_isMachine;
    bool m_isForLearning;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CPACKPROJECTHOOKHOST_H ? */
