/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H
#include "pluginglueOGRENEXT_COgreNextLayeredSurface.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLAYEREDSURFACE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

namespace {

// the places of the values, see GucefLayeredSurface_piece_all.any
enum EValue
{
    VALUE_BLENDING = 1,
    VALUE_DETAIL = 2,
    VALUE_FAR = 3,
    VALUE_WALL = 4,
    VALUE_STRATA = 5,
    VALUE_BURNT = 6,
    VALUE_DUST = 7,
    VALUE_HEAT = 8,
    VALUE_STRESS_COLOUR = 9,
    VALUE_STRESS_SHAPE = 10,
    VALUE_LOOK = 11,
    VALUE_USER = 12,
    VALUE_KINDS = 16,
    VALUE_STRATUM = 20,
    VALUE_LAYERS = 28,
    VALUE_COUNT = VALUE_LAYERS + 3 * COgreNextLayeredSurface::MaxLayers
};

const Ogre::PbsTextureTypes Slots[ COgreNextLayeredSurface::TEXTURE_COUNT ] =
{
    Ogre::PBSM_DIFFUSE, Ogre::PBSM_DETAIL0, Ogre::PBSM_DETAIL1, Ogre::PBSM_DETAIL2, Ogre::PBSM_DETAIL3, Ogre::PBSM_DETAIL_WEIGHT, Ogre::PBSM_SPECULAR
};

const char* const TextureProperties[ COgreNextLayeredSurface::TEXTURE_COUNT ] =
{
    "gucef_layered_colour", "gucef_layered_normals", "gucef_layered_surface", "gucef_layered_weights", "gucef_layered_state", "gucef_layered_stress", "gucef_layered_macro"
};

const Float32 White[ 3 ] = { 1.0f, 1.0f, 1.0f };

}

/*-------------------------------------------------------------------------*/

COgreNextLayeredSurface::COgreNextLayeredSurface( void )
    : COgreNextSurfaceMaterial( "GucefLayered_code" )
    , m_kind( KIND_GROUND )
    , m_features( 0 )
    , m_blendedLayers( MaxBlendedLayers )
    , m_hasTwoProjections( true )
    , m_kindCount( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextLayeredSurface::~COgreNextLayeredSurface()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextLayeredSurface::Create( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, EKind kind, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CreateValues( hlms, datablock, VALUE_COUNT, problem ) )
        return false;
    for ( UInt32 t=0; t<TEXTURE_COUNT; ++t )
        SetTexture( (ETexture) t, GUCEF_NULL );
    m_kind = kind;
    m_features = FEATURE_EDGE_NOISE | FEATURE_SLOPE | FEATURE_VARIATION | FEATURE_FAR | FEATURE_STATE | FEATURE_STATE_GLOW | FEATURE_STRESS;
    SetDetail( MaxBlendedLayers, true );
    SetMapArea( 0.0f, 0.0f, 1.0f, 1.0f );
    SetGroundKindCount( 1 );
    for ( UInt32 k=0; k<MaxGroundKinds; ++k )
        SetGroundKind( k, k, k );
    for ( UInt32 l=0; l<MaxLayers; ++l )
    {
        SetLayer( l, 12.0f, White );
        SetLayerSurface( l, 1.0f, 0.0f, 1.0f, 0.5f );
        SetLayerHeight( l, 1.0f, 0.0f );
    }
    SetBlending( 0.1f, 0.4f, 0.6f );
    SetProjectionLimit( 0.8f );
    SetVariation( 64.0f, 0.15f );
    SetFarLayer( 0.05f, 0.5f, 0.23f );
    SetWallLayers( 0, 1, 2, 0.45f, 0.7f );
    SetStrata( 1, 1.0f, 0.5f, 0.35f, 0.0f );
    for ( UInt32 s=0; s<MaxStrata; ++s )
        SetStratum( s, White, 0 != s % 2 );
    const Float32 burnt[ 3 ] = { 0.12f, 0.11f, 0.10f };
    const Float32 dust[ 3 ] = { 0.24f, 0.21f, 0.17f };
    const Float32 heat[ 3 ] = { 3.0f, 1.2f, 0.3f };
    const Float32 stress[ 3 ] = { 0.35f, 0.55f, 0.9f };
    SetBurnt( burnt, 0.95f );
    SetDust( dust, 0.95f );
    SetWet( 0.6f, 0.15f );
    SetHeat( heat, 0.5f );
    SetStress( stress, 2.0f, 2.0f, 0.15f, 0.02f, 0.8f );
    SetReflection( 0.5f, 1.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetDetail( UInt32 blendedLayers, bool hasTwoProjections )
{GUCEF_TRACE;

    const UInt32 most = KIND_WALL == m_kind ? 2 : (UInt32) MaxBlendedLayers;
    m_blendedLayers = blendedLayers < 1 ? 1 : ( blendedLayers > most ? most : blendedLayers );
    m_hasTwoProjections = hasTwoProjections;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetShortForm( void )
{GUCEF_TRACE;

    SetDetail( 1, false );
    m_features = FEATURE_STATE;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::EnableFeature( EFeature feature, bool isOn )
{GUCEF_TRACE;

    m_features = isOn ? m_features | feature : m_features & ~(UInt32) feature;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLayeredSurface::IsFeatureEnabled( EFeature feature ) const
{GUCEF_TRACE;

    return 0 != ( m_features & feature );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLayeredSurface::SetTexture( ETexture texture, Ogre::TextureGpu* gpuTexture )
{GUCEF_TRACE;

    const bool isPicture = texture <= TEXTURE_SURFACE || TEXTURE_VARIATION == texture;
    return texture < TEXTURE_COUNT && SetTextureOfSlot( Slots[ texture ], gpuTexture, isPicture ? SAMPLING_PICTURE : SAMPLING_MAP );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetGroundKindCount( UInt32 count )
{GUCEF_TRACE;

    m_kindCount = count < 1 ? 1 : ( count > MaxGroundKinds ? (UInt32) MaxGroundKinds : count );
    SetComponent( VALUE_BLENDING, 0, (Float32) m_kindCount );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetGroundKind( UInt32 kind, UInt32 layer, UInt32 steepLayer )
{GUCEF_TRACE;

    if ( kind >= MaxGroundKinds || layer >= MaxLayers || steepLayer >= MaxLayers )
        return;
    SetComponent( VALUE_KINDS + kind / 2, kind % 2 * 2, (Float32) layer );
    SetComponent( VALUE_KINDS + kind / 2, kind % 2 * 2 + 1, (Float32) steepLayer );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetLayer( UInt32 layer, Float32 width, const Float32 tint[ 3 ] )
{GUCEF_TRACE;

    if ( layer < MaxLayers )
        SetValue( VALUE_LAYERS + layer * 3, tint[ 0 ], tint[ 1 ], tint[ 2 ], width > 0.0f ? 1.0f / width : 1.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetLayerSurface( UInt32 layer, Float32 roughnessFactor, Float32 roughnessOffset, Float32 normalStrength, Float32 porosity, Float32 metalness, Float32 emission )
{GUCEF_TRACE;

    if ( layer >= MaxLayers )
        return;
    SetValue( VALUE_LAYERS + layer * 3 + 1, roughnessFactor, roughnessOffset, normalStrength, porosity );
    SetComponent( VALUE_LAYERS + layer * 3 + 2, 2, emission );
    SetComponent( VALUE_LAYERS + layer * 3 + 2, 3, metalness );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetLayerHeight( UInt32 layer, Float32 factor, Float32 offset )
{GUCEF_TRACE;

    if ( layer >= MaxLayers )
        return;
    SetComponent( VALUE_LAYERS + layer * 3 + 2, 0, factor );
    SetComponent( VALUE_LAYERS + layer * 3 + 2, 1, offset );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetBlending( Float32 band, Float32 heightShare, Float32 edgeNoise )
{GUCEF_TRACE;

    SetValue( VALUE_BLENDING, (Float32) m_kindCount, band > 0.001f ? band : 0.001f, edgeNoise, heightShare );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetProjectionLimit( Float32 normalY )
{GUCEF_TRACE;

    SetComponent( VALUE_DETAIL, 0, normalY );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetVariation( Float32 size, Float32 strength )
{GUCEF_TRACE;

    SetComponent( VALUE_DETAIL, 1, size > 0.0f ? 1.0f / size : 0.0f );
    SetComponent( VALUE_DETAIL, 2, strength );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetFarLayer( Float32 metresPerPixel, Float32 share, Float32 scale )
{GUCEF_TRACE;

    SetComponent( VALUE_FAR, 0, metresPerPixel > 1.0e-4f ? metresPerPixel : 1.0e-4f );
    SetComponent( VALUE_FAR, 1, share );
    SetComponent( VALUE_DETAIL, 3, scale );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetWallLayers( UInt32 first, UInt32 second, UInt32 cover, Float32 coverStart, Float32 coverEnd )
{GUCEF_TRACE;

    if ( first >= MaxLayers || second >= MaxLayers || cover >= MaxLayers )
        return;
    SetValue( VALUE_WALL, (Float32) first, (Float32) second, (Float32) cover, GetComponent( VALUE_WALL, 3 ) );
    SetComponent( VALUE_FAR, 2, coverStart );
    SetComponent( VALUE_FAR, 3, coverEnd > coverStart ? coverEnd : coverStart + 0.001f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetStrata( UInt32 count, Float32 height, Float32 waves, Float32 streaks, Float32 dust )
{GUCEF_TRACE;

    SetValue( VALUE_STRATA, (Float32) ( count < 1 ? 1 : ( count > MaxStrata ? (UInt32) MaxStrata : count ) ), waves, streaks, dust );
    SetComponent( VALUE_WALL, 3, height > 0.01f ? height : 0.01f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetStratum( UInt32 index, const Float32 colour[ 3 ], bool hasSecondLayer )
{GUCEF_TRACE;

    if ( index < MaxStrata )
        SetValue( VALUE_STRATUM + index, colour[ 0 ], colour[ 1 ], colour[ 2 ], hasSecondLayer ? 1.0f : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetBurnt( const Float32 colour[ 3 ], Float32 roughness )
{GUCEF_TRACE;

    SetValue( VALUE_BURNT, colour[ 0 ], colour[ 1 ], colour[ 2 ], roughness );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetDust( const Float32 colour[ 3 ], Float32 roughness )
{GUCEF_TRACE;

    SetValue( VALUE_DUST, colour[ 0 ], colour[ 1 ], colour[ 2 ], roughness );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetWet( Float32 darkness, Float32 roughness )
{GUCEF_TRACE;

    SetComponent( VALUE_HEAT, 3, darkness );
    SetComponent( VALUE_LOOK, 1, roughness );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetHeat( const Float32 light[ 3 ], Float32 around )
{GUCEF_TRACE;

    SetColour( VALUE_HEAT, light );
    SetComponent( VALUE_LOOK, 3, around );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetStress( const Float32 colour[ 3 ], Float32 light, Float32 size, Float32 speed, Float32 crackWidth, Float32 lift )
{GUCEF_TRACE;

    SetValue( VALUE_STRESS_COLOUR, colour[ 0 ], colour[ 1 ], colour[ 2 ], light );
    SetValue( VALUE_STRESS_SHAPE, size > 0.01f ? size : 0.01f, speed, crackWidth, lift );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::SetReflection( Float32 specular, Float32 occlusion )
{GUCEF_TRACE;

    SetComponent( VALUE_LOOK, 0, specular );
    SetComponent( VALUE_LOOK, 2, occlusion );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextLayeredSurface::GetUserValueIndex( void ) const
{GUCEF_TRACE;

    return VALUE_USER;
}

/*-------------------------------------------------------------------------*/

const char*
COgreNextLayeredSurface::GetUserTexturePiece( void ) const
{GUCEF_TRACE;

    return "GucefLayered_userTexture";
}

/*-------------------------------------------------------------------------*/

void
COgreNextLayeredSurface::AddProperties( COgreNextMaterialExtension& extension ) const
{GUCEF_TRACE;

    const UInt32 passes = COgreNextMaterialExtension::PASS_COLOUR;
    extension.SetProperty( "gucef_layered", m_kind, passes );
    extension.SetProperty( "gucef_layered_blend", (Int32) m_blendedLayers, passes );
    extension.SetProperty( "gucef_layered_projections", m_hasTwoProjections ? 2 : 1, passes );
    extension.SetProperty( "gucef_layered_types", (Int32) m_kindCount, passes );
    for ( UInt32 t=0; t<TEXTURE_COUNT; ++t )
    {
        const bool isOff = ( TEXTURE_STATE == t && !IsFeatureEnabled( FEATURE_STATE ) ) || ( TEXTURE_STRESS == t && !IsFeatureEnabled( FEATURE_STRESS ) ) ||
                           ( TEXTURE_VARIATION == t && !IsFeatureEnabled( FEATURE_VARIATION ) );
        if ( !isOff && GUCEF_NULL != GetTextureOfSlot( Slots[ t ] ) )
            extension.SetProperty( TextureProperties[ t ], 1, passes );
    }
    if ( IsSigned( GetTextureOfSlot( Slots[ TEXTURE_NORMAL ] ) ) )
        extension.SetProperty( "gucef_layered_normals_signed", 1, passes );
    if ( KIND_GROUND == m_kind && IsFeatureEnabled( FEATURE_EDGE_NOISE ) )
        extension.SetProperty( "gucef_layered_edge_noise", 1, passes );
    if ( KIND_GROUND == m_kind && IsFeatureEnabled( FEATURE_SLOPE ) )
        extension.SetProperty( "gucef_layered_slope", 1, passes );
    if ( IsFeatureEnabled( FEATURE_VARIATION ) )
        extension.SetProperty( "gucef_layered_variation", 1, passes );
    if ( IsFeatureEnabled( FEATURE_FAR ) )
        extension.SetProperty( "gucef_layered_far", 1, passes );
    if ( IsFeatureEnabled( FEATURE_HEX_TILING ) )
        extension.SetProperty( "gucef_layered_hex", 1, passes );
    if ( IsFeatureEnabled( FEATURE_STATE_GLOW ) )
        extension.SetProperty( "gucef_layered_glow", 1, passes );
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
