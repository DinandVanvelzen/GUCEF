/*
 *  gucefMATERIAL: the clouds of a sky on the CPU: their density and the share of the sun light that they let through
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

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATERIAL_CCLOUDFIELD_H
#include "gucefMATERIAL_CCloudField.h"
#define GUCEF_MATERIAL_CCLOUDFIELD_H
#endif /* GUCEF_MATERIAL_CCLOUDFIELD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SkyConstantNames[ CCloudField::SkyConstantCount ] = { "cloudLayer", "cloudShape", "cloudWind", "cloudAlbedo", "cloudCamera" };
const char* const ShadowConstantNames[ CCloudField::ShadowConstantCount ] = { "shadowLayer", "shadowShape", "shadowCamera", "shadowSun", "shadowMap", "shadowWind" };

/*-------------------------------------------------------------------------*/

void
Set( Float32 constant[ 4 ], Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    constant[ 0 ] = x;
    constant[ 1 ] = y;
    constant[ 2 ] = z;
    constant[ 3 ] = w;
}

/*-------------------------------------------------------------------------*/

/** The share of the layer height at a height fraction, as GUCEF_cloudHeightProfile of GucefCloud.glsl */
Float32
GetHeightProfile( Float32 fraction )
{GUCEF_TRACE;

    return MATH::Clamp01< Float32 >( fraction / 0.1f ) * MATH::Clamp01< Float32 >( ( 1.0f - fraction ) / 0.3f );
}

/*-------------------------------------------------------------------------*/

Float32
GetScale( const CCloudField::TCloudLayer& clouds )
{GUCEF_TRACE;

    return clouds.shapeScale > 0.01f ? clouds.shapeScale : 0.01f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CCloudField::CloudSeed;
const Float32 CCloudField::ShapeTile = 16000.0f;
const Float32 CCloudField::DetailTile = 1500.0f;
const Float32 CCloudField::Extinction = 0.04f;
const Float32 CCloudField::MaxDistance = 60000.0f;
const Float32 CCloudField::ForwardAnisotropy = 0.8f;
const UInt32 CCloudField::SkyConstantCount;
const UInt32 CCloudField::ShadowConstantCount;

/*-------------------------------------------------------------------------*/

CCloudField::CCloudField( void )
    : m_clouds()
    , m_groundSphereRadius( 6360000.0f )
    , m_time( 0.0f )
    , m_shapeTexels( GUCEF_NULL )
{GUCEF_TRACE;

    m_cameraPosition[ 0 ] = m_cameraPosition[ 1 ] = m_cameraPosition[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CCloudField::~CCloudField()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCloudField::GetVolumeTexels( const CCloudNoise::TByteVector*& shape, const CCloudNoise::TByteVector*& detail, CORE::CString& problem )
{GUCEF_TRACE;

    static MT::CMutex lock;
    static CCloudNoise::TByteVector shapeTexels;
    static CCloudNoise::TByteVector detailTexels;
    MT::CScopeMutex scope( lock );
    if ( shapeTexels.empty() || detailTexels.empty() )
    {
        if ( !CCloudNoise::GenerateShapeVolume( CloudSeed, CCloudNoise::DefaultShapeSize, shapeTexels, problem ) ||
             !CCloudNoise::GenerateDetailVolume( CloudSeed, CCloudNoise::DefaultDetailSize, detailTexels, problem ) )
        {
            shapeTexels.clear();
            detailTexels.clear();
            return false;
        }
    }
    shape = &shapeTexels;
    detail = &detailTexels;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCloudField::SetClouds( const TCloudLayer& clouds, Float32 groundSphereRadius, CORE::CString& problem )
{GUCEF_TRACE;

    if ( CSceneLookDefinition::CLOUDS_NONE != clouds.kind && GUCEF_NULL == m_shapeTexels )
    {
        const CCloudNoise::TByteVector* shape = GUCEF_NULL;
        const CCloudNoise::TByteVector* detail = GUCEF_NULL;
        if ( !GetVolumeTexels( shape, detail, problem ) )
            return false;
        m_shapeTexels = shape;
    }
    m_clouds = clouds;
    m_groundSphereRadius = groundSphereRadius;
    return true;
}

/*-------------------------------------------------------------------------*/

const CCloudField::TCloudLayer&
CCloudField::GetClouds( void ) const
{GUCEF_TRACE;

    return m_clouds;
}

/*-------------------------------------------------------------------------*/

bool
CCloudField::HasClouds( void ) const
{GUCEF_TRACE;

    return CSceneLookDefinition::CLOUDS_NONE != m_clouds.kind && GUCEF_NULL != m_shapeTexels;
}

/*-------------------------------------------------------------------------*/

void
CCloudField::SetTime( Float32 seconds )
{GUCEF_TRACE;

    m_time = seconds;
}

/*-------------------------------------------------------------------------*/

void
CCloudField::SetCameraPosition( const Float32 position[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_cameraPosition[ i ] = position[ i ];
}

/*-------------------------------------------------------------------------*/

void
CCloudField::GetCameraPosition( Float32 position[ 3 ] ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        position[ i ] = m_cameraPosition[ i ];
}

/*-------------------------------------------------------------------------*/

void
CCloudField::GetWindOffset( Float32 offset[ 2 ] ) const
{GUCEF_TRACE;

    offset[ 0 ] = m_clouds.windDirection[ 0 ] * m_clouds.windSpeed * m_time;
    offset[ 1 ] = m_clouds.windDirection[ 1 ] * m_clouds.windSpeed * m_time;
}

/*-------------------------------------------------------------------------*/

void
CCloudField::SampleShape( Float32 u, Float32 v, Float32 w, Float32 rgba[ 4 ] ) const
{GUCEF_TRACE;

    const Int32 size = (Int32) CCloudNoise::DefaultShapeSize;
    // texel centres at ( i + 0.5 ) / size, as the GPU filters
    const Float32 coordinates[ 3 ] = { u * size - 0.5f, v * size - 0.5f, w * size - 0.5f };
    Int32 low[ 3 ];
    Float32 fraction[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float32 base = floorf( coordinates[ a ] );
        fraction[ a ] = coordinates[ a ] - base;
        low[ a ] = (Int32) base;
    }
    for ( UInt32 c=0; c<4; ++c )
        rgba[ c ] = 0.0f;
    for ( UInt32 corner=0; corner<8; ++corner )
    {
        Float32 weight = 1.0f;
        Int32 index[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            const Int32 high = ( corner >> a ) & 1;
            weight *= high ? fraction[ a ] : 1.0f - fraction[ a ];
            index[ a ] = ( ( low[ a ] + high ) % size + size ) % size;
        }
        const UInt8* texel = &(*m_shapeTexels)[ ( ( index[ 2 ] * size + index[ 1 ] ) * size + index[ 0 ] ) * 4 ];
        for ( UInt32 c=0; c<4; ++c )
            rgba[ c ] += weight * texel[ c ] / 255.0f;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CCloudField::GetDensity( const Float32 position[ 3 ] ) const
{GUCEF_TRACE;

    if ( !HasClouds() || m_clouds.coverage <= 0.0f )
        return 0.0f;

    // the height above the ground sphere surface below the camera, as the shader measures it from the ground sphere centre
    const Float64 groundRadius = m_groundSphereRadius;
    const Float64 dx = position[ 0 ] - m_cameraPosition[ 0 ];
    const Float64 dz = position[ 2 ] - m_cameraPosition[ 2 ];
    const Float64 up = groundRadius + ( m_cameraPosition[ 1 ] > 1.0f ? m_cameraPosition[ 1 ] : 1.0f ) + ( position[ 1 ] - m_cameraPosition[ 1 ] );
    const Float64 height = sqrt( dx * dx + dz * dz + up * up ) - groundRadius;
    const Float32 fraction = CSceneLookDefinition::CLOUDS_LAYER2D == m_clouds.kind ? 0.5f :
                             (Float32) ( ( height - m_clouds.bottomAltitude ) / ( m_clouds.thickness > 1.0f ? m_clouds.thickness : 1.0f ) );

    Float32 wind[ 2 ];
    GetWindOffset( wind );
    const Float32 tile = ShapeTile / GetScale( m_clouds );
    Float32 shape[ 4 ];
    SampleShape( ( position[ 0 ] + wind[ 0 ] ) / tile, position[ 1 ] / tile, ( position[ 2 ] + wind[ 1 ] ) / tile, shape );
    const Float32 worley = shape[ 1 ] * 0.625f + shape[ 2 ] * 0.25f + shape[ 3 ] * 0.125f;
    const Float32 low = worley - 1.0f;
    const Float32 base = MATH::Clamp01< Float32 >( ( shape[ 0 ] - low ) / ( 1.0f - low > 1.0e-5f ? 1.0f - low : 1.0e-5f ) );
    return MATH::Clamp01< Float32 >( base * GetHeightProfile( fraction ) + 2.0f * m_clouds.coverage - 1.0f );
}

/*-------------------------------------------------------------------------*/

Float32
CCloudField::GetTransmittance( const Float32 position[ 3 ], const Float32 sunDirection[ 3 ] ) const
{GUCEF_TRACE;

    if ( !HasClouds() || m_clouds.coverage <= 0.0f || sunDirection[ 1 ] <= 0.0f )
        return 1.0f;

    if ( CSceneLookDefinition::CLOUDS_LAYER2D == m_clouds.kind )
    {
        // the 2D layer hides its cover of the sun where the ray meets it
        const Float32 distance = ( m_clouds.bottomAltitude - position[ 1 ] ) / sunDirection[ 1 ];
        if ( distance <= 0.0f )
            return 1.0f;
        const Float32 point[ 3 ] = { position[ 0 ] + sunDirection[ 0 ] * distance, m_clouds.bottomAltitude, position[ 2 ] + sunDirection[ 2 ] * distance };
        return 1.0f - GetDensity( point ) * MATH::Clamp01< Float32 >( m_clouds.opacity );
    }

    // the part of the ray between the bottom and the top of the layer, the ground sphere taken flat over that distance
    const Float32 bottom = m_clouds.bottomAltitude > position[ 1 ] ? m_clouds.bottomAltitude : position[ 1 ];
    const Float32 top = m_clouds.bottomAltitude + m_clouds.thickness;
    if ( top <= bottom )
        return 1.0f;
    const Float32 start = ( bottom - position[ 1 ] ) / sunDirection[ 1 ];
    const Float32 end = ( top - position[ 1 ] ) / sunDirection[ 1 ];
    const UInt32 steps = 64;
    const Float32 stepLength = ( end - start ) / (Float32) steps;
    Float64 depth = 0.0;
    for ( UInt32 i=0; i<steps; ++i )
    {
        const Float32 t = start + ( (Float32) i + 0.5f ) * stepLength;
        const Float32 point[ 3 ] = { position[ 0 ] + sunDirection[ 0 ] * t, position[ 1 ] + sunDirection[ 1 ] * t, position[ 2 ] + sunDirection[ 2 ] * t };
        depth += GetDensity( point ) * Extinction * m_clouds.density * stepLength;
    }
    return (Float32) exp( -depth );
}

/*-------------------------------------------------------------------------*/

const char*
CCloudField::GetSkyConstantName( UInt32 index )
{GUCEF_TRACE;

    return index < SkyConstantCount ? SkyConstantNames[ index ] : "";
}

/*-------------------------------------------------------------------------*/

void
CCloudField::GetSkyConstants( Float32 constants[ SkyConstantCount ][ 4 ] ) const
{GUCEF_TRACE;

    const bool hasClouds = HasClouds();
    const Float32 scale = GetScale( m_clouds );
    Float32 wind[ 2 ];
    GetWindOffset( wind );
    Set( constants[ 0 ], hasClouds ? (Float32) m_clouds.kind : 0.0f, 0.001f * m_clouds.bottomAltitude, 0.001f * m_clouds.thickness, hasClouds ? MATH::Clamp01< Float32 >( m_clouds.coverage ) : 0.0f );
    Set( constants[ 1 ], 1000.0f * Extinction * m_clouds.density, 0.001f * ShapeTile / scale, MATH::Clamp01< Float32 >( m_clouds.erosion ), MATH::Clamp01< Float32 >( m_clouds.opacity ) );
    Set( constants[ 2 ], 0.001f * ( m_cameraPosition[ 0 ] + wind[ 0 ] ), 0.001f * ( m_cameraPosition[ 2 ] + wind[ 1 ] ), 0.001f * DetailTile / scale, 0.001f * MaxDistance );
    Set( constants[ 3 ], m_clouds.albedo[ 0 ], m_clouds.albedo[ 1 ], m_clouds.albedo[ 2 ], ForwardAnisotropy );
    Set( constants[ 4 ], 0.001f * m_cameraPosition[ 1 ], 0.001f * m_groundSphereRadius, 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

const char*
CCloudField::GetShadowConstantName( UInt32 index )
{GUCEF_TRACE;

    return index < ShadowConstantCount ? ShadowConstantNames[ index ] : "";
}

/*-------------------------------------------------------------------------*/

void
CCloudField::GetShadowConstants( const Float32 sunDirection[ 3 ], const Float32 centre[ 2 ], Float32 extent, UInt32 size, Float32 constants[ ShadowConstantCount ][ 4 ] ) const
{GUCEF_TRACE;

    const Float32* camera = m_cameraPosition;
    Float32 wind[ 2 ];
    GetWindOffset( wind );
    Set( constants[ 0 ], (Float32) m_clouds.kind, m_clouds.bottomAltitude, m_clouds.thickness, m_clouds.coverage );
    Set( constants[ 1 ], Extinction * m_clouds.density, ShapeTile / GetScale( m_clouds ), m_clouds.opacity, 0.0f );
    Set( constants[ 2 ], camera[ 0 ], camera[ 1 ] > 1.0f ? camera[ 1 ] : 1.0f, camera[ 2 ], m_groundSphereRadius );
    Set( constants[ 3 ], sunDirection[ 0 ], sunDirection[ 1 ], sunDirection[ 2 ], camera[ 1 ] );
    Set( constants[ 4 ], centre[ 0 ], centre[ 1 ], extent, (Float32) size );
    Set( constants[ 5 ], wind[ 0 ], wind[ 1 ], 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CCloudField::GetShadowCentre( const Float32 sunDirection[ 3 ], Float32 centre[ 2 ] ) const
{GUCEF_TRACE;

    const Float32 rise = m_clouds.bottomAltitude - m_cameraPosition[ 1 ];
    centre[ 0 ] = m_cameraPosition[ 0 ] + sunDirection[ 0 ] / sunDirection[ 1 ] * rise;
    centre[ 1 ] = m_cameraPosition[ 2 ] + sunDirection[ 2 ] / sunDirection[ 1 ] * rise;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
