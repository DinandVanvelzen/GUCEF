/*
 *  AssetWorkbenchLib: the adjustment documents of a model of a remote store, fetched with the model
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CREMOTEASSETFILESYSTEM_H
#include "gucefASSETSTORE_CIRemoteFileSource.h"
#define GUCEF_ASSETSTORE_CREMOTEASSETFILESYSTEM_H
#endif /* GUCEF_ASSETSTORE_CREMOTEASSETFILESYSTEM_H ? */

#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetConverterLib_CRigEditPostProcessor.h"
#include "AssetConverterLib_CRigMappingLookup.h"
#include "AssetConverterLib_CVfsPaths.h"

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H
#include "AssetWorkbenchLib_CWorkbenchStoreAssetOpen.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H ? */

#include "AssetWorkbenchLib_CRemoteAdjustmentDiscovery.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt32 MaxClipFiles = 512;

CORE::CString
Below( const CORE::CString& folder, const CORE::CString& name )
{
    return folder.IsNULLOrEmpty() ? name : folder + "/" + name;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRemoteAdjustmentDiscovery::CRemoteAdjustmentDiscovery( const CORE::CString& clientPath )
    : ASSETSTORE::CIRemoteFileDiscovery()
    , m_clientPath( clientPath )
    , m_found( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRemoteAdjustmentDiscovery::~CRemoteAdjustmentDiscovery()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CRemoteAdjustmentDiscovery::GetFoundCount( void ) const
{GUCEF_TRACE;

    return m_found;
}

/*-------------------------------------------------------------------------*/

void
CRemoteAdjustmentDiscovery::Discover( ASSETSTORE::CIRemoteFileSource& system, CORE::CString::StringVector& servicePaths )
{GUCEF_TRACE;

    m_found = 0;
    CORE::CString service;
    CORE::CString root, packFolder, relative;
    if ( !system.ToServicePath( m_clientPath, service ) || !CWorkbenchStoreAssetOpen::SplitOriginalPath( service, root, packFolder, relative ) )
        return;
    const CORE::CString intermediate = ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, ASSETSTORE::CPackStorageLayout::IntermediateArea ), packFolder );
    const CORE::CString document = ASSETCONVERTER::CVfsPaths::Normalize( ASSETCONVERTER::CRigEditPostProcessor::GetDocumentPath( intermediate, relative ) );
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( document );
    const CORE::CString documentName = ASSETCONVERTER::CVfsPaths::NameOf( document );
    const CORE::CString& suffix = ASSETCONVERTER::CRigEditDocument::FileSuffix;
    if ( !documentName.EndsWith( suffix ) )
        return;
    const CORE::CString stem = documentName.SubstrFromRange( 0, documentName.Length() - suffix.Length() );

    CORE::CString::StringVector dirs;
    CORE::CString::StringVector files;
    if ( !system.GetFolderEntries( folder, dirs, files ) )
        return;
    const CORE::CString names[ 4 ] = { documentName, stem + ASSETCONVERTER::CRigMappingLookup::FileSuffix, stem + ".import.json", stem + ".material-params.json" };
    for ( size_t i=0; i<files.size(); ++i )
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            if ( files[ i ] != names[ n ] )
                continue;
            servicePaths.push_back( Below( folder, files[ i ] ) );
            ++m_found;
        }
    }
    const CORE::CString clipFolderName = stem + ".authored-clips";
    for ( size_t d=0; d<dirs.size(); ++d )
    {
        if ( dirs[ d ] != clipFolderName )
            continue;
        const CORE::CString clips = Below( folder, clipFolderName );
        CORE::CString::StringVector clipDirs;
        CORE::CString::StringVector clipFiles;
        if ( !system.GetFolderEntries( clips, clipDirs, clipFiles ) )
            break;
        for ( size_t i=0; i<clipFiles.size() && i<MaxClipFiles; ++i )
        {
            servicePaths.push_back( Below( clips, clipFiles[ i ] ) );
            ++m_found;
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRemoteAdjustmentDiscovery: " << m_clientPath << " has " << m_found << " adjustment documents" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
