/*
 *  pluginglueOGRE: draws the sky: atmosphere, gradient, cube, equirectangular and procedural kinds, clouds, sun disc and stars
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#include <math.h>

#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgreMatrix4.h"
#include "OgrePass.h"
#include "OgrePixelFormat.h"
#include "OgreRenderOperation.h"
#include "OgreRenderQueue.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreTextureUnitState.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#include "pluginglueOGRE_CAtmosphereLuts.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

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

/** The material in "GucefSky.material" that every sky clones */
const char* const SkyMaterialName = "GucefSky/Sky";

/** The texture units of the sky pass, in the order of the samplers of GucefSky_ps.glsl */
enum ESkyUnit
{
    UNIT_TRANSMITTANCE = 0,
    UNIT_SKY_VIEW,
    UNIT_CUBE,
    UNIT_PANORAMA,
    UNIT_CLOUD_SHAPE,
    UNIT_CLOUD_DETAIL,
    UNIT_COUNT
};

const char* const SamplerNames[ UNIT_COUNT ] = { "transmittanceLut", "skyViewLut", "skyCube", "skyPanorama", "cloudShapeVolume", "cloudDetailVolume" };

/** The anisotropy of the forward lobe of the cloud phase function */
const Float32 CloudForwardAnisotropy = 0.8f;

/** The codes of the kinds in skyParams.x of GucefSky_ps.glsl */
const Float32 KindNone = 0.0f;
const Float32 KindAtmosphere = 1.0f;
const Float32 KindGradient = 2.0f;
const Float32 KindCube = 3.0f;
const Float32 KindEquirect = 4.0f;
const Float32 KindUnityProcedural = 5.0f;

/*-------------------------------------------------------------------------*/

void
SetConstant( Ogre::GpuProgramParameters& parameters, const char* name, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    parameters.setNamedConstant( name, Ogre::Vector4( x, y, z, w ) );
}

/*-------------------------------------------------------------------------*/

/** A 1 x 1 black texture of 'type' (2D or cube) */
Ogre::TexturePtr
MakeBlackTexture( const CORE::CString& name, const CORE::CString& group, Ogre::TextureType type )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, group, type, 1, 1, 0, Ogre::PF_BYTE_RGBA );
    UInt8 black[ 4 ] = { 0, 0, 0, 255 };
    Ogre::PixelBox box( 1, 1, 1, Ogre::PF_BYTE_RGBA, black );
    for ( UInt32 face=0; face<(UInt32) texture->getNumFaces(); ++face )
        texture->getBuffer( face, 0 )->blitFromMemory( box );
    return texture;
}

/*-------------------------------------------------------------------------*/

/**
 *  The texels of the cloud volumes of CSkyRenderable::CloudSeed, made once per process (seconds of CPU time) and shared
 *  by every sky; false with 'problem' when they cannot be made
 */
bool
GetCloudVolumeTexels( const CCloudNoise::TByteVector*& shape, const CCloudNoise::TByteVector*& detail, CORE::CString& problem )
{GUCEF_TRACE;

    static MT::CMutex lock;
    static CCloudNoise::TByteVector shapeTexels;
    static CCloudNoise::TByteVector detailTexels;
    MT::CScopeMutex scope( lock );
    if ( shapeTexels.empty() || detailTexels.empty() )
    {
        if ( !CCloudNoise::GenerateShapeVolume( CSkyRenderable::CloudSeed, CCloudNoise::DefaultShapeSize, shapeTexels, problem ) ||
             !CCloudNoise::GenerateDetailVolume( CSkyRenderable::CloudSeed, CCloudNoise::DefaultDetailSize, detailTexels, problem ) )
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

/** A 3D texture of 'size'^3 RGBA bytes from 'texels' */
Ogre::TexturePtr
MakeVolumeTexture( const CORE::CString& name, const CORE::CString& group, UInt32 size, const CCloudNoise::TByteVector& texels )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, group, Ogre::TEX_TYPE_3D, size, size, size, 0, Ogre::PF_BYTE_RGBA );
    Ogre::PixelBox box( size, size, size, Ogre::PF_BYTE_RGBA, const_cast< UInt8* >( &texels[ 0 ] ) );
    texture->getBuffer( 0, 0 )->blitFromMemory( box );
    return texture;
}


/*-------------------------------------------------------------------------*/

/** The share of the layer height at a height fraction, as GUCEF_cloudHeightProfile of GucefCloud.glsl */
Float32
CloudHeightProfile( Float32 fraction )
{GUCEF_TRACE;

    return MATH::Clamp01< Float32 >( fraction / 0.1f ) * MATH::Clamp01< Float32 >( ( 1.0f - fraction ) / 0.3f );
}

/*-------------------------------------------------------------------------*/

void
SetUnitTexture( Ogre::Pass& pass, UInt32 unitIndex, const Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    Ogre::TextureUnitState* unit = pass.getTextureUnitState( (unsigned short) unitIndex );
    if ( GUCEF_NULL != unit )
        unit->setTexture( texture );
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

const Float32 CSkyRenderable::CloudShapeTile = 16000.0f;
const Float32 CSkyRenderable::CloudDetailTile = 1500.0f;
const Float32 CSkyRenderable::CloudExtinction = 0.04f;
const Float32 CSkyRenderable::CloudMaxDistance = 60000.0f;

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyRenderable::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefSky";
    return movableType;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::NeedsAtmosphere( const CSceneLookDefinition::SSky& sky )
{GUCEF_TRACE;

    return "atmosphere" == sky.kind || ( "sphere" == sky.kind && sky.coloursFromSun );
}

/*-------------------------------------------------------------------------*/

CSkyRenderable::CSkyRenderable( const CORE::CString& name )
    : Ogre::MovableObject( name.STL_String() )
    , Ogre::Renderable()
    , m_resourceGroup()
    , m_sky()
    , m_luts( GUCEF_NULL )
    , m_time( 0.0f )
    , m_kindCode( KindNone )
    , m_isTextureEncoded( false )
    , m_material()
    , m_skyTexture()
    , m_black2D()
    , m_blackCube()
    , m_black3D()
    , m_cloudShape()
    , m_cloudDetail()
    , m_cloudShapeTexels()
    , m_triangle()
    , m_bounds()
    , m_noLights()
    , m_created( false )
{GUCEF_TRACE;

    m_sunDirection[ 0 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunDirection[ 2 ] = 0.0f;
    m_sunIlluminance[ 0 ] = 1.0f;
    m_sunIlluminance[ 1 ] = 1.0f;
    m_sunIlluminance[ 2 ] = 1.0f;
    m_cameraPosition[ 0 ] = m_cameraPosition[ 1 ] = m_cameraPosition[ 2 ] = 0.0f;
    m_bounds.setInfinite();
    setRenderQueueGroup( (Ogre::uint8) Ogre::RENDER_QUEUE_SKIES_EARLY );
    setCastShadows( false );
    setQueryFlags( 0 );
}

/*-------------------------------------------------------------------------*/

CSkyRenderable::~CSkyRenderable()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::Create( const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    Ogre::MaterialPtr source = Ogre::MaterialManager::getSingleton().getByName( SkyMaterialName, Ogre::RGN_INTERNAL );
    if ( !source )
        source = Ogre::MaterialManager::getSingleton().getByName( SkyMaterialName );
    if ( !source )
    {
        problem = CORE::CString( "CSkyRenderable::Create: the material " ) + SkyMaterialName + " is not loaded (the data of pluginglueOGRE is not mounted)";
        return false;
    }
    try
    {
        m_resourceGroup = resourceGroup;
        if ( !m_triangle.Create( problem ) )
            return false;

        static UInt32 counter = 0;
        const CORE::CString prefix = "GucefSky/" + CORE::ToString( ++counter ) + "/";
        m_black2D = MakeBlackTexture( prefix + "Black2D", resourceGroup, Ogre::TEX_TYPE_2D );
        m_blackCube = MakeBlackTexture( prefix + "BlackCube", resourceGroup, Ogre::TEX_TYPE_CUBE_MAP );
        m_black3D = MakeBlackTexture( prefix + "Black3D", resourceGroup, Ogre::TEX_TYPE_3D );

        m_material = source->clone( ( prefix + "Sky" ).STL_String(), resourceGroup.STL_String() );
        Ogre::Pass* pass = m_material->getTechnique( 0 )->getPass( 0 );
        for ( UInt32 i=0; i<UNIT_COUNT; ++i )
        {
            Ogre::TextureUnitState* unit = pass->createTextureUnitState();
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
            unit->setTextureFiltering( Ogre::TFO_BILINEAR );
            if ( UNIT_CLOUD_SHAPE == i || UNIT_CLOUD_DETAIL == i )
            {
                unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_WRAP );
                unit->setTexture( m_black3D );
            }
            else
            {
                unit->setTexture( UNIT_CUBE == i ? m_blackCube : m_black2D );
            }
        }
        // the panorama wraps around horizontally
        pass->getTextureUnitState( UNIT_PANORAMA )->setTextureAddressingMode( Ogre::TextureUnitState::TAM_WRAP,
                                                                                Ogre::TextureUnitState::TAM_CLAMP,
                                                                                Ogre::TextureUnitState::TAM_CLAMP );
        m_material->load();
        if ( 0 == m_material->getNumSupportedTechniques() )
        {
            problem = CORE::CString( "CSkyRenderable::Create: the material " ) + SkyMaterialName + " is not supported: " +
                      CORE::CString( m_material->getUnsupportedTechniquesExplanation() );
            Destroy();
            return false;
        }
        if ( pass->hasFragmentProgram() )
        {
            Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
            parameters->setIgnoreMissingParams( true );
            // GLSL before 4.2 has no binding of a sampler in the source: the units are set as constants
            for ( UInt32 i=0; i<UNIT_COUNT; ++i )
                parameters->setNamedConstant( SamplerNames[ i ], (int) i );
            parameters->setNamedAutoConstant( "invProjection", Ogre::GpuProgramParameters::ACT_INVERSE_PROJECTION_MATRIX );
            parameters->setNamedAutoConstant( "invView", Ogre::GpuProgramParameters::ACT_INVERSE_VIEW_MATRIX );
        }
        m_created = true;
        PrepareForDraw( 1.0f );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSkyRenderable::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::SetSky( const CSceneLookDefinition::SSky& sky, CAtmosphereLuts* luts, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "CSkyRenderable::SetSky: the sky is not created";
        return false;
    }
    if ( NeedsAtmosphere( sky ) && ( GUCEF_NULL == luts || !luts->IsCreated() ) )
    {
        problem = "CSkyRenderable::SetSky: the sky kind \"" + sky.kind + "\" needs the atmosphere tables";
        return false;
    }

    Float32 kindCode = KindNone;
    if ( NeedsAtmosphere( sky ) )
        kindCode = KindAtmosphere;
    else if ( "sphere" == sky.kind || "gradient" == sky.kind )
        kindCode = KindGradient;
    else if ( "cubemap" == sky.kind )
        kindCode = KindCube;
    else if ( "equirect" == sky.kind )
        kindCode = KindEquirect;
    else if ( "unityProcedural" == sky.kind )
        kindCode = KindUnityProcedural;

    Ogre::TexturePtr texture;
    bool isEncoded = false;
    if ( KindCube == kindCode || KindEquirect == kindCode )
    {
        if ( sky.texture.IsNULLOrEmpty() )
        {
            problem = "CSkyRenderable::SetSky: the sky kind \"" + sky.kind + "\" has no texture";
            return false;
        }
        try
        {
            texture = Ogre::TextureManager::getSingleton().load( sky.texture.STL_String(), m_resourceGroup.STL_String(),
                                                                 KindCube == kindCode ? Ogre::TEX_TYPE_CUBE_MAP : Ogre::TEX_TYPE_2D );
        }
        catch ( const Ogre::Exception& e )
        {
            problem = "CSkyRenderable::SetSky: the texture \"" + sky.texture + "\" does not load: " + CORE::CString( e.getFullDescription() );
            return false;
        }
        isEncoded = !Ogre::PixelUtil::isFloatingPoint( texture->getFormat() );
    }

    if ( CSceneLookDefinition::CLOUDS_NONE != sky.clouds.kind && !CreateCloudVolumes( problem ) )
        return false;

    m_sky = sky;
    m_luts = KindAtmosphere == kindCode ? luts : GUCEF_NULL;
    m_kindCode = kindCode;
    m_skyTexture = texture;
    m_isTextureEncoded = isEncoded;
    BindTextures();
    PrepareForDraw( 1.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::BindTextures( void )
{GUCEF_TRACE;

    Ogre::Pass* pass = GetPass();
    if ( GUCEF_NULL == pass )
        return;
    const bool hasLuts = GUCEF_NULL != m_luts && m_luts->IsCreated();
    SetUnitTexture( *pass, UNIT_TRANSMITTANCE, hasLuts ? m_luts->GetTransmittanceLut() : m_black2D );
    SetUnitTexture( *pass, UNIT_SKY_VIEW, hasLuts ? m_luts->GetSkyViewLut() : m_black2D );
    SetUnitTexture( *pass, UNIT_CUBE, KindCube == m_kindCode && m_skyTexture ? m_skyTexture : m_blackCube );
    SetUnitTexture( *pass, UNIT_PANORAMA, KindEquirect == m_kindCode && m_skyTexture ? m_skyTexture : m_black2D );
    const bool hasClouds = CSceneLookDefinition::CLOUDS_NONE != m_sky.clouds.kind && m_cloudShape && m_cloudDetail;
    SetUnitTexture( *pass, UNIT_CLOUD_SHAPE, hasClouds ? m_cloudShape : m_black3D );
    SetUnitTexture( *pass, UNIT_CLOUD_DETAIL, hasClouds ? m_cloudDetail : m_black3D );
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::CreateCloudVolumes( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_cloudShape && m_cloudDetail )
        return true;
    const CCloudNoise::TByteVector* shape = GUCEF_NULL;
    const CCloudNoise::TByteVector* detail = GUCEF_NULL;
    if ( !GetCloudVolumeTexels( shape, detail, problem ) )
        return false;
    try
    {
        m_cloudShapeTexels = *shape;
        const CORE::CString prefix = CORE::CString( getName() ) + "/";
        m_cloudShape = MakeVolumeTexture( prefix + "CloudShape", m_resourceGroup, CCloudNoise::DefaultShapeSize, *shape );
        m_cloudDetail = MakeVolumeTexture( prefix + "CloudDetail", m_resourceGroup, CCloudNoise::DefaultDetailSize, *detail );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSkyRenderable::CreateCloudVolumes: " + CORE::CString( e.getFullDescription() );
    }
    RemoveTexture( m_cloudShape );
    RemoveTexture( m_cloudDetail );
    m_cloudShapeTexels.clear();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SampleShape( Float32 u, Float32 v, Float32 w, Float32 rgba[ 4 ] ) const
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
        const UInt8* texel = &m_cloudShapeTexels[ ( ( index[ 2 ] * size + index[ 1 ] ) * size + index[ 0 ] ) * 4 ];
        for ( UInt32 c=0; c<4; ++c )
            rgba[ c ] += weight * texel[ c ] / 255.0f;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CSkyRenderable::GetCloudDensity( const Float32 position[ 3 ] ) const
{GUCEF_TRACE;

    const CSceneLookDefinition::SCloudLayer& clouds = m_sky.clouds;
    if ( CSceneLookDefinition::CLOUDS_NONE == clouds.kind || m_cloudShapeTexels.empty() || clouds.coverage <= 0.0f )
        return 0.0f;

    // the height above the planet surface below the camera, as the shader measures it from the planet centre
    const Float64 planet = m_sky.planetRadius;
    const Float64 dx = position[ 0 ] - m_cameraPosition[ 0 ];
    const Float64 dz = position[ 2 ] - m_cameraPosition[ 2 ];
    const Float64 up = planet + ( m_cameraPosition[ 1 ] > 1.0f ? m_cameraPosition[ 1 ] : 1.0f ) + ( position[ 1 ] - m_cameraPosition[ 1 ] );
    const Float64 height = sqrt( dx * dx + dz * dz + up * up ) - planet;
    const Float32 fraction = CSceneLookDefinition::CLOUDS_LAYER2D == clouds.kind ? 0.5f :
                             (Float32) ( ( height - clouds.bottomAltitude ) / ( clouds.thickness > 1.0f ? clouds.thickness : 1.0f ) );

    const Float32 wind[ 2 ] = { clouds.windDirection[ 0 ] * clouds.windSpeed * m_time, clouds.windDirection[ 1 ] * clouds.windSpeed * m_time };
    const Float32 tile = CloudShapeTile / ( clouds.shapeScale > 0.01f ? clouds.shapeScale : 0.01f );
    Float32 shape[ 4 ];
    SampleShape( ( position[ 0 ] + wind[ 0 ] ) / tile, position[ 1 ] / tile, ( position[ 2 ] + wind[ 1 ] ) / tile, shape );
    const Float32 worley = shape[ 1 ] * 0.625f + shape[ 2 ] * 0.25f + shape[ 3 ] * 0.125f;
    const Float32 low = worley - 1.0f;
    const Float32 base = MATH::Clamp01< Float32 >( ( shape[ 0 ] - low ) / ( 1.0f - low > 1.0e-5f ? 1.0f - low : 1.0e-5f ) );
    return MATH::Clamp01< Float32 >( base * CloudHeightProfile( fraction ) + 2.0f * clouds.coverage - 1.0f );
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CSkyRenderable::GetCloudShapeVolume( void ) const
{GUCEF_TRACE;

    return m_cloudShape;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::HasClouds( void ) const
{GUCEF_TRACE;

    return CSceneLookDefinition::CLOUDS_NONE != m_sky.clouds.kind && m_cloudShape && !m_cloudShapeTexels.empty();
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::GetCloudWindOffset( Float32 offset[ 2 ] ) const
{GUCEF_TRACE;

    const CSceneLookDefinition::SCloudLayer& clouds = m_sky.clouds;
    offset[ 0 ] = clouds.windDirection[ 0 ] * clouds.windSpeed * m_time;
    offset[ 1 ] = clouds.windDirection[ 1 ] * clouds.windSpeed * m_time;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::GetCameraPosition( Float32 position[ 3 ] ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        position[ i ] = m_cameraPosition[ i ];
}

/*-------------------------------------------------------------------------*/

Float32
CSkyRenderable::GetCloudTransmittance( const Float32 position[ 3 ], const Float32 sunDirection[ 3 ] ) const
{GUCEF_TRACE;

    const CSceneLookDefinition::SCloudLayer& clouds = m_sky.clouds;
    if ( CSceneLookDefinition::CLOUDS_NONE == clouds.kind || m_cloudShapeTexels.empty() || clouds.coverage <= 0.0f || sunDirection[ 1 ] <= 0.0f )
        return 1.0f;

    if ( CSceneLookDefinition::CLOUDS_LAYER2D == clouds.kind )
    {
        // the 2D layer hides its cover of the sun where the ray meets it
        const Float32 distance = ( clouds.bottomAltitude - position[ 1 ] ) / sunDirection[ 1 ];
        if ( distance <= 0.0f )
            return 1.0f;
        const Float32 point[ 3 ] = { position[ 0 ] + sunDirection[ 0 ] * distance, clouds.bottomAltitude, position[ 2 ] + sunDirection[ 2 ] * distance };
        return 1.0f - GetCloudDensity( point ) * MATH::Clamp01< Float32 >( clouds.opacity );
    }

    // the part of the ray between the bottom and the top of the layer, the planet taken flat over that distance
    const Float32 bottom = clouds.bottomAltitude > position[ 1 ] ? clouds.bottomAltitude : position[ 1 ];
    const Float32 top = clouds.bottomAltitude + clouds.thickness;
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
        depth += GetCloudDensity( point ) * CloudExtinction * clouds.density * stepLength;
    }
    return (Float32) exp( -depth );
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::PrepareForDraw( Float32 exposure, bool withSunDisc )
{GUCEF_TRACE;

    Ogre::Pass* pass = GetPass();
    if ( GUCEF_NULL == pass || !pass->hasFragmentProgram() )
        return;

    Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
    parameters->setIgnoreMissingParams( true );
    const CSceneLookDefinition::SSky& sky = m_sky;

    Float32 intensity = sky.intensity;
    if ( KindCube == m_kindCode || KindEquirect == m_kindCode )
        intensity *= sky.textureIntensity;
    SetConstant( *parameters, "skyParams", m_kindCode, intensity, sky.textureRotation, exposure );

    const Float32 cosHalfDisc = sky.sunDiscAngle > 0.0f ? (Float32) cos( 0.5 * sky.sunDiscAngle ) : 1.0f;
    SetConstant( *parameters, "skySun", m_sunDirection[ 0 ], m_sunDirection[ 1 ], m_sunDirection[ 2 ], cosHalfDisc );
    SetConstant( *parameters, "skySunIlluminance", m_sunIlluminance[ 0 ], m_sunIlluminance[ 1 ], m_sunIlluminance[ 2 ],
                 withSunDisc ? sky.sunDiscLuminanceScale : 0.0f );
    SetConstant( *parameters, "skyZenith", sky.zenithColour[ 0 ], sky.zenithColour[ 1 ], sky.zenithColour[ 2 ], sky.horizonFalloff );
    const bool hasStars = KindAtmosphere == m_kindCode || KindGradient == m_kindCode;
    SetConstant( *parameters, "skyHorizon", sky.horizonColour[ 0 ], sky.horizonColour[ 1 ], sky.horizonColour[ 2 ], hasStars ? sky.starsBrightness : 0.0f );
    SetConstant( *parameters, "skyGround", sky.groundColour[ 0 ], sky.groundColour[ 1 ], sky.groundColour[ 2 ], m_isTextureEncoded ? 1.0f : 0.0f );
    SetConstant( *parameters, "skyLuminance", sky.skyLuminanceFactor[ 0 ], sky.skyLuminanceFactor[ 1 ], sky.skyLuminanceFactor[ 2 ], 0.0f );
    SetConstant( *parameters, "skyUnity0", sky.unityProcedural[ 0 ], sky.unityProcedural[ 1 ], sky.unityProcedural[ 2 ], sky.unityProcedural[ 3 ] );
    SetConstant( *parameters, "skyUnity1", sky.unitySkyTint[ 0 ], sky.unitySkyTint[ 1 ], sky.unitySkyTint[ 2 ], sky.unityProcedural[ 4 ] );
    SetConstant( *parameters, "skyUnity2", sky.unityGroundColour[ 0 ], sky.unityGroundColour[ 1 ], sky.unityGroundColour[ 2 ], 0.0f );

    // the clouds, lengths in kilometres
    const CSceneLookDefinition::SCloudLayer& clouds = sky.clouds;
    const bool hasClouds = CSceneLookDefinition::CLOUDS_NONE != clouds.kind && m_cloudShape && m_cloudDetail;
    const Float32 scale = clouds.shapeScale > 0.01f ? clouds.shapeScale : 0.01f;
    const Float32 windX = clouds.windDirection[ 0 ] * clouds.windSpeed * m_time;
    const Float32 windZ = clouds.windDirection[ 1 ] * clouds.windSpeed * m_time;
    SetConstant( *parameters, "cloudLayer", hasClouds ? (Float32) clouds.kind : 0.0f, 0.001f * clouds.bottomAltitude, 0.001f * clouds.thickness,
                 hasClouds ? MATH::Clamp01< Float32 >( clouds.coverage ) : 0.0f );
    SetConstant( *parameters, "cloudShape", 1000.0f * CloudExtinction * clouds.density, 0.001f * CloudShapeTile / scale, MATH::Clamp01< Float32 >( clouds.erosion ), MATH::Clamp01< Float32 >( clouds.opacity ) );
    SetConstant( *parameters, "cloudWind", 0.001f * ( m_cameraPosition[ 0 ] + windX ), 0.001f * ( m_cameraPosition[ 2 ] + windZ ),
                 0.001f * CloudDetailTile / scale, 0.001f * CloudMaxDistance );
    SetConstant( *parameters, "cloudAlbedo", clouds.albedo[ 0 ], clouds.albedo[ 1 ], clouds.albedo[ 2 ], CloudForwardAnisotropy );
    SetConstant( *parameters, "cloudCamera", 0.001f * m_cameraPosition[ 1 ], 0.001f * sky.planetRadius, 0.0f, 0.0f );
    if ( GUCEF_NULL != m_luts && m_luts->IsCreated() )
        m_luts->SetShaderConstants( *parameters );
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SetSunDirection( const Float32 direction[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_sunDirection[ i ] = direction[ i ];
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SetSunIlluminance( const Float32 illuminance[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_sunIlluminance[ i ] = illuminance[ i ];
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SetTime( Float32 seconds )
{GUCEF_TRACE;

    m_time = seconds;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SetCameraPosition( const Float32 position[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_cameraPosition[ i ] = position[ i ];
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::_notifyCurrentCamera( Ogre::Camera* camera )
{GUCEF_TRACE;

    Ogre::MovableObject::_notifyCurrentCamera( camera );
    if ( GUCEF_NULL != camera )
    {
        const Ogre::Vector3& position = camera->getDerivedPosition();
        const Float32 xyz[ 3 ] = { (Float32) position.x, (Float32) position.y, (Float32) position.z };
        SetCameraPosition( xyz );
    }
}

/*-------------------------------------------------------------------------*/

const CSceneLookDefinition::SSky&
CSkyRenderable::GetSky( void ) const
{GUCEF_TRACE;

    return m_sky;
}

/*-------------------------------------------------------------------------*/

Ogre::Pass*
CSkyRenderable::GetPass( void ) const
{GUCEF_TRACE;

    if ( !m_material || 0 == m_material->getNumTechniques() )
        return GUCEF_NULL;
    Ogre::Technique* technique = m_material->getBestTechnique();
    if ( GUCEF_NULL == technique )
        technique = m_material->getTechnique( 0 );
    return 0 < technique->getNumPasses() ? technique->getPass( 0 ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::IsDrawn( void ) const
{GUCEF_TRACE;

    return m_created && KindNone != m_kindCode;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::Destroy( void )
{GUCEF_TRACE;

    if ( m_material )
    {
        Ogre::MaterialManager::getSingleton().remove( m_material );
        m_material.reset();
    }
    m_skyTexture.reset();
    RemoveTexture( m_black2D );
    RemoveTexture( m_blackCube );
    RemoveTexture( m_black3D );
    RemoveTexture( m_cloudShape );
    RemoveTexture( m_cloudDetail );
    m_cloudShapeTexels.clear();
    m_triangle.Destroy();
    m_luts = GUCEF_NULL;
    m_kindCode = KindNone;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyRenderable::getMovableType( void ) const
{GUCEF_TRACE;

    return GetMovableTypeName();
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
CSkyRenderable::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CSkyRenderable::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

    if ( !IsDrawn() )
        return;
    PrepareForDraw( (Float32) CExposureSubRenderState::GetSharedExposure() );
    queue->addRenderable( this, mRenderQueueID, mRenderQueuePriority );
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

    if ( m_created )
        visitor->visit( this, 0, false );
}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
CSkyRenderable::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

    m_triangle.GetRenderOperation( op );
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = Ogre::Matrix4::IDENTITY;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CSkyRenderable::getSquaredViewDepth( const Ogre::Camera* cam ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
CSkyRenderable::getLights( void ) const
{GUCEF_TRACE;

    return m_noLights;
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
