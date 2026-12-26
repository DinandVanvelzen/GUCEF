/*
 *  assetpluginMAYA: CMayaImporter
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAFILELOADER_H
#include "assetpluginMAYA_CMayaFileLoader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAFILELOADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAFILELOADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#include "assetpluginMAYA_CMayaScene.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAASCIIREADER_H
#include "assetpluginMAYA_CMayaAsciiReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAASCIIREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAASCIIREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYABINARYREADER_H
#include "assetpluginMAYA_CMayaBinaryReader.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYABINARYREADER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYABINARYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENEBUILDER_H
#include "assetpluginMAYA_CMayaSceneBuilder.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENEBUILDER_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENEBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKLISTING_H
#include "AssetConverterLib_CAssetPackListing.h"
#define ASSETCONVERTERLIB_CASSETPACKLISTING_H
#endif /* ASSETCONVERTERLIB_CASSETPACKLISTING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKPROFILE_H
#include "AssetConverterLib_CAssetPackProfile.h"
#define ASSETCONVERTERLIB_CASSETPACKPROFILE_H
#endif /* ASSETCONVERTERLIB_CASSETPACKPROFILE_H ? */

#include <string.h>

#include "assetpluginMAYA_CMayaImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "maya";

/*-------------------------------------------------------------------------*/

CMayaImporter::CMayaImporter( void )
    : ASSETCONVERTER::CIAssetImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaImporter::~CMayaImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CMayaImporter::GetName( void ) const
{GUCEF_TRACE;

    return "maya";
}

/*-------------------------------------------------------------------------*/

UInt32
CMayaImporter::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CMayaImporter::CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ).Lowercase();
    return "ma" == extension || "mb" == extension;
}

/*-------------------------------------------------------------------------*/

bool
CMayaImporter::Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out.m_provenance.importerName = GetName();
    out.m_provenance.importerVersion = GetVersion();

    GUCEF::vector< UInt8 > bytes;
    CORE::CString error;
    if ( !CMayaFileLoader::Load( vfsPath, bytes, error ) )
    {
        report.AddError( SourceName, vfsPath, error );
        return false;
    }

    CMayaScene scene;
    const bool isBinary = bytes.size() >= 4 && ( 0 == memcmp( &bytes[ 0 ], "FOR4", 4 ) || 0 == memcmp( &bytes[ 0 ], "FOR8", 4 ) );
    bool read = false;
    if ( isBinary )
    {
        CMayaBinaryReader reader( scene, report, vfsPath );
        read = reader.Read( &bytes[ 0 ], bytes.size() );
    }
    else if ( !bytes.empty() )
    {
        CMayaAsciiReader reader( scene, report, vfsPath );
        read = reader.Read( (const char*) &bytes[ 0 ], bytes.size() );
    }
    if ( !read )
    {
        report.AddError( SourceName, vfsPath, "the file is no Maya scene: it holds no node, attribute or connection that can be read" );
        return false;
    }
    out.m_provenance.sourceFormat = isBinary ? "mb" : "ma";
    CMayaSceneBuilder builder( scene, vfsPath, context, out, report );
    return builder.Build();
}

/*-------------------------------------------------------------------------*/

void
CMayaImporter::GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
{GUCEF_TRACE;

    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "ma", ASSETCONVERTER::ASSETKIND_MODEL ) );
    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "mb", ASSETCONVERTER::ASSETKIND_MODEL ) );
}

/*-------------------------------------------------------------------------*/

bool
CMayaImporter::RecognisePack( const ASSETCONVERTER::CAssetPackListing& listing, ASSETCONVERTER::CAssetPackProfile& profile ) const
{GUCEF_TRACE;

    // a folder with Maya scene files and nothing that says it belongs to an engine: a pack of models
    CORE::CString::StringVector keywords;
    keywords.push_back( "scene" );
    keywords.push_back( "demo" );
    keywords.push_back( "sample" );
    CORE::CString::StringVector ascii;
    CORE::CString::StringVector binary;
    listing.FindFilesRanked( "*.ma", keywords, ascii, 16 );
    listing.FindFilesRanked( "*.mb", keywords, binary, 16 );
    if ( ascii.empty() && binary.empty() )
        return false;
    CORE::CString::StringVector models = ascii;
    models.insert( models.end(), binary.begin(), binary.end() );
    if ( models.size() > 16 )
        models.resize( 16 );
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

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
