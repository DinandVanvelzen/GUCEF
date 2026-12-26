/*
 *  AssetConverterLib: writes the animation graphs of a scene into the intermediate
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

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#include "AssetConverterLib_CAssetAnimationExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#include "AssetConverterLib_CAssetRigDocumentExporter.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H ? */

#include "AssetConverterLib_CAssetAnimationGraphExporter.h"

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

const CORE::CString CAssetAnimationGraphExporter::FolderSuffix = ".animgraphs";
const CORE::CString CAssetAnimationGraphExporter::FileSuffix = ".animgraph.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ExporterSource = "AnimationGraphs";

/** The clip file of this asset that the clip exporter recorded for the animation; empty when it recorded none */
CORE::CString
FindRecordedClipPath( const CAssetScene& scene, const CORE::CString& intermediateDir, const CORE::CString& animationName )
{GUCEF_TRACE;

    const CORE::CDataNode* animationFacts = scene.m_rig.FindChild( CAssetAnimationExporter::FactsName );
    const CORE::CDataNode* clips = GUCEF_NULL == animationFacts ? GUCEF_NULL : animationFacts->FindChild( "clips" );
    if ( GUCEF_NULL == clips )
        return CORE::CString::Empty;

    for ( CORE::CDataNode::const_iterator i = clips->ConstBegin(); i != clips->ConstEnd(); ++i )
    {
        const CORE::CDataNode* entry = *i;
        const CORE::CString file = entry->GetAttributeValueOrChildValueByName( "file" ).AsString();
        if ( file.IsNULLOrEmpty() )
            continue;
        if ( entry->GetAttributeValueOrChildValueByName( "name" ).AsString() == animationName ||
             entry->GetAttributeValueOrChildValueByName( "take" ).AsString() == animationName )
            return CVfsPaths::Join( intermediateDir, file );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ClipPathOf( const CAssetScene& scene                            ,
            const CAssetAnimationGraph::SClipReference& clip    ,
            const CORE::CString& intermediateDir                ,
            const CORE::CString& assetPath                      )
{GUCEF_TRACE;

    const bool ownAsset = clip.assetPath.IsNULLOrEmpty() ||
                          CVfsPaths::Normalize( clip.assetPath ) == CVfsPaths::Normalize( assetPath );
    if ( ownAsset )
    {
        const CORE::CString recorded = FindRecordedClipPath( scene, intermediateDir, clip.animationName );
        if ( !recorded.IsNULLOrEmpty() )
            return recorded;
        return CAssetAnimationGraphExporter::PredictClipPath( intermediateDir, assetPath, clip.animationName );
    }
    return CAssetAnimationGraphExporter::PredictClipPath( intermediateDir, clip.assetPath, clip.animationName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
TakeName( const CORE::CString& wanted, CORE::CString::StringSet& taken )
{GUCEF_TRACE;

    CORE::CString name = wanted;
    for ( UInt32 n=2; !taken.insert( name.Lowercase() ).second; ++n )
        name = wanted + "_" + CORE::UInt32ToString( n );
    return name;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAssetAnimationGraphExporter::AppliesTo( const CAssetScene& scene )
{GUCEF_TRACE;

    return !scene.m_animationGraphs.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetAnimationGraphExporter::PredictClipPath( const CORE::CString& intermediateDir ,
                                               const CORE::CString& assetPath       ,
                                               const CORE::CString& animationName   )
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + CAssetAnimationExporter::ClipFolderSuffix,
                            CAssetAnimationExporter::MakeFileName( animationName, "clip0" ) + ".gucanim" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetAnimationGraphExporter::PredictGraphPath( const CORE::CString& intermediateDir ,
                                                const CORE::CString& assetPath       ,
                                                const CORE::CString& graphName       )
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + FolderSuffix,
                            CAssetAnimationExporter::MakeFileName( graphName, "graph0" ) + FileSuffix );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationGraphExporter::Export( CAssetScene& scene                    ,
                                      const CORE::CString& intermediateDir  ,
                                      const CORE::CString& assetPath        ,
                                      CConversionReport& report             )
{GUCEF_TRACE;

    const CORE::CString folder = CVfsPaths::WithoutExtension( CVfsPaths::Join( intermediateDir, assetPath ) ) + FolderSuffix;
    CORE::CString::StringSet taken;
    bool success = true;

    for ( size_t g=0; g<scene.m_animationGraphs.size(); ++g )
    {
        CAssetAnimationGraph& graph = scene.m_animationGraphs[ g ];

        CORE::CString::StringVector clipPaths;
        for ( size_t c=0; c<graph.clips.size(); ++c )
            clipPaths.push_back( ClipPathOf( scene, graph.clips[ c ], intermediateDir, assetPath ) );

        CORE::CString::StringVector programPaths;
        for ( size_t p=0; p<graph.programs.size(); ++p )
        {
            const CAssetAnimationGraph::SProgramReference& program = graph.programs[ p ];
            programPaths.push_back( CAssetRigDocumentExporter::PredictDocumentPath( intermediateDir, program.assetPath.IsNULLOrEmpty() ? assetPath : program.assetPath,
                                                                                    CAssetRigDocument::KindRigProgram, program.programName, CORE::CString::Empty ) );
        }

        CORE::CDataNode document;
        CORE::CString problem;
        if ( !graph.BuildDocument( clipPaths, programPaths, document, problem ) )
        {
            report.AddError( ExporterSource, graph.name, "the animation graph cannot be built: " + problem );
            success = false;
            continue;
        }

        ANIMATION::CAnimationGraphDefinition definition;
        if ( !definition.Read( document, problem ) )
        {
            report.AddError( ExporterSource, graph.name, "the animation graph is not valid: " + problem );
            success = false;
            continue;
        }

        const CORE::CString name = TakeName( CAssetAnimationExporter::MakeFileName( graph.name, "graph" + CORE::UInt32ToString( (UInt32) g ) ), taken );
        const CORE::CString path = CVfsPaths::Join( folder, name + FileSuffix );
        if ( !CCanonicalJson::Store( path, document ) )
        {
            report.AddError( ExporterSource, path, "the animation graph cannot be written" );
            success = false;
            continue;
        }

        CORE::CString::StringVector references;
        for ( size_t c=0; c<clipPaths.size(); ++c )
            if ( references.end() == std::find( references.begin(), references.end(), clipPaths[ c ] ) )
                references.push_back( clipPaths[ c ] );
        for ( size_t p=0; p<programPaths.size(); ++p )
            if ( references.end() == std::find( references.begin(), references.end(), programPaths[ p ] ) )
                references.push_back( programPaths[ p ] );
        report.AddOutputFile( path, references );
        graph.exportedPath = path;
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
