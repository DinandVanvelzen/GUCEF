/*
 *  AssetConverterLib: the material graph step of a conversion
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

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H
#include "AssetConverterLib_CMaterialGraphTemplateBuilder.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H ? */

#include "AssetConverterLib_CMaterialGraphExporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CMaterialGraphExporter::FolderSuffix = ".materialgraphs";
const CORE::CString CMaterialGraphExporter::KindExtension = "gupmatgraph";
const CORE::CString CMaterialGraphExporter::CodecName = "json";

namespace {
const char* const ExporterSource = "MaterialGraphs";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CMaterialGraphExporter::AppliesTo( const CAssetScene& scene )
{GUCEF_TRACE;

    return !scene.m_materialGraphs.empty() ||
           scene.m_settings.GetAttributeValueOrChildValueByName( "materialGraphTemplates" ).AsBool( false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphExporter::GetGraphPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& hash )
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + FolderSuffix,
                            CDataFileCodec::MakeFileName( hash, KindExtension, CodecName ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraphExporter::AddTemplateGraphs( CAssetScene& scene, CConversionReport& report )
{GUCEF_TRACE;

    UInt32 made = 0;
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
    {
        const CAssetMaterial& material = scene.m_materials[ m ];
        if ( !CMaterialGraphTemplateBuilder::NeedsGraph( material ) || GUCEF_NULL != material.m_extensions.FindChild( "GUCEF_material_graph" ) )
            continue;

        CAssetMaterialGraph graph;
        CMaterialGraphTemplateBuilder::TTextureBindingVector bindings;
        CORE::CString::StringVector problems;
        const bool built = CMaterialGraphTemplateBuilder::Build( material, graph, bindings, problems );
        for ( size_t p=0; p<problems.size(); ++p )
            if ( built )
                report.AddApproximation( ExporterSource, material.m_name, problems[ p ] );
            else
                report.AddError( ExporterSource, material.m_name, problems[ p ] );
        if ( !built )
            continue;

        scene.SetMaterialGraph( (UInt32) m, graph );
        CORE::CDataNode* extension = scene.m_materials[ m ].m_extensions.FindChild( "GUCEF_material_graph" );
        CORE::CDataNode* list = extension->AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
        for ( size_t b=0; b<bindings.size(); ++b )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", bindings[ b ].name );
            entry->SetAttribute( "texture", bindings[ b ].textureIndex );
        }
        ++made;
    }
    return made;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphExporter::Export( CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CConversionReport& report )
{GUCEF_TRACE;

    if ( scene.m_settings.GetAttributeValueOrChildValueByName( "materialGraphTemplates" ).AsBool( false ) )
        AddTemplateGraphs( scene, report );

    bool success = true;
    for ( size_t g=0; g<scene.m_materialGraphs.size(); ++g )
    {
        const CAssetMaterialGraph& graph = scene.m_materialGraphs[ g ];
        const CORE::CString hash = graph.GetHash();

        CORE::CString problem;
        if ( !graph.Validate( problem ) )
        {
            report.AddError( ExporterSource, graph.name.IsNULLOrEmpty() ? hash : graph.name, "the material graph is not valid: " + problem );
            success = false;
            continue;
        }

        CORE::CDataNode document;
        graph.Serialize( document );
        const CORE::CString path = GetGraphPath( intermediateDir, assetPath, hash );
        if ( !CDataFileCodec::Store( path, document ) )
        {
            report.AddError( ExporterSource, path, "the material graph cannot be written" );
            success = false;
            continue;
        }
        report.AddOutputFile( path, CORE::CString::StringVector() );

        for ( size_t m=0; m<scene.m_materials.size(); ++m )
        {
            CORE::CDataNode* extension = scene.m_materials[ m ].m_extensions.FindChild( "GUCEF_material_graph" );
            if ( GUCEF_NULL != extension && extension->GetAttributeValueOrChildValueByName( "hash" ).AsString() == hash )
                extension->SetAttribute( "graph", path );
        }
    }
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
