/*
 *  pluginglueOGRE: captures the sky into a cube texture, prefilters it for reflections and computes the spherical harmonics ambient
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

#include "OgreDepthBuffer.h"
#include "OgreException.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreRenderTexture.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreTextureUnitState.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_CTSPHERICALHARMONICS_H
#include "gucefMATH_CTSphericalHarmonics.h"
#define GUCEF_MATH_CTSPHERICALHARMONICS_H
#endif /* GUCEF_MATH_CTSPHERICALHARMONICS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#include "pluginglueOGRE_CSkyLightCapture.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H ? */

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

const char* const PrefilterMaterialName = "GucefSky/Prefilter";

/**
 *  Per face of an OpenGL cube map (+X, -X, +Y, -Y, +Z, -Z) the texel space direction r = a A + b B + M of the face
 *  coordinates a = 2 s - 1 (s the texture coordinate along the row) and b = 1 - 2 t (t the texture coordinate across the
 *  rows): the columns A, B and M, from the selection table of the OpenGL specification (sc, tc over the major axis).
 */
const Float32 FaceColumns[ 6 ][ 3 ][ 3 ] =
{
    { {  0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f,  0.0f }, {  1.0f,  0.0f,  0.0f } },
    { {  0.0f, 0.0f,  1.0f }, { 0.0f, 1.0f,  0.0f }, { -1.0f,  0.0f,  0.0f } },
    { {  1.0f, 0.0f,  0.0f }, { 0.0f, 0.0f, -1.0f }, {  0.0f,  1.0f,  0.0f } },
    { {  1.0f, 0.0f,  0.0f }, { 0.0f, 0.0f,  1.0f }, {  0.0f, -1.0f,  0.0f } },
    { {  1.0f, 0.0f,  0.0f }, { 0.0f, 1.0f,  0.0f }, {  0.0f,  0.0f,  1.0f } },
    { { -1.0f, 0.0f,  0.0f }, { 0.0f, 1.0f,  0.0f }, {  0.0f,  0.0f, -1.0f } }
};

/*-------------------------------------------------------------------------*/

/**
 *  The view matrix whose inverse turns the view space point ( a, b, 1 ) of a face into its direction: in texel space, or
 *  with 'toWorld' in the world (z mirrored). The passes get the identity projection, which the render system flips for
 *  render textures that need it, so the row of the face with b = 1 is the first row of the texture in every render system.
 */
Ogre::Affine3
FaceView( UInt32 face, bool toWorld )
{GUCEF_TRACE;

    Float32 m[ 3 ][ 3 ];  // m[ row ][ column ] of the inverse view (columns A, B, M)
    for ( UInt32 column=0; column<3; ++column )
        for ( UInt32 row=0; row<3; ++row )
            m[ row ][ column ] = FaceColumns[ face ][ column ][ row ];
    if ( toWorld )
        for ( UInt32 column=0; column<3; ++column )
            m[ 2 ][ column ] = -m[ 2 ][ column ];

    // the matrix is orthonormal: the view is its transpose
    return Ogre::Affine3( m[ 0 ][ 0 ], m[ 1 ][ 0 ], m[ 2 ][ 0 ], 0.0f,
                          m[ 0 ][ 1 ], m[ 1 ][ 1 ], m[ 2 ][ 1 ], 0.0f,
                          m[ 0 ][ 2 ], m[ 1 ][ 2 ], m[ 2 ][ 2 ], 0.0f );
}

/*-------------------------------------------------------------------------*/

/** A cube render texture of 16 bit floats with a viewport without a camera on every face and level, drawn only on request */
Ogre::TexturePtr
MakeCube( const CORE::CString& name, const CORE::CString& group, UInt32 levels )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, group, Ogre::TEX_TYPE_CUBE_MAP,
                                                                                  CSkyLightCapture::CubeSize, CSkyLightCapture::CubeSize,
                                                                                  (int) levels - 1, Ogre::PF_FLOAT16_RGBA, Ogre::TU_RENDERTARGET );
    for ( UInt32 face=0; face<6; ++face )
    {
        for ( UInt32 level=0; level<levels; ++level )
        {
            Ogre::RenderTarget* target = texture->getBuffer( face, level )->getRenderTarget();
            target->setAutoUpdated( false );
            target->setDepthBufferPool( Ogre::DepthBuffer::POOL_NO_DEPTH );
            Ogre::Viewport* viewport = target->addViewport( GUCEF_NULL );
            viewport->setClearEveryFrame( false );
            viewport->setOverlaysEnabled( false );
            viewport->setShadowsEnabled( false );
        }
    }
    return texture;
}

/*-------------------------------------------------------------------------*/

void
RemoveTexture( Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    if ( texture )
    {
        Ogre::TextureManager::getSingleton().remove( texture );
        texture.reset();
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CSkyLightCapture::CubeSize;
const UInt32 CSkyLightCapture::CubeLevels;
const UInt32 CSkyLightCapture::PrefilterSamples;
const UInt32 CSkyLightCapture::ShCoefficientCount;

/*-------------------------------------------------------------------------*/

CSkyLightCapture::CSkyLightCapture( void )
    : m_sceneManager( GUCEF_NULL )
    , m_resourceGroup()
    , m_source()
    , m_cube()
    , m_prefilter()
    , m_triangle()
    , m_recaptureAngle( 0.0f )
    , m_recaptureCosine( 1.0f )
    , m_recaptureInterval( 0.0f )
    , m_secondsSinceCapture( 0.0f )
    , m_skyRevision( 0 )
    , m_captureCount( 0 )
    , m_captured( false )
    , m_created( false )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<9; ++c )
        m_sh[ c ][ 0 ] = m_sh[ c ][ 1 ] = m_sh[ c ][ 2 ] = 0.0f;
    m_sunDirection[ 0 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunDirection[ 2 ] = 0.0f;
    SetRecaptureThresholds( MATH::CTMathConstants< Float32 >::Pi() / 180.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

CSkyLightCapture::~CSkyLightCapture()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == sceneManager )
    {
        problem = "CSkyLightCapture::Create: no scene manager";
        return false;
    }
    Ogre::MaterialPtr source = Ogre::MaterialManager::getSingleton().getByName( PrefilterMaterialName, Ogre::RGN_INTERNAL );
    if ( !source )
        source = Ogre::MaterialManager::getSingleton().getByName( PrefilterMaterialName );
    if ( !source )
    {
        problem = CORE::CString( "CSkyLightCapture::Create: the material " ) + PrefilterMaterialName + " is not loaded (the data of pluginglueOGRE is not mounted)";
        return false;
    }
    try
    {
        m_sceneManager = sceneManager;
        m_resourceGroup = resourceGroup;
        if ( !m_triangle.Create( problem ) )
        {
            Destroy();
            return false;
        }
        static UInt32 counter = 0;
        const CORE::CString prefix = "GucefSkyLight/" + CORE::ToString( ++counter ) + "/";
        m_source = MakeCube( prefix + "Source", resourceGroup, 1 );
        m_cube = MakeCube( prefix + "Cube", resourceGroup, CubeLevels );

        m_prefilter = source->clone( ( prefix + "Prefilter" ).STL_String(), resourceGroup.STL_String() );
        Ogre::Pass* pass = m_prefilter->getTechnique( 0 )->getPass( 0 );
        Ogre::TextureUnitState* unit = pass->createTextureUnitState();
        unit->setTexture( m_source );
        unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
        unit->setTextureFiltering( Ogre::TFO_BILINEAR );
        m_prefilter->load();
        if ( 0 == m_prefilter->getNumSupportedTechniques() )
        {
            problem = CORE::CString( "CSkyLightCapture::Create: the material " ) + PrefilterMaterialName + " is not supported: " +
                      CORE::CString( m_prefilter->getUnsupportedTechniquesExplanation() );
            Destroy();
            return false;
        }
        pass = m_prefilter->getBestTechnique()->getPass( 0 );
        if ( pass->hasFragmentProgram() )
        {
            Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
            parameters->setIgnoreMissingParams( true );
            parameters->setNamedConstant( "sourceCube", (int) 0 );
            parameters->setNamedAutoConstant( "invProjection", Ogre::GpuProgramParameters::ACT_INVERSE_PROJECTION_MATRIX );
            parameters->setNamedAutoConstant( "invView", Ogre::GpuProgramParameters::ACT_INVERSE_VIEW_MATRIX );
        }
        m_created = true;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSkyLightCapture::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSkyLightCapture::GetTexelDirection( UInt32 face, UInt32 column, UInt32 row, UInt32 size, Float32 direction[ 3 ] )
{GUCEF_TRACE;

    const Float32 a = 2.0f * ( (Float32) column + 0.5f ) / (Float32) size - 1.0f;
    const Float32 b = 1.0f - 2.0f * ( (Float32) row + 0.5f ) / (Float32) size;
    const UInt32 f = face < 6 ? face : 5;
    Float32 length = 0.0f;
    for ( UInt32 i=0; i<3; ++i )
    {
        direction[ i ] = a * FaceColumns[ f ][ 0 ][ i ] + b * FaceColumns[ f ][ 1 ][ i ] + FaceColumns[ f ][ 2 ][ i ];
        length += direction[ i ] * direction[ i ];
    }
    length = sqrtf( length );
    for ( UInt32 i=0; i<3; ++i )
        direction[ i ] /= length;
    // texel space to the world
    direction[ 2 ] = -direction[ 2 ];
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::Capture( CSkyRenderable& sky, const Float32 position[ 3 ], const Float32 sunDirection[ 3 ], UInt32 skyRevision, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "CSkyLightCapture::Capture: the capture is not created";
        return false;
    }
    Ogre::Pass* skyPass = sky.GetPass();
    Ogre::Pass* prefilterPass = m_prefilter->getBestTechnique()->getPass( 0 );
    if ( GUCEF_NULL == skyPass || !sky.IsCreated() )
    {
        problem = "CSkyLightCapture::Capture: the sky is not created";
        return false;
    }

    const MATERIAL::CSceneLookDefinition::SSky& definition = sky.GetSky();
    sky.SetCameraPosition( position );
    sky.PrepareForDraw( 1.0f, false );
    for ( UInt32 face=0; face<6; ++face )
    {
        Ogre::Viewport* viewport = m_source->getBuffer( face, 0 )->getRenderTarget()->getViewport( 0 );
        if ( !m_triangle.Draw( *m_sceneManager, *skyPass, *viewport, FaceView( face, true ), Ogre::Matrix4::IDENTITY, problem ) )
            return false;
    }

    if ( prefilterPass->hasFragmentProgram() )
    {
        Ogre::GpuProgramParametersSharedPtr parameters = prefilterPass->getFragmentProgramParameters();
        const bool replacesLower = definition.lowerHemisphereBlack;
        parameters->setNamedConstant( "lowerHemisphere", Ogre::Vector4( definition.lowerHemisphereColour[ 0 ], definition.lowerHemisphereColour[ 1 ],
                                                                        definition.lowerHemisphereColour[ 2 ], replacesLower ? 1.0f : 0.0f ) );
    }
    for ( UInt32 level=0; level<CubeLevels; ++level )
    {
        // the inverse of lod = ( levels - 1 ) r ( 2 - r ) of the image based lighting state
        const Float32 roughness = 1.0f - sqrtf( 1.0f - (Float32) level / (Float32) ( CubeLevels - 1 ) );
        if ( prefilterPass->hasFragmentProgram() )
            prefilterPass->getFragmentProgramParameters()->setNamedConstant( "prefilterParams",
                Ogre::Vector4( roughness * roughness, (Ogre::Real) PrefilterSamples, 0.0f, 0.0f ) );
        for ( UInt32 face=0; face<6; ++face )
        {
            Ogre::Viewport* viewport = m_cube->getBuffer( face, level )->getRenderTarget()->getViewport( 0 );
            if ( !m_triangle.Draw( *m_sceneManager, *prefilterPass, *viewport, FaceView( face, false ), Ogre::Matrix4::IDENTITY, problem ) )
                return false;
        }
    }

    if ( !ComputeHarmonics( definition, problem ) )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        m_sunDirection[ i ] = sunDirection[ i ];
    m_skyRevision = skyRevision;
    m_secondsSinceCapture = 0.0f;
    ++m_captureCount;
    m_captured = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::ComputeHarmonics( const MATERIAL::CSceneLookDefinition::SSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 size = CubeSize;
    GUCEF::vector< Float32 > texels( size * size * 4 );
    MATH::CSphericalHarmonicsL2 harmonics;
    Float64 totalSolidAngle = 0.0;
    try
    {
        for ( UInt32 face=0; face<6; ++face )
        {
            Ogre::PixelBox box( size, size, 1, Ogre::PF_FLOAT32_RGBA, &texels[ 0 ] );
            m_source->getBuffer( face, 0 )->blitToMemory( box );
            for ( UInt32 row=0; row<size; ++row )
            {
                for ( UInt32 column=0; column<size; ++column )
                {
                    Float32 direction[ 3 ];
                    GetTexelDirection( face, column, row, size, direction );
                    const Float32 a = 2.0f * ( (Float32) column + 0.5f ) / (Float32) size - 1.0f;
                    const Float32 b = 1.0f - 2.0f * ( (Float32) row + 0.5f ) / (Float32) size;
                    const Float32 texelSide = 2.0f / (Float32) size;
                    const Float32 solidAngle = texelSide * texelSide / powf( 1.0f + a * a + b * b, 1.5f );
                    const Float32* rgba = &texels[ ( row * size + column ) * 4 ];
                    Float32 red = rgba[ 0 ];
                    Float32 green = rgba[ 1 ];
                    Float32 blue = rgba[ 2 ];
                    if ( sky.lowerHemisphereBlack && direction[ 1 ] < 0.0f )
                    {
                        red = sky.lowerHemisphereColour[ 0 ];
                        green = sky.lowerHemisphereColour[ 1 ];
                        blue = sky.lowerHemisphereColour[ 2 ];
                    }
                    harmonics.AddRadiance( direction[ 0 ], direction[ 1 ], direction[ 2 ], red, green, blue, solidAngle );
                    totalSolidAngle += solidAngle;
                }
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSkyLightCapture::ComputeHarmonics: " + CORE::CString( e.getFullDescription() );
        return false;
    }
    // the texel solid angles add up to 4 pi up to the midpoint rule; scale to the exact sphere
    if ( totalSolidAngle > 0.0 )
        harmonics.Scale( (Float32) ( 4.0 * MATH::CTMathConstants< Float64 >::Pi() / totalSolidAngle ) );
    for ( UInt32 c=0; c<9; ++c )
        for ( UInt32 channel=0; channel<3; ++channel )
            m_sh[ c ][ channel ] = harmonics.coefficients[ channel * 9 + c ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::NeedsCapture( const Float32 sunDirection[ 3 ], UInt32 skyRevision ) const
{GUCEF_TRACE;

    if ( !m_captured || skyRevision != m_skyRevision )
        return true;
    if ( m_recaptureInterval > 0.0f && m_secondsSinceCapture >= m_recaptureInterval )
        return true;
    const Float32 cosine = sunDirection[ 0 ] * m_sunDirection[ 0 ] + sunDirection[ 1 ] * m_sunDirection[ 1 ] + sunDirection[ 2 ] * m_sunDirection[ 2 ];
    return m_recaptureAngle > 0.0f ? cosine < m_recaptureCosine : cosine < 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CSkyLightCapture::SetRecaptureThresholds( Float32 sunAngle, Float32 intervalSeconds )
{GUCEF_TRACE;

    m_recaptureAngle = sunAngle > 0.0f ? sunAngle : 0.0f;
    m_recaptureCosine = cosf( m_recaptureAngle );
    m_recaptureInterval = intervalSeconds > 0.0f ? intervalSeconds : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CSkyLightCapture::GetRecaptureAngle( void ) const
{GUCEF_TRACE;

    return m_recaptureAngle;
}

/*-------------------------------------------------------------------------*/

Float32
CSkyLightCapture::GetRecaptureInterval( void ) const
{GUCEF_TRACE;

    return m_recaptureInterval;
}

/*-------------------------------------------------------------------------*/

void
CSkyLightCapture::AdvanceTime( Float32 seconds )
{GUCEF_TRACE;

    if ( seconds > 0.0f )
        m_secondsSinceCapture += seconds;
}

/*-------------------------------------------------------------------------*/

void
CSkyLightCapture::Destroy( void )
{GUCEF_TRACE;

    if ( m_prefilter )
    {
        Ogre::MaterialManager::getSingleton().remove( m_prefilter );
        m_prefilter.reset();
    }
    RemoveTexture( m_cube );
    RemoveTexture( m_source );
    m_triangle.Destroy();
    m_sceneManager = GUCEF_NULL;
    m_captured = false;
    m_captureCount = 0;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CSkyLightCapture::GetCubeTexture( void ) const
{GUCEF_TRACE;

    return m_cube;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CSkyLightCapture::GetSourceCubeTexture( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::HasCapture( void ) const
{GUCEF_TRACE;

    return m_captured;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkyLightCapture::GetCaptureCount( void ) const
{GUCEF_TRACE;

    return m_captureCount;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::GetRadianceHarmonics( MATH::CSphericalHarmonicsL2& harmonics ) const
{GUCEF_TRACE;

    if ( !m_captured )
        return false;
    for ( UInt32 c=0; c<9; ++c )
        for ( UInt32 channel=0; channel<3; ++channel )
            harmonics.coefficients[ channel * 9 + c ] = m_sh[ c ][ channel ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::GetMeanRadiance( Float32 rgb[ 3 ] ) const
{GUCEF_TRACE;

    if ( !m_captured )
        return false;
    // the mean is c_00 Y_00 of the orthonormal basis
    const Float32 y00 = MATH::CTSphericalHarmonicsBasis< Float32 >::GetNormalisationFactor( 0, MATH::SHNORM_ORTHONORMAL );
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] = m_sh[ 0 ][ i ] * y00;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::GetAmbientSh( Float32 coefficients[ 9 ][ 3 ] ) const
{GUCEF_TRACE;

    if ( !m_captured )
        return false;

    for ( UInt32 c=0; c<9; ++c )
        for ( UInt32 i=0; i<3; ++i )
            coefficients[ c ][ i ] = m_sh[ c ][ i ];
    return true;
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
