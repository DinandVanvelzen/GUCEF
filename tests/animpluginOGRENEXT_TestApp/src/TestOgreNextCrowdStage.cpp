/*
 *  animpluginOGRENEXT_TestApp: tests of the GUCEF plugin joining gucefANIMATION and Ogre-Next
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
#include <string.h>

#include "OgreCamera.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreMeshManager.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubMesh2.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorShadowNode.h"
#include "Compositor/OgreCompositorWorkspace.h"


#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#include "TestOgreNextCrowdStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const PluginGroup = "OgreNextCrowdTest";
const char* const GroundName = "animpluginOGRENEXT_TestApp/CrowdGround";
const char* const ShadowNode = "animpluginOGRENEXT_TestApp/CrowdShadows";
const char* const PlainWorkspace = "animpluginOGRENEXT_TestApp/CrowdWorkspace";
const char* const ShadowWorkspace = "animpluginOGRENEXT_TestApp/CrowdShadowWorkspace";

/*-------------------------------------------------------------------------*/

void
AddPlugin( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgreNextPlugin" );
    entry->SetAttribute( "LoadFailAllowed", false );
}

/*-------------------------------------------------------------------------*/

bool
SetUp( const char* renderSystemPlugin, const char* renderer )
{GUCEF_TRACE;

    // makes the plugin manager of the OgreNext plugins and the root
    PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance();
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", PluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPlugin( *group, renderSystemPlugin );
    AddPlugin( *group, "OgreNextPlugin_GucefVFS" );
    AddPlugin( *group, "OgreNextPlugin_ParticleFX" );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector available;
    setup.GetAvailableRenderers( available );
    bool found = false;
    for ( size_t i=0; i<available.size(); ++i )
        found = found || available[ i ].Equals( renderer, false );
    if ( !found )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup::SRenderSystemOption offscreen;
    offscreen.renderer = "OpenGL 3+ Rendering Subsystem";
    offscreen.name = "Interface";
    offscreen.value = "Headless EGL / PBuffer";
    setup.AddRenderSystemOption( offscreen );
    setup.SetGucefPbs( true );
    Ogre::NameValuePairList windowParameters;
    if ( 0 == strcmp( "Vulkan", renderer ) )
        windowParameters[ "windowType" ] = "null";
    return setup.InitialiseRoot( renderer ) && GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( "CrowdWindow", 64, 64, false, &windowParameters ) && setup.RegisterHlms();
}

/*-------------------------------------------------------------------------*/

void
TearDown( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( PluginGroup );
    pluginControl.ClearMetaDataFromGroup( PluginGroup );
    PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

/** Three splits of a directional light, the first of 2048 texels and the others of 1024 */
void
MakeShadowNode( void )
{GUCEF_TRACE;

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
    Ogre::ShadowNodeHelper::createShadowNodeWithSettings( Ogre::Root::getSingleton().getCompositorManager2(), Ogre::Root::getSingleton().getRenderSystem()->getCapabilities(), ShadowNode, params, false );
}

/*-------------------------------------------------------------------------*/

/** The mesh and the material of the ground, which stay with the root */
Ogre::MeshPtr
GetGround( void )
{GUCEF_TRACE;

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( GroundName );
    if ( mesh )
        return mesh;
    Ogre::HlmsPbsDatablock* datablock = static_cast< Ogre::HlmsPbsDatablock* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS )->createDatablock( GroundName, GroundName,
                Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
    datablock->setDiffuse( Ogre::Vector3( 0.2f, 0.22f, 0.18f ) );
    datablock->setRoughness( 1.0f );
    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
    const Ogre::String oldName = Ogre::String( GroundName ) + "/v1";
    Ogre::v1::MeshPtr oldMesh = Ogre::v1::MeshManager::getSingleton().createPlane( oldName, group, Ogre::Plane( Ogre::Vector3::UNIT_Y, 0.0f ), 1000.0f, 1000.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Z );
    mesh = Ogre::MeshManager::getSingleton().createByImportingV1( GroundName, group, oldMesh.get(), true, true, true );
    mesh->load();
    mesh->getSubMesh( 0 )->setMaterialName( GroundName );
    Ogre::v1::MeshManager::getSingleton().remove( oldMesh );
    return mesh;
}

}

/*-------------------------------------------------------------------------*/

void
RunOnCrowdRenderers( const char* suite, void ( *tests )( const char* renderer ), UInt32 traits )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    static const char* const renderers[][ 2 ] = { { "Metal", "OgreNextRenderSystem_Metal" } };
    #else
    static const char* const renderers[][ 2 ] = { { "OpenGL", "OgreNextRenderSystem_GL3Plus" }, { "Vulkan", "OgreNextRenderSystem_Vulkan" } };
    #endif
    const UInt32 rendererCount = sizeof( renderers ) / sizeof( renderers[ 0 ] );
    const CORE::CString only = CORE::GetEnv( "GUCEF_TEST_OGRENEXT_RENDERER" );
    for ( UInt32 r=0; r<rendererCount; ++r )
    {
        if ( !only.IsNULLOrEmpty() && !only.Equals( renderers[ r ][ 0 ], false ) )
            continue;
        bool ready = false;
        const CORE::CString name = CORE::CString( suite ) + " on " + renderers[ r ][ 0 ] + ": the OgreNext systems with a window without a display";
        GUCEF_TESTFW_CLASSIFIED_TESTCASE( name.C_String(), traits )
            if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
                GUCEF_TESTFW_SKIP( "GUCEF_TEST_RENDER_GPU=0" );
            try
            {
                ready = SetUp( renderers[ r ][ 1 ], renderers[ r ][ 0 ] );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Crowd tests: " << e.getFullDescription() );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            if ( !ready )
            {
                TearDown();
                GUCEF_TESTFW_SKIP( "the renderer cannot be used on this system" );
            }
        GUCEF_TESTFW_TESTCASE_END
        if ( ready )
        {
            tests( renderers[ r ][ 0 ] );
            TearDown();
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCrowdStage::CCrowdStage( UInt32 width, UInt32 height, bool withShadows, UInt32 workerCount, Ogre::CompositorWorkspaceListener* listener )
    : m_width( width )
    , m_height( height )
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_texture( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_image()
{GUCEF_TRACE;

    static UInt32 counter = 0;
    const Ogre::String name = ( "crowd_" + CORE::ToString( ++counter ) ).STL_String();
    Ogre::Root& root = Ogre::Root::getSingleton();
    m_sceneManager = root.createSceneManager( Ogre::ST_GENERIC, workerCount, name );
    m_sceneManager->setShadowDirectionalLightExtrusionDistance( 300.0f );
    m_sceneManager->setShadowFarDistance( 300.0f );
    m_sceneManager->setAmbientLight( Ogre::ColourValue( 0.25f, 0.28f, 0.32f ), Ogre::ColourValue( 0.18f, 0.16f, 0.14f ), Ogre::Vector3::UNIT_Y );

    m_camera = m_sceneManager->createCamera( "crowdcamera" );
    m_camera->setFOVy( Ogre::Degree( 40.0f ) );
    m_camera->setAspectRatio( (Ogre::Real) width / (Ogre::Real) height );
    m_camera->setNearClipDistance( 1.0f );
    m_camera->setFarClipDistance( 1000.0f );
    Look( Ogre::Vector3::ZERO, 20.0f, 55.0f );

    Ogre::Light* light = m_sceneManager->createLight();
    m_sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( light );
    light->setType( Ogre::Light::LT_DIRECTIONAL );
    light->setDirection( Ogre::Vector3( 0.6f, -0.8f, -0.5f ).normalisedCopy() );
    light->setPowerScale( 2.0f );

    Ogre::Item* ground = m_sceneManager->createItem( GetGround(), Ogre::SCENE_STATIC );
    m_sceneManager->getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC )->attachObject( ground );

    m_texture = root.getRenderSystem()->getTextureGpuManager()->createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    m_texture->setResolution( width, height );
    m_texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM_SRGB );
    m_texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );

    Ogre::CompositorManager2* compositor = root.getCompositorManager2();
    const char* workspace = withShadows ? ShadowWorkspace : PlainWorkspace;
    if ( !compositor->hasWorkspaceDefinition( workspace ) )
    {
        if ( withShadows )
            MakeShadowNode();
        compositor->createBasicWorkspaceDef( workspace, Ogre::ColourValue( 0.1f, 0.1f, 0.15f, 1.0f ), withShadows ? Ogre::IdString( ShadowNode ) : Ogre::IdString() );
    }
    m_workspace = compositor->addWorkspace( m_sceneManager, m_texture, m_camera, workspace, true );
    if ( GUCEF_NULL != listener )
        m_workspace->addListener( listener );
}

/*-------------------------------------------------------------------------*/

CCrowdStage::~CCrowdStage()
{GUCEF_TRACE;

    Ogre::Root& root = Ogre::Root::getSingleton();
    root.getCompositorManager2()->removeWorkspace( m_workspace );
    root.getRenderSystem()->getTextureGpuManager()->destroyTexture( m_texture );
    root.destroySceneManager( m_sceneManager );
}

/*-------------------------------------------------------------------------*/

void
CCrowdStage::Look( const Ogre::Vector3& at, Float32 distance, Float32 pitch )
{GUCEF_TRACE;

    const Float32 angle = pitch * 3.14159265f / 180.0f;
    m_camera->setPosition( at + Ogre::Vector3( 0.0f, sinf( angle ), cosf( angle ) ) * distance );
    m_camera->lookAt( at );
}

/*-------------------------------------------------------------------------*/

void
CCrowdStage::Draw( bool withPicture )
{GUCEF_TRACE;

    Ogre::Root::getSingleton().renderOneFrame();
    if ( withPicture )
        m_image.convertFromTexture( m_texture, 0, 0 );
}

/*-------------------------------------------------------------------------*/

void
CCrowdStage::SetEnabled( bool isEnabled )
{GUCEF_TRACE;

    m_workspace->setEnabled( isEnabled );
}

/*-------------------------------------------------------------------------*/

Int32
CCrowdStage::GetByte( UInt32 x, UInt32 y, UInt32 channel ) const
{GUCEF_TRACE;

    return (Int32) static_cast< const UInt8* >( m_image.getData( 0 ).at( x, y, 0 ) )[ channel ];
}

/*-------------------------------------------------------------------------*/

Float32
CCrowdStage::GetDifference( const Ogre::Image2& other, UInt32 x0, UInt32 y0, UInt32 x1, UInt32 y1 ) const
{GUCEF_TRACE;

    Float64 sum = 0.0;
    const Ogre::TextureBox box = other.getData( 0 );
    for ( UInt32 y=y0; y<y1; ++y )
        for ( UInt32 x=x0; x<x1; ++x )
            for ( UInt32 c=0; c<3; ++c )
                sum += fabs( (Float64) GetByte( x, y, c ) - (Float64) static_cast< const UInt8* >( box.at( x, y, 0 ) )[ c ] );
    return (Float32) ( sum / ( 3.0 * ( x1 - x0 ) * ( y1 - y0 ) ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CCrowdStage::CountDifferent( const Ogre::Image2& other, Int32 tolerance ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    const Ogre::TextureBox box = other.getData( 0 );
    for ( UInt32 y=0; y<m_height; ++y )
        for ( UInt32 x=0; x<m_width; ++x )
        {
            bool isDifferent = false;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Int32 difference = GetByte( x, y, c ) - (Int32) static_cast< const UInt8* >( box.at( x, y, 0 ) )[ c ];
                isDifferent = isDifferent || difference > tolerance || difference < -tolerance;
            }
            count += isDifferent ? 1 : 0;
        }
    return count;
}

/*-------------------------------------------------------------------------*/

void
CCrowdStage::Save( const CORE::CString& name ) const
{GUCEF_TRACE;

    const CORE::CString directory = CORE::GetEnv( "GUCEF_TEST_SHOT_DIR" );
    if ( directory.IsNULLOrEmpty() )
        return;
    CORE::CFileAccess file( CORE::CombinePath( directory, name + ".ppm" ), "wb" );
    const CORE::CString header = "P6\n" + CORE::ToString( m_width ) + " " + CORE::ToString( m_height ) + "\n255\n";
    file.Write( header.C_String(), header.ByteSize() - 1, 1 );
    GUCEF::vector< UInt8 > row( m_width * 3 );
    for ( UInt32 y=0; y<m_height; ++y )
    {
        for ( UInt32 x=0; x<m_width; ++x )
            for ( UInt32 c=0; c<3; ++c )
                row[ x * 3 + c ] = (UInt8) GetByte( x, y, c );
        file.Write( &row[ 0 ], (UInt32) row.size(), 1 );
    }
    file.Close();
}

/*-------------------------------------------------------------------------*/
