/*
 *  assetcookerOGRE: What the material graphs of the 1.x line can draw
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CMATERIALSCRIPTWRITER_H
#include "assetcookerOGRE_CMaterialScriptWriter.h"
#define GUCEF_ASSETCOOKER_OGRE_CMATERIALSCRIPTWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CMATERIALSCRIPTWRITER_H ? */

#include "assetcookerOGRE_CMaterialGraphChecker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

typedef PLUGINGLUE::OGRE::CMaterialGraphCompiler TCompiler;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphChecker::CMaterialGraphChecker( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphChecker::~CMaterialGraphChecker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckGraph( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    // every domain has a pass: what a stage cannot do is the answer of the other checks
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckVertexStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    CORE::CString text;
    return TCompiler::CompileToText( graph, MATERIAL::CMaterialGraph::STAGE_VERTEX, text, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckPixelStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    CORE::CString text;
    return TCompiler::CompileToText( graph, MATERIAL::CMaterialGraph::STAGE_PIXEL, text, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckTerrainLayer( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const
{GUCEF_TRACE;

    UInt32 inputMask = 0;
    CORE::CString::StringSet needed;
    return TCompiler::GetTerrainLayerNeeds( graph, inputMask, needed, problem );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphChecker::GetVertexTextures( const MATERIAL::CMaterialGraph& graph, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    const TCompiler::EVertexOutput outputs[ 2 ] = { TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, TCompiler::VERTEX_OUTPUT_POSITION_OS };
    for ( UInt32 o=0; o<2; ++o )
    {
        UInt32 mask = 0;
        CORE::CString::StringSet needed;
        CORE::CString problem;
        if ( TCompiler::GetVertexStageNeeds( graph, outputs[ o ], mask, needed, problem ) )
            names.insert( names.end(), needed.begin(), needed.end() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::CheckTextures( const MATERIAL::CMaterialGraph& graph, const CORE::CString::StringVector& available, CORE::CString& problem ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphChecker::NeedsTemplate( const ASSETCONVERTER::CAssetMaterial& material ) const
{GUCEF_TRACE;

    typedef OGRECOMMON::CMaterialGraphCook TCook;

    // the blend is that of a pass, whatever lights the surface
    const CORE::CDataNode* blend = material.m_extensions.FindChild( "GUCEF_materials_blend" );
    if ( GUCEF_NULL != blend )
    {
        const CORE::CString mode = blend->GetAttributeValueOrChildValueByName( "mode" ).AsString();
        if ( "additive" == mode || "modulate" == mode || "alphaComposite" == mode || "alphaHoldout" == mode )
            return true;
    }
    if ( material.m_unlit )
        return false;
    // a cut out surface without a shine (leaves) is drawn by the metal roughness stage: as cheap as other cut outs and lit like its impostor
    const bool isMatte = CMaterialScriptWriter::IsMatteCutOut( material );
    return TCook::HasValue( material, "KHR_materials_clearcoat", "clearcoatFactor", 0.0f ) ||
           TCook::HasColour( material, "KHR_materials_sheen", "sheenColorFactor", 0.0f ) ||
           TCook::HasValue( material, "KHR_materials_anisotropy", "anisotropyStrength", 0.0f ) ||
           ( !isMatte && TCook::HasValue( material, "KHR_materials_specular", "specularFactor", 1.0f ) ) || TCook::HasMember( material, "KHR_materials_specular", "specularTexture" ) ||
           TCook::HasValue( material, "KHR_materials_ior", "ior", 1.5f ) ||
           TCook::HasValue( material, "KHR_materials_transmission", "transmissionFactor", 0.0f ) ||
           TCook::HasMember( material, "GUCEF_materials_shading", "model" ) || TCook::HasMember( material, "GUCEF_materials_parallax", "texture" ) ||
           TCook::HasMember( material, "GUCEF_materials_detail", "albedoTexture" ) || TCook::HasMember( material, "GUCEF_materials_detail", "normalTexture" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
