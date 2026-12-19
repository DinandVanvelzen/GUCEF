/*
 *  pluginglueOGRENEXT: the light of a sky on the materials of a pass, from a picture of the sky in a cube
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
#include "OgreAsyncTextureTicket.h"
#include "OgreBitwise.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgrePass.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreTechnique.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"
#include "OgreTextureUnitState.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#include "pluginglueOGRENEXT_COgreNextSky.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H
#include "pluginglueOGRENEXT_COgreNextSkyLight.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H ? */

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextSkyLight::SkyLightProperty = "gucef_sky_light";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const CubeTextureName = "gucefSkyCube";
const UInt32 PassVectorCount = 8;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSkyLight::COgreNextSkyLight( void )
    : COgreNextHlmsPassFeature( Order )
    , m_sky( GUCEF_NULL )
    , m_name()
    , m_source( GUCEF_NULL )
    , m_cube( GUCEF_NULL )
    , m_skyMaterial()
    , m_prefilter()
    , m_passes()
    , m_ticket( GUCEF_NULL )
    , m_isDownloading( false )
    , m_samplerblock( GUCEF_NULL )
    , m_harmonics()
    , m_reflectionFactor( 1.0f )
    , m_secondsSinceCapture( 0.0f )
    , m_isInvalid( true )
    , m_captureCount( 0 )
    , m_isActive( true )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        m_diffuseFactor[ i ] = 1.0f;
        m_sunDirection[ i ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

COgreNextSkyLight::~COgreNextSkyLight()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSkyLight::GetLevelRoughness( UInt32 level )
{GUCEF_TRACE;

    // the inverse of level = ( CubeLevels - 1 ) r ( 2 - r )
    return 1.0f - sqrtf( 1.0f - (Float32) level / (Float32) ( CubeLevels - 1 ) );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkyLight::Create( Ogre::SceneManager* sceneManager, const COgreNextSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    static UInt32 counter = 0;
    m_name = "GucefSkyLightNext" + CORE::ToString( ++counter );
    m_sky = &sky;
    m_captureCount = 0;
    m_isInvalid = true;
    m_harmonics.SetZero();
    try
    {
        static const char* const textureNames[ 1 ] = { "sourceCube" };
        m_source = COgreNextQuadTargets::MakeTexture( m_name + "/Source", Ogre::TextureTypes::TypeCube, CubeSize, CubeSize, 1, Ogre::PFG_RGBA16_FLOAT );
        m_cube = COgreNextQuadTargets::MakeTexture( m_name + "/Cube", Ogre::TextureTypes::TypeCube, CubeSize, CubeSize, CubeLevels, Ogre::PFG_RGBA16_FLOAT );
        m_skyMaterial = sky.MakeCubeMaterial( m_name + "/Sky", problem );
        if ( m_skyMaterial )
            m_prefilter = COgreNextQuadPass::MakeMaterial( m_name + "/Prefilter", "GucefSkyPrefilter", textureNames, 1, CORE::CString::Empty, "GucefBloom", problem );
        if ( m_prefilter )
        {
            m_prefilter->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( 0 )->setTexture( m_source );
            const COgreNextSky::TSky& look = sky.GetSky();
            COgreNextQuadPass::GetParameters( m_prefilter )->setNamedConstant( "lowerHemisphere", Ogre::Vector4( look.lowerHemisphereColour[ 0 ], look.lowerHemisphereColour[ 1 ], look.lowerHemisphereColour[ 2 ],
                                                                                                                 look.lowerHemisphereBlack ? 1.0f : 0.0f ) );
            for ( UInt32 face=0; face<6; ++face )
                m_passes.Add( m_skyMaterial, m_source, face, 0, Ogre::Vector4( (Ogre::Real) face, (Ogre::Real) CubeSize, 0.0f, 0.0f ) );
            for ( UInt32 level=0; level<CubeLevels; ++level )
            {
                const Float32 roughness = GetLevelRoughness( level );
                for ( UInt32 face=0; face<6; ++face )
                    m_passes.Add( m_prefilter, m_cube, face, level, Ogre::Vector4( (Ogre::Real) face, (Ogre::Real) ( CubeSize >> level ), roughness * roughness, (Ogre::Real) PrefilterSamples ) );
            }
            Ogre::HlmsSamplerblock samplerblock;
            samplerblock.setFiltering( Ogre::TFO_TRILINEAR );
            samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
            m_samplerblock = Ogre::Root::getSingleton().getHlmsManager()->getSamplerblock( samplerblock );
            m_ticket = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createAsyncTextureTicket( CubeSize, CubeSize, 6, Ogre::TextureTypes::TypeCube, Ogre::PFG_RGBA16_FLOAT );
            if ( m_passes.Create( sceneManager, problem ) )
                return true;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::Destroy( void )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    m_passes.Destroy();
    m_skyMaterial.reset();
    m_prefilter.reset();
    COgreNextQuadPass::RemoveMaterial( m_name + "/Sky" );
    COgreNextQuadPass::RemoveMaterial( m_name + "/Prefilter" );
    if ( GUCEF_NULL != m_ticket )
        Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyAsyncTextureTicket( m_ticket );
    m_ticket = GUCEF_NULL;
    m_isDownloading = false;
    COgreNextQuadTargets::RemoveTexture( m_cube );
    COgreNextQuadTargets::RemoveTexture( m_source );
    if ( GUCEF_NULL != m_samplerblock )
        Ogre::Root::getSingleton().getHlmsManager()->destroySamplerblock( m_samplerblock );
    m_samplerblock = GUCEF_NULL;
    m_sky = GUCEF_NULL;
    m_captureCount = 0;
    m_name.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkyLight::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::Invalidate( void )
{GUCEF_TRACE;

    m_isInvalid = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkyLight::Update( const Float32 sunDirection[ 3 ], Float32 deltaSeconds, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsCreated() )
    {
        problem = "the sky light is not created";
        return false;
    }
    try
    {
        if ( m_isDownloading && m_ticket->queryIsTransferDone() )
            ReadHarmonics();
        m_secondsSinceCapture += deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
        const COgreNextSky::TSky& look = m_sky->GetSky();
        const Float32 cosine = sunDirection[ 0 ] * m_sunDirection[ 0 ] + sunDirection[ 1 ] * m_sunDirection[ 1 ] + sunDirection[ 2 ] * m_sunDirection[ 2 ];
        const bool isSame = sunDirection[ 0 ] == m_sunDirection[ 0 ] && sunDirection[ 1 ] == m_sunDirection[ 1 ] && sunDirection[ 2 ] == m_sunDirection[ 2 ];
        const bool hasMoved = !isSame && ( !( look.skyLightRecaptureAngle > 0.0f ) || cosine < cosf( look.skyLightRecaptureAngle ) );
        const bool isOld = look.skyLightRecaptureInterval > 0.0f && m_secondsSinceCapture >= look.skyLightRecaptureInterval;
        // the picture before is read first
        if ( m_isDownloading || !( m_isInvalid || hasMoved || isOld ) )
            return true;

        m_sky->UpdateCubeMaterial( m_skyMaterial );
        if ( !m_passes.Draw( problem ) )
            return false;
        const bool isFirst = 0 == m_captureCount;
        m_ticket->download( m_source, 0, !isFirst );
        m_isDownloading = true;
        if ( isFirst )
            ReadHarmonics();
        for ( UInt32 i=0; i<3; ++i )
            m_sunDirection[ i ] = sunDirection[ i ];
        m_secondsSinceCapture = 0.0f;
        m_isInvalid = false;
        ++m_captureCount;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::GetTexelDirection( UInt32 face, UInt32 column, UInt32 row, UInt32 size, Float32 direction[ 3 ] )
{GUCEF_TRACE;

    // as GUCEF_cubeDirection() of GucefCubeFace.any
    const Float32 a = 2.0f * ( (Float32) column + 0.5f ) / (Float32) size - 1.0f;
    const Float32 b = 1.0f - 2.0f * ( (Float32) row + 0.5f ) / (Float32) size;
    const Float32 faces[ 6 ][ 3 ] = { { 1.0f, b, -a }, { -1.0f, b, a }, { a, 1.0f, -b }, { a, -1.0f, b }, { a, b, 1.0f }, { -a, b, -1.0f } };
    const Float32 length = sqrtf( a * a + b * b + 1.0f );
    for ( UInt32 i=0; i<3; ++i )
        direction[ i ] = faces[ face < 6 ? face : 5 ][ i ] / length;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::ReadHarmonics( void )
{GUCEF_TRACE;

    const COgreNextSky::TSky& look = m_sky->GetSky();
    MATH::CSphericalHarmonicsL2 harmonics;
    Float32 total = 0.0f;
    for ( UInt32 face=0; face<6; ++face )
    {
        const Ogre::TextureBox box = m_ticket->map( face );
        for ( UInt32 row=0; row<CubeSize; ++row )
        {
            const UInt16* texel = static_cast< const UInt16* >( box.at( 0, row, 0 ) );
            for ( UInt32 column=0; column<CubeSize; ++column, texel+=4 )
            {
                Float32 direction[ 3 ];
                GetTexelDirection( face, column, row, CubeSize, direction );
                // the solid angle of a texel falls with the cube of the length of its direction, which is one over the largest part of the unit vector
                const Float32 x = fabsf( direction[ 0 ] ), y = fabsf( direction[ 1 ] ), z = fabsf( direction[ 2 ] );
                const Float32 largest = x > y ? ( x > z ? x : z ) : ( y > z ? y : z );
                const Float32 solidAngle = largest * largest * largest * 4.0f / (Float32) ( CubeSize * CubeSize );
                const bool isBelow = look.lowerHemisphereBlack && direction[ 1 ] < 0.0f;
                harmonics.AddRadiance( direction[ 0 ], direction[ 1 ], direction[ 2 ], isBelow ? look.lowerHemisphereColour[ 0 ] : Ogre::Bitwise::halfToFloat( texel[ 0 ] ),
                                       isBelow ? look.lowerHemisphereColour[ 1 ] : Ogre::Bitwise::halfToFloat( texel[ 1 ] ), isBelow ? look.lowerHemisphereColour[ 2 ] : Ogre::Bitwise::halfToFloat( texel[ 2 ] ), solidAngle );
                total += solidAngle;
            }
        }
        m_ticket->unmap();
    }
    harmonics.Scale( 4.0f * Ogre::Math::PI / total );
    m_harmonics = harmonics;
    m_isDownloading = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::SetIntensity( const Float32 diffuse[ 3 ], Float32 reflection )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_diffuseFactor[ i ] = diffuse[ i ];
    m_reflectionFactor = reflection;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkyLight::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive && 0 < m_captureCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkyLight::GetCaptureCount( void ) const
{GUCEF_TRACE;

    return m_captureCount;
}

/*-------------------------------------------------------------------------*/

const MATH::CSphericalHarmonicsL2&
COgreNextSkyLight::GetHarmonics( void ) const
{GUCEF_TRACE;

    return m_harmonics;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextSkyLight::GetSourceCube( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextSkyLight::GetPrefilteredCube( void ) const
{GUCEF_TRACE;

    return m_cube;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || !IsActive() )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( SkyLightProperty, 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkyLight::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    return 0 != Ogre::Hlms::getProperty( properties, SkyLightProperty ) ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    if ( 0 != Ogre::Hlms::getProperty( properties, SkyLightProperty ) )
        hlms._setTextureReg( Ogre::PixelShader, CubeTextureName, firstSlot );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot, m_cube, m_samplerblock );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkyLight::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || !IsActive() ? 0 : PassVectorCount * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyLight::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    Float32 constants[ 7 ][ 4 ];
    m_harmonics.GetIrradiancePolynomial( constants );
    for ( UInt32 i=0; i<6; ++i )
    {
        for ( UInt32 c=0; c<4; ++c )
            data[ i * 4 + c ] = constants[ i ][ c ] * m_diffuseFactor[ i % 3 ];
    }
    for ( UInt32 c=0; c<3; ++c )
        data[ 24 + c ] = constants[ 6 ][ c ] * m_diffuseFactor[ c ];
    data[ 27 ] = 0.0f;
    data[ 28 ] = m_reflectionFactor;
    data[ 29 ] = (Float32) ( CubeLevels - 1 );
    data[ 30 ] = data[ 31 ] = 0.0f;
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
