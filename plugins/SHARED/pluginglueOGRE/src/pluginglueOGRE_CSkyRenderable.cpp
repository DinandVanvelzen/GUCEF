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

#ifndef GUCEF_MATERIAL_CSKYCONSTANTS_H
#include "gucefMATERIAL_CSkyConstants.h"
#define GUCEF_MATERIAL_CSKYCONSTANTS_H
#endif /* GUCEF_MATERIAL_CSKYCONSTANTS_H ? */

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

/** A 3D texture of 'size'^3 RGBA bytes from 'texels' */
Ogre::TexturePtr
MakeVolumeTexture( const CORE::CString& name, const CORE::CString& group, UInt32 size, const MATERIAL::CCloudNoise::TByteVector& texels )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, group, Ogre::TEX_TYPE_3D, size, size, size, 0, Ogre::PF_BYTE_RGBA );
    Ogre::PixelBox box( size, size, size, Ogre::PF_BYTE_RGBA, const_cast< UInt8* >( &texels[ 0 ] ) );
    texture->getBuffer( 0, 0 )->blitFromMemory( box );
    return texture;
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

const Ogre::String&
CSkyRenderable::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefSky";
    return movableType;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::NeedsAtmosphere( const MATERIAL::CSceneLookDefinition::SSky& sky )
{GUCEF_TRACE;

    return MATERIAL::CSkyConstants::NeedsAtmosphere( sky );
}

/*-------------------------------------------------------------------------*/

CSkyRenderable::CSkyRenderable( const CORE::CString& name )
    : Ogre::MovableObject( name.STL_String() )
    , Ogre::Renderable()
    , m_resourceGroup()
    , m_sky()
    , m_luts( GUCEF_NULL )
    , m_kind( MATERIAL::CSkyConstants::KIND_NONE )
    , m_isTextureEncoded( false )
    , m_material()
    , m_skyTexture()
    , m_black2D()
    , m_blackCube()
    , m_black3D()
    , m_cloudShape()
    , m_cloudDetail()
    , m_clouds()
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
CSkyRenderable::SetSky( const MATERIAL::CSceneLookDefinition::SSky& sky, CAtmosphereLuts* luts, CORE::CString& problem )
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

    const MATERIAL::CSkyConstants::EKind kind = MATERIAL::CSkyConstants::GetKind( sky );
    Ogre::TexturePtr texture;
    bool isEncoded = false;
    if ( MATERIAL::CSkyConstants::KIND_CUBE == kind || MATERIAL::CSkyConstants::KIND_EQUIRECTANGULAR == kind )
    {
        if ( sky.texture.IsNULLOrEmpty() )
        {
            problem = "CSkyRenderable::SetSky: the sky kind \"" + sky.kind + "\" has no texture";
            return false;
        }
        try
        {
            texture = Ogre::TextureManager::getSingleton().load( sky.texture.STL_String(), m_resourceGroup.STL_String(),
                                                                 MATERIAL::CSkyConstants::KIND_CUBE == kind ? Ogre::TEX_TYPE_CUBE_MAP : Ogre::TEX_TYPE_2D );
        }
        catch ( const Ogre::Exception& e )
        {
            problem = "CSkyRenderable::SetSky: the texture \"" + sky.texture + "\" does not load: " + CORE::CString( e.getFullDescription() );
            return false;
        }
        // Ogre does not count the block compressed format with floats as a floating point format
        const Ogre::PixelFormat format = texture->getFormat();
        isEncoded = !Ogre::PixelUtil::isFloatingPoint( format ) && Ogre::PF_BC6H_UF16 != format && Ogre::PF_BC6H_SF16 != format;
    }

    if ( !m_clouds.SetClouds( sky.clouds, sky.groundSphereRadius, problem ) || ( m_clouds.HasClouds() && !CreateCloudVolumes( problem ) ) )
        return false;

    m_sky = sky;
    m_luts = MATERIAL::CSkyConstants::KIND_ATMOSPHERE == kind ? luts : GUCEF_NULL;
    m_kind = kind;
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
    SetUnitTexture( *pass, UNIT_CUBE, MATERIAL::CSkyConstants::KIND_CUBE == m_kind && m_skyTexture ? m_skyTexture : m_blackCube );
    SetUnitTexture( *pass, UNIT_PANORAMA, MATERIAL::CSkyConstants::KIND_EQUIRECTANGULAR == m_kind && m_skyTexture ? m_skyTexture : m_black2D );
    const bool hasClouds = HasClouds();
    SetUnitTexture( *pass, UNIT_CLOUD_SHAPE, hasClouds ? m_cloudShape : m_black3D );
    SetUnitTexture( *pass, UNIT_CLOUD_DETAIL, hasClouds ? m_cloudDetail : m_black3D );
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::CreateCloudVolumes( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_cloudShape && m_cloudDetail )
        return true;
    const MATERIAL::CCloudNoise::TByteVector* shape = GUCEF_NULL;
    const MATERIAL::CCloudNoise::TByteVector* detail = GUCEF_NULL;
    if ( !MATERIAL::CCloudField::GetVolumeTexels( shape, detail, problem ) )
        return false;
    try
    {
        const CORE::CString prefix = CORE::CString( getName() ) + "/";
        m_cloudShape = MakeVolumeTexture( prefix + "CloudShape", m_resourceGroup, MATERIAL::CCloudNoise::DefaultShapeSize, *shape );
        m_cloudDetail = MakeVolumeTexture( prefix + "CloudDetail", m_resourceGroup, MATERIAL::CCloudNoise::DefaultDetailSize, *detail );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSkyRenderable::CreateCloudVolumes: " + CORE::CString( e.getFullDescription() );
    }
    RemoveTexture( m_cloudShape );
    RemoveTexture( m_cloudDetail );
    return false;
}

/*-------------------------------------------------------------------------*/

Float32
CSkyRenderable::GetCloudDensity( const Float32 position[ 3 ] ) const
{GUCEF_TRACE;

    return m_clouds.GetDensity( position );
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CSkyRenderable::GetCloudShapeVolume( void ) const
{GUCEF_TRACE;

    return m_cloudShape;
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CCloudField&
CSkyRenderable::GetCloudField( void ) const
{GUCEF_TRACE;

    return m_clouds;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::HasClouds( void ) const
{GUCEF_TRACE;

    return m_clouds.HasClouds() && m_cloudShape && m_cloudDetail;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::GetCloudWindOffset( Float32 offset[ 2 ] ) const
{GUCEF_TRACE;

    m_clouds.GetWindOffset( offset );
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::GetCameraPosition( Float32 position[ 3 ] ) const
{GUCEF_TRACE;

    m_clouds.GetCameraPosition( position );
}

/*-------------------------------------------------------------------------*/

Float32
CSkyRenderable::GetCloudTransmittance( const Float32 position[ 3 ], const Float32 sunDirection[ 3 ] ) const
{GUCEF_TRACE;

    return m_clouds.GetTransmittance( position, sunDirection );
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
    Float32 constants[ MATERIAL::CSkyConstants::SkyConstantCount ][ 4 ];
    MATERIAL::CSkyConstants::GetSkyConstants( m_sky, m_sunDirection, m_sunIlluminance, exposure, withSunDisc, m_isTextureEncoded, constants );
    for ( UInt32 i=0; i<MATERIAL::CSkyConstants::SkyConstantCount; ++i )
        SetConstant( *parameters, MATERIAL::CSkyConstants::GetSkyConstantName( i ), constants[ i ][ 0 ], constants[ i ][ 1 ], constants[ i ][ 2 ], constants[ i ][ 3 ] );

    Float32 clouds[ MATERIAL::CCloudField::SkyConstantCount ][ 4 ];
    m_clouds.GetSkyConstants( clouds );
    for ( UInt32 i=0; i<MATERIAL::CCloudField::SkyConstantCount; ++i )
        SetConstant( *parameters, MATERIAL::CCloudField::GetSkyConstantName( i ), clouds[ i ][ 0 ], clouds[ i ][ 1 ], clouds[ i ][ 2 ], clouds[ i ][ 3 ] );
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

    m_clouds.SetTime( seconds );
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SetCameraPosition( const Float32 position[ 3 ] )
{GUCEF_TRACE;

    m_clouds.SetCameraPosition( position );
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

const MATERIAL::CSceneLookDefinition::SSky&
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

    return m_created && MATERIAL::CSkyConstants::KIND_NONE != m_kind;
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
    m_triangle.Destroy();
    m_luts = GUCEF_NULL;
    m_kind = MATERIAL::CSkyConstants::KIND_NONE;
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
