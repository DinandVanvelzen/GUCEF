/*
 *  assetpluginGLTF: the importer of glTF and GLB files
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

#ifndef GUCEF_ASSETPLUGIN_GLTF_CGLTFSCENEREADER_H
#include "assetpluginGLTF_CGltfSceneReader.h"
#define GUCEF_ASSETPLUGIN_GLTF_CGLTFSCENEREADER_H
#endif /* GUCEF_ASSETPLUGIN_GLTF_CGLTFSCENEREADER_H ? */

#include "AssetConverterLib_CAssetPackListing.h"
#include "AssetConverterLib_CAssetPackProfile.h"

#include "assetpluginGLTF_CGltfImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GLTF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGltfImporter::CGltfImporter( void )
    : ASSETCONVERTER::CIAssetImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGltfImporter::~CGltfImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGltfImporter::GetName( void ) const
{GUCEF_TRACE;

    return "gltf";
}

/*-------------------------------------------------------------------------*/

UInt32
CGltfImporter::GetVersion( void ) const
{GUCEF_TRACE;

    // 2: reads the masks of the vertices (_MASK_0)
    // 3: reads the hidden face sets (gucefHiddenFaceSets, gucefHiddenBy)
    // 4: records the normalized relations: external buffers (usesFile) and images (usesTexture), unresolved uris kept
    // 5: reads the arrays of cloths, grooms, rig logics and baked lighting (GUCEF_cloth, GUCEF_groom, GUCEF_rig_logic, GUCEF_baked_lighting)
    //    and the lightmap facts of meshes and nodes
    // 6: marks the colours of COLOR_0 as those of the base colour, reads the other ones (_COLOR_0)
    // 7: reads the second normal map of materials (GUCEF_materials_tangent_frame)
    // 8: reads the further textures of materials (GUCEF_materials_masks)
    return 8;
}

/*-------------------------------------------------------------------------*/

bool
CGltfImporter::CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath );
    return "gltf" == extension || "glb" == extension;
}

/*-------------------------------------------------------------------------*/

bool
CGltfImporter::Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out.m_provenance.importerName = GetName();
    out.m_provenance.importerVersion = GetVersion();
    CGltfSceneReader reader( vfsPath, context, out, report );
    return reader.Read();
}

/*-------------------------------------------------------------------------*/

void
CGltfImporter::GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
{GUCEF_TRACE;

    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "gltf", ASSETCONVERTER::ASSETKIND_MODEL ) );
    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "glb", ASSETCONVERTER::ASSETKIND_MODEL ) );
}

/*-------------------------------------------------------------------------*/

bool
CGltfImporter::RecognisePack( const ASSETCONVERTER::CAssetPackListing& listing, ASSETCONVERTER::CAssetPackProfile& profile ) const
{GUCEF_TRACE;

    // a folder with glTF files and nothing that says it belongs to an engine: a pack of models
    CORE::CString::StringVector keywords;
    keywords.push_back( "scene" );
    keywords.push_back( "demo" );
    keywords.push_back( "sample" );
    CORE::CString::StringVector models;
    listing.FindFilesRanked( "*.gltf", keywords, models, 16 );
    listing.FindFilesRanked( "*.glb", keywords, models, 16 );
    if ( models.empty() )
        return false;
    profile.Clear();
    profile.packType = "model-pack";
    profile.packTypeName = "Model pack";
    profile.confidence = 30;
    profile.showcaseCandidates = models;
    listing.GetSubFolders( CORE::CString::Empty, profile.groupingHints );
    return true;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GLTF */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
