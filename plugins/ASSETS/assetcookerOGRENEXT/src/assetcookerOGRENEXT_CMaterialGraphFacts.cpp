/*
 *  assetcookerOGRENEXT: What a material graph asks of the meshes that are drawn with it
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#include "gucefMATERIAL_CMaterialGraphStagePlan.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#include "pluginglueOGRENEXT_CMaterialGraphPieceWriter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H ? */

#include "assetcookerOGRENEXT_CMaterialGraphFacts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphFacts::CMaterialGraphFacts( void )
    : m_uvSetCount( 0 )
    , m_needsTangents( false )
    , m_readsVertexColours( false )
    , m_textureNames()
    , m_ignoredOutputs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphFacts::Build( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    typedef MATERIAL::CMaterialGraphStagePlan TPlan;
    typedef PLUGINGLUE::OGRENEXT::CMaterialGraphPieceWriter TWriter;

    *this = CMaterialGraphFacts();
    TPlan plan;
    TWriter writer;
    if ( !plan.Build( graph, problem ) || !writer.Write( plan, problem ) )
        return false;
    m_ignoredOutputs = writer.GetIgnoredOutputs();

    UInt32 needs = 0;
    for ( UInt32 stage=0; stage<2; ++stage )
    {
        TPlan::TNameVector outputs;
        TPlan::TNodeIdVector nodes;
        UInt32 stageNeeds = 0;
        plan.GetStageOutputs( 0 == stage ? MATERIAL::CMaterialGraph::STAGE_VERTEX : MATERIAL::CMaterialGraph::STAGE_PIXEL, outputs );
        plan.GetNodes( outputs, nodes, stageNeeds );
        needs |= stageNeeds;
    }
    const TPlan::TTextureVector& textures = plan.GetTextures();
    for ( size_t t=0; t<textures.size(); ++t )
    {
        needs |= textures[ t ].uvSets & TPlan::NEED_UV_MASK;
        m_textureNames.push_back( textures[ t ].name );
    }
    for ( UInt32 set=0; set<8; ++set )
        if ( 0 != ( needs & ( TPlan::NEED_UV0 << set ) ) )
            m_uvSetCount = set + 1;
    m_readsVertexColours = 0 != ( needs & TPlan::NEED_VERTEXCOLOUR );

    const MATERIAL::CMaterialGraph& written = plan.GetGraph();
    m_needsTangents = 0 != ( needs & TPlan::NEED_TANGENT ) || textures.size() > TWriter::MaxTexturesWithoutTangents ||
                      ( written.tangentSpaceNormal && written.outputs.find( "normal" ) != written.outputs.end() ) ||
                      written.outputs.find( "anisotropy" ) != written.outputs.end() || "hair" == written.shadingModel;
    if ( m_needsTangents && 0 == m_uvSetCount )
        m_uvSetCount = 1;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraphFacts::GetUvSetCount( void ) const
{GUCEF_TRACE;

    return m_uvSetCount;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphFacts::NeedsTangents( void ) const
{GUCEF_TRACE;

    return m_needsTangents;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphFacts::ReadsVertexColours( void ) const
{GUCEF_TRACE;

    return m_readsVertexColours;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMaterialGraphFacts::GetTextureNames( void ) const
{GUCEF_TRACE;

    return m_textureNames;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMaterialGraphFacts::GetIgnoredOutputs( void ) const
{GUCEF_TRACE;

    return m_ignoredOutputs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
