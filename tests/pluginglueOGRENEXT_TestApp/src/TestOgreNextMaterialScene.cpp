/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include "OgreRoot.h"
#include "OgreArchive.h"
#include "OgreCamera.h"
#include "OgreHighLevelGpuProgram.h"
#include "OgreArchiveManager.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreItem.h"
#include "OgreEntity.h"
#include "OgreLight.h"
#include "OgreMeshManager.h"
#include "OgreRenderSystem.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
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

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextEffects.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSupport.h"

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
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SceneMesh = "pluginglueOGRENEXT_TestApp/MaterialPlane";
const char* const SceneWorkspace = "pluginglueOGRENEXT_TestApp/MaterialWorkspace";
const char* const SceneShadowWorkspace = "pluginglueOGRENEXT_TestApp/MaterialShadowWorkspace";
const char* const SceneShadowNode = "pluginglueOGRENEXT_TestApp/MaterialShadowNode";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialTestPbs::CMaterialTestPbs( Ogre::Archive* dataFolder, Ogre::ArchiveVec* libraryFolders )
    : GUCEF::PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs( dataFolder, libraryFolders )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialTestPbs::~CMaterialTestPbs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialTestPbs::GetShaderCount( void ) const
{GUCEF_TRACE;

    return (UInt32) mShaderCodeCache.size();
}

/*-------------------------------------------------------------------------*/

void
CMaterialTestPbs::GetTexts( TTextVector& texts ) const
{GUCEF_TRACE;

    texts.clear();
    for ( size_t s=0; s<mShaderCodeCache.size(); ++s )
    {
        for ( UInt32 stage=Ogre::VertexShader; stage<=Ogre::PixelShader; ++stage )
        {
            const Ogre::GpuProgramPtr& program = mShaderCodeCache[ s ].shaders[ stage ];
            texts.push_back( program ? CORE::CString( program->getSource().c_str() ) : CORE::CString() );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The folder of the templates of another language: that of the renderer is one of the three */
static CORE::CString
GetFolderOfLanguage( const Ogre::String& folder, const char* languageFolder )
{GUCEF_TRACE;

    return CORE::CString( folder.c_str() ).ReplaceSubstr( "/GLSL", languageFolder ).ReplaceSubstr( "/HLSL", languageFolder ).ReplaceSubstr( "/Metal", languageFolder );
}

/*-------------------------------------------------------------------------*/

void
CMaterialTestPbs::MakeTextsOfLanguage( const CORE::CString& language, TTextVector& texts )
{GUCEF_TRACE;

    const ShaderCodeCacheVec made( mShaderCodeCache );
    const char* const folder = "hlsl" == language ? "/HLSL" : "/Metal";
    const Ogre::String ownProfile = mShaderProfile;
    const Ogre::String ownFileExt = mShaderFileExt;
    const Ogre::IdString ownSyntax = mShaderSyntax;

    Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
    Ogre::ArchiveVec ownLibraries = getPiecesLibraryAsArchiveVec();
    Ogre::Archive* ownData = mDataFolder;
    Ogre::ArchiveVec libraries( ownLibraries );
    for ( size_t l=0; l<libraries.size(); ++l )
    {
        const CORE::CString name = GetFolderOfLanguage( libraries[ l ]->getName(), folder );
        if ( name != libraries[ l ]->getName().c_str() )
            libraries[ l ] = archives.load( name.C_String(), "GucefVFS", true );
    }
    Ogre::Archive* data = archives.load( GetFolderOfLanguage( mDataFolder->getName(), folder ).C_String(), "GucefVFS", true );
    reloadFrom( data, &libraries );

    mShaderProfile = language.C_String();
    mShaderSyntax = language.C_String();
    mShaderFileExt = "hlsl" == language ? ".hlsl" : ".metal";
    mShaderCodeCache.clear();
    for ( size_t s=0; s<made.size(); ++s )
    {
        ShaderCodeCache code( made[ s ].mergedCache.pieces );
        code.mergedCache.setProperties = made[ s ].mergedCache.setProperties;
        compileShaderCode( code );
    }
    GetTexts( texts );
    reloadFrom( ownData, &ownLibraries );
    mShaderProfile = ownProfile;
    mShaderFileExt = ownFileExt;
    mShaderSyntax = ownSyntax;
    mShaderCodeCache = made;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTestPbs::IsInOtherLanguages( const char* expected )
{GUCEF_TRACE;

    const char* const languages[ 2 ] = { "hlsl", "metal" };
    for ( UInt32 l=0; l<2; ++l )
    {
        TTextVector texts;
        MakeTextsOfLanguage( languages[ l ], texts );
        bool isFound = false;
        for ( size_t i=0; i<texts.size(); ++i )
        {
            if ( texts[ i ].HasSubstr( "@insertpiece" ) >= 0 || texts[ i ].HasSubstr( "@property" ) >= 0 || texts[ i ].HasSubstr( "@value" ) >= 0 )
                return false;
            isFound = isFound || texts[ i ].HasSubstr( expected ) >= 0;
        }
        if ( !isFound )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CMaterialTestPbs*
CMaterialTestPbs::Register( bool withLibrary )
{GUCEF_TRACE;

    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
    Ogre::Hlms* registered = hlmsManager->getHlms( Ogre::HLMS_PBS );
    Ogre::Archive* data = registered->getDataFolder();
    Ogre::ArchiveVec libraries = registered->getPiecesLibraryAsArchiveVec();
    const bool hasLibrary = !libraries.empty() && libraries.back()->getName().find( LibraryFolder ) != Ogre::String::npos;
    if ( hasLibrary && !withLibrary )
        libraries.pop_back();
    if ( !hasLibrary && withLibrary )
        libraries.push_back( Ogre::ArchiveManager::getSingleton().load( CORE::CString( "pluginglueOGRENEXT/" ).C_String() + Ogre::String( LibraryFolder ), "GucefVFS", true ) );
    // the destructor of the HLMS needs the manager for both, which it has no more after it is unregistered
    registered->destroyAllDatablocks();
    registered->_clearShaderCache();
    hlmsManager->unregisterHlms( Ogre::HLMS_PBS );
    CMaterialTestPbs* hlms = OGRE_NEW CMaterialTestPbs( data, &libraries );
    hlmsManager->registerHlms( hlms );
    hlms->loadLtcMatrix();
    MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/EffectBody", Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );   // the one of the mesh
    return hlms;
}

/*-------------------------------------------------------------------------*/

CMaterialTestScene::CMaterialTestScene( bool withShadows, const char* workspace, UInt32 size )
    : m_rig()
    , m_camera( GUCEF_NULL )
    , m_texture( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_size( size )
    , m_image()
{GUCEF_TRACE;

    static UInt32 counter = 0;
    Ogre::Root& root = Ogre::Root::getSingleton();
    m_camera = m_rig.sm->createCamera( "materialcamera" );
    m_camera->setPosition( 0.0f, 0.0f, 6.0f );
    m_camera->lookAt( 0.0f, 0.0f, 0.0f );
    m_camera->setFOVy( Ogre::Degree( 45.0f ) );
    m_camera->setAspectRatio( 1.0f );
    m_camera->setNearClipDistance( 0.1f );
    m_camera->setFarClipDistance( 100.0f );
    m_rig.sm->setShadowDirectionalLightExtrusionDistance( 50.0f );
    m_rig.sm->setShadowFarDistance( 50.0f );

    Ogre::TextureGpuManager* textures = root.getRenderSystem()->getTextureGpuManager();
    m_texture = textures->createTexture( ( "MaterialPicture" + CORE::UInt32ToString( ++counter ) ).STL_String(), Ogre::GpuPageOutStrategy::Discard,
                                         Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    m_texture->setResolution( size, size );
    m_texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    m_texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );

    Ogre::CompositorManager2* compositor = root.getCompositorManager2();
    if ( GUCEF_NULL == workspace )
        workspace = withShadows ? SceneShadowWorkspace : SceneWorkspace;
    if ( !compositor->hasWorkspaceDefinition( workspace ) )
    {
        if ( withShadows )
            MakeMaterialTestShadowNode( SceneShadowNode );
        compositor->createBasicWorkspaceDef( workspace, Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 1.0f ), withShadows ? Ogre::IdString( SceneShadowNode ) : Ogre::IdString() );
    }
    m_workspace = compositor->addWorkspace( m_rig.sm, m_texture, m_camera, workspace, true );
}

/*-------------------------------------------------------------------------*/

CMaterialTestScene::~CMaterialTestScene()
{GUCEF_TRACE;

    Ogre::Root& root = Ogre::Root::getSingleton();
    root.getCompositorManager2()->removeWorkspace( m_workspace );
    root.getRenderSystem()->getTextureGpuManager()->destroyTexture( m_texture );
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
CMaterialTestScene::AddItem( const char* datablock, const Ogre::Vector3& position, Ogre::Real size )
{GUCEF_TRACE;

    Ogre::SceneNode* node = GUCEF_NULL;
    Ogre::Item* item = MakeEffectTestItem( m_rig.sm, SceneMesh, node );
    item->getSubItem( 0 )->setDatablock( datablock );
    node->setPosition( position );
    node->setScale( size, size, size );
    return item;
}

/*-------------------------------------------------------------------------*/

Ogre::v1::Entity*
CMaterialTestScene::AddEntity( const char* datablock, const Ogre::Vector3& position, Ogre::Real size )
{GUCEF_TRACE;

    const Ogre::String& group = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    const Ogre::String name = Ogre::String( SceneMesh ) + "Entity";
    if ( !Ogre::v1::MeshManager::getSingleton().getByName( name, group ) )
        Ogre::v1::MeshManager::getSingleton().createPlane( name, group, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ), 1.0f, 1.0f );
    Ogre::v1::Entity* entity = m_rig.sm->createEntity( name, group );
    entity->setDatablock( datablock );
    Ogre::SceneNode* node = m_rig.sm->getRootSceneNode()->createChildSceneNode();
    node->attachObject( entity );
    node->setPosition( position );
    node->setScale( size, size, size );
    return entity;
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
CMaterialTestScene::AddLight( Ogre::uint32 type, const Ogre::Vector3& position, const Ogre::Vector3& direction, Ogre::Real power )
{GUCEF_TRACE;

    Ogre::Light* light = m_rig.sm->createLight();
    Ogre::SceneNode* node = m_rig.sm->getRootSceneNode()->createChildSceneNode();
    node->attachObject( light );
    light->setType( (Ogre::Light::LightTypes) type );
    light->setPowerScale( power );
    node->setPosition( position );
    light->setDirection( direction.normalisedCopy() );
    return light;
}

/*-------------------------------------------------------------------------*/

void
CMaterialTestScene::Draw( void )
{GUCEF_TRACE;

    Ogre::Root::getSingleton().renderOneFrame();
    m_image.convertFromTexture( m_texture, 0, 0 );
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialTestScene::Byte( Ogre::Real x, Ogre::Real y, UInt32 channel ) const
{GUCEF_TRACE;

    const Ogre::Real halfWidth = 6.0f * (Ogre::Real) tan( 22.5 * 3.14159265358979 / 180.0 );
    const UInt32 column = (UInt32) ( ( x / halfWidth * 0.5f + 0.5f ) * (Ogre::Real) m_size );
    const UInt32 row = (UInt32) ( ( 0.5f - y / halfWidth * 0.5f ) * (Ogre::Real) m_size );
    return (Int32) static_cast< const UInt8* >( m_image.getData( 0 ).at( column, row, 0 ) )[ channel ];
}

/*-------------------------------------------------------------------------*/

bool
CMaterialTestScene::Is( Ogre::Real x, Ogre::Real y, Int32 r, Int32 g, Int32 b, Int32 tolerance ) const
{GUCEF_TRACE;

    const bool same = abs( Byte( x, y, 0 ) - r ) <= tolerance && abs( Byte( x, y, 1 ) - g ) <= tolerance && abs( Byte( x, y, 2 ) - b ) <= tolerance;
    if ( !same )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Material tests: the point " << x << "," << y << " is " << Byte( x, y, 0 ) << "," << Byte( x, y, 1 ) << "," << Byte( x, y, 2 )
            << ", expected " << r << "," << g << "," << b );
    return same;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
CMaterialTestScene::GetSceneManager( void ) const
{GUCEF_TRACE;

    return m_rig.sm;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
CMaterialTestScene::GetCamera( void ) const
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

const Ogre::Image2&
CMaterialTestScene::GetPicture( void ) const
{GUCEF_TRACE;

    return m_image;
}

/*-------------------------------------------------------------------------*/

CLookTestScene::CLookTestScene( bool sRgbTarget, UInt32 size )
    : scene( false )
    , look()
    , m_target( GUCEF_NULL )
    , m_size( size )
    , m_image()
{GUCEF_TRACE;

    static UInt32 counter = 0;
    m_target = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( ( "LookPicture" + CORE::UInt32ToString( ++counter ) ).STL_String(), Ogre::GpuPageOutStrategy::Discard,
                                                                                                    Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
    m_target->setResolution( size, size );
    m_target->setPixelFormat( sRgbTarget ? Ogre::PFG_RGBA8_UNORM_SRGB : Ogre::PFG_RGBA8_UNORM );
    m_target->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    // the values of the other tests are those of the light of the lights alone
    look.Enable( PLUGINGLUE::OGRENEXT::COgreNextSceneLook::FEATURE_INDIRECT_LIGHT, false );
    // and the texels at an edge those of its two sides
    look.Enable( PLUGINGLUE::OGRENEXT::COgreNextSceneLook::FEATURE_ANTIALIASING, false );
}

/*-------------------------------------------------------------------------*/

CLookTestScene::~CLookTestScene()
{GUCEF_TRACE;

    look.Destroy();
    Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyTexture( m_target );
}

/*-------------------------------------------------------------------------*/

bool
CLookTestScene::Create( const MATERIAL::CSceneLookDefinition& definition, const char* resourceGroup )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( look.Create( scene.GetSceneManager(), m_target, scene.GetCamera(), definition, resourceGroup, problem ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Look tests: " << problem );
    return false;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
CLookTestScene::AddLamp( const Ogre::Vector3& colour, Ogre::Real x, Ogre::Real y, Ogre::Real size )
{GUCEF_TRACE;

    static UInt32 counter = 0;
    const CORE::CString name = "pluginglueOGRENEXT_TestApp/Lamp" + CORE::UInt32ToString( ++counter );
    Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( name.C_String(), Ogre::Vector3::ZERO );
    datablock->setSpecular( Ogre::Vector3::ZERO );
    datablock->setEmissive( colour );
    return scene.AddItem( name.C_String(), Ogre::Vector3( x, y, 0.0f ), size );
}

/*-------------------------------------------------------------------------*/

void
CLookTestScene::Draw( Float32 deltaSeconds )
{GUCEF_TRACE;

    look.Update( deltaSeconds );
    Ogre::Root::getSingleton().renderOneFrame();
    m_image.convertFromTexture( m_target, 0, 0 );
}

/*-------------------------------------------------------------------------*/

Int32
CLookTestScene::Byte( Ogre::Real x, Ogre::Real y, UInt32 channel ) const
{GUCEF_TRACE;

    const Ogre::Real halfWidth = 6.0f * 0.414213562f;
    return (Int32) static_cast< const UInt8* >( m_image.getData( 0 ).at( (size_t) ( ( x / halfWidth * 0.5f + 0.5f ) * (Ogre::Real) m_size ), (size_t) ( ( 0.5f - y / halfWidth * 0.5f ) * (Ogre::Real) m_size ), 0 ) )[ channel ];
}

/*-------------------------------------------------------------------------*/

bool
CLookTestScene::Shows( Ogre::Real x, Ogre::Real y, const Float32 display[ 3 ], Int32 tolerance ) const
{GUCEF_TRACE;

    const Float32 linear[ 3 ] = { MATH::SrgbToLinear< Float32 >( display[ 0 ] ), MATH::SrgbToLinear< Float32 >( display[ 1 ] ), MATH::SrgbToLinear< Float32 >( display[ 2 ] ) };
    return Is( x, y, linear, tolerance );
}

/*-------------------------------------------------------------------------*/

bool
CLookTestScene::Is( Ogre::Real x, Ogre::Real y, const Float32 colour[ 3 ], Int32 tolerance ) const
{GUCEF_TRACE;

    bool same = true;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 clamped = colour[ c ] < 0.0f ? 0.0f : ( colour[ c ] > 1.0f ? 1.0f : colour[ c ] );
        const Int32 expected = (Int32) ( MATH::LinearToSrgb< Float32 >( clamped ) * 255.0f + 0.5f );
        if ( abs( Byte( x, y, c ) - expected ) > tolerance )
        {
            same = false;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Look tests: the point " << x << "," << y << " has " << Byte( x, y, c ) << " in channel " << c << ", expected " << expected );
        }
    }
    return same;
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CLookTestScene::GetRay( Ogre::Real x, Ogre::Real y ) const
{GUCEF_TRACE;

    const Ogre::Real width = 12.0f * 0.414213562f / (Ogre::Real) m_size;
    const Ogre::Vector3 inView( ( Ogre::Math::Floor( x / width ) + 0.5f ) * width, ( Ogre::Math::Ceil( y / width ) - 0.5f ) * width, -6.0f );
    return scene.GetCamera()->getDerivedOrientation() * inView.normalisedCopy();
}

/*-------------------------------------------------------------------------*/

const Ogre::Image2&
CLookTestScene::GetPicture( void ) const
{GUCEF_TRACE;

    return m_image;
}

/*-------------------------------------------------------------------------*/

CContentGroup::CContentGroup( void )
    : m_dir( MakeCleanTestDir( "scenecontent" ) )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_dir, GetName(), false, false, "/ogn_scene_content" );
    Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "/ogn_scene_content", "GucefVFS", GetName() );
}

/*-------------------------------------------------------------------------*/

CContentGroup::~CContentGroup()
{GUCEF_TRACE;

    Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( GetName() );
    Ogre::ArchiveManager::getSingleton().unload( "/ogn_scene_content" );
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( GetName() );
    RemoveTestWorkDir();
}

/*-------------------------------------------------------------------------*/

const char*
CContentGroup::GetName( void )
{GUCEF_TRACE;

    return "ogn_scene_content";
}

/*-------------------------------------------------------------------------*/

void
CContentGroup::AddPage( const char* name, UInt32 size, const Ogre::ColourValue& first, const Ogre::ColourValue& perColumn, const Ogre::ColourValue& perRow,
                        Ogre::PixelFormatGpu format ) const
{GUCEF_TRACE;

    Ogre::Image2 image;
    image.createEmptyImage( size, size, 1, Ogre::TextureTypes::Type2D, format );
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
            image.setColourAt( first + perColumn * (Ogre::Real) x + perRow * (Ogre::Real) y, x, y, 0 );
    }
    image.save( ( m_dir + "/" + name ).STL_String(), 0, 1 );
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CContentGroup::AddCube( const char* name, const Ogre::ColourValue faces[ 6 ] ) const
{GUCEF_TRACE;

    Ogre::Image2 image;
    image.createEmptyImage( 4, 4, 6, Ogre::TextureTypes::TypeCube, Ogre::PFG_RGBA16_FLOAT );
    for ( UInt32 texel=0; texel<96; ++texel )
        image.setColourAt( faces[ texel / 16 ], texel % 4, texel / 4 % 4, texel / 16 );
    image.save( ( m_dir + "/" + name ).STL_String(), 0, 1 );
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CContentGroup::AddText( const char* name, const CORE::CString& text ) const
{GUCEF_TRACE;

    CORE::WriteStringAsTextFile( m_dir + "/" + name, text );
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CContentGroup::AddFile( const char* name, const CORE::CDynamicBuffer& content ) const
{GUCEF_TRACE;

    {
        CORE::CFileAccess file( m_dir + "/" + name, "wb" );
        file.Write( content.GetConstBufferPtr(), content.GetDataSize(), 1 );
    }
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CContentGroup::Refresh( void ) const
{GUCEF_TRACE;

    Ogre::ResourceGroupManager::getSingleton().removeResourceLocation( "/ogn_scene_content", GetName() );
    Ogre::ArchiveManager::getSingleton().unload( "/ogn_scene_content" );
    Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "/ogn_scene_content", "GucefVFS", GetName() );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPbsDatablock*
MakeMaterialTestDatablock( const char* name, const Ogre::Vector3& diffuse )
{GUCEF_TRACE;

    Ogre::Hlms* hlms = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS );
    Ogre::HlmsPbsDatablock* datablock = static_cast< Ogre::HlmsPbsDatablock* >( hlms->getDatablock( name ) );
    if ( GUCEF_NULL == datablock )
        datablock = static_cast< Ogre::HlmsPbsDatablock* >( hlms->createDatablock( name, name, Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
    datablock->setDiffuse( diffuse );
    datablock->setRoughness( 1.0f );
    return datablock;
}

/*-------------------------------------------------------------------------*/

void
MakeMaterialTestShadowNode( const char* name )
{GUCEF_TRACE;

    Ogre::ShadowNodeHelper::ShadowParamVec params;
    Ogre::ShadowNodeHelper::ShadowParam param;
    param.technique = Ogre::SHADOWMAP_FOCUSED;
    param.numPssmSplits = 0;
    param.atlasId = 0;
    param.resolution[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 512, 512 );
    param.atlasStart[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 0, 0 );
    param.supportedLightTypes = 0;
    param.addLightType( Ogre::Light::LT_DIRECTIONAL );
    params.push_back( param );
    Ogre::ShadowNodeHelper::createShadowNodeWithSettings( Ogre::Root::getSingleton().getCompositorManager2(), Ogre::Root::getSingleton().getRenderSystem()->getCapabilities(), name, params, false );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
MakeMaterialTestTexture( const char* name, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* texture = textures->findTextureNoThrow( name );
    if ( GUCEF_NULL != texture )
        return texture;
    Ogre::Image2 image;
    image.createEmptyImage( 4, 4, 1, Ogre::TextureTypes::Type2DArray, Ogre::PFG_RGBA8_UNORM );
    for ( UInt32 y=0; y<4; ++y )
        for ( UInt32 x=0; x<4; ++x )
        {
            UInt8* texel = static_cast< UInt8* >( image.getData( 0 ).at( x, y, 0 ) );
            texel[ 0 ] = r;
            texel[ 1 ] = g;
            texel[ 2 ] = b;
            texel[ 3 ] = a;
        }
    texture = textures->createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
    texture->setResolution( 4, 4, 1 );
    texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
    image.uploadTo( texture, 0, 0 );
    return texture;
}

/*-------------------------------------------------------------------------*/

void
SaveMaterialTestPicture( const CORE::CString& name, const Ogre::Image2& picture )
{GUCEF_TRACE;

    CORE::CString path = CORE::GetEnv( "GUCEF_TEST_PICTURES" );
    if ( path.IsNULLOrEmpty() )
        return;
    CORE::AppendToPath( path, name + ".ppm" );
    CORE::CFileAccess file( path, "wb" );
    const CORE::CString header = "P6 " + CORE::ToString( picture.getWidth() ) + " " + CORE::ToString( picture.getHeight() ) + " 255\n";
    file.Write( header.C_String(), header.ByteSize() - 1, 1 );
    GUCEF::vector< UInt8 > row( (size_t) picture.getWidth() * 3 );
    for ( UInt32 y=0; y<picture.getHeight(); ++y )
    {
        const UInt8* texel = static_cast< const UInt8* >( picture.getData( 0 ).at( 0, y, 0 ) );
        for ( size_t x=0; x<picture.getWidth(); ++x )
            for ( size_t c=0; c<3; ++c )
                row[ x * 3 + c ] = texel[ x * 4 + c ];
        file.Write( &row[ 0 ], (UInt32) row.size(), 1 );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CompareMaterialTestPictures( const Ogre::Image2& a, const Ogre::Image2& b, Int32 tolerance, Float32& mean )
{GUCEF_TRACE;

    mean = 255.0f;
    if ( 0 == a.getWidth() || a.getWidth() != b.getWidth() || a.getHeight() != b.getHeight() )
        return 1.0f;
    UInt64 sum = 0;
    UInt32 different = 0;
    for ( UInt32 y=0; y<a.getHeight(); ++y )
        for ( UInt32 x=0; x<a.getWidth(); ++x )
        {
            const UInt8* first = static_cast< const UInt8* >( a.getData( 0 ).at( x, y, 0 ) );
            const UInt8* second = static_cast< const UInt8* >( b.getData( 0 ).at( x, y, 0 ) );
            Int32 most = 0;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Int32 difference = abs( (Int32) first[ c ] - (Int32) second[ c ] );
                most = difference > most ? difference : most;
                sum += (UInt64) difference;
            }
            if ( most > tolerance )
                ++different;
        }
    const Float32 pixels = (Float32) a.getWidth() * (Float32) a.getHeight();
    mean = (Float32) sum / ( pixels * 3.0f );
    return (Float32) different / pixels;
}

/*-------------------------------------------------------------------------*/

void
RunOnMaterialTestRenderers( const char* suite, void ( *tests )( const char* renderer ) )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    static const char* const renderers[][ 2 ] = { { "Metal", "OgreNextRenderSystem_Metal" } };
    #else
    static const char* const renderers[][ 2 ] = { { "OpenGL", "OgreNextRenderSystem_GL3Plus" }, { "Vulkan", "OgreNextRenderSystem_Vulkan" } };
    #endif
    const UInt32 rendererCount = sizeof( renderers ) / sizeof( renderers[ 0 ] );
    for ( UInt32 r=0; r<rendererCount; ++r )
    {
        bool ready = false;
        const CORE::CString name = CORE::CString( suite ) + " on " + renderers[ r ][ 0 ] + ": the OgreNext systems with a window without a display";
        GUCEF_TESTFW_TESTCASE( name.C_String() )
            if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
                GUCEF_TESTFW_SKIP( "GUCEF_TEST_RENDER_GPU=0" );
            try
            {
                ready = SetUpEffectSystems( renderers[ r ][ 1 ], renderers[ r ][ 0 ] );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Material tests: " << e.getFullDescription() );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            if ( !ready )
            {
                TearDownEffectSystems();
                GUCEF_TESTFW_SKIP( "the renderer cannot be used on this system" );
            }
        GUCEF_TESTFW_TESTCASE_END
        if ( ready )
        {
            tests( renderers[ r ][ 0 ] );
            TearDownEffectSystems();
        }
    }
}

/*-------------------------------------------------------------------------*/
