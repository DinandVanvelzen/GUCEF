/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H
#include "assetpluginUSD_CUsdStage.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#include "assetpluginUSD_CUsdImportContext.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSCENEBUILDER_H
#include "assetpluginUSD_CUsdSceneBuilder.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSCENEBUILDER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSCENEBUILDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H
#include "assetpluginUSD_CUsdLayerFile.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETFILEKIND_H
#include "AssetConverterLib_CAssetFileKind.h"
#define ASSETCONVERTERLIB_CASSETFILEKIND_H
#endif /* ASSETCONVERTERLIB_CASSETFILEKIND_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#include "assetpluginUSD_CUsdImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdImporter::CUsdImporter( void )
    : ASSETCONVERTER::CIAssetImporter()
    , m_lock()
    , m_packages()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdImporter::~CUsdImporter()
{GUCEF_TRACE;

    for ( size_t p=0; p<m_packages.size(); ++p )
    {
        m_packages[ p ]->Close();
        GUCEF_DELETE m_packages[ p ];
    }
    m_packages.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdImporter::GetName( void ) const
{GUCEF_TRACE;

    return "usd";
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdImporter::GetVersion( void ) const
{GUCEF_TRACE;

    // 2: marks the display color of a mesh without a material as the base colour
    return 2;
}

/*-------------------------------------------------------------------------*/

bool
CUsdImporter::CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath );
    if ( "usda" == extension || "usdc" == extension || "usdz" == extension )
        return true;
    // a .usd file is a crate or text file: its first bytes tell
    return "usd" == extension && CUsdLayerFile::FORMAT_UNKNOWN != CUsdLayerFile::DetectFile( vfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CUsdImporter::ConsumesArchive( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    return "usdz" == ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CUsdImporter::Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out.m_provenance.importerName = GetName();
    out.m_provenance.importerVersion = GetVersion();

    CUsdStage stage;
    CORE::CString error;
    if ( !stage.Open( vfsPath, error ) )
    {
        report.AddError( "usd", vfsPath, "The file cannot be opened as a USD stage: " + error );
        return false;
    }
    {
        CUsdImportContext context( stage, out, report, vfsPath );
        CUsdSceneBuilder builder( context );
        builder.Build();
    }

    // the files of a usdz package stay readable for the textures of the scene
    GUCEF::vector< CUsdPackage* > packages;
    CORE::CString::StringVector sources;
    stage.GetResolver().DetachPackages( packages, sources );
    if ( !packages.empty() )
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t p=0; p<packages.size(); ++p )
            m_packages.push_back( packages[ p ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdImporter::GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
{GUCEF_TRACE;

    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "usd", ASSETCONVERTER::ASSETKIND_MODEL ) );
    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "usda", ASSETCONVERTER::ASSETKIND_MODEL ) );
    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "usdc", ASSETCONVERTER::ASSETKIND_MODEL ) );
    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "usdz", ASSETCONVERTER::ASSETKIND_MODEL ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
