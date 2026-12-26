/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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
#include <algorithm>

#include "OgreCamera.h"
#include "OgreLight.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorShadowNode.h"
#include "Compositor/OgreCompositorWorkspace.h"

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#include "TestPackStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const StageShadowNode = "OgreNextPackRender/Shadows";
static const char* const StageWorkspace = "OgreNextPackRender/Workspace";
static const Float32 StageFieldOfView = 40.0f;      // degrees, vertical

/*-------------------------------------------------------------------------*/

/** Three splits of a directional light */
static void
MakeStageWorkspace( void )
{GUCEF_TRACE;

    Ogre::CompositorManager2* compositor = Ogre::Root::getSingleton().getCompositorManager2();
    if ( compositor->hasWorkspaceDefinition( StageWorkspace ) )
        return;
    Ogre::ShadowNodeHelper::ShadowParamVec params;
    Ogre::ShadowNodeHelper::ShadowParam param;
    param.technique = Ogre::SHADOWMAP_PSSM;
    param.numPssmSplits = 3;
    param.atlasId = 0;
    param.resolution[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 2048, 2048 );
    param.resolution[ 1 ] = param.resolution[ 2 ] = Ogre::ShadowNodeHelper::Resolution( 1024, 1024 );
    param.atlasStart[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 0, 0 );
    param.atlasStart[ 1 ] = Ogre::ShadowNodeHelper::Resolution( 0, 2048 );
    param.atlasStart[ 2 ] = Ogre::ShadowNodeHelper::Resolution( 1024, 2048 );
    param.supportedLightTypes = 0;
    param.addLightType( Ogre::Light::LT_DIRECTIONAL );
    params.push_back( param );
    Ogre::ShadowNodeHelper::createShadowNodeWithSettings( compositor, Ogre::Root::getSingleton().getRenderSystem()->getCapabilities(), StageShadowNode, params, false );
    compositor->createBasicWorkspaceDef( StageWorkspace, Ogre::ColourValue( 0.22f, 0.27f, 0.36f, 1.0f ), Ogre::IdString( StageShadowNode ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackStage::CPackStage( UInt32 width, UInt32 height )
    : m_width( width )
    , m_height( height )
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_texture( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_image()
{GUCEF_TRACE;

    static UInt32 counter = 0;
    const Ogre::String name = ( "packstage_" + CORE::ToString( ++counter ) ).STL_String();
    Ogre::Root& root = Ogre::Root::getSingleton();
    MakeStageWorkspace();
    m_sceneManager = root.createSceneManager( Ogre::ST_GENERIC, 1, name );
    m_sceneManager->setAmbientLight( Ogre::ColourValue( 0.55f, 0.6f, 0.7f ), Ogre::ColourValue( 0.35f, 0.32f, 0.28f ), Ogre::Vector3::UNIT_Y );

    m_camera = m_sceneManager->createCamera( name );
    m_camera->setFOVy( Ogre::Degree( StageFieldOfView ) );
    m_camera->setAspectRatio( (Ogre::Real) width / (Ogre::Real) height );

    Ogre::Light* light = m_sceneManager->createLight();
    m_sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( light );
    light->setType( Ogre::Light::LT_DIRECTIONAL );
    light->setDirection( Ogre::Vector3( -0.5f, -0.75f, -0.6f ).normalisedCopy() );
    light->setPowerScale( Ogre::Math::PI * 1.2f );

    m_texture = root.getRenderSystem()->getTextureGpuManager()->createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    m_texture->setResolution( width, height );
    m_texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM_SRGB );
    m_texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    m_workspace = root.getCompositorManager2()->addWorkspace( m_sceneManager, m_texture, m_camera, StageWorkspace, true );
    Look( Ogre::AxisAlignedBox( -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f ), 30.0f, 20.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

CPackStage::~CPackStage()
{GUCEF_TRACE;

    Ogre::Root& root = Ogre::Root::getSingleton();
    root.getCompositorManager2()->removeWorkspace( m_workspace );
    root.getRenderSystem()->getTextureGpuManager()->destroyTexture( m_texture );
    m_sceneManager->clearScene( true );
    root.destroySceneManager( m_sceneManager );
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager&
CPackStage::GetSceneManager( void )
{GUCEF_TRACE;

    return *m_sceneManager;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera&
CPackStage::GetCamera( void )
{GUCEF_TRACE;

    return *m_camera;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CPackStage::GetTexture( void )
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

void
CPackStage::Look( const Ogre::AxisAlignedBox& box, Float32 yaw, Float32 pitch, Float32 fill )
{GUCEF_TRACE;

    const Float32 toRadians = 3.14159265f / 180.0f;
    const Ogre::Vector3 at = box.getCenter();
    const Float32 radius = box.getHalfSize().length();
    const Ogre::Vector3 direction( cosf( pitch * toRadians ) * sinf( yaw * toRadians ), sinf( pitch * toRadians ), cosf( pitch * toRadians ) * cosf( yaw * toRadians ) );
    const Ogre::Vector3 right = Ogre::Vector3::UNIT_Y.crossProduct( direction ).normalisedCopy();
    const Ogre::Vector3 up = direction.crossProduct( right );
    const Float32 slopeY = tanf( StageFieldOfView * 0.5f * toRadians ) * fill;
    const Float32 slopeX = slopeY * (Float32) m_width / (Float32) m_height;

    // near enough that the corners of the box reach the part of the picture to fill
    Float32 distance = 0.0f;
    for ( UInt32 c=0; c<8; ++c )
    {
        const Ogre::Vector3 corner = Ogre::Vector3( 0 != ( c & 1 ) ? 1.0f : -1.0f, 0 != ( c & 2 ) ? 1.0f : -1.0f, 0 != ( c & 4 ) ? 1.0f : -1.0f ) * box.getHalfSize();
        const Float32 depth = corner.dotProduct( direction );
        distance = std::max( distance, std::max( depth + fabsf( corner.dotProduct( right ) ) / slopeX, depth + fabsf( corner.dotProduct( up ) ) / slopeY ) );
    }
    m_camera->setPosition( at + direction * distance );
    m_camera->lookAt( at );
    m_camera->setNearClipDistance( distance * 0.02f );
    m_camera->setFarClipDistance( distance * 60.0f );
    m_sceneManager->setShadowFarDistance( distance + radius * 6.0f );
    m_sceneManager->setShadowDirectionalLightExtrusionDistance( distance + radius * 6.0f );
}

/*-------------------------------------------------------------------------*/

void
CPackStage::Draw( void )
{GUCEF_TRACE;

    Ogre::Root& root = Ogre::Root::getSingleton();
    for ( UInt32 frame=0; frame<3; ++frame )
    {
        root.renderOneFrame();
        root.getRenderSystem()->getTextureGpuManager()->waitForStreamingCompletion();
    }
    root.renderOneFrame();
    m_image.convertFromTexture( m_texture, 0, 0 );
}

/*-------------------------------------------------------------------------*/

const Ogre::Image2&
CPackStage::GetPicture( void ) const
{GUCEF_TRACE;

    return m_image;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackStage::CountDifferent( const Ogre::Image2& other, Int32 tolerance ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    const Ogre::TextureBox mine = m_image.getData( 0 );
    const Ogre::TextureBox theirs = other.getData( 0 );
    for ( UInt32 y=0; y<m_height; ++y )
        for ( UInt32 x=0; x<m_width; ++x )
        {
            const UInt8* a = static_cast< const UInt8* >( mine.at( x, y, 0 ) );
            const UInt8* b = static_cast< const UInt8* >( theirs.at( x, y, 0 ) );
            bool isDifferent = false;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Int32 difference = (Int32) a[ c ] - (Int32) b[ c ];
                isDifferent = isDifferent || difference > tolerance || difference < -tolerance;
            }
            count += isDifferent ? 1 : 0;
        }
    return count;
}

/*-------------------------------------------------------------------------*/

Float32
CPackStage::GetMean( void ) const
{GUCEF_TRACE;

    Float64 sum = 0.0;
    const Ogre::TextureBox box = m_image.getData( 0 );
    for ( UInt32 y=0; y<m_height; ++y )
        for ( UInt32 x=0; x<m_width; ++x )
            for ( UInt32 c=0; c<3; ++c )
                sum += (Float64) static_cast< const UInt8* >( box.at( x, y, 0 ) )[ c ];
    return (Float32) ( sum / ( 3.0 * m_width * m_height ) );
}

/*-------------------------------------------------------------------------*/

bool
CPackStage::Save( const CORE::CString& filePath ) const
{GUCEF_TRACE;

    CORE::CFileAccess file( filePath, "wb" );
    if ( !file.Opened() )
        return false;
    const CORE::CString header = "P6\n" + CORE::ToString( m_width ) + " " + CORE::ToString( m_height ) + "\n255\n";
    bool written = 1 == file.Write( header.C_String(), header.ByteSize() - 1, 1 );
    GUCEF::vector< UInt8 > row( m_width * 3 );
    const Ogre::TextureBox box = m_image.getData( 0 );
    for ( UInt32 y=0; y<m_height; ++y )
    {
        for ( UInt32 x=0; x<m_width; ++x )
            for ( UInt32 c=0; c<3; ++c )
                row[ x * 3 + c ] = static_cast< const UInt8* >( box.at( x, y, 0 ) )[ c ];
        written = 1 == file.Write( &row[ 0 ], (UInt32) row.size(), 1 ) && written;
    }
    file.Close();
    return written;
}

/*-------------------------------------------------------------------------*/
