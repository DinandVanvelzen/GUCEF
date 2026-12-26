/*
 *  assetpluginABC: CAbcImporter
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCSCENEBUILDER_H
#include "assetpluginABC_CAbcSceneBuilder.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCSCENEBUILDER_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCSCENEBUILDER_H ? */

#include "AssetConverterLib_CAssetPackListing.h"

#include "AssetConverterLib_CAssetPackProfile.h"

#include "assetpluginABC_CAbcImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "alembic";

/*-------------------------------------------------------------------------*/

CAbcImporter::CAbcImporter( void )
    : ASSETCONVERTER::CIAssetImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcImporter::~CAbcImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAbcImporter::GetName( void ) const
{GUCEF_TRACE;

    return "alembic";
}

/*-------------------------------------------------------------------------*/

UInt32
CAbcImporter::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CAbcImporter::CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    return "abc" == ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ).Lowercase();
}

/*-------------------------------------------------------------------------*/

bool
CAbcImporter::Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out.m_provenance.importerName = GetName();
    out.m_provenance.importerVersion = GetVersion();

    CAbcArchive archive;
    CORE::CString error;
    if ( !archive.Open( vfsPath, error ) )
    {
        report.AddError( SourceName, vfsPath, error );
        return false;
    }
    CAbcSceneBuilder builder( archive, vfsPath, out, report );
    return builder.Build();
}

/*-------------------------------------------------------------------------*/

void
CAbcImporter::GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
{GUCEF_TRACE;

    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "abc", ASSETCONVERTER::ASSETKIND_MODEL ) );
}

/*-------------------------------------------------------------------------*/

bool
CAbcImporter::RecognisePack( const ASSETCONVERTER::CAssetPackListing& listing, ASSETCONVERTER::CAssetPackProfile& profile ) const
{GUCEF_TRACE;

    // a folder with Alembic archives and nothing that says it belongs to an engine: a pack of models
    CORE::CString::StringVector keywords;
    keywords.push_back( "scene" );
    keywords.push_back( "demo" );
    keywords.push_back( "sample" );
    CORE::CString::StringVector models;
    if ( 0 == listing.FindFilesRanked( "*.abc", keywords, models, 16 ) )
        return false;
    profile.Clear();
    profile.packType = "model-pack";
    profile.packTypeName = "Model pack";
    profile.confidence = 25;
    profile.showcaseCandidates = models;
    listing.GetSubFolders( CORE::CString::Empty, profile.groupingHints );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
