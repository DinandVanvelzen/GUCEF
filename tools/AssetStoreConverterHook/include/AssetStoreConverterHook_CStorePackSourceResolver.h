/*
 *  AssetStoreConverterHook: finds the sources of pack projects in an asset store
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

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H
#define ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#include "AssetConverterLib_CPackBuildSourceCandidate.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#include "AssetConverterLib_CPackBuildFolderSourceResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

namespace GUCEF { namespace ASSETCONVERTER { class CIPackBuildObserver; class CPackBuildSource; class CPackProjectItem; class CPackProjectLink; } }
namespace GUCEF { namespace ASSETSTORE { class CAssetPackRecord; class CAssetRecord; class CAssetReprocessRequest; class CIAssetStoreService; class CIRemoteFileSource; } }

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

/**
 *  Finds the sources of pack projects through the asset store service, local or remote: traces picked files of each stage
 *  to their original, has missing originals fetched and missing intermediates made. The files are read through the VFS (of a
 *  remote store through its shares); the catalogue adds the revision, the licence and what is known of an original that is
 *  not there.
 *
 *  Fetching starts the job "pack_redownload_original" of the store, an intermediate the job "asset_regenerate_intermediate";
 *  both wait for the end of the job. The store decides by its own rules, also by the licence of the source pack: when it
 *  refuses, the reason is in the source and the build makes the intermediate itself. A local service moves its jobs on by the
 *  pulses of the program, so the calls belong on the thread of a task while the program pulses.
 *
 *  Source packs in the layout of folders per pack (version 1 of the storage layout) are not traced.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CStorePackSourceResolver : public ASSETCONVERTER::CIPackBuildSourceResolver
{
    public:

    /** The service is not owned; 'mountName' is the mount of the project that stands for the store */
    CStorePackSourceResolver( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& mountName );

    virtual ~CStorePackSourceResolver() GUCEF_VIRTUAL_OVERRIDE;

    /** The files of a remote service as they are mounted on this computer, not owned; NULL for a service of this process. Set before the first use */
    void SetRemoteFiles( const ASSETSTORE::CIRemoteFileSource* files );

    /**
     *  For whom the store is asked, by default for the owner: a machine, for which the store does not go past a licence refusal;
     *  a caller of a learning role, to whom packs that no machine may learn from are not suggested. Set before the first use
     */
    void SetCaller( bool isMachine, bool isForLearning );

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, ASSETCONVERTER::CPackProjectLink& link, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const ASSETCONVERTER::CPackProjectLink& link, ASSETCONVERTER::CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Fetch( const ASSETCONVERTER::CPackProjectLink& link, ASSETCONVERTER::CIPackBuildObserver* observer, ASSETCONVERTER::CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeIntermediate( const ASSETCONVERTER::CPackProjectLink& link, ASSETCONVERTER::CIPackBuildObserver* observer, ASSETCONVERTER::CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Suggest( const ASSETCONVERTER::CPackProjectItem& item, UInt32 maxCount, ASSETCONVERTER::TPackBuildSourceCandidateVector& candidates ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTSharedPtr< ASSETCONVERTER::CPackBuildFolderSourceResolver, MT::CMutex > TFolderResolverPtr;

    /** The folders of the locations of the store, read again when 'refresh' is set; NULL with the reason when the store does not tell them */
    TFolderResolverPtr GetFolders( bool refresh, CORE::CString& reason );

    CORE::CString ToClientPath( const CORE::CString& servicePath ) const;

    /** The record of the source pack with the folder "<site>/<pack>" */
    bool FindPack( const CORE::CString& sourcePack, const CORE::CString& assetPath, ASSETSTORE::CAssetPackRecord& pack );

    bool FindAsset( const ASSETSTORE::CAssetPackRecord& pack, const CORE::CString& assetPath, ASSETSTORE::CAssetRecord& asset );

    /** What the catalogue knows of the asset, in the link */
    void DescribeLink( const ASSETSTORE::CAssetPackRecord& pack, const ASSETSTORE::CAssetRecord& asset, ASSETCONVERTER::CPackProjectLink& link ) const;

    /** Starts the job and waits for its end; false with the reason when it did not succeed */
    bool RunJob( ASSETSTORE::CAssetReprocessRequest& spec, ASSETCONVERTER::CIPackBuildObserver* observer, CORE::CString& reason ) const;

    CStorePackSourceResolver( const CStorePackSourceResolver& src );              /**< not implemented */
    CStorePackSourceResolver& operator=( const CStorePackSourceResolver& src );   /**< not implemented */

    ASSETSTORE::CIAssetStoreService* m_service;
    CORE::CString m_mountName;
    const ASSETSTORE::CIRemoteFileSource* m_remoteFiles;
    bool m_isMachine;
    bool m_isForLearning;
    TFolderResolverPtr m_folders;
    CORE::CString::StringVector m_locationRoots;    /**< the VFS roots of the locations as the service has them */
    CORE::CString m_indexedPackId;                  /**< the source pack of m_assetIds */
    CORE::CString::StringMap m_assetIds;            /**< asset path to asset id of one source pack */
    MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H ? */
