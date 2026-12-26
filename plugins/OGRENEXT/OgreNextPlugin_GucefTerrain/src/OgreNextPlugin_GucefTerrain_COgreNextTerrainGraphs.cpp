/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreTextureFilters.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#include "pluginglueOGRENEXT_CGraphMaterialBinding.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#include "pluginglueOGRENEXT_CMaterialGraphPieceWriter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H
#include "pluginglueOGRENEXT_COgreNextVectorBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainGraphs.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The names of a texture slot of the stock HLMS: a table set up with aggregate initialisation */
struct SSlotName
{
    Ogre::PbsTextureTypes slot;
    const char* map;
    const char* slice;
};

const SSlotName SlotNames[] =
{
    { Ogre::PBSM_DIFFUSE,       "diffuse_map",      "texIndex_diffuseIdx" },
    { Ogre::PBSM_DETAIL0,       "detail_map0",      "texIndex_detailMapIdx0" },
    { Ogre::PBSM_DETAIL1,       "detail_map1",      "texIndex_detailMapIdx1" },
    { Ogre::PBSM_SPECULAR,      "specular_map",     "texIndex_specularIdx" },
    { Ogre::PBSM_ROUGHNESS,     "roughness_map",    "texIndex_roughnessIdx" },
    { Ogre::PBSM_EMISSIVE,      "emissive_map",     "texIndex_emissiveMapIdx" },
    { Ogre::PBSM_NORMAL,        "normal_map_tex",   "texIndex_normalIdx" },
    { Ogre::PBSM_DETAIL0_NM,    "detail_map_nm0",   "texIndex_detailNormMapIdx0" },
    { Ogre::PBSM_DETAIL1_NM,    "detail_map_nm1",   "texIndex_detailNormMapIdx1" },
    { Ogre::PBSM_DETAIL2_NM,    "detail_map_nm2",   "texIndex_detailNormMapIdx2" },
    { Ogre::PBSM_DETAIL3_NM,    "detail_map_nm3",   "texIndex_detailNormMapIdx3" }
};

Ogre::TextureAddressingMode
GetAddressingMode( const CORE::CString& name )
{GUCEF_TRACE;

    return "clamp" == name ? Ogre::TAM_CLAMP : ( "mirror" == name ? Ogre::TAM_MIRROR : Ogre::TAM_WRAP );
}

}

/*-------------------------------------------------------------------------*/

COgreNextTerrainGraphs::COgreNextTerrainGraphs( void )
    : m_hlms( GUCEF_NULL )
    , m_freeSlots()
    , m_textures()
    , m_graphs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextTerrainGraphs::~COgreNextTerrainGraphs()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainGraphs::Create( COgreNextHlmsPbs& hlms, const TSlotVector& freeSlots )
{GUCEF_TRACE;

    Clear();
    m_hlms = &hlms;
    for ( size_t s=0; s<sizeof( SlotNames ) / sizeof( SlotNames[ 0 ] ); ++s )
        for ( size_t i=0; i<freeSlots.size(); ++i )
            if ( SlotNames[ s ].slot == freeSlots[ i ] )
                m_freeSlots.push_back( freeSlots[ i ] );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainGraphs::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_graphs.size(); ++i )
    {
        if ( 0 != m_graphs[ i ].offset )
            m_hlms->GetParameterBuffer().Free( m_graphs[ i ].offset, m_graphs[ i ].size );
        GUCEF_DELETE m_graphs[ i ].writer;
    }
    m_graphs.clear();
    m_textures.clear();
    m_freeSlots.clear();
    m_hlms = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextTerrainGraphs::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_graphs.size();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainGraphs::ReadCollectionValues( CGraph& graph ) const
{GUCEF_TRACE;

    bool isChanged = false;
    for ( size_t i=0; i<graph.collectionValues.size(); ++i )
    {
        const CCollectionValue& value = graph.collectionValues[ i ];
        Float32 values[ 4 ];
        if ( !m_hlms->GetGraphMaterials().GetCollectionValue( value.collection, value.name, values ) )
            continue;
        for ( UInt32 c=0; c<value.width; ++c )
        {
            isChanged = isChanged || graph.values[ value.offset + c ] != values[ c ];
            graph.values[ value.offset + c ] = values[ c ];
        }
    }
    return isChanged;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainGraphs::Add( const CORE::CString& graphResource, const CORE::CString& resourceGroup, UInt32 layer, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hlms )
    {
        problem = "the graphs are not created";
        return false;
    }
    CORE::CDataNode document;
    if ( !COgreNextSceneExtras::ReadDocument( graphResource, resourceGroup, document, problem ) )
        return false;
    MATERIAL::CMaterialGraph graph;
    if ( !graph.Deserialize( document ) )
    {
        problem = "the document " + graphResource + " is not a material graph";
        return false;
    }
    MATERIAL::CMaterialGraphStagePlan plan;
    if ( !plan.Build( graph, problem ) )
        return false;
    CMaterialGraphPieceWriter* const writer = GUCEF_NEW CMaterialGraphPieceWriter();
    if ( !writer->WriteLayer( plan, problem ) || !AddWritten( graph, plan, *writer, graphResource, resourceGroup, layer, problem ) )
    {
        GUCEF_DELETE writer;
        return false;
    }
    for ( size_t i=0; i<writer->GetIgnoredOutputs().size(); ++i )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextTerrainGraphs: a layer of a terrain is drawn without the output " << writer->GetIgnoredOutputs()[ i ] << " of " << graphResource );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainGraphs::AddWritten( const MATERIAL::CMaterialGraph& graph, const MATERIAL::CMaterialGraphStagePlan& plan, CMaterialGraphPieceWriter& writer, const CORE::CString& graphResource, const CORE::CString& resourceGroup, UInt32 layer, CORE::CString& problem )
{GUCEF_TRACE;

    CGraph added;
    added.writer = &writer;
    added.layer = layer;
    added.offset = 0;
    added.size = writer.GetValueSize();
    added.values.assign( (size_t) added.size * 4, 0.0f );
    TTextureVector textures( m_textures );
    TSlotVector freeSlots( m_freeSlots );
    CORE::CString before, after;
    Ogre::ResourceGroupManager& resources = Ogre::ResourceGroupManager::getSingleton();
    for ( size_t t=0; t<plan.GetTextures().size(); ++t )
    {
        const MATERIAL::CMaterialGraphStagePlan::STexture& description = plan.GetTextures()[ t ];
        const CORE::CString subject = "the texture '" + description.name + "' of " + graphResource;
        if ( description.defaultResource.IsNULLOrEmpty() || !resources.resourceExists( resourceGroup.C_String(), description.defaultResource.C_String() ) )
        {
            problem = subject + " is not there: '" + description.defaultResource + "'";
            return false;
        }
        const bool isCube = "cube" == description.kind, isArray = "2dArray" == description.kind;
        const CORE::CString resource = description.defaultResource + ( description.srgb ? "#srgb" : "#linear" );
        const CORE::CString alias = resource + "|" + description.address[ 0 ] + "|" + description.address[ 1 ] + "|" + description.filter + "|" + CORE::ToString( description.anisotropy );
        size_t found = 0;
        while ( found < textures.size() && textures[ found ].alias != alias )
            ++found;
        if ( found == textures.size() )
        {
            if ( freeSlots.empty() )
            {
                problem = subject + " has no place: the graphs of the layers have too many textures";
                return false;
            }
            CTexture texture;
            texture.alias = alias;
            texture.slot = freeSlots.front();
            freeSlots.erase( freeSlots.begin() );
            Ogre::uint32 flags = isCube || isArray ? 0 : Ogre::TextureFlags::AutomaticBatching;
            if ( description.srgb )
                flags |= Ogre::TextureFlags::PrefersLoadingFromFileAsSRGB;
            texture.texture = m_hlms->getRenderSystem()->getTextureGpuManager()->createOrRetrieveTexture( description.defaultResource.C_String(), resource.C_String(), Ogre::GpuPageOutStrategy::Discard, flags,
                                  isCube ? Ogre::TextureTypes::TypeCube : ( isArray ? Ogre::TextureTypes::Type2DArray : Ogre::TextureTypes::Type2D ), resourceGroup.C_String(), Ogre::TextureFilter::TypeGenerateDefaultMipmaps );
            if ( isCube )
                texture.texture = CGraphMaterialBinding::GetFaces( *texture.texture );
            texture.sampler.mU = isCube ? Ogre::TAM_CLAMP : GetAddressingMode( description.address[ 0 ] );
            texture.sampler.mV = isCube ? Ogre::TAM_CLAMP : GetAddressingMode( description.address[ 1 ] );
            texture.sampler.mW = Ogre::TAM_WRAP;
            const bool isPoint = "point" == description.filter;
            if ( description.anisotropy > 1 && !isPoint )
            {
                texture.sampler.setFiltering( Ogre::TFO_ANISOTROPIC );
                texture.sampler.mMaxAnisotropy = (Ogre::Real) description.anisotropy;
            }
            else
                texture.sampler.setFiltering( isPoint ? Ogre::TFO_NONE : ( "linear" == description.filter ? Ogre::TFO_BILINEAR : Ogre::TFO_TRILINEAR ) );
            if ( isPoint )
                texture.sampler.mMipFilter = Ogre::FO_POINT;
            textures.push_back( texture );
        }
        size_t s = 0;
        while ( SlotNames[ s ].slot != textures[ found ].slot )
            ++s;
        const CORE::CString number = CORE::ToString( (UInt32) t );
        before += "#define gucefLayerTexture" + number + " textureMaps@value( " + SlotNames[ s ].map + "_idx )\n";
        before += "#define gucefLayerSampler" + number + " samplerState@value( " + SlotNames[ s ].map + "_sampler )\n";
        before += "#define gucefLayerSlice" + number + " " + SlotNames[ s ].slice + "\n";
        after += "#undef gucefLayerTexture" + number + "\n#undef gucefLayerSampler" + number + "\n#undef gucefLayerSlice" + number + "\n";
        const Int32 sizeOffset = writer.GetTextureSizeOffset( (UInt32) t );
        if ( sizeOffset >= 0 )
        {
            textures[ found ].texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
            textures[ found ].texture->waitForMetadata();
            added.values[ (size_t) sizeOffset * 4 ] = (Float32) textures[ found ].texture->getWidth();
            added.values[ (size_t) sizeOffset * 4 + 1 ] = (Float32) textures[ found ].texture->getHeight();
            added.values[ (size_t) sizeOffset * 4 + 2 ] = (Float32) textures[ found ].texture->getInternalSliceStart();
        }
    }

    for ( size_t v=0; v<plan.GetValues().size(); ++v )
    {
        const MATERIAL::CMaterialGraphStagePlan::SValue& value = plan.GetValues()[ v ];
        for ( UInt32 c=0; c<value.width; ++c )
            added.values[ value.offset + c ] = value.defaults[ c ];
        if ( value.collectionIndex < 0 )
            continue;
        CCollectionValue collectionValue;
        collectionValue.collection = value.collection;
        collectionValue.name = value.name;
        collectionValue.width = value.width;
        collectionValue.offset = value.offset;
        added.collectionValues.push_back( collectionValue );
    }
    ReadCollectionValues( added );
    if ( added.size > 0 )
    {
        added.offset = m_hlms->GetParameterBuffer().Allocate( added.size );
        if ( 0 == added.offset )
        {
            problem = "the parameter buffer is full";
            return false;
        }
        m_hlms->GetParameterBuffer().Write( added.offset, &added.values[ 0 ], added.size );
    }

    const bool hasHeight = graph.outputs.end() != graph.outputs.find( "layerHeight" );
    added.text = "{\nconst float gucefTerrainGraph = " + CORE::ToString( GetCount() ) + ".0;\nconst int gucefTerrainGraphLayer = " + CORE::ToString( layer ) + ";\n";
    added.text += CORE::CString( "const float gucefTerrainGraphHeight = " ) + ( hasHeight ? "1.0" : "0.0" ) + ";\n@insertpiece( GucefTerrain_startGraph )\nGucefLayerSurface gucefLayer;\n";
    if ( added.size > 0 )
        added.text += "gucefParameterOffset = " + CORE::ToString( added.offset ) + "u;\n";
    added.text += before + writer.GetPixelText() + after + "@insertpiece( GucefTerrain_storeGraph )\n}\n";
    m_graphs.push_back( added );
    m_textures = textures;
    m_freeSlots = freeSlots;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainGraphs::ApplyTextures( Ogre::HlmsPbsDatablock& datablock ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_textures.size(); ++i )
        datablock.setTexture( m_textures[ i ].slot, m_textures[ i ].texture, &m_textures[ i ].sampler );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainGraphs::AddTo( COgreNextMaterialExtension& extension ) const
{GUCEF_TRACE;

    if ( m_graphs.empty() )
        return;
    CORE::CString text;
    for ( size_t i=0; i<m_graphs.size(); ++i )
    {
        m_graphs[ i ].writer->AddTo( extension );
        text += m_graphs[ i ].text;
    }
    // the normal that comes out of the layers is that of the world
    extension.SetProperty( "gucef_graph_normal_tangent", 0, COgreNextMaterialExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_graph_wants_tangents", 0, COgreNextMaterialExtension::PASS_COLOUR );
    extension.SetProperty( "gucef_terrain_graphs", 1, COgreNextMaterialExtension::PASS_COLOUR );
    extension.SetPiece( Ogre::PixelShader, "GucefTerrain_graphs", text, COgreNextMaterialExtension::PASS_COLOUR );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainGraphs::Update( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_graphs.size(); ++i )
        if ( 0 != m_graphs[ i ].offset && !m_graphs[ i ].collectionValues.empty() && ReadCollectionValues( m_graphs[ i ] ) )
            m_hlms->GetParameterBuffer().Write( m_graphs[ i ].offset, &m_graphs[ i ].values[ 0 ], m_graphs[ i ].size );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
