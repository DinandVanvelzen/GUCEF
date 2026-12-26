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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H
#include "pluginglueOGRENEXT_COgreNextFlowSurface.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTFLOWSURFACE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

namespace {

// the places of the values, see GucefFlowSurface_piece_all.any
enum EValue
{
    VALUE_PATTERN = 1,
    VALUE_SHALLOW = 2,
    VALUE_DEEP = 3,
    VALUE_DEPTH = 4,
    VALUE_FOAM = 5,
    VALUE_SPEEDS = 6,
    VALUE_CRUST = 7,
    VALUE_GLOW = 8,
    VALUE_SHAPE = 9,
    VALUE_USER = 10,
    VALUE_COUNT = VALUE_USER + COgreNextSurfaceMaterial::UserValueCount
};

const Ogre::PbsTextureTypes Slots[ COgreNextFlowSurface::TEXTURE_COUNT ] = { Ogre::PBSM_DETAIL2, Ogre::PBSM_DETAIL0, Ogre::PBSM_DIFFUSE };

}

/*-------------------------------------------------------------------------*/

COgreNextFlowSurface::COgreNextFlowSurface( void )
    : COgreNextSurfaceMaterial( "GucefFlow_code" )
    , m_kind( KIND_LIQUID )
    , m_features( 0 )
    , m_streakPlaces( 7 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextFlowSurface::~COgreNextFlowSurface()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextFlowSurface::Create( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, EKind kind, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CreateValues( hlms, datablock, VALUE_COUNT, problem ) )
        return false;
    for ( UInt32 t=0; t<TEXTURE_COUNT; ++t )
        SetTexture( (ETexture) t, GUCEF_NULL );
    m_kind = kind;
    m_features = FEATURE_FOAM;
    datablock.setTransparency( 1.0f, KIND_LIQUID == kind ? Ogre::HlmsPbsDatablock::Fade : Ogre::HlmsPbsDatablock::None );
    const Float32 shallow[ 3 ] = { 0.10f, 0.22f, 0.20f };
    const Float32 deep[ 3 ] = { 0.01f, 0.05f, 0.08f };
    const Float32 foam[ 3 ] = { 0.75f, 0.80f, 0.80f };
    const Float32 crust[ 3 ] = { 0.045f, 0.040f, 0.038f };
    const Float32 glow[ 3 ] = { 2.5f, 1.0f, 0.25f };
    SetMapArea( 0.0f, 0.0f, 1.0f, 1.0f );
    SetPattern( 2.0f, 0.25f, 1.0f, 2.2f );
    SetSpeeds( 0.3f, 1.0f );
    SetFallSpeed( 4.0f );
    SetLiquidColours( shallow, 0.45f, deep, 0.92f );
    SetDepth( 4.0f, 0.8f );
    SetFoam( foam, 1.0f, 0.2f );
    SetRipples( 3.0f, 0.35f );
    SetCrust( crust, 0.9f, 2.5f );
    SetGlow( glow, 0.05f );
    SetReflection( 0.12f, 0.5f, 1.33f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::EnableFeature( EFeature feature, bool isOn )
{GUCEF_TRACE;

    m_features = isOn ? m_features | feature : m_features & ~(UInt32) feature;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextFlowSurface::IsFeatureEnabled( EFeature feature ) const
{GUCEF_TRACE;

    return 0 != ( m_features & feature );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextFlowSurface::SetTexture( ETexture texture, Ogre::TextureGpu* gpuTexture )
{GUCEF_TRACE;

    return texture < TEXTURE_COUNT && SetTextureOfSlot( Slots[ texture ], gpuTexture, TEXTURE_FLOW == texture ? SAMPLING_MAP : SAMPLING_PICTURE );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetStreakQuality( UInt32 places )
{GUCEF_TRACE;

    m_streakPlaces = places < 3 ? 3 : ( places > 9 ? 9 : places );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetPattern( Float32 cycleSeconds, Float32 width, Float32 lengthPerSpeed, Float32 contrast )
{GUCEF_TRACE;

    SetValue( VALUE_PATTERN, cycleSeconds > 0.01f ? cycleSeconds : 0.01f, width > 0.001f ? width : 0.001f, lengthPerSpeed, contrast );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetSpeeds( Float32 smooth, Float32 white )
{GUCEF_TRACE;

    SetComponent( VALUE_SPEEDS, 0, smooth );
    SetComponent( VALUE_SPEEDS, 1, white );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetFallSpeed( Float32 speed )
{GUCEF_TRACE;

    SetComponent( VALUE_SHAPE, 2, speed );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetLiquidColours( const Float32 shallow[ 3 ], Float32 shallowOpacity, const Float32 deep[ 3 ], Float32 deepOpacity )
{GUCEF_TRACE;

    SetValue( VALUE_SHALLOW, shallow[ 0 ], shallow[ 1 ], shallow[ 2 ], shallowOpacity );
    SetValue( VALUE_DEEP, deep[ 0 ], deep[ 1 ], deep[ 2 ], deepOpacity );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetDepth( Float32 range, Float32 shallowLimit )
{GUCEF_TRACE;

    SetComponent( VALUE_DEPTH, 0, range );
    SetComponent( VALUE_DEPTH, 1, shallowLimit > 0.001f ? shallowLimit : 0.001f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetFoam( const Float32 colour[ 3 ], Float32 strength, Float32 width )
{GUCEF_TRACE;

    SetValue( VALUE_FOAM, colour[ 0 ], colour[ 1 ], colour[ 2 ], strength );
    SetComponent( VALUE_DEPTH, 2, width );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetRipples( Float32 size, Float32 strength )
{GUCEF_TRACE;

    SetComponent( VALUE_SPEEDS, 2, strength );
    SetComponent( VALUE_SPEEDS, 3, size > 0.0f ? 1.0f / size : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetCrust( const Float32 colour[ 3 ], Float32 roughness, Float32 plateSize )
{GUCEF_TRACE;

    SetValue( VALUE_CRUST, colour[ 0 ], colour[ 1 ], colour[ 2 ], roughness );
    SetComponent( VALUE_SHAPE, 0, plateSize > 0.0f ? 1.0f / plateSize : 1.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetGlow( const Float32 light[ 3 ], Float32 open )
{GUCEF_TRACE;

    SetValue( VALUE_GLOW, light[ 0 ], light[ 1 ], light[ 2 ], open );
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::SetReflection( Float32 roughness, Float32 specular, Float32 refraction )
{GUCEF_TRACE;

    SetComponent( VALUE_DEPTH, 3, roughness );
    SetComponent( VALUE_SHAPE, 1, specular );
    SetComponent( VALUE_SHAPE, 3, refraction );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextFlowSurface::GetUserValueIndex( void ) const
{GUCEF_TRACE;

    return VALUE_USER;
}

/*-------------------------------------------------------------------------*/

const char*
COgreNextFlowSurface::GetUserTexturePiece( void ) const
{GUCEF_TRACE;

    return "GucefFlow_userTexture";
}

/*-------------------------------------------------------------------------*/

void
COgreNextFlowSurface::AddProperties( COgreNextMaterialExtension& extension ) const
{GUCEF_TRACE;

    const UInt32 passes = COgreNextMaterialExtension::PASS_COLOUR;
    extension.SetProperty( "gucef_flow", m_kind, passes );
    extension.SetProperty( "gucef_flow_taps", (Int32) m_streakPlaces, passes );
    if ( GUCEF_NULL != GetTextureOfSlot( Slots[ TEXTURE_FLOW ] ) )
    {
        extension.SetProperty( "gucef_flow_map", 1, passes );
        if ( IsFeatureEnabled( FEATURE_TEMPERATURE ) )
            extension.SetProperty( "gucef_flow_temperature", 1, passes );
    }
    if ( KIND_CRUST == m_kind )
    {
        if ( GUCEF_NULL != GetTextureOfSlot( Slots[ TEXTURE_COLOUR ] ) )
            extension.SetProperty( "gucef_flow_colour", 1, passes );
        return;
    }
    extension.SetProperty( "gucef_graph_alpha", 1, passes );
    if ( GUCEF_NULL != GetTextureOfSlot( Slots[ TEXTURE_NORMAL ] ) )
    {
        extension.SetProperty( "gucef_flow_normals", 1, passes );
        if ( IsSigned( GetTextureOfSlot( Slots[ TEXTURE_NORMAL ] ) ) )
            extension.SetProperty( "gucef_flow_normals_signed", 1, passes );
    }
    if ( IsFeatureEnabled( FEATURE_FOAM ) )
        extension.SetProperty( "gucef_flow_foam", 1, passes );
    if ( IsFeatureEnabled( FEATURE_REFRACTION ) || IsFeatureEnabled( FEATURE_SCENE_DEPTH ) )
    {
        extension.SetProperty( "hlms_vpos", 1, passes );
        extension.SetProperty( "gucef_graph_ps_screen", 1, passes );
        extension.SetProperty( "gucef_graph_reads_scene", 1, passes );
    }
    if ( IsFeatureEnabled( FEATURE_REFRACTION ) )
        extension.SetProperty( "gucef_graph_refraction", 1, passes );
    if ( IsFeatureEnabled( FEATURE_SCENE_DEPTH ) )
        extension.SetProperty( "gucef_flow_scene_depth", 1, passes );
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
