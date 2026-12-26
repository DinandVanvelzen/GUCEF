/*
 *  pluginglueOGRE: The RTSS sub render state of the surface of a terrain page of a ".gupterrain" definition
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

#include <math.h>

#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreTextureUnitState.h"
#include "OgreStringConverter.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreComponents.h"

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
#include "OgreTerrain.h"
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#include "pluginglueOGRE_CCloudShadowSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H
#include "pluginglueOGRE_CGupTerrainLayerArrays.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#include "pluginglueOGRE_CGupTerrainMaterialGenerator.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#include "pluginglueOGRE_CGupTerrainSurface.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Ogre::RTShader::Operand::OpMask g_channel[ 4 ] = { Ogre::RTShader::Operand::OPM_X, Ogre::RTShader::Operand::OPM_Y,
                                                        Ogre::RTShader::Operand::OPM_Z, Ogre::RTShader::Operand::OPM_W };

/** A name with a number: "name3" */
Ogre::String
Numbered( const char* name, UInt32 number )
{GUCEF_TRACE;

    return Ogre::String( name ) + Ogre::StringConverter::toString( number );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CGupTerrainSurface::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GupTerrainSurface";
    return typeName;
}

/*-------------------------------------------------------------------------*/

CGupTerrainSurface::CGupTerrainSurface( void )
    : Ogre::RTShader::SubRenderState()
    , m_terrain( GUCEF_NULL )
    , m_definition()
    , m_page( 0 )
    , m_forCompositeMap( false )
    , m_holesOnly( false )
    , m_shadowCaster( false )
    , m_normalMapping( true )
    , m_surfaceTextures( true )
    , m_pbr( false )
    , m_virtualTexture( false )
    , m_cloudShadow( false )
    , m_cloudShadowUnit( -1 )
    , m_textureArrays( true )
    , m_usingArrays( false )
    , m_normalArray( false )
    , m_holes( false )
    , m_lightMap( false )
    , m_colourMap( false )
    , m_layerCount( 0 )
    , m_blendTextureCount( 0 )
    , m_firstUnit( 0 )
    , m_layerSurface()
    , m_layerModes()
    , m_layerSlices()
    , m_pageUniform()
    , m_holeUniform()
    , m_layerUV()
    , m_layerMisc()
    , m_layerSlice()
    , m_layerGraphs()
    , m_layerGraphUnits()
    , m_layerGraphUniforms()
    , m_graphInputs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupTerrainSurface::~CGupTerrainSurface()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGupTerrainSurface::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CGupTerrainSurface::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // as Ogre's terrain surface: before the lighting, which reads the normal it makes
    return Ogre::RTShader::FFP_LIGHTING - 1;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainSurface::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CGupTerrainSurface& other = static_cast< const CGupTerrainSurface& >( rhs );
    m_forCompositeMap = other.m_forCompositeMap;
    m_holesOnly = other.m_holesOnly;
    m_shadowCaster = other.m_shadowCaster;
    m_normalMapping = other.m_normalMapping;
    m_surfaceTextures = other.m_surfaceTextures;
    m_pbr = other.m_pbr;
    m_virtualTexture = other.m_virtualTexture;
    m_cloudShadow = other.m_cloudShadow;
    m_cloudShadowUnit = other.m_cloudShadowUnit;
    m_textureArrays = other.m_textureArrays;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( "for_composite_map" == name )
        return Ogre::StringConverter::parse( value, m_forCompositeMap );
    if ( "holes_only" == name )
        return Ogre::StringConverter::parse( value, m_holesOnly );
    if ( "shadow_caster" == name )
        return Ogre::StringConverter::parse( value, m_shadowCaster );
    if ( "use_normal_mapping" == name )
        return Ogre::StringConverter::parse( value, m_normalMapping );
    if ( "use_surface_textures" == name )
        return Ogre::StringConverter::parse( value, m_surfaceTextures );
    if ( "use_pbr" == name )
        return Ogre::StringConverter::parse( value, m_pbr );
    if ( "virtual_texture" == name )
        return Ogre::StringConverter::parse( value, m_virtualTexture );
    if ( "cloud_shadow" == name )
        return Ogre::StringConverter::parse( value, m_cloudShadow );
    if ( "use_texture_arrays" == name )
        return Ogre::StringConverter::parse( value, m_textureArrays );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::IsHolesOnly( void ) const
{GUCEF_TRACE;

    return m_holesOnly;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::IsVirtualTexture( void ) const
{GUCEF_TRACE;

    return m_virtualTexture;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::IsForCompositeMap( void ) const
{GUCEF_TRACE;

    return m_forCompositeMap;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupTerrainSurface::GetLayerCount( void ) const
{GUCEF_TRACE;

    return m_layerCount;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::HasHoles( void ) const
{GUCEF_TRACE;

    return m_holes;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::IsUsingTextureArrays( void ) const
{GUCEF_TRACE;

    return m_usingArrays;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupTerrainSurface::GetGraphLayerCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t l=0; l<m_layerGraphs.size(); ++l )
        if ( GUCEF_NULL != m_layerGraphs[ l ] )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupTerrainSurface::GetBlendMode( const CORE::CString& blend )
{GUCEF_TRACE;

    if ( blend == CTerrainDefinition::BlendHeight )
        return 1;
    if ( blend == CTerrainDefinition::BlendHeightTransition )
        return 2;
    if ( blend == CTerrainDefinition::BlendAlpha )
        return 3;
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainSurface::GetLayerWeights( UInt32 layerCount, const Float32* blend, const UInt32* modes, const Float32* heights,
                                     const Float32* transitions, Float32* weights )
{GUCEF_TRACE;

    if ( 0 == layerCount || GUCEF_NULL == blend || GUCEF_NULL == modes || GUCEF_NULL == heights || GUCEF_NULL == transitions || GUCEF_NULL == weights )
        return;

    // the sequential blend of the layers that are not alpha layers, from the top layer down (GUP_peelWeight)
    Float32 rest = 1.0f;
    for ( UInt32 l=layerCount-1; l>0; --l )
    {
        if ( 3 == modes[ l ] )
        {
            weights[ l ] = 0.0f;
            continue;
        }
        weights[ l ] = blend[ l ] * rest;
        rest = rest * ( 1.0f - blend[ l ] );
    }
    weights[ 0 ] = rest;

    // the heights (GUP_maxHeightWeight, GUP_weightHeightUnreal, GUP_weightHeightTransition)
    Float32 largest = 0.0f;
    for ( UInt32 l=0; l<layerCount; ++l )
        if ( 2 == modes[ l ] )
            largest = std::max( largest, heights[ l ] * weights[ l ] );
    for ( UInt32 l=0; l<layerCount; ++l )
    {
        if ( 1 == modes[ l ] )
        {
            const Float32 w = weights[ l ] * 2.0f - 1.0f + heights[ l ];
            weights[ l ] = weights[ l ] > 0.0f ? std::min( std::max( w, 0.0001f ), 1.0f ) : 0.0f;
        }
        else
        if ( 2 == modes[ l ] )
        {
            const Float32 t = std::max( transitions[ l ], 0.00001f );
            weights[ l ] = ( std::max( 0.0f, heights[ l ] * weights[ l ] + t - largest ) + 0.000001f ) * weights[ l ];
        }
    }

    // normalised (GUP_resolveLayers)
    Float32 total = 0.0f;
    for ( UInt32 l=0; l<layerCount; ++l )
        if ( 0 == l || 3 != modes[ l ] )
            total += weights[ l ];
    total = std::max( total, 0.0000001f );
    for ( UInt32 l=0; l<layerCount; ++l )
        if ( 0 == l || 3 != modes[ l ] )
            weights[ l ] /= total;

    // the alpha layers over them in layer order (GUP_alphaLayer)
    for ( UInt32 l=1; l<layerCount; ++l )
    {
        if ( 3 != modes[ l ] )
            continue;
        const Float32 alpha = blend[ l ];
        for ( UInt32 k=0; k<layerCount; ++k )
            weights[ k ] *= 1.0f - alpha;
        weights[ l ] = alpha;
    }
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainSurface::GetLayerParameters( const CTerrainDefinition::CLayer& layer, Float32 uvParams[ 4 ], Float32 rotation[ 4 ] )
{GUCEF_TRACE;

    const Float32 repeatX = layer.GetRepeat() > 0.0f ? layer.GetRepeat() : 1.0f;
    const Float32 repeatZ = layer.GetRepeatZ() > 0.0f ? layer.GetRepeatZ() : repeatX;
    uvParams[ 0 ] = 1.0f / repeatX;
    uvParams[ 1 ] = 1.0f / repeatZ;
    uvParams[ 2 ] = layer.GetOffset( 0 );
    uvParams[ 3 ] = layer.GetOffset( 1 );
    rotation[ 0 ] = (Float32) cos( (Float64) layer.GetRotation() );
    rotation[ 1 ] = (Float32) sin( (Float64) layer.GetRotation() );
    rotation[ 2 ] = layer.GetHeightTransition();
    rotation[ 3 ] = (Float32) GetBlendMode( layer.GetBlend() );
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::LoadLayerGraph( UInt32 layer, const CORE::CString& graphName, Ogre::Pass& pass )
{GUCEF_TRACE;

    typedef CMaterialGraphCompiler TCompiler;

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN

    const Ogre::String& group = m_terrain->_getDerivedResourceGroup();
    CORE::CString problem;
    const MATERIAL::CMaterialGraph* graph = COgreGlobal::Instance()->GetMaterialGraphLibrary().Get( graphName, problem, group );
    UInt32 needs = 0;
    CORE::CString::StringSet textures;
    if ( GUCEF_NULL == graph || !TCompiler::GetTerrainLayerNeeds( *graph, needs, textures, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The material graph " << graphName << " of layer " << layer << " of terrain " <<
                         m_terrain->getMaterialName() << " is not applied, the layer is drawn with its pictures: " << problem );
        return false;
    }
    if ( m_forCompositeMap )
    {
        // the composite map is drawn without the terrain geometry: there is no world or camera position
        bool hasPosition = 0 != ( needs & ( ( 1u << TCompiler::PIXEL_INPUT_WORLD_POSITION ) | ( 1u << TCompiler::PIXEL_INPUT_OBJECT_TO_WORLD ) ) );
        for ( size_t n=0; n<graph->nodes.size() && !hasPosition; ++n )
            hasPosition = "cameraPosition" == graph->nodes[ n ].op || "cameraVector" == graph->nodes[ n ].op;
        if ( hasPosition )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The material graph " << graphName << " of layer " << layer << " of terrain " <<
                             m_terrain->getMaterialName() << " reads the world or camera position, which the composite map pass does not have: "
                             "the composite map draws the layer with its pictures" );
            return false;
        }
    }

    // the textures of the graph by their default resource
    const unsigned short firstUnit = pass.getNumTextureUnitStates();
    TCompiler::TTextureUnitMap units;
    for ( CORE::CString::StringSet::const_iterator t = textures.begin(); t != textures.end() && problem.IsNULLOrEmpty(); ++t )
    {
        const CORE::CDataNode* entry = GUCEF_NULL;
        for ( const CORE::CDataNode* e = graph->textures.GetFirstChild(); GUCEF_NULL != e && GUCEF_NULL == entry; e = e->GetNext() )
            if ( *t == e->GetAttributeValueOrChildValueByName( "name" ).AsString() )
                entry = e;
        const CORE::CString resource = GUCEF_NULL != entry ? entry->GetAttributeValueOrChildValueByName( "default" ).AsString() : CORE::CString();
        const CORE::CString kind = GUCEF_NULL != entry ? entry->GetAttributeValueOrChildValueByName( "kind" ).AsString() : CORE::CString();
        if ( resource.IsNULLOrEmpty() || ( !kind.IsNULLOrEmpty() && "2d" != kind ) )
        {
            problem = "the texture '" + *t + "' has no default resource or is not a 2d texture";
            break;
        }
        try
        {
            Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().load( resource.STL_String(), group, Ogre::TEX_TYPE_2D );
            Ogre::TextureUnitState* unit = pass.createTextureUnitState();
            unit->setName( t->STL_String() );
            unit->setTexture( texture );
            // the addressing of the graph texture: "address" holds one mode for both directions or two (u, v)
            CORE::CDataNode::TVariantVector modes;
            if ( !entry->GetValuesOfChildByName( "address", modes ) )
            {
                CORE::CString::StringVector words = entry->GetAttributeValueOrChildValueByName( "address" ).AsString().ParseElements( ' ', false );
                for ( size_t w=0; w<words.size(); ++w )
                    modes.push_back( CORE::CVariant( words[ w ] ) );
            }
            Ogre::TextureUnitState::UVWAddressingMode addressing;
            Ogre::TextureAddressingMode* targets[ 3 ] = { &addressing.u, &addressing.v, &addressing.w };
            for ( UInt32 a=0; a<3; ++a )
            {
                const CORE::CString mode = modes.empty() ? CORE::CString( "wrap" ) : modes[ a < modes.size() ? a : modes.size() - 1 ].AsString();
                *targets[ a ] = "clamp" == mode ? Ogre::TAM_CLAMP : ( "mirror" == mode ? Ogre::TAM_MIRROR : Ogre::TAM_WRAP );
            }
            unit->setTextureAddressingMode( addressing );
            units[ *t ] = (UInt32) ( pass.getNumTextureUnitStates() - 1 );
        }
        catch ( const Ogre::Exception& e )
        {
            problem = "the texture '" + *t + "' (" + resource + ") cannot be loaded: " + e.getDescription();
        }
    }
    if ( !problem.IsNULLOrEmpty() )
    {
        while ( pass.getNumTextureUnitStates() > firstUnit )
            pass.removeTextureUnitState( (unsigned short) ( pass.getNumTextureUnitStates() - 1 ) );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The material graph " << graphName << " of layer " << layer << " of terrain " <<
                         m_terrain->getMaterialName() << " is not applied, the layer is drawn with its pictures: " << problem );
        return false;
    }
    m_layerGraphs[ layer ] = graph;
    m_layerGraphUnits[ layer ] = units;
    m_graphInputs |= needs;
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::preAddToRenderState( const Ogre::RTShader::RenderState* /*renderState*/, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN

    if ( GUCEF_NULL == srcPass || GUCEF_NULL == dstPass )
        return false;
    const Ogre::Any& binding = srcPass->getUserObjectBindings().getUserAny( "Terrain" );
    const Ogre::Terrain* const* terrain = binding.has_value() ? Ogre::any_cast< const Ogre::Terrain* >( &binding ) : GUCEF_NULL;
    if ( GUCEF_NULL == terrain || GUCEF_NULL == *terrain )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The pass has no terrain in its user any \"Terrain\"" );
        return false;
    }
    m_terrain = *terrain;

    // the page of a definition, when the terrain has one
    m_definition.reset();
    m_page = 0;
    const CTerrainDefinition::CPage* page = GUCEF_NULL;
    CGupTerrainMaterialGenerator* generator = CGupTerrainMaterialGenerator::GetDefault();
    if ( GUCEF_NULL != generator && generator->FindPage( m_terrain, m_definition, m_page ) && m_definition && m_page < m_definition->pages.size() )
        page = &m_definition->pages[ m_page ];
    else
        m_definition.reset();

    m_firstUnit = (UInt32) dstPass->getNumTextureUnitStates();
    m_cloudShadowUnit = -1;
    Ogre::SamplerPtr clampSampler = Ogre::TextureManager::getSingleton().createSampler();
    clampSampler->setAddressingMode( Ogre::TAM_CLAMP );
    clampSampler->setFiltering( Ogre::FT_MIP, Ogre::FO_NONE );

    // the hole picture of the page
    m_holes = false;
    m_layerGraphs.clear();
    m_layerGraphUnits.clear();
    m_layerGraphUniforms.clear();
    m_graphInputs = 0;
    Ogre::TextureUnitState* holesUnit = GUCEF_NULL;
    if ( GUCEF_NULL != page && !page->GetHoles().IsNULLOrEmpty() )
    {
        try
        {
            Ogre::TexturePtr holes = Ogre::TextureManager::getSingleton().load( page->GetHoles().STL_String(), m_terrain->_getDerivedResourceGroup(),
                                                                                Ogre::TEX_TYPE_2D, 0 );
            Ogre::SamplerPtr holeSampler = Ogre::TextureManager::getSingleton().createSampler();
            holeSampler->setAddressingMode( Ogre::TAM_CLAMP );
            if ( m_definition->holesPerQuad )
                holeSampler->setFiltering( Ogre::FO_POINT, Ogre::FO_POINT, Ogre::FO_NONE );
            else
                holeSampler->setFiltering( Ogre::FO_LINEAR, Ogre::FO_LINEAR, Ogre::FO_NONE );
            holesUnit = dstPass->createTextureUnitState();
            holesUnit->setTexture( holes );
            holesUnit->setSampler( holeSampler );
            m_holes = true;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The hole picture " << page->GetHoles() << " cannot be loaded, the page is drawn without holes: " << e.getDescription() );
        }
    }
    if ( m_holesOnly )
    {
        m_layerCount = 0;
        return true;
    }

    Ogre::TextureUnitState* tu = dstPass->createTextureUnitState();
    tu->setTexture( m_terrain->getTerrainNormalMap() );
    tu->setSampler( clampSampler );

    m_colourMap = false;
    if ( Ogre::TexturePtr colourMap = m_terrain->getGlobalColourMap() )
    {
        tu = dstPass->createTextureUnitState();
        tu->setTexture( colourMap );
        tu->setSampler( clampSampler );
        m_colourMap = true;
    }
    m_lightMap = false;
    if ( Ogre::TexturePtr lightMap = m_terrain->getLightmap() )
    {
        tu = dstPass->createTextureUnitState();
        tu->setTexture( lightMap );
        tu->setSampler( clampSampler );
        m_lightMap = true;
    }

    const std::vector< Ogre::TexturePtr >& blendTextures = m_terrain->getBlendTextures();
    m_blendTextureCount = (UInt32) blendTextures.size();
    for ( size_t b=0; b<blendTextures.size(); ++b )
    {
        tu = srcPass->createTextureUnitState();
        tu->setTexture( blendTextures[ b ] );
        tu->setSampler( clampSampler );
    }

    m_layerCount = (UInt32) m_terrain->getLayerCount();
    m_layerSurface.assign( m_layerCount, false );
    m_layerModes.assign( m_layerCount, 0 );
    m_layerSlices.assign( m_layerCount, 0 );
    for ( UInt32 l=0; l<m_layerCount; ++l )
    {
        const bool known = m_definition && GUCEF_NULL != page && l < page->GetLayers().size() && page->GetLayers()[ l ] < m_definition->layers.size();
        if ( known )
            m_layerModes[ l ] = GetBlendMode( m_definition->layers[ page->GetLayers()[ l ] ].GetBlend() );
        m_layerSlices[ l ] = known ? page->GetLayers()[ l ] : l;
    }
    // the base of a page has nothing below it to lerp over: it blends by weight
    if ( m_layerCount > 0 && 3 == m_layerModes[ 0 ] )
        m_layerModes[ 0 ] = 0;

    // the layer pictures as slices of texture arrays: all layers of the definition (the pages share the arrays), else the
    // layers of the terrain
    m_usingArrays = false;
    m_normalArray = false;
    if ( m_textureArrays && m_layerCount > 0 && CGupTerrainLayerArrays::IsSupported() )
    {
        CGupTerrainLayerArrays::TStringVector albedoNames, normalNames, surfaceNames, albedoSlices, normalSlices, surfaceSlices;
        if ( m_definition )
        {
            for ( size_t d=0; d<m_definition->layers.size(); ++d )
            {
                albedoNames.push_back( m_definition->layers[ d ].GetAlbedoSpecular().STL_String() );
                normalNames.push_back( m_definition->layers[ d ].GetNormalHeight().STL_String() );
                surfaceNames.push_back( m_definition->layers[ d ].GetSurface().STL_String() );
                albedoSlices.push_back( m_definition->layers[ d ].GetAlbedoSpecularSlice().STL_String() );
                normalSlices.push_back( m_definition->layers[ d ].GetNormalHeightSlice().STL_String() );
                surfaceSlices.push_back( m_definition->layers[ d ].GetSurfaceSlice().STL_String() );
            }
        }
        else
        {
            for ( UInt32 l=0; l<m_layerCount; ++l )
            {
                albedoNames.push_back( m_terrain->getLayerTextureName( (Ogre::uint8) l, 0 ) );
                normalNames.push_back( m_terrain->getLayerTextureName( (Ogre::uint8) l, 1 ) );
                surfaceNames.push_back( m_terrain->getLayerTextureName( (Ogre::uint8) l, 2 ) );
            }
        }
        const Ogre::String& group = m_terrain->_getDerivedResourceGroup();
        const UInt32 size = m_definition ? m_definition->textureArraySize : 0;
        static const UInt8 albedoFill[ 4 ] = { 255, 255, 255, 0 };
        static const UInt8 normalFill[ 4 ] = { 128, 128, 255, 255 };     // flat, height 1 (GUP_flatNormal)
        static const UInt8 surfaceFill[ 4 ] = { 0, 255, 255, 255 };
        const bool normals = m_normalMapping && CGupTerrainLayerArrays::HasAny( normalNames );
        const bool surfaces = m_surfaceTextures && ( m_pbr || m_virtualTexture ) && CGupTerrainLayerArrays::HasAny( surfaceNames );
        // the compressed slices of the definition where the render system takes them, else the pictures
        Ogre::TexturePtr albedoArray = CGupTerrainLayerArrays::GetCompressed( albedoSlices, group );
        Ogre::TexturePtr normalArray = normals ? CGupTerrainLayerArrays::GetCompressed( normalSlices, group ) : Ogre::TexturePtr();
        Ogre::TexturePtr surfaceArray = surfaces ? CGupTerrainLayerArrays::GetCompressed( surfaceSlices, group ) : Ogre::TexturePtr();
        if ( !albedoArray )
            albedoArray = CGupTerrainLayerArrays::Get( albedoNames, group, size, albedoFill );
        if ( normals && !normalArray )
            normalArray = CGupTerrainLayerArrays::Get( normalNames, group, size, normalFill );
        if ( surfaces && !surfaceArray )
            surfaceArray = CGupTerrainLayerArrays::Get( surfaceNames, group, size, surfaceFill );
        if ( albedoArray && ( !normals || normalArray ) && ( !surfaces || surfaceArray ) )
        {
            // the default sampler of the texture units (wrap), as the 2D layer textures have
            srcPass->createTextureUnitState()->setTexture( albedoArray );
            if ( normals )
                srcPass->createTextureUnitState()->setTexture( normalArray );
            if ( surfaces )
            {
                srcPass->createTextureUnitState()->setTexture( surfaceArray );
                for ( UInt32 l=0; l<m_layerCount; ++l )
                    m_layerSurface[ l ] = m_layerSlices[ l ] < surfaceNames.size() && !surfaceNames[ m_layerSlices[ l ] ].empty();
            }
            m_normalMapping = normals;
            m_normalArray = normals;
            m_usingArrays = true;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The texture arrays of the layers of terrain " << m_terrain->getMaterialName() <<
                             " cannot be made, every layer picture takes a texture unit" );
        }
    }
    if ( !m_usingArrays )
    {
        m_normalMapping = m_normalMapping && m_layerCount > 0 && !m_terrain->getLayerTextureName( 0, 1 ).empty();
        for ( UInt32 l=0; l<m_layerCount; ++l )
        {
            srcPass->createTextureUnitState( m_terrain->getLayerTextureName( (Ogre::uint8) l, 0 ) );
            if ( m_normalMapping )
                srcPass->createTextureUnitState( m_terrain->getLayerTextureName( (Ogre::uint8) l, 1 ) );
            const Ogre::String& surface = m_terrain->getLayerTextureName( (Ogre::uint8) l, 2 );
            if ( m_surfaceTextures && ( m_pbr || m_virtualTexture ) && !surface.empty() )
            {
                srcPass->createTextureUnitState( surface );
                m_layerSurface[ l ] = true;
            }
        }
    }

    // the material graphs of the layers, their textures after the layer pictures
    m_layerGraphs.assign( m_layerCount, GUCEF_NULL );
    m_layerGraphUnits.assign( m_layerCount, CMaterialGraphCompiler::TTextureUnitMap() );
    m_layerGraphUniforms.assign( m_layerCount, CMaterialGraphUniforms() );
    for ( UInt32 l=0; l<m_layerCount; ++l )
    {
        if ( !m_definition || GUCEF_NULL == page || l >= page->GetLayers().size() || page->GetLayers()[ l ] >= m_definition->layers.size() )
            continue;
        const CORE::CString& graphName = m_definition->layers[ page->GetLayers()[ l ] ].GetMaterialGraph();
        if ( !graphName.IsNULLOrEmpty() )
            LoadLayerGraph( l, graphName, *srcPass );
    }

    // the cloud shadow map last: its unit is found by its index, not by the order of the samplers above
    m_cloudShadowUnit = -1;
    if ( m_cloudShadow && srcPass->getLightingEnabled() && CCloudShadowSubRenderState::GetSharedTexture() )
    {
        tu = dstPass->createTextureUnitState();
        tu->setTexture( CCloudShadowSubRenderState::GetSharedTexture() );
        tu->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
        tu->setTextureFiltering( Ogre::TFO_BILINEAR );
        m_cloudShadowUnit = (Int32) dstPass->getNumTextureUnitStates() - 1;
    }
    return true;

    #else

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: This platform has no Ogre terrain" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet || GUCEF_NULL == m_terrain )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* psMain = psProgram->getMain();
    Function* vsMain = vsProgram->getMain();

    // RTSLib_Colour first: the libraries of the lighting (FFPLib_Texturing) use its ENABLE_LINEAR_COLOUR
    psProgram->addDependency( "RTSLib_Colour" );
    psProgram->addDependency( "GupTerrainSurface" );

    ParameterPtr uvVS = vsMain->resolveOutputParameter( Parameter::SPC_TEXTURE_COORDINATE0, Ogre::GCT_FLOAT2 );
    if ( m_forCompositeMap )
    {
        ParameterPtr uvIn = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0, Ogre::GCT_FLOAT2 );
        vsMain->getStage( FFP_VS_TEXTURING ).assign( uvIn, uvVS );
    }
    ParameterPtr uvPS = psMain->resolveInputParameter( uvVS );
    uvPS->setHighP( true );

    int texUnit = (int) m_firstUnit;
    FunctionStageRef stage = psMain->getStage( FFP_PS_COLOUR_BEGIN );

    // the holes first: a discarded fragment needs nothing else
    if ( m_holes )
    {
        ParameterPtr holes = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gupHoles", texUnit++ );
        m_holeUniform = psProgram->resolveParameter( Ogre::GCT_FLOAT3, "gupHoleUV" );
        psMain->getStage( FFP_PS_PRE_PROCESS + 1 ).callFunction( "GUP_terrainHoles", { In( holes ), In( uvPS ), In( m_holeUniform ) } );
    }
    if ( m_holesOnly )
    {
        if ( m_shadowCaster )
        {
            // the colour of Ogre's shadow casters: the ambient light, the shadow colour while Ogre draws the casters, times the surface ambient
            ParameterPtr ambient = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_DERIVED_AMBIENT_LIGHT_COLOUR );
            ParameterPtr outDiffuse = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
            psMain->getStage( FFP_PS_COLOUR_END + 1 ).assign( In( ambient ), Out( outDiffuse ) );
        }
        return true;
    }

    psProgram->addDependency( "FFPLib_Transform" );
    psProgram->addDependency( "SGXLib_NormalMap" );
    psProgram->addDependency( "SGXLib_IntegratedPSSM" );

    ParameterPtr globalNormal = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "globalNormal", texUnit++ );
    ParameterPtr colourMap;
    if ( m_colourMap )
        colourMap = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "globalColour", texUnit++ );
    ParameterPtr lightMap;
    if ( m_lightMap )
        lightMap = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "lightMap", texUnit++ );

    ParameterPtr normal = psMain->resolveLocalParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
    ParameterPtr normalMatrix = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_NORMAL_MATRIX );
    ParameterPtr diffuse = psMain->resolveLocalParameter( Parameter::SPC_COLOR_DIFFUSE );
    ParameterPtr outDiffuse = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    ParameterPtr psSpecular = psMain->resolveLocalParameter( Parameter::SPC_COLOR_SPECULAR );
    ParameterPtr diffuseSpec = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "diffuseSpec" );
    ParameterPtr tsNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "TSnormal" );
    ParameterPtr surfaceOrm = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gupOrm" );
    ParameterPtr texTmp = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "texTmp" );
    ParameterPtr localXZ = psMain->resolveLocalParameter( Ogre::GCT_FLOAT2, "gupLocalXZ" );
    localXZ->setHighP( true );
    m_pageUniform = psProgram->resolveParameter( Ogre::GCT_FLOAT4, "gupPage" );

    stage.assign( Ogre::Vector4( 1 ), outDiffuse );
    stage.callFunction( "SGX_FetchNormal", globalNormal, uvPS, normal );
    stage.callBuiltin( "mul", normalMatrix, normal, normal );
    stage.assign( Ogre::Vector4::ZERO, psSpecular );
    stage.callFunction( "GUP_terrainLocalPosition", In( uvPS ), In( m_pageUniform ), Out( localXZ ) );

    // the sequential blend weights of the Ogre terrain to weights per layer
    GUCEF::vector< ParameterPtr > blendWeights;
    for ( UInt32 b=0; b<m_blendTextureCount; ++b )
    {
        ParameterPtr weight = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, Numbered( "blendWeight", b ) );
        ParameterPtr blendTex = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "blendTex", texUnit++ );
        stage.sampleTexture( blendTex, uvPS, weight );
        blendWeights.push_back( weight );
    }
    GUCEF::vector< ParameterPtr > weights( m_layerCount );
    for ( UInt32 l=0; l<m_layerCount; ++l )
        weights[ l ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, Numbered( "gupWeight", l ) );
    ParameterPtr rest = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gupRest" );
    stage.assign( In( 1.0f ), Out( rest ) );
    for ( UInt32 l=m_layerCount; l>1; --l )
    {
        const UInt32 layer = l - 1;
        const UInt32 b = ( layer - 1 ) / 4;
        if ( b >= blendWeights.size() )
        {
            stage.assign( In( 0.0f ), Out( weights[ layer ] ) );
            continue;
        }
        // an alpha layer keeps its blend value as its opacity and leaves the rest to the layers below
        if ( 3 == m_layerModes[ layer ] )
            stage.assign( In( blendWeights[ b ] ).mask( g_channel[ ( layer - 1 ) % 4 ] ), Out( weights[ layer ] ) );
        else
            stage.callFunction( "GUP_peelWeight", { In( blendWeights[ b ] ).mask( g_channel[ ( layer - 1 ) % 4 ] ), InOut( rest ), Out( weights[ layer ] ) } );
    }
    if ( m_layerCount > 0 )
        stage.assign( In( rest ), Out( weights[ 0 ] ) );

    // the layers: their textures at their own coordinates
    m_layerUV.clear();
    m_layerMisc.clear();
    m_layerSlice.clear();
    ParameterPtr albedoArray, normalArray, surfaceArray;
    if ( m_usingArrays )
    {
        albedoArray = psProgram->resolveParameter( Ogre::GCT_SAMPLER2DARRAY, "gupAlbedoArray", texUnit++ );
        if ( m_normalArray )
            normalArray = psProgram->resolveParameter( Ogre::GCT_SAMPLER2DARRAY, "gupNormalArray", texUnit++ );
        bool surfaces = false;
        for ( UInt32 l=0; l<m_layerCount; ++l )
            surfaces = surfaces || m_layerSurface[ l ];
        if ( surfaces )
            surfaceArray = psProgram->resolveParameter( Ogre::GCT_SAMPLER2DARRAY, "gupSurfaceArray", texUnit++ );
    }
    GUCEF::vector< ParameterPtr > albedos( m_layerCount ), normals( m_layerCount ), orms( m_layerCount ), layerUVs( m_layerCount );
    for ( UInt32 l=0; l<m_layerCount; ++l )
    {
        UniformParameterPtr uvParams = psProgram->resolveParameter( Ogre::GCT_FLOAT4, "gupLayerUV" );
        UniformParameterPtr misc = psProgram->resolveParameter( Ogre::GCT_FLOAT4, "gupLayerMisc" );
        m_layerUV.push_back( uvParams );
        m_layerMisc.push_back( misc );
        ParameterPtr uv = psMain->resolveLocalParameter( Ogre::GCT_FLOAT2, Numbered( "gupUV", l ) );
        uv->setHighP( true );
        layerUVs[ l ] = uv;
        albedos[ l ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, Numbered( "gupAlbedo", l ) );
        normals[ l ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, Numbered( "gupNormal", l ) );
        orms[ l ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, Numbered( "gupLayerOrm", l ) );

        stage.callFunction( "GUP_layerUV", { In( localXZ ), In( uvParams ), In( misc ).xy(), Out( uv ) } );
        if ( m_usingArrays )
        {
            // the slice of the layer and whether it has a surface picture
            UniformParameterPtr slice = psProgram->resolveParameter( Ogre::GCT_FLOAT4, "gupLayerSlice" );
            m_layerSlice.push_back( slice );
            stage.callFunction( "GUP_sampleAlbedoArray", { In( albedoArray ), In( uv ), In( slice ), Out( albedos[ l ] ) } );
            if ( normalArray )
                stage.callFunction( "GUP_sampleNormalArray", { In( normalArray ), In( uv ), In( slice ), Out( normals[ l ] ) } );
            else
                stage.callFunction( "GUP_flatNormal", std::vector< Operand >( 1, Out( normals[ l ] ) ) );
            if ( surfaceArray )
                stage.callFunction( "GUP_sampleSurfaceArray", { In( surfaceArray ), In( uv ), In( slice ), In( albedos[ l ] ), Out( orms[ l ] ) } );
            else
                stage.callFunction( "GUP_defaultSurface", In( albedos[ l ] ), Out( orms[ l ] ) );
            continue;
        }
        ParameterPtr albedoTex = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "difftex", texUnit++ );
        stage.callFunction( "GUP_sampleAlbedo", In( albedoTex ), In( uv ), Out( albedos[ l ] ) );
        if ( m_normalMapping )
        {
            ParameterPtr normalTex = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "normtex", texUnit++ );
            stage.callFunction( "GUP_sampleNormal", In( normalTex ), In( uv ), Out( normals[ l ] ) );
        }
        else
        {
            stage.callFunction( "GUP_flatNormal", std::vector< Operand >( 1, Out( normals[ l ] ) ) );
        }
        if ( l < m_layerSurface.size() && m_layerSurface[ l ] )
        {
            ParameterPtr surfaceTex = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "surftex", texUnit++ );
            stage.callFunction( "GUP_sampleSurface", In( surfaceTex ), In( uv ), Out( orms[ l ] ) );
        }
        else
        {
            stage.callFunction( "GUP_defaultSurface", In( albedos[ l ] ), Out( orms[ l ] ) );
        }
    }

    // the layers with a material graph: the surface of the pixel stage of the graph in the place of the pictures (the
    // height stays that of the normal picture unless the graph has layerHeight)
    if ( !CreateGraphLayers( *vsProgram, *psProgram, stage, globalNormal, uvPS, localXZ, layerUVs, albedos, normals, orms ) )
        return false;

    // the weights modified by the heights of the layers
    ParameterPtr largest = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gupLargest" );
    stage.assign( In( 0.0f ), Out( largest ) );
    for ( UInt32 l=0; l<m_layerCount; ++l )
        if ( 2 == m_layerModes[ l ] )
            stage.callFunction( "GUP_maxHeightWeight", { In( weights[ l ] ), In( normals[ l ] ).w(), InOut( largest ) } );
    for ( UInt32 l=0; l<m_layerCount; ++l )
    {
        if ( 1 == m_layerModes[ l ] )
            stage.callFunction( "GUP_weightHeightUnreal", In( weights[ l ] ), In( normals[ l ] ).w(), Out( weights[ l ] ) );
        else
        if ( 2 == m_layerModes[ l ] )
            stage.callFunction( "GUP_weightHeightTransition", { In( weights[ l ] ), In( normals[ l ] ).w(), In( m_layerMisc[ l ] ).z(), In( largest ), Out( weights[ l ] ) } );
    }

    // the sums and the result
    ParameterPtr sumAlbedo = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gupSumAlbedo" );
    ParameterPtr sumDerivative = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gupSumDerivative" );
    ParameterPtr sumOrm = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gupSumOrm" );
    ParameterPtr sumWeight = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gupSumWeight" );
    stage.assign( Ogre::Vector4::ZERO, sumAlbedo );
    stage.assign( Ogre::Vector3::ZERO, sumDerivative );
    stage.assign( Ogre::Vector3::ZERO, sumOrm );
    stage.assign( In( 0.0f ), Out( sumWeight ) );
    for ( UInt32 l=0; l<m_layerCount; ++l )
        if ( 3 != m_layerModes[ l ] )
            stage.callFunction( "GUP_accumulateLayer", { In( weights[ l ] ), In( albedos[ l ] ), In( normals[ l ] ), In( orms[ l ] ),
                                                         InOut( sumAlbedo ), InOut( sumDerivative ), InOut( sumOrm ), InOut( sumWeight ) } );
    ParameterPtr derivative = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gupDerivative" );
    stage.callFunction( "GUP_resolveLayers", { In( sumAlbedo ), In( sumDerivative ), In( sumOrm ), In( sumWeight ),
                                               Out( diffuseSpec ), Out( derivative ), Out( surfaceOrm ) } );
    // the alpha layers over the blend, in layer order
    for ( UInt32 l=1; l<m_layerCount; ++l )
        if ( 3 == m_layerModes[ l ] )
            stage.callFunction( "GUP_alphaLayer", { In( weights[ l ] ), In( albedos[ l ] ), In( normals[ l ] ), In( orms[ l ] ),
                                                    InOut( diffuseSpec ), InOut( derivative ), InOut( surfaceOrm ) } );
    stage.callFunction( "GUP_derivativeNormal", In( derivative ), Out( tsNormal ) );

    // the virtual texture mode: the surface without lighting into two render targets
    if ( m_virtualTexture )
    {
        ParameterPtr worldNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gupWorldNormal" );
        stage.callFunction( "GUP_terrainObjectNormal", In( globalNormal ), In( uvPS ), Out( worldNormal ) );
        if ( m_normalMapping )
            stage.callFunction( "GUP_terrainWorldNormal", { In( tsNormal ), InOut( worldNormal ) } );
        if ( colourMap )
        {
            stage.sampleTexture( colourMap, uvPS, texTmp );
            stage.mul( In( diffuseSpec ).xyz(), In( texTmp ).xyz(), Out( diffuseSpec ).xyz() );
        }
        ParameterPtr target1 = psMain->resolveOutputParameter( Parameter::SPS_COLOR, 1, Parameter::SPC_COLOR_SPECULAR, Ogre::GCT_FLOAT4 );
        psMain->getStage( FFP_PS_COLOUR_END + 1 ).callFunction( "GUP_virtualTextureOutput", { In( diffuseSpec ), In( worldNormal ), In( surfaceOrm ),
                                                                                               Out( outDiffuse ), Out( target1 ) } );
        return true;
    }

    if ( m_normalMapping )
        stage.callFunction( "GUP_terrainNormal", { In( tsNormal ), In( normalMatrix ), InOut( normal ) } );

    // the specular of the per pixel lighting of Ogre: the alpha of the albedo as the vertex colour for TVC_SPECULAR
    if ( !m_pbr )
        stage.mul( In( diffuseSpec ).w(), Ogre::Vector4( 1 ), diffuse );

    // the shadow factor of the sun: Ogre's shadow mapping, then min( that, light map ), then times the cloud shadow
    if ( lightMap || 0 <= m_cloudShadowUnit )
    {
        ParameterPtr shadowFactor = psMain->getLocalParameter( "lShadowFactor" );
        if ( !shadowFactor )
        {
            shadowFactor = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "lShadowFactor", 1 );
            psProgram->addPreprocessorDefines( "SHADOWLIGHT_COUNT=1" );
        }
        FunctionStageRef before = psMain->getStage( FFP_PS_COLOUR_BEGIN - 1 );
        before.assign( { In( 1 ), Out( shadowFactor ), At( 0 ) } );
        if ( lightMap )
        {
            FunctionStageRef after = psMain->getStage( FFP_PS_COLOUR_BEGIN + 1 );
            after.callFunction( "GUP_terrainShadowFactor", { In( lightMap ), In( uvPS ), InOut( shadowFactor ), At( 0 ) } );
        }
        if ( 0 <= m_cloudShadowUnit )
        {
            UniformParameterPtr cloudShadowMap = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, CCloudShadowSubRenderState::GetSamplerName(), m_cloudShadowUnit );
            ParameterPtr worldPosition = CCloudShadowSubRenderState::ResolveWorldPosition( *vsProgram, *psProgram );
            if ( !cloudShadowMap || !worldPosition || !CCloudShadowSubRenderState::ResolveConstants( *psProgram, m_cloudShadowConstants ) )
                return false;
            CCloudShadowSubRenderState::ApplyToShadowFactor( *psProgram, cloudShadowMap, m_cloudShadowConstants, worldPosition, shadowFactor );
        }
    }
    if ( colourMap )
    {
        FunctionStageRef afterLighting = psMain->getStage( FFP_PS_COLOUR_BEGIN + 2 );
        afterLighting.sampleTexture( colourMap, uvPS, texTmp );
        afterLighting.mul( In( diffuseSpec ).xyz(), In( texTmp ).xyz(), Out( diffuseSpec ).xyz() );
    }

    FunctionStageRef texturing = psMain->getStage( FFP_PS_TEXTURING );
    texturing.mul( In( diffuseSpec ).xyz(), In( outDiffuse ).xyz(), Out( outDiffuse ).xyz() );
    psMain->getStage( FFP_PS_COLOUR_END ).add( In( outDiffuse ).xyz(), In( psSpecular ).xyz(), Out( outDiffuse ).xyz() );

    if ( m_pbr )
    {
        // after the Cook Torrance lighting made its parameters of the pass (FFP_PS_PBR_LIGHTING_BEGIN) and before it lights
        // (FFP_PS_PBR_LIGHTING_END): the parameters of the layers
        ParameterPtr ormParams = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "ormParams" );
        ParameterPtr baseColor = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "baseColor" );
        ParameterPtr pixelParams = psMain->resolveLocalStructParameter( "PixelParams", "pixel" );
        FunctionStageRef pbr = psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN + 1 );
        pbr.assign( In( surfaceOrm ), Out( ormParams ) );
        pbr.callFunction( "PBR_MakeParams", { In( baseColor ), In( ormParams ), InOut( pixelParams ) } );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainSurface::CreateGraphLayers( Ogre::RTShader::Program& vsProgram                          ,
                                       Ogre::RTShader::Program& psProgram                          ,
                                       Ogre::RTShader::FunctionStageRef& stage                     ,
                                       const Ogre::RTShader::ParameterPtr& globalNormal            ,
                                       const Ogre::RTShader::ParameterPtr& uvPS                    ,
                                       const Ogre::RTShader::ParameterPtr& localXZ                 ,
                                       const TParameterVector& layerUVs                            ,
                                       const TParameterVector& albedos                             ,
                                       const TParameterVector& normals                             ,
                                       const TParameterVector& orms                                )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;
    typedef CMaterialGraphCompiler TCompiler;

    if ( 0 == GetGraphLayerCount() )
        return true;
    Function* psMain = psProgram.getMain();

    // the inputs of the graphs: the normal of the terrain map is that of the terrain, also when no graph reads it
    TCompiler::TInputMap inputs;
    ParameterPtr terrainNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gupGraphNormalWS" );
    stage.callFunction( "GUP_terrainObjectNormal", In( globalNormal ), In( uvPS ), Out( terrainNormal ) );
    inputs[ TCompiler::PIXEL_INPUT_NORMAL_WS ] = terrainNormal;
    if ( 0 != ( m_graphInputs & ( ( 1u << TCompiler::PIXEL_INPUT_TANGENT_WS ) | ( 1u << TCompiler::PIXEL_INPUT_TANGENT_FRAME ) ) ) )
    {
        ParameterPtr tangent = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gupGraphTangentWS" );
        stage.callFunction( "GUP_terrainTangent", In( terrainNormal ), Out( tangent ) );
        inputs[ TCompiler::PIXEL_INPUT_TANGENT_WS ] = tangent;
        // the tangent is +X and the bitangent +Z, which cross( normal, tangent ) points away from
        ParameterPtr frame = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gupGraphTangentFrame" );
        stage.assign( In( tangent ), Out( frame ).xyz() );
        stage.assign( In( -1.0f ), Out( frame ).w() );
        inputs[ TCompiler::PIXEL_INPUT_TANGENT_FRAME ] = frame;
    }
    if ( 0 != ( m_graphInputs & ( 1u << TCompiler::PIXEL_INPUT_WORLD_POSITION ) ) )
    {
        ParameterPtr worldPosition = CCloudShadowSubRenderState::ResolveWorldPosition( vsProgram, psProgram );
        if ( !worldPosition )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The programs of terrain " << m_terrain->getMaterialName() << " have no clip space position: the world position of the layer graphs cannot be made" );
            return false;
        }
        inputs[ TCompiler::PIXEL_INPUT_WORLD_POSITION ] = worldPosition;
    }
    if ( 0 != ( m_graphInputs & ( 1u << TCompiler::PIXEL_INPUT_OBJECT_TO_WORLD ) ) )
        inputs[ TCompiler::PIXEL_INPUT_OBJECT_TO_WORLD ] = psProgram.resolveParameter( Ogre::GpuProgramParameters::ACT_WORLD_MATRIX );
    if ( 0 != ( m_graphInputs & ( 1u << TCompiler::PIXEL_INPUT_TWO_SIDED_SIGN ) ) )
    {
        psProgram.addDependency( "GucefMaterialGraph" );
        ParameterPtr faceSign = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gupGraphFaceSign" );
        ParameterPtr frontFacing = psMain->resolveInputParameter( Parameter::SPC_FRONT_FACING );
        UniformParameterPtr targetFlipped = psProgram.resolveParameter( Ogre::GpuProgramParameters::ACT_RENDER_TARGET_FLIPPING );
        stage.callBuiltin( "GUCEF_MG_FaceSign", In( frontFacing ), In( targetFlipped ), Out( faceSign ) );
        inputs[ TCompiler::PIXEL_INPUT_TWO_SIDED_SIGN ] = faceSign;
    }
    if ( 0 != ( m_graphInputs & ( 1u << TCompiler::PIXEL_INPUT_FRAG_COORD ) ) )
    {
        // the position of the fragment in pixels: the clip space position of the vertex program as the input of the pixel program
        ParameterPtr vsPosition = vsProgram.getMain()->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
        inputs[ TCompiler::PIXEL_INPUT_FRAG_COORD ] = psMain->resolveInputParameter( vsPosition );
    }
    inputs[ TCompiler::PIXEL_INPUT_TEXCOORD0 + 1 ] = localXZ;
    inputs[ TCompiler::PIXEL_INPUT_TEXCOORD0 + 2 ] = uvPS;

    for ( UInt32 l=0; l<m_layerCount && l<m_layerGraphs.size(); ++l )
    {
        const MATERIAL::CMaterialGraph* graph = m_layerGraphs[ l ];
        if ( GUCEF_NULL == graph )
            continue;
        inputs[ TCompiler::PIXEL_INPUT_TEXCOORD0 ] = layerUVs[ l ];
        const Ogre::String prefix = Numbered( "gupLg", l ) + "_";
        TCompiler::TOutputMap outputs;
        outputs[ TCompiler::PIXEL_OUTPUT_BASE_COLOR ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, prefix + "baseColor" );
        outputs[ TCompiler::PIXEL_OUTPUT_METALLIC ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, prefix + "metallic" );
        outputs[ TCompiler::PIXEL_OUTPUT_ROUGHNESS ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, prefix + "roughness" );
        outputs[ TCompiler::PIXEL_OUTPUT_AMBIENT_OCCLUSION ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, prefix + "occlusion" );
        outputs[ TCompiler::PIXEL_OUTPUT_NORMAL ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, prefix + "normal" );
        const bool hasHeight = graph->outputs.end() != graph->outputs.find( "layerHeight" );
        if ( hasHeight )
            outputs[ TCompiler::TERRAIN_LAYER_OUTPUT_HEIGHT ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, prefix + "height" );
        CORE::CString problem;
        if ( !TCompiler::CompileTerrainLayer( *graph, psProgram, *psMain, FFP_PS_COLOUR_BEGIN, inputs, m_layerGraphUnits[ l ], outputs, prefix, prefix, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainSurface: The material graph of layer " << l << " of terrain " << m_terrain->getMaterialName() << " does not compile: " << problem );
            return false;
        }
        stage.callFunction( "GUP_graphLayer", { In( outputs[ TCompiler::PIXEL_OUTPUT_BASE_COLOR ] ), In( outputs[ TCompiler::PIXEL_OUTPUT_METALLIC ] ),
                                                In( outputs[ TCompiler::PIXEL_OUTPUT_ROUGHNESS ] ), In( outputs[ TCompiler::PIXEL_OUTPUT_AMBIENT_OCCLUSION ] ),
                                                In( outputs[ TCompiler::PIXEL_OUTPUT_NORMAL ] ), In( graph->tangentSpaceNormal ? 1.0f : 0.0f ), In( terrainNormal ),
                                                InOut( albedos[ l ] ), InOut( normals[ l ] ), Out( orms[ l ] ) } );
        if ( hasHeight )
            stage.callFunction( "GUP_graphLayerHeight", { In( outputs[ TCompiler::TERRAIN_LAYER_OUTPUT_HEIGHT ] ), InOut( normals[ l ] ) } );
        m_layerGraphUniforms[ l ].Resolve( *graph, psProgram, prefix );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainSurface::UpdateParams( void )
{GUCEF_TRACE;

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN

    if ( GUCEF_NULL == m_terrain )
        return;

    const CTerrainDefinition::CPage* page = ( m_definition && m_page < m_definition->pages.size() ) ? &m_definition->pages[ m_page ] : GUCEF_NULL;
    if ( m_holeUniform )
    {
        Ogre::Vector3 holeUV( 1.0f, 0.0f, m_definition ? (Ogre::Real) m_definition->holeThreshold : 0.5f );
        if ( m_definition && !m_definition->holesPerQuad )
        {
            const Ogre::Real q = (Ogre::Real) m_definition->pageQuads;
            holeUV = Ogre::Vector3( q / ( q + 1.0f ), 0.5f / ( q + 1.0f ), holeUV.z );
        }
        m_holeUniform->setGpuParameter( holeUV );
    }
    CCloudShadowSubRenderState::WriteConstants( m_cloudShadowConstants );

    // the parameters (their defaults: a layer graph is written per terrain material), collection entries and time of the
    // layer graphs; a terrain layer graph reads no bounds of a renderable
    static const CMaterialGraphUniforms::TGraphParameterMap noValues;
    for ( size_t l=0; l<m_layerGraphs.size() && l<m_layerGraphUniforms.size(); ++l )
        if ( GUCEF_NULL != m_layerGraphs[ l ] )
            m_layerGraphUniforms[ l ].Update( *m_layerGraphs[ l ], noValues, GUCEF_NULL, (Float32) CExposureSubRenderState::GetSharedExposure() );

    if ( m_pageUniform )
    {
        // the smallest corner of the page in the local space of the grid: uv (0, 0) is the corner with the smallest x and z
        const Ogre::Real size = m_terrain->getWorldSize();
        Ogre::Vector4 placement;
        if ( GUCEF_NULL != page )
        {
            const Ogre::Real pageSize = (Ogre::Real) m_definition->pageQuads * m_definition->spacing;
            placement = Ogre::Vector4( (Ogre::Real) page->GetX() * pageSize, (Ogre::Real) page->GetZ() * pageSize, size, size );
        }
        else
        {
            const Ogre::Vector3& centre = m_terrain->getPosition();
            placement = Ogre::Vector4( centre.x - size * 0.5f, centre.z - size * 0.5f, size, size );
        }
        m_pageUniform->setGpuParameter( placement );
    }
    for ( UInt32 l=0; l<m_layerUV.size() && l<m_layerMisc.size() && l<m_layerCount; ++l )
    {
        Float32 uvParams[ 4 ] = { 1.0f, 1.0f, 0.0f, 0.0f };
        Float32 misc[ 4 ] = { 1.0f, 0.0f, 0.1f, 0.0f };
        if ( GUCEF_NULL != page && l < page->GetLayers().size() && page->GetLayers()[ l ] < m_definition->layers.size() )
        {
            GetLayerParameters( m_definition->layers[ page->GetLayers()[ l ] ], uvParams, misc );
        }
        else
        {
            const Ogre::Real worldSize = m_terrain->getLayerWorldSize( (Ogre::uint8) l );
            uvParams[ 0 ] = uvParams[ 1 ] = worldSize > 0.0f ? 1.0f / worldSize : 1.0f;
        }
        m_layerUV[ l ]->setGpuParameter( Ogre::Vector4( uvParams[ 0 ], uvParams[ 1 ], uvParams[ 2 ], uvParams[ 3 ] ) );
        m_layerMisc[ l ]->setGpuParameter( Ogre::Vector4( misc[ 0 ], misc[ 1 ], misc[ 2 ], misc[ 3 ] ) );
        if ( l < m_layerSlice.size() && l < m_layerSlices.size() )
            m_layerSlice[ l ]->setGpuParameter( Ogre::Vector4( (Ogre::Real) m_layerSlices[ l ], m_layerSurface[ l ] ? 1.0f : 0.0f, 0.0f, 0.0f ) );
    }

    #endif
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainSurface::updateGpuProgramsParams( Ogre::Renderable* /*rend*/                  ,
                                             const Ogre::Pass* /*pass*/                   ,
                                             const Ogre::AutoParamDataSource* /*source*/  ,
                                             const Ogre::LightList* /*lightList*/         )
{GUCEF_TRACE;

    UpdateParams();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
