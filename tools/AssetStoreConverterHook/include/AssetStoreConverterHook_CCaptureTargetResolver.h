/*
 *  AssetStoreConverterHook: finds the files of a target of a capture and decides whether they may be shown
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

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURETARGETRESOLVER_H
#define ASSETSTORECONVERTERHOOK_CCAPTURETARGETRESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCACHEENTRY_H
#include "AssetConverterLib_CAssetCacheEntry.h"
#define ASSETCONVERTERLIB_CASSETCACHEENTRY_H
#endif /* ASSETCONVERTERLIB_CASSETCACHEENTRY_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURETARGET_H
#include "AssetStoreConverterHook_CCaptureTarget.h"
#define ASSETSTORECONVERTERHOOK_CCAPTURETARGET_H
#endif /* ASSETSTORECONVERTERHOOK_CCAPTURETARGET_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCONVERTERPACK_H
#include "AssetStoreConverterHook_CConverterPack.h"
#define ASSETSTORECONVERTERHOOK_CCONVERTERPACK_H
#endif /* ASSETSTORECONVERTERHOOK_CCONVERTERPACK_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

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
 *  Turns a target of a render request into the files of a capture: a converter pack (below the roots of the pipeline
 *  operations) with an asset path, or an asset of the primary store.
 *
 *  The content gate comes first (ASSETSTORE::CAssetContentExposureGate): nothing of a pack that withholds its content
 *  is read for a capture. The resolver is made with the restriction flags that keep content from who asked for the
 *  render; a pack whose licence carries one of them withholds like any other. The files are only those of the asset in
 *  the stage that is shown: of the source the file, the files the conversion read with it and the files of the assets it
 *  uses; of the intermediate and the cooked stage the files the cache entry of the converter lists. Every file lies in the folder of its pack for that stage, also when
 *  symbolic links are followed; what does not is left out or refused. A file that also belongs to another converter pack
 *  that withholds its content, or a converter pack whose files are in a pack of the primary store that withholds, makes
 *  the whole target withheld: a pack cannot gain exposure through a second identity.
 *
 *  Without a stage in the request the cooked one is shown, else the intermediate one, else the source.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CCaptureTargetResolver
{
    public:

    /** A target as the request names it; the members are checked by the caller to be free of control characters */
    struct SRequest
    {
        CORE::CString packId;
        CORE::CString assetPath;
        CORE::CString stage;
        CORE::CString profile;
        CORE::CString storeAssetId;
        CORE::CString cookTarget;       /**< the cook target whose output the stage "cooked" shows; empty: the default target */
    };

    enum EResult
    {
        RESOLVED = 0 ,
        WITHHELD     ,      /**< the content may not be shown; the reason says why */
        FAILED              /**< there is nothing to capture; the reason says why */
    };

    CCaptureTargetResolver( ASSETSTORE::CIAssetStoreService& service  ,
                            const ASSETSTORE::TAssetToolRootVector& roots ,
                            UInt32 maxFiles                           ,
                            UInt64 maxBytes                           ,
                            const CORE::CString::StringSet& withheldRestrictions = CORE::CString::StringSet() );

    /** Fills the target; for a WITHHELD target its owners name the packs the content is of */
    EResult Resolve( const SRequest& request, CCaptureTarget& target, CORE::CString& reason ) const;

    /** The content gate once more for a target that was resolved: licences can change while a capture is made */
    bool MayBeShown( const CCaptureTarget& target, CORE::CString& reason ) const;

    private:

    /** Where the files of an asset are */
    struct SPlaces
    {
        CORE::CString assetPath;                /**< relative to the sources of the pack */
        CORE::CString sourceFolder;             /**< the sources of the pack: a folder, or an archive file that is opened as one */
        CORE::CString intermediateFolder;
        CORE::CString cookedFolder;             /**< the output of the pack, the folders of the profiles below it */
        CORE::CString cookedAreaName;           /**< the name of the area of the cooked files, for entries written elsewhere */
        CORE::CString profile;                  /**< as asked for, may be empty */
        CORE::CString cookTarget;               /**< the cook target of the cooked files; empty: the default target */
        CORE::CString::StringVector companions; /**< VFS paths of files of the assets the asset uses */
        bool store;

        SPlaces( void ) : store( false ) {}
    };

    CCaptureTargetResolver( const CCaptureTargetResolver& src );              /**< not implemented */
    CCaptureTargetResolver& operator=( const CCaptureTargetResolver& src );   /**< not implemented */

    bool PlaceConverterPack( const SRequest& request, SPlaces& places, CORE::CString& reason ) const;
    bool PlaceStoreAsset( const SRequest& request, SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const;
    bool IsGateOpen( const CCaptureTarget& target, const CORE::CString& stage, CORE::CString& reason ) const;
    bool CheckOtherIdentities( const CCaptureTarget& target, CORE::CString& reason ) const;

    bool CollectStage( const SPlaces& places, const CORE::CString& stage, CCaptureTarget& target, CORE::CString& reason ) const;
    bool CollectSource( const SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const;
    bool CollectIntermediate( const SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const;
    bool CollectCooked( const SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const;
    bool LoadCacheEntry( const SPlaces& places, ASSETCONVERTER::CAssetCacheEntry& entry ) const;

    /** Adds a file below 'folder' under its path relative to 'relativeBase'; false (with the reason) when the bounds are passed */
    bool AddFile( CCaptureTarget& target, const CORE::CString& folder, const CORE::CString& relativeBase, const CORE::CString& vfsPath,
                  CORE::CString& reason ) const;

    /** Whether the file lies in the folder, also when symbolic links are followed */
    static bool IsInFolder( const CORE::CString& folder, const CORE::CString& vfsPath );

    ASSETSTORE::CIAssetStoreService& m_service;
    ASSETSTORE::TAssetToolRootVector m_roots;
    UInt32 m_maxFiles;
    UInt64 m_maxBytes;
    CORE::CString::StringSet m_withheldRestrictions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CCAPTURETARGETRESOLVER_H ? */
