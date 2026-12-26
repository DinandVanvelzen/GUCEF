/*
 *  AssetConverterLib: a host of the operations on pack projects that works with folders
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#define ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#include "AssetConverterLib_CIPackProjectHost.h"
#define ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#endif /* ASSETCONVERTERLIB_CIPACKPROJECTHOST_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackProject;

/*-------------------------------------------------------------------------*/

/**
 *  The host of the operations for programs without a store or an open project: the command line, scripts and tests.
 *  Projects are files below the allowed folders, the source resolver and the keys are the ones it is given, and the
 *  revision of a project is the hash of its document.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectFolderHost : public CIPackProjectHost
{
    public:

    CPackProjectFolderHost( void );

    virtual ~CPackProjectFolderHost() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The VFS path of a project below the folders: a path, a path below one of the folders, or the name of its file without the
     *  ending. A path without a file is the place of a new project. False with the reason outside of the folders
     */
    static bool FindProject( const CORE::CString::StringVector& vfsFolders, const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason );

    /** Whether a VFS path is below one of the folders, once it is without "." and ".." segments; 'normalised' gets it like that */
    static bool IsBelow( const CORE::CString::StringVector& vfsFolders, const CORE::CString& vfsPath, CORE::CString& normalised );

    /** A resolver for the folder mounts of a project that are below one of the folders; the others are left out and logged */
    static TIPackBuildSourceResolverPtr MakeFolderResolver( const CPackProject& project, const CORE::CString& projectVfsPath, const CORE::CString::StringVector& vfsFolders );

    void AddProjectFolder( const CORE::CString& vfsFolder );

    /** Empty for "build" next to the project */
    void SetOutputFolder( const CORE::CString& vfsFolder );

    /** Empty for ".packcache" next to the project */
    void SetCacheFolder( const CORE::CString& vfsFolder );

    /** The storage location of an asset store that projects are published to; empty for none */
    void SetPublishFolder( const CORE::CString& vfsFolder );

    /** Not set: the mounts of the project as folders */
    void SetSourceResolver( const TIPackBuildSourceResolverPtr& resolver );

    void SetKeySource( const TIPackBuildKeySourcePtr& keySource );

    /** Not allowed by default: only a key that the key source holds as a development key is used then, whatever a project calls it */
    void SetReleaseKeysAllowed( bool allowed );

    virtual bool ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CIPackBuildSourceResolver* GetSourceResolver( const CPackProject& project, const CORE::CString& projectVfsPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CIPackBuildKeySource* GetKeySource( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MayUseKey( const CORE::CString& name, bool isDevelopment ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadProject( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool StoreProject( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackProjectFolderHost( const CPackProjectFolderHost& src );              /**< not implemented */
    CPackProjectFolderHost& operator=( const CPackProjectFolderHost& src );   /**< not implemented */

    CORE::CString::StringVector m_projectFolders;
    CORE::CString m_outputFolder;
    CORE::CString m_cacheFolder;
    CORE::CString m_publishFolder;
    TIPackBuildSourceResolverPtr m_sourceResolver;
    TIPackBuildSourceResolverPtr m_folderResolver;     /**< of the project that was asked for last */
    TIPackBuildKeySourcePtr m_keySource;
    bool m_releaseKeysAllowed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H ? */
