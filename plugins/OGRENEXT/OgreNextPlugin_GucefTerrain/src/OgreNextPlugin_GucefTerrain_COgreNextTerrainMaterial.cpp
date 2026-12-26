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

#include <math.h>
#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreTextureGpu.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainMaterial.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H ? */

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

// the values as the head of GucefTerrain_piece_all.any lists them
const UInt32 ValueEye = 0;
const UInt32 ValueOrigin = 1;
const UInt32 ValueSize = 2;
const UInt32 ValueMaps = 3;
const UInt32 ValueLook = 4;
const UInt32 ValueFar = 5;
const UInt32 ValueSurface = 6;
const UInt32 ValueLayers = 7;
const UInt32 ValueUser = 8;
const UInt32 ValuePages = 12;
const UInt32 ValuesPerPage = 3;
const UInt32 ValuesPerLayer = 3;

const Ogre::PbsTextureTypes SlotColours = Ogre::PBSM_DIFFUSE;
const Ogre::PbsTextureTypes SlotHoles = Ogre::PBSM_EMISSIVE;
const Ogre::PbsTextureTypes SlotWeights = Ogre::PBSM_DETAIL_WEIGHT;
const Ogre::PbsTextureTypes SlotPictureNormals = Ogre::PBSM_DETAIL0;
const Ogre::PbsTextureTypes SlotPictureSurfaces = Ogre::PBSM_DETAIL1;
const Ogre::PbsTextureTypes SlotNormals = Ogre::PBSM_DETAIL2;
const Ogre::PbsTextureTypes SlotHeights = Ogre::PBSM_DETAIL3;

const Ogre::Real MapAnisotropy = 4.0f;

}

/*-------------------------------------------------------------------------*/

COgreNextTerrainMaterial::COgreNextTerrainMaterial( void )
    : COgreNextSurfaceMaterial( "GucefTerrain_code" )
    , m_pageCount( 0 )
    , m_layerCount( 0 )
    , m_maxPageLayers( 1 )
    , m_graphs( GUCEF_NULL )
    , m_hasHoles( false )
    , m_hasPictures( false )
    , m_hasSurfaces( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextTerrainMaterial::~COgreNextTerrainMaterial()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextTerrainMaterial::Create( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, UInt32 pageCount, UInt32 layerCount, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CreateValues( hlms, datablock, ValuePages + pageCount * ValuesPerPage + layerCount * ValuesPerLayer, problem ) )
        return false;
    m_pageCount = pageCount;
    m_layerCount = layerCount;
    m_maxPageLayers = 1;
    m_graphs = GUCEF_NULL;
    m_hasHoles = m_hasPictures = m_hasSurfaces = false;
    SetValue( ValueLayers, (Float32) ( ValuePages + pageCount * ValuesPerPage ), 0.0f, 0.0f, 0.0f );
    for ( UInt32 i=0; i<layerCount; ++i )
        SetLayer( i, CTerrainLayer() );
    SetSpecular( 0.5f );
    SetVariation( 0.12f, 90.0f );
    SetFarPictures( 0.6f, 0.23f, 0.05f );
    SetSteepPictures( 0.75f, 0.55f );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextTerrainMaterial::GetUserValueIndex( void ) const
{GUCEF_TRACE;

    return ValueUser;
}

/*-------------------------------------------------------------------------*/

const char*
COgreNextTerrainMaterial::GetUserTexturePiece( void ) const
{GUCEF_TRACE;

    return "GucefTerrain_userTexture";
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetGround( const CTerrainHeightField& field, UInt32 pageQuads )
{GUCEF_TRACE;

    const UInt32 columns = field.GetColumns() - 1, rows = field.GetRows() - 1;
    const UInt32 side = pageQuads > 0 ? pageQuads : ( columns > rows ? columns : rows );
    SetComponent( ValueEye, 3, field.GetSpacing() );
    SetValue( ValueOrigin, field.GetX(), field.GetY(), field.GetZ(), field.GetRange() );
    SetValue( ValueSize, (Float32) columns, (Float32) rows, (Float32) side, (Float32) ( ( columns + side - 1 ) / side ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetEye( Float32 x, Float32 z, Float32 height )
{GUCEF_TRACE;

    SetValue( ValueEye, x, z, height, GetComponent( ValueEye, 3 ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetMap( Ogre::PbsTextureTypes slot, Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    if ( !SetTextureOfSlot( slot, texture, SAMPLING_MAP ) || GUCEF_NULL == texture )
        return;
    Ogre::HlmsSamplerblock sampler;
    sampler.setAddressingMode( Ogre::TAM_CLAMP );
    sampler.setFiltering( Ogre::TFO_ANISOTROPIC );
    sampler.mMaxAnisotropy = MapAnisotropy;
    GetDatablock()->setSamplerblock( slot, sampler );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetGroundTextures( Ogre::TextureGpu* heights, Ogre::TextureGpu* normals )
{GUCEF_TRACE;

    SetTextureOfSlot( SlotHeights, heights, SAMPLING_POINT_MAP );
    SetMap( SlotNormals, normals );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetHoles( Ogre::TextureGpu* holes, bool isPerQuad, Float32 threshold )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    SetTextureOfSlot( SlotHoles, holes, isPerQuad ? SAMPLING_POINT_MAP : SAMPLING_MAP );
    m_hasHoles = GUCEF_NULL != holes;
    SetComponent( ValueMaps, 2, isPerQuad ? 0.0f : 0.5f );
    SetComponent( ValueMaps, 3, isPerQuad ? 0.0f : 1.0f );
    SetComponent( ValueLook, 0, threshold );
    GetDatablock()->setAlphaTest( GUCEF_NULL != holes ? Ogre::CMPF_GREATER_EQUAL : Ogre::CMPF_ALWAYS_PASS );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetWeights( Ogre::TextureGpu* weights )
{GUCEF_TRACE;

    SetMap( SlotWeights, weights );
    const Float32 size = GUCEF_NULL != weights && weights->getWidth() > 0 ? (Float32) weights->getWidth() : 1.0f;
    SetComponent( ValueMaps, 0, ( size - 1.0f ) / size );
    SetComponent( ValueMaps, 1, 0.5f / size );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetPictures( Ogre::TextureGpu* colours, Ogre::TextureGpu* normals, Ogre::TextureGpu* surfaces )
{GUCEF_TRACE;

    SetTextureOfSlot( SlotColours, colours, SAMPLING_PICTURE );
    SetTextureOfSlot( SlotPictureNormals, normals, SAMPLING_PICTURE );
    SetTextureOfSlot( SlotPictureSurfaces, surfaces, SAMPLING_PICTURE );
    m_hasPictures = GUCEF_NULL != colours && GUCEF_NULL != normals;
    m_hasSurfaces = GUCEF_NULL != surfaces;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::GetFreeSlots( COgreNextTerrainGraphs::TSlotVector& slots ) const
{GUCEF_TRACE;

    static const Ogre::PbsTextureTypes all[] = { SlotColours, SlotHoles, SlotPictureNormals, SlotPictureSurfaces, Ogre::PBSM_SPECULAR, Ogre::PBSM_ROUGHNESS, Ogre::PBSM_NORMAL,
                                                 Ogre::PBSM_DETAIL0_NM, Ogre::PBSM_DETAIL1_NM, Ogre::PBSM_DETAIL2_NM, Ogre::PBSM_DETAIL3_NM };
    slots.clear();
    for ( size_t i=0; i<sizeof( all ) / sizeof( all[ 0 ] ); ++i )
        if ( GUCEF_NULL == GetTextureOfSlot( all[ i ] ) )
            slots.push_back( all[ i ] );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetGraphs( const COgreNextTerrainGraphs* graphs )
{GUCEF_TRACE;

    m_graphs = graphs;
    if ( GUCEF_NULL != graphs && IsCreated() )
        graphs->ApplyTextures( *GetDatablock() );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextTerrainMaterial::GetLayerIndex( UInt32 layer ) const
{GUCEF_TRACE;

    return ValuePages + m_pageCount * ValuesPerPage + layer * ValuesPerLayer;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetLayer( UInt32 index, const CTerrainLayer& layer )
{GUCEF_TRACE;

    if ( index >= m_layerCount )
        return;
    const UInt32 value = GetLayerIndex( index );
    SetValue( value, layer.GetRepeatX() != 0.0f ? 1.0f / layer.GetRepeatX() : 0.0f, layer.GetRepeatZ() != 0.0f ? 1.0f / layer.GetRepeatZ() : 0.0f, layer.GetOffsetX(), layer.GetOffsetZ() );
    SetValue( value + 1, cosf( layer.GetRotation() ), sinf( layer.GetRotation() ), (Float32) layer.GetBlending(), layer.GetTransition() );
    SetValue( value + 2, (Float32) layer.GetSlice(), layer.HasSurface() ? 1.0f : 0.0f, (Float32) layer.GetGraph(), layer.GetNormalStrength() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetPage( UInt32 page, const UInt32* layers, UInt32 layerCount, UInt32 firstWeightSlice )
{GUCEF_TRACE;

    if ( page >= m_pageCount )
        return;
    const UInt32 count = layerCount < MaxPageLayers ? layerCount : MaxPageLayers;
    const UInt32 value = ValuePages + page * ValuesPerPage;
    for ( UInt32 l=0; l<MaxPageLayers; ++l )
        SetComponent( value + l / 4, l % 4, l < count ? (Float32) layers[ l ] : 0.0f );
    SetValue( value + 2, (Float32) count, (Float32) firstWeightSlice, 0.0f, 0.0f );
    if ( count > m_maxPageLayers )
        m_maxPageLayers = count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetVariation( Float32 strength, Float32 size )
{GUCEF_TRACE;

    SetComponent( ValueLook, 1, strength );
    SetComponent( ValueLook, 2, size > 0.0f ? 1.0f / size : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetFarPictures( Float32 share, Float32 scale, Float32 metresPerPixel )
{GUCEF_TRACE;

    SetComponent( ValueLook, 3, scale );
    SetComponent( ValueFar, 0, metresPerPixel > 0.0f ? metresPerPixel : 1.0e-6f );
    SetComponent( ValueFar, 1, share );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetSteepPictures( Float32 start, Float32 end )
{GUCEF_TRACE;

    SetComponent( ValueFar, 2, start );
    SetComponent( ValueFar, 3, end );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::SetSpecular( Float32 specular )
{GUCEF_TRACE;

    SetComponent( ValueSurface, 0, specular );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaterial::AddProperties( COgreNextMaterialExtension& extension ) const
{GUCEF_TRACE;

    typedef COgreNextMaterialExtension TExtension;
    extension.SetProperty( "gucef_terrain", 1 );
    extension.SetProperty( "gucef_terrain_layers", (Int32) m_maxPageLayers );
    extension.SetProperty( "gucef_graph_vs", 1 );
    extension.SetProperty( "gucef_graph_vs_parameters", 1 );
    extension.SetProperty( "gucef_graph_vs_textures", 1 );
    extension.SetProperty( "gucef_graph_offset", 1 );
    extension.SetProperty( "gucef_parameters", 1 );
    extension.SetUsesObjectData( true );
    COgreNextHlmsPbs::SetHasVertexTextures( *GetDatablock(), true );
    if ( GUCEF_NULL != m_graphs )
        m_graphs->AddTo( extension );
    if ( m_hasHoles )
    {
        extension.SetProperty( "gucef_terrain_holes", 1 );
        extension.SetProperty( "gucef_graph_ps", 1, TExtension::PASS_CASTER );
        extension.SetProperty( "gucef_graph_ps_position", 1, TExtension::PASS_CASTER );
        extension.SetProperty( "gucef_graph_ps_parameters", 1, TExtension::PASS_CASTER );
    }
    if ( m_hasPictures )
        extension.SetProperty( "gucef_terrain_pictures", 1, TExtension::PASS_COLOUR );
    if ( m_hasSurfaces )
        extension.SetProperty( "gucef_terrain_surfaces", 1, TExtension::PASS_COLOUR );
    for ( UInt32 i=0; i<m_layerCount; ++i )
    {
        const Int32 blending = (Int32) GetComponent( GetLayerIndex( i ) + 1, 2 );
        if ( CTerrainLayer::BLENDING_HEIGHT == blending || CTerrainLayer::BLENDING_HEIGHT_TRANSITION == blending )
            extension.SetProperty( "gucef_terrain_height_blend", 1, TExtension::PASS_COLOUR );
        if ( CTerrainLayer::BLENDING_OPACITY == blending )
            extension.SetProperty( "gucef_terrain_alpha", 1, TExtension::PASS_COLOUR );
    }
    if ( IsSigned( GetTextureOfSlot( SlotNormals ) ) )
        extension.SetProperty( "gucef_terrain_signed_normals", 1 );
    if ( GetComponent( ValueFar, 2 ) > 0.0f )
        extension.SetProperty( "gucef_terrain_steep", 1, TExtension::PASS_COLOUR );
    if ( GetComponent( ValueLook, 1 ) > 0.0f || GetComponent( ValueFar, 1 ) > 0.0f )
        extension.SetProperty( "gucef_terrain_variation", 1, TExtension::PASS_COLOUR );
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
