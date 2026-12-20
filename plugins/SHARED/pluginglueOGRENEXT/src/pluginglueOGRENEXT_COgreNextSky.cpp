/*
 *  pluginglueOGRENEXT: the sky of a look behind the scene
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

#include <string.h>
#include "OgreHlmsDatablock.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreImage2.h"
#include "OgrePass.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRectangle2D2.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTechnique.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"
#include "OgreTextureUnitState.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#include "pluginglueOGRENEXT_COgreNextSkyAtmosphere.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#include "pluginglueOGRENEXT_COgreNextSky.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The depth of the far plane in clip space for the render system in use */
Float32
GetFarDepth( void )
{GUCEF_TRACE;

    Ogre::Matrix4 converted;
    Ogre::Root::getSingleton().getRenderSystem()->_convertProjectionMatrix( Ogre::Matrix4::IDENTITY, converted );
    const Ogre::Vector4 place = converted * Ogre::Vector4( 0.0f, 0.0f, 1.0f, 1.0f );
    return place.z / place.w;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSky::COgreNextSky( void )
    : m_sceneManager( GUCEF_NULL )
    , m_atmosphere( GUCEF_NULL )
    , m_name()
    , m_sky()
    , m_kind( MATERIAL::CSkyConstants::KIND_NONE )
    , m_clouds()
    , m_areCloudsEnabled( true )
    , m_texture( GUCEF_NULL )
    , m_isTextureEncoded( false )
    , m_material()
    , m_rectangle( GUCEF_NULL )
{GUCEF_TRACE;

    m_volumes[ 0 ] = m_volumes[ 1 ] = GUCEF_NULL;
    m_sunDirection[ 0 ] = m_sunDirection[ 2 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunIlluminance[ 0 ] = m_sunIlluminance[ 1 ] = m_sunIlluminance[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextSky::~COgreNextSky()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSky::Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, const TSky& sky, const COgreNextSkyAtmosphere* atmosphere, bool visible, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    m_kind = MATERIAL::CSkyConstants::GetKind( sky );
    if ( GUCEF_NULL == sceneManager || MATERIAL::CSkyConstants::KIND_NONE == m_kind )
    {
        problem = "there is no scene manager, or the sky \"" + sky.kind + "\" has nothing to draw";
        return false;
    }
    if ( MATERIAL::CSkyConstants::NeedsAtmosphere( sky ) && ( GUCEF_NULL == atmosphere || !atmosphere->IsCreated() ) )
    {
        problem = "the sky \"" + sky.kind + "\" needs the tables of the atmosphere";
        return false;
    }
    static UInt32 counter = 0;
    m_name = "GucefSkyNext" + CORE::ToString( ++counter );
    m_sceneManager = sceneManager;
    m_atmosphere = MATERIAL::CSkyConstants::KIND_ATMOSPHERE == m_kind ? atmosphere : GUCEF_NULL;
    m_sky = sky;
    try
    {
        if ( LoadTexture( resourceGroup, problem ) && m_clouds.SetClouds( sky.clouds, sky.groundSphereRadius, problem ) )
        {
            const MATERIAL::CCloudNoise::TByteVector* shape = GUCEF_NULL;
            const MATERIAL::CCloudNoise::TByteVector* detail = GUCEF_NULL;
            const bool hasVolumes = !m_clouds.HasClouds() || MATERIAL::CCloudField::GetVolumeTexels( shape, detail, problem );
            if ( GUCEF_NULL != shape && GUCEF_NULL != detail )
            {
                m_volumes[ 0 ] = MakeVolume( m_name + "/CloudShape", MATERIAL::CCloudNoise::DefaultShapeSize, *shape );
                m_volumes[ 1 ] = MakeVolume( m_name + "/CloudDetail", MATERIAL::CCloudNoise::DefaultDetailSize, *detail );
            }
            if ( hasVolumes )
                m_material = MakeMaterial( m_name, false, problem );
        }
        if ( m_material )
        {
            m_rectangle = sceneManager->createRectangle2D( Ogre::SCENE_DYNAMIC );
            m_rectangle->initialize( Ogre::BT_DEFAULT, Ogre::Rectangle2D::GeometryFlagQuad );
            m_rectangle->setGeometry( -Ogre::Vector2::UNIT_SCALE, Ogre::Vector2( 2.0f, 2.0f ) );
            m_rectangle->update();
            // the programs take the projection and the view of the camera
            m_rectangle->setUseIdentityProjection( false );
            m_rectangle->setUseIdentityView( false );
            m_rectangle->setCastShadows( false );
            m_rectangle->setQueryFlags( 0 );
            m_rectangle->setRenderQueueGroup( RenderQueue );
            m_rectangle->setMaterial( m_material );
            sceneManager->getRootSceneNode( Ogre::SCENE_DYNAMIC )->attachObject( m_rectangle );
            m_rectangle->setVisible( visible );
            Update();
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

bool
COgreNextSky::LoadTexture( const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    if ( MATERIAL::CSkyConstants::KIND_CUBE != m_kind && MATERIAL::CSkyConstants::KIND_EQUIRECTANGULAR != m_kind )
        return true;
    if ( m_sky.texture.IsNULLOrEmpty() )
    {
        problem = "the sky \"" + m_sky.kind + "\" has no texture";
        return false;
    }
    // OgreNext takes a white picture for a file that is not there, which a cube cannot be made of
    const size_t dot = m_sky.texture.STL_String().rfind( '.' );
    const Ogre::String name = m_sky.texture.STL_String(), extension = Ogre::String::npos == dot ? "" : name.substr( dot );
    const bool hasSixFiles = MATERIAL::CSkyConstants::KIND_CUBE == m_kind && ".dds" != extension && ".ktx" != extension && ".oitd" != extension;
    if ( !Ogre::ResourceGroupManager::getSingleton().resourceExists( resourceGroup.STL_String(), hasSixFiles ? name.substr( 0, dot ) + "_rt" + extension : name ) )
    {
        problem = "the texture " + m_sky.texture + " of the sky is not in the resource group " + resourceGroup;
        return false;
    }
    // with a name of its own: another user of the file can have it with other settings
    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    m_texture = textures->createTexture( name, ( m_name + "/" + m_sky.texture ).STL_String(), Ogre::GpuPageOutStrategy::Discard, 0,
                                         MATERIAL::CSkyConstants::KIND_CUBE == m_kind ? Ogre::TextureTypes::TypeCube : Ogre::TextureTypes::Type2D, resourceGroup.STL_String() );
    m_texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    m_texture->waitForData();
    if ( m_texture->getWidth() < 1 || !m_texture->isDataReady() )
    {
        problem = "the texture " + m_sky.texture + " of the sky cannot be read";
        return false;
    }
    const Ogre::PixelFormatGpu format = m_texture->getPixelFormat();
    m_isTextureEncoded = !Ogre::PixelFormatGpuUtils::isFloat( format ) && !Ogre::PixelFormatGpuUtils::isHalf( format ) && !Ogre::PixelFormatGpuUtils::isFloatRare( format ) &&
                         !Ogre::PixelFormatGpuUtils::isSRgb( format ) && Ogre::PFG_BC6H_UF16 != format && Ogre::PFG_BC6H_SF16 != format;
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextSky::MakeVolume( const CORE::CString& name, UInt32 size, const MATERIAL::CCloudNoise::TByteVector& texels )
{GUCEF_TRACE;

    Ogre::Image2 image;
    image.createEmptyImage( size, size, size, Ogre::TextureTypes::Type3D, Ogre::PFG_RGBA8_UNORM );
    const Ogre::TextureBox box = image.getData( 0 );
    for ( UInt32 z=0; z<size; ++z )
    {
        for ( UInt32 y=0; y<size; ++y )
            memcpy( box.at( 0, y, z ), &texels[ ( (size_t) z * size + y ) * size * 4 ], (size_t) size * 4 );
    }
    Ogre::TextureGpu* texture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture,
                                                                                                                     Ogre::TextureTypes::Type3D );
    texture->setResolution( size, size, size );
    texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
    image.uploadTo( texture, 0, 0 );
    return texture;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreNextSky::MakeMaterial( const CORE::CString& name, bool forCube, CORE::CString& problem ) const
{GUCEF_TRACE;

    // the first two units have the textures of the kind, the last two the clouds. A unit without use has a texture as well
    const bool withClouds = GUCEF_NULL != m_volumes[ 0 ];
    const char* names[ 4 ] = { "transmittanceLut", "skyViewLut", "cloudShapeVolume", "cloudDetailVolume" };
    Ogre::TextureGpu* textures[ 4 ] = { m_volumes[ 0 ], m_volumes[ 0 ], m_volumes[ 0 ], m_volumes[ 1 ] };
    UInt32 count = withClouds ? 4 : 0;
    if ( MATERIAL::CSkyConstants::KIND_ATMOSPHERE == m_kind )
    {
        textures[ 0 ] = m_atmosphere->GetTable( COgreNextSkyAtmosphere::TABLE_TRANSMITTANCE );
        textures[ 1 ] = m_atmosphere->GetTable( COgreNextSkyAtmosphere::TABLE_SKY_VIEW );
        count = withClouds ? 4 : 2;
    }
    else
    if ( GUCEF_NULL != m_texture )
    {
        names[ 0 ] = MATERIAL::CSkyConstants::KIND_CUBE == m_kind ? "skyCube" : "skyPanorama";
        textures[ 0 ] = m_texture;
        count = withClouds ? 4 : 1;
    }
    const CORE::CString defines = "GUCEF_SKY_KIND=" + CORE::ToString( (UInt32) m_kind ) + ",GUCEF_SKY_CLOUDS=" + ( withClouds ? "1" : "0" ) + ",GUCEF_SKY_CUBE=" + ( forCube ? "1" : "0" );
    Ogre::MaterialPtr material = COgreNextQuadPass::MakeMaterial( name, "GucefSky", names, count, defines, forCube ? "GucefBloom" : "GucefSky", problem );
    if ( !material )
        return material;

    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    Ogre::HlmsSamplerblock samplerblock;
    samplerblock.setFiltering( Ogre::TFO_BILINEAR );
    for ( UInt32 i=0; i<count; ++i )
    {
        samplerblock.setAddressingMode( i < 2 ? Ogre::TAM_CLAMP : Ogre::TAM_WRAP );
        if ( 0 == i && MATERIAL::CSkyConstants::KIND_EQUIRECTANGULAR == m_kind )
            samplerblock.mU = Ogre::TAM_WRAP;
        pass->getTextureUnitState( i )->setSamplerblock( samplerblock );
        pass->getTextureUnitState( i )->setTexture( textures[ i ] );
    }
    if ( !forCube )
    {
        Ogre::HlmsMacroblock macroblock;
        macroblock.mDepthCheck = true;
        macroblock.mDepthWrite = false;
        macroblock.mCullMode = Ogre::CULL_NONE;
        pass->setMacroblock( macroblock );
        Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( material );
        parameters->setNamedAutoConstant( "invProjection", Ogre::GpuProgramParameters::ACT_INVERSE_PROJECTION_MATRIX );
        parameters->setNamedAutoConstant( "invView", Ogre::GpuProgramParameters::ACT_INVERSE_VIEW_MATRIX );
        pass->getVertexProgramParameters()->setNamedConstant( "skyDepth", Ogre::Vector4( GetFarDepth(), 0.0f, 0.0f, 0.0f ) );
    }
    return material;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreNextSky::MakeCubeMaterial( const CORE::CString& name, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !IsCreated() )
    {
        problem = "the sky is not created";
        return Ogre::MaterialPtr();
    }
    return MakeMaterial( name, true, problem );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSky::UpdateCubeMaterial( const Ogre::MaterialPtr& material ) const
{GUCEF_TRACE;

    SetConstants( *COgreNextQuadPass::GetParameters( material ), false );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSky::SetConstants( Ogre::GpuProgramParameters& parameters, bool withSunDisc ) const
{GUCEF_TRACE;

    Float32 constants[ MATERIAL::CSkyConstants::SkyConstantCount ][ 4 ];
    MATERIAL::CSkyConstants::GetSkyConstants( m_sky, m_sunDirection, m_sunIlluminance, 1.0f, withSunDisc, m_isTextureEncoded, constants );
    for ( UInt32 i=0; i<MATERIAL::CSkyConstants::SkyConstantCount; ++i )
        parameters.setNamedConstant( MATERIAL::CSkyConstants::GetSkyConstantName( i ), Ogre::Vector4( constants[ i ][ 0 ], constants[ i ][ 1 ], constants[ i ][ 2 ], constants[ i ][ 3 ] ) );
    Float32 clouds[ MATERIAL::CCloudField::SkyConstantCount ][ 4 ];
    m_clouds.GetSkyConstants( clouds );
    const Float32 factor = m_areCloudsEnabled ? 1.0f : 0.0f;
    for ( UInt32 i=0; i<MATERIAL::CCloudField::SkyConstantCount; ++i )
        parameters.setNamedConstant( MATERIAL::CCloudField::GetSkyConstantName( i ), Ogre::Vector4( clouds[ i ][ 0 ], clouds[ i ][ 1 ], clouds[ i ][ 2 ], clouds[ i ][ 3 ] ) * factor );
    if ( GUCEF_NULL != m_atmosphere )
        m_atmosphere->SetShaderConstants( parameters );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSky::Update( void )
{GUCEF_TRACE;

    if ( IsCreated() )
        SetConstants( *COgreNextQuadPass::GetParameters( m_material ), true );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSky::SetVisible( bool visible )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_rectangle )
        m_rectangle->setVisible( visible );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSky::SetSun( const Float32 direction[ 3 ], const Float32 illuminance[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        m_sunDirection[ i ] = direction[ i ];
        m_sunIlluminance[ i ] = illuminance[ i ];
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSky::SetCloudsEnabled( bool enabled )
{GUCEF_TRACE;

    m_areCloudsEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSky::HasClouds( void ) const
{GUCEF_TRACE;

    return m_areCloudsEnabled && GUCEF_NULL != m_volumes[ 0 ];
}

/*-------------------------------------------------------------------------*/

MATERIAL::CCloudField&
COgreNextSky::GetClouds( void )
{GUCEF_TRACE;

    return m_clouds;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextSky::GetCloudShapeVolume( void ) const
{GUCEF_TRACE;

    return m_volumes[ 0 ];
}

/*-------------------------------------------------------------------------*/

const COgreNextSky::TSky&
COgreNextSky::GetSky( void ) const
{GUCEF_TRACE;

    return m_sky;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSky::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSky::Destroy( void )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    if ( GUCEF_NULL != m_rectangle )
    {
        m_rectangle->detachFromParent();
        m_sceneManager->destroyRectangle2D( m_rectangle );
    }
    m_rectangle = GUCEF_NULL;
    m_material.reset();
    COgreNextQuadPass::RemoveMaterial( m_name );
    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    if ( GUCEF_NULL != m_texture )
        textures->destroyTexture( m_texture );
    m_texture = GUCEF_NULL;
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( GUCEF_NULL != m_volumes[ i ] )
            textures->destroyTexture( m_volumes[ i ] );
        m_volumes[ i ] = GUCEF_NULL;
    }
    m_atmosphere = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_kind = MATERIAL::CSkyConstants::KIND_NONE;
    m_name.Clear();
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
