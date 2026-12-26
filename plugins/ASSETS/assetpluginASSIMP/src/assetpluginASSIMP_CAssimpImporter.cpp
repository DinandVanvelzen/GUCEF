/*
 *  assetpluginASSIMP: CAssimpImporter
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CAssetPackListing.h"
#include "AssetConverterLib_CAssetPackProfile.h"

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPFORMATS_H
#include "assetpluginASSIMP_CAssimpFormats.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPFORMATS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPFORMATS_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPSCENEREADER_H
#include "assetpluginASSIMP_CAssimpSceneReader.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPSCENEREADER_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPSCENEREADER_H ? */

#include "assetpluginASSIMP_CAssimpImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssimpImporter::CAssimpImporter( void )
    : ASSETCONVERTER::CIAssetImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssimpImporter::~CAssimpImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssimpImporter::GetName( void ) const
{GUCEF_TRACE;

    return "assimp";
}

/*-------------------------------------------------------------------------*/

UInt32
CAssimpImporter::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CAssimpImporter::CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    return CAssimpFormats::IsClaimed( ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssimpImporter::Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out.m_provenance.importerName = GetName();
    out.m_provenance.importerVersion = GetVersion();
    CAssimpSceneReader reader( vfsPath, context, out, report );
    return reader.Read();
}

/*-------------------------------------------------------------------------*/

void
CAssimpImporter::GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
{GUCEF_TRACE;

    for ( const char* const* extension = CAssimpFormats::GetExtensions(); GUCEF_NULL != *extension; ++extension )
        kinds.push_back( ASSETCONVERTER::CAssetFileKind( *extension, ASSETCONVERTER::ASSETKIND_MODEL ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssimpImporter::RecognisePack( const ASSETCONVERTER::CAssetPackListing& listing, ASSETCONVERTER::CAssetPackProfile& profile ) const
{GUCEF_TRACE;

    // a folder with models of the formats of assimp and nothing that says it belongs to an engine: a pack of models
    CORE::CString::StringVector keywords;
    keywords.push_back( "scene" );
    keywords.push_back( "demo" );
    keywords.push_back( "sample" );
    CORE::CString::StringVector models;
    for ( const char* const* extension = CAssimpFormats::GetExtensions(); GUCEF_NULL != *extension && models.size() < 16; ++extension )
    {
        CORE::CString::StringVector found;
        listing.FindFilesRanked( CORE::CString( "*." ) + *extension, keywords, found, (UInt32) ( 16 - models.size() ) );
        models.insert( models.end(), found.begin(), found.end() );
    }
    if ( models.empty() )
        return false;

    profile.Clear();
    profile.packType = "model-pack";
    profile.packTypeName = "Model pack";
    profile.confidence = 20;
    profile.showcaseCandidates = models;
    listing.GetSubFolders( CORE::CString::Empty, profile.groupingHints );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
