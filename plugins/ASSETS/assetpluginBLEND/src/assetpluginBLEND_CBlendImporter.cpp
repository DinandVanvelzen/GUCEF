/*
 *  assetpluginBLEND: The importer of Blender files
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSCENEBUILDER_H
#include "assetpluginBLEND_CBlendSceneBuilder.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSCENEBUILDER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSCENEBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETFILEKIND_H
#include "AssetConverterLib_CAssetFileKind.h"
#define ASSETCONVERTERLIB_CASSETFILEKIND_H
#endif /* ASSETCONVERTERLIB_CASSETFILEKIND_H ? */

#include "assetpluginBLEND_CBlendImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendImporter::CBlendImporter( void )
    : ASSETCONVERTER::CIAssetImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendImporter::~CBlendImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendImporter::GetName( void ) const
{GUCEF_TRACE;

    return "blend";
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendImporter::GetVersion( void ) const
{GUCEF_TRACE;

    // 1: meshes, materials, images and the object hierarchy
    // 2: armatures, skins, shape keys, animation, node graph materials, lights, cameras, collection instances and the evaluation of modifiers
    return 2;
}

/*-------------------------------------------------------------------------*/

bool
CBlendImporter::CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& /* context */ ) const
{GUCEF_TRACE;

    return "blend" == ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CBlendImporter::Import( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    out.m_provenance.importerName = GetName();
    out.m_provenance.importerVersion = GetVersion();
    CBlendSceneBuilder builder( vfsPath, context, out, report );
    return builder.Build();
}

/*-------------------------------------------------------------------------*/

void
CBlendImporter::GetDefaultSettings( CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    CORE::CDataNode* own = settings.FindOrAddChild( CBlendSceneBuilder::GetSettingsName(), GUCEF_DATATYPE_OBJECT );
    own->SetAttribute( "exportHiddenObjects", false );
    own->SetAttribute( "evaluateModifiers", true );
    own->SetAttribute( "subdivisionLevelsCap", (UInt32) 0 );
}

/*-------------------------------------------------------------------------*/

void
CBlendImporter::GetDefaultPostProcessors( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.push_back( "NameHints" );
    names.push_back( "GenerateTangents" );
    names.push_back( "PruneEmptyNodes" );
    names.push_back( "MergeIdenticalMaterials" );
}

/*-------------------------------------------------------------------------*/

void
CBlendImporter::GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
{GUCEF_TRACE;

    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "blend", ASSETCONVERTER::ASSETKIND_MODEL ) );
    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "blend1", ASSETCONVERTER::ASSETKIND_OTHER ) );
    kinds.push_back( ASSETCONVERTER::CAssetFileKind( "blend2", ASSETCONVERTER::ASSETKIND_OTHER ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
