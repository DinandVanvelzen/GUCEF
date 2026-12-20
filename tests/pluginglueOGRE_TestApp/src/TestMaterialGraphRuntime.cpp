/*
 *  pluginglueOGRE_TestApp: Tests of the run time of material graphs: the vertex stage compiler, the graph library, the
 *  parameter collection registry, the wind settings and the graph in the transform state GUCEF_Transform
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

#include <stdlib.h>
#include <math.h>
#include <exception>

#include "OgreRoot.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreException.h"
#include "OgreArchiveManager.h"
#include "OgreEntity.h"
#include "OgreSubMesh.h"
#include "OgreMesh.h"
#include "OgreSkeletonManager.h"
#include "OgreSkeleton.h"
#include "OgreSkeletonInstance.h"
#include "OgreBone.h"
#include "OgreScriptCompiler.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreGpuProgram.h"
#include "OgreMatrix3.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#include "pluginglueOGRE_CWindSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"

#include "TestSupport.h"
#include "TestMaterialGraphRuntime.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive;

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

typedef MATERIAL::CMaterialGraph                        TGraph;
typedef MATERIAL::CMaterialGraphEvaluator               TEvaluator;
typedef PLUGINGLUE::OGRE::CMaterialGraphCompiler        TCompiler;
typedef PLUGINGLUE::OGRE::CMaterialGraphLibrary         TLibrary;
typedef PLUGINGLUE::OGRE::CMaterialParameterCollectionRegistry TRegistry;
typedef PLUGINGLUE::OGRE::CTransformSubRenderState      TTransform;
typedef PLUGINGLUE::OGRE::CInstanceBatchBuilder         TBuilder;
typedef SFX::CInstanceBatchFile            TBatchFile;
typedef GUCEF::vector< Int32 >                          TIds;

const char* const OgrePluginGroup = "ogrematerialgraphtests";
const char* const TestGroup = "pluginglueOGRE_TestApp.MaterialGraphTests";
const char* const BaseMaterial = "pluginglueOGRE_TestApp/MaterialGraphQuad";
const char* const QuadMesh = "pluginglueOGRE_TestApp/MaterialGraphQuad.mesh";
const char* const SkinMesh = "pluginglueOGRE_TestApp/MaterialGraphSkinned.mesh";
const char* const SkinSkeleton = "pluginglueOGRE_TestApp/MaterialGraphSkinned.skeleton";
const Float32 CameraDistance = 20.0f;
const Float32 FieldOfView = 0.78539816339f;     /* 45 degrees, vertical */
const UInt32 ViewWidth = 320;
const UInt32 ViewHeight = 240;
/** How far, in pixels, the centre of a quad drawn by the GPU may be from where the CPU evaluator puts it */
const Float32 PixelTolerance = 0.1f;
/**
 *  The turn of every quad about the view axis: the edges cross the pixels at every phase, so the centre of the covered
 *  pixels is the centre of the quad to a small part of a pixel (the edges of an unturned quad move it up to half a pixel)
 */
const Float32 QuadTurn = 0.4f;
/** The half size of the window of pixels around a quad: a turned 2 by 2 quad reaches 21 pixels from its centre */
const Int32 WindowRadius = 28;

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-4f )
{
    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

/** A node of an op, its width from the widths of the operands; -1 when the op does not take them */
Int32
Op( TGraph& graph, const char* op, const TIds& in, const CORE::CDataNode* attributes = GUCEF_NULL )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<in.size(); ++i )
        widths.push_back( graph.nodes[ in[ i ] ].width );
    CORE::CDataNode none;
    const UInt32 width = TGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : none );
    return 0 == width ? -1 : graph.AddNode( op, in, width, attributes );
}

TIds Ids( void ) { return TIds(); }
TIds Ids( Int32 a ) { return TIds( 1, a ); }
TIds Ids( Int32 a, Int32 b ) { TIds ids( 1, a ); ids.push_back( b ); return ids; }
TIds Ids( Int32 a, Int32 b, Int32 c ) { TIds ids = Ids( a, b ); ids.push_back( c ); return ids; }
TIds Ids( Int32 a, Int32 b, Int32 c, Int32 d ) { TIds ids = Ids( a, b, c ); ids.push_back( d ); return ids; }

Int32 K1( TGraph& graph, Float32 a ) { return graph.AddConstant( &a, 1 ); }
Int32 K3( TGraph& graph, Float32 a, Float32 b, Float32 c ) { const Float32 v[ 3 ] = { a, b, c }; return graph.AddConstant( v, 3 ); }

/** A node of an op with one attribute */
Int32
OpWith( TGraph& graph, const char* op, const TIds& in, const char* attribute, const CORE::CVariant& value )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    attributes.SetAttribute( attribute, value );
    return Op( graph, op, in, &attributes );
}

/*-------------------------------------------------------------------------*/

/** A sampler for graphs without textures */
class CNoTextures : public TEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        return false;
    }
};

/*-------------------------------------------------------------------------*/

/** The point of a graph on the CPU: an object at 'pivot', seen from the camera of the test scenes */
TEvaluator::SContext
MakeContext( const Ogre::Vector3& pivot, Float32 time = 0.0f, Float32 gameTime = 0.0f )
{GUCEF_TRACE;

    TEvaluator::SContext context;
    for ( UInt32 c=0; c<3; ++c )
    {
        context.objectPosition[ c ] = pivot[ c ];
        context.worldPosition[ c ] = pivot[ c ];
        context.cameraPosition[ c ] = 2 == c ? CameraDistance : 0.0f;
        for ( UInt32 k=0; k<3; ++k )
            context.objectToWorld[ c ][ k ] = c == k ? 1.0f : 0.0f;
        context.objectToWorld[ c ][ 3 ] = pivot[ c ];
    }
    context.time = time;
    context.gameTime = gameTime;
    return context;
}

/*-------------------------------------------------------------------------*/

/** The world position offset of a graph on the CPU; the collections take the values of the registry, a parameter can be given */
bool
EvaluateOffset( const TGraph& graph, const TEvaluator::SContext& context, Ogre::Vector3& offset, const char* parameter = GUCEF_NULL, const Float32* values = GUCEF_NULL, UInt32 count = 0 )
{GUCEF_TRACE;

    CNoTextures sampler;
    TEvaluator evaluator( graph, sampler );
    if ( GUCEF_NULL != parameter )
        evaluator.SetParameter( parameter, values, count );
    UInt32 index = 0;
    for ( const CORE::CDataNode* c = graph.collections.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext(), ++index )
    {
        TRegistry& registry = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if ( registry.GetValue( c->GetAttributeValueOrChildValueByName( "collection" ).AsString(), c->GetAttributeValueOrChildValueByName( "parameter" ).AsString(), value ) )
            evaluator.SetCollectionValue( index, value, graph.GetCollectionWidth( index ) );
    }
    Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    UInt32 width = 0;
    if ( !evaluator.Evaluate( "worldPositionOffset", context, out, width ) || 3 != width || !evaluator.GetProblems().empty() )
        return false;
    offset = Ogre::Vector3( out[ 0 ], out[ 1 ], out[ 2 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

/** The Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator, a red quad mesh of 2 by 2 metres and a skinned copy of it */
bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_MaterialGraph", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;

    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( BaseMaterial, TestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
    pass->setCullingMode( Ogre::CULL_NONE );

    Ogre::ManualObject quad( "quad" );
    quad.begin( BaseMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, TestGroup );
    const float corners[ 4 ][ 2 ] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad.position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
        quad.normal( 0.0f, 0.0f, 1.0f );
        quad.colour( 1.0f, 0.0f, 0.0f, 1.0f );
    }
    quad.triangle( 0, 1, 2 );
    quad.triangle( 0, 2, 3 );
    quad.end();
    Ogre::MeshPtr mesh = quad.convertToMesh( QuadMesh, TestGroup );

    // the skinned copy: one bone, every vertex on it with weight 1
    Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().create( SkinSkeleton, TestGroup );
    skeleton->createBone( "root" );
    skeleton->setBindingPose();
    Ogre::MeshPtr skinned = mesh->clone( SkinMesh, TestGroup );
    Ogre::SubMesh* subMesh = skinned->getSubMesh( 0 );
    const size_t vertexCount = subMesh->useSharedVertices ? skinned->sharedVertexData->vertexCount : subMesh->vertexData->vertexCount;
    for ( size_t v=0; v<vertexCount; ++v )
    {
        Ogre::VertexBoneAssignment assignment;
        assignment.vertexIndex = (unsigned int) v;
        assignment.boneIndex = 0;
        assignment.weight = 1.0f;
        subMesh->addBoneAssignment( assignment );
    }
    skinned->_notifySkeleton( skeleton );
    skinned->_compileBoneAssignments();
    return LoadJsonCodec();
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** Parses a material script into the test group */
void
ParseMaterialScript( const Ogre::String& script )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, TestGroup );
}

/*-------------------------------------------------------------------------*/

/** An unlit vertex coloured material with the shader generator states 'states' */
void
MakeMaterial( const Ogre::String& name, const Ogre::String& states )
{GUCEF_TRACE;

    ParseMaterialScript( "material " + name + "\n{\n technique\n {\n  pass\n  {\n   lighting off\n   diffuse vertexcolour\n   ambient vertexcolour\n"
                         "   cull_hardware none\n   rtshader_system\n   {\n" + states + "\n   }\n  }\n }\n}\n" );
}

/*-------------------------------------------------------------------------*/

/** Adds a graph to the library of the runtime under a name and makes a material that applies it */
bool
AddGraphMaterial( const Ogre::String& name, const TGraph& graph, const Ogre::String& extra = Ogre::String(), const Ogre::String& before = Ogre::String() )
{GUCEF_TRACE;

    CORE::CString problem;
    TLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
    library.Remove( name );
    if ( !library.Add( name, graph, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphRuntime tests: the graph " << name << " is refused: " << problem );
        return false;
    }
    MakeMaterial( name, before + "    gucef_transform graph \"" + name + "\"" + extra );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The GUCEF_Transform state that made the programs of the generated technique of a material (the state of the target
 *  render state of its first pass, not the template of the material); NULL when it has none
 */
const TTransform*
FindTransform( const Ogre::String& material )
{GUCEF_TRACE;

    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( material, TestGroup );
    if ( !found )
        return GUCEF_NULL;
    for ( unsigned short t=0; t<found->getNumTechniques(); ++t )
    {
        Ogre::Technique* technique = found->getTechnique( t );
        if ( technique->getSchemeName() != Ogre::MSN_SHADERGEN || 0 == technique->getNumPasses() )
            continue;
        const Ogre::Any& data = technique->getPass( 0 )->getUserObjectBindings().getUserAny( Ogre::RTShader::TargetRenderState::UserKey );
        if ( !data.has_value() )
            continue;
        const Ogre::RTShader::TargetRenderStatePtr state = Ogre::any_cast< Ogre::RTShader::TargetRenderStatePtr >( data );
        return state ? static_cast< const TTransform* >( state->getSubRenderState( TTransform::GetTypeName() ) ) : GUCEF_NULL;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The source of the vertex program of the generated technique of a material, for the log when a check fails */
Ogre::String
GeneratedVertexProgram( const Ogre::String& material )
{GUCEF_TRACE;

    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( material, TestGroup );
    if ( !found )
        return Ogre::String();
    for ( unsigned short t=0; t<found->getNumTechniques(); ++t )
    {
        Ogre::Technique* technique = found->getTechnique( t );
        if ( technique->getSchemeName() != Ogre::MSN_SHADERGEN || 0 == technique->getNumPasses() )
            continue;
        const Ogre::GpuProgramPtr& program = technique->getPass( 0 )->getVertexProgram();
        if ( program )
            return program->getSource();
    }
    return Ogre::String();
}

/*-------------------------------------------------------------------------*/

/** A scene seen from (0, 0, 20) down the negative z axis into a texture */
class CGraphScene
{
    public:

    explicit CGraphScene( const char* textureName )
        : m_sceneManager( GUCEF_NULL ), m_camera( GUCEF_NULL ), m_pixels( (size_t) ViewWidth * ViewHeight * 4 ), m_texture(), m_target( GUCEF_NULL ), m_entityCount( 0 )
    {
        m_sceneManager = Ogre::Root::getSingleton().createSceneManager();
        m_camera = m_sceneManager->createCamera( "camera" );
        m_camera->setNearClipDistance( 0.5f );
        m_camera->setFarClipDistance( 200.0f );
        m_camera->setFOVy( Ogre::Radian( FieldOfView ) );
        m_camera->setAspectRatio( (Ogre::Real) ViewWidth / (Ogre::Real) ViewHeight );
        Ogre::SceneNode* cameraNode = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->setPosition( 0, 0, CameraDistance );
        cameraNode->attachObject( m_camera );

        m_texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewWidth, ViewHeight, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( m_camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CGraphScene()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( m_sceneManager );
    }

    Ogre::SceneManager& GetSceneManager( void ) { return *m_sceneManager; }

    const GUCEF::vector< UInt8 >& GetPixels( void ) const { return m_pixels; }

    /** An entity of a mesh with a material at a position */
    Ogre::Entity* AddEntity( const char* mesh, const Ogre::String& material, const Ogre::Vector3& position )
    {
        Ogre::Entity* entity = m_sceneManager->createEntity( "entity" + Ogre::StringConverter::toString( ++m_entityCount ), mesh, TestGroup );
        entity->setMaterialName( material, TestGroup );
        m_sceneManager->getRootSceneNode()->createChildSceneNode( position, Ogre::Quaternion( Ogre::Radian( QuadTurn ), Ogre::Vector3::UNIT_Z ) )->attachObject( entity );
        return entity;
    }

    void Draw( void )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        m_target->update();
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, ViewWidth, ViewHeight ), Ogre::PixelBox( ViewWidth, ViewHeight, 1, Ogre::PF_BYTE_RGBA, &m_pixels[ 0 ] ) );
    }

    /** The pixel position (x right, y down, pixel centres at .5) of a world point */
    void Project( const Ogre::Vector3& world, Float32& px, Float32& py ) const
    {
        const Ogre::Vector4 clip = m_camera->getProjectionMatrix() * ( m_camera->getViewMatrix() * Ogre::Vector4( world.x, world.y, world.z, 1.0f ) );
        px = ( clip.x / clip.w + 1.0f ) * 0.5f * (Float32) ViewWidth;
        py = ( 1.0f - clip.y / clip.w ) * 0.5f * (Float32) ViewHeight;
    }

    /**
     *  How far the centre of the red pixels in a window around where a world point is seen is from that point, in pixels;
     *  false when the window has no red or red on its border (the quad is not wholly inside it)
     */
    bool MeasureFrom( const Ogre::Vector3& world, Int32 radius, Float32& dx, Float32& dy ) const
    {
        Float32 px = 0.0f, py = 0.0f;
        Project( world, px, py );
        const Int32 cx = (Int32) floorf( px ), cy = (Int32) floorf( py );
        Float64 sx = 0.0, sy = 0.0;
        UInt32 count = 0;
        for ( Int32 y=cy-radius; y<=cy+radius; ++y )
        {
            for ( Int32 x=cx-radius; x<=cx+radius; ++x )
            {
                if ( x < 0 || y < 0 || x >= (Int32) ViewWidth || y >= (Int32) ViewHeight )
                    continue;
                const UInt8* p = &m_pixels[ ( (size_t) y * ViewWidth + x ) * 4 ];
                if ( p[ 0 ] < 128 )
                    continue;
                if ( y == cy-radius || y == cy+radius || x == cx-radius || x == cx+radius )
                    return false;
                sx += x + 0.5;
                sy += y + 0.5;
                ++count;
            }
        }
        if ( count < 16 )
            return false;
        dx = (Float32) ( sx / count ) - px;
        dy = (Float32) ( sy / count ) - py;
        return true;
    }

    /** Whether the quad around a world point is drawn there within the tolerance; logs the error */
    bool SeesQuadAt( const Ogre::Vector3& world, const char* what, Int32 radius = WindowRadius ) const
    {
        Float32 dx = 0.0f, dy = 0.0f;
        const bool isFound = MeasureFrom( world, radius, dx, dy );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphRuntime tests: " << what << ": expected centre (" << world.x << ", " << world.y << ", " << world.z
            << "), GPU - CPU " << ( isFound ? "" : "(not found) " ) << dx << ", " << dy << " pixels" );
        return isFound && fabsf( dx ) <= PixelTolerance && fabsf( dy ) <= PixelTolerance;
    }

    private:

    CGraphScene( const CGraphScene& src );
    CGraphScene& operator=( const CGraphScene& src );

    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    GUCEF::vector< UInt8 > m_pixels;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
    UInt32 m_entityCount;
};

/*-------------------------------------------------------------------------*/

/** RotateAboutAxis( axis (0, 0, 1), angle pi / 2, pivot 0, position (1, 0, 0) ): the offset of a quarter turn, (-1, 1, 0) */
TGraph
MakeRotateGraph( void )
{GUCEF_TRACE;

    TGraph graph;
    const Int32 rotated = Op( graph, "rotateAboutAxis", Ids( K3( graph, 0.0f, 0.0f, 1.0f ), K1( graph, 1.57079632679f ), K3( graph, 0.0f, 0.0f, 0.0f ), K3( graph, 1.0f, 0.0f, 0.0f ) ) );
    graph.outputs[ "worldPositionOffset" ] = rotated;
    return graph;
}

/*-------------------------------------------------------------------------*/

void
TestCompilerWithoutGpu( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "MaterialGraphCompiler: the calls of a vertex stage as text, its inputs, and the ops the vertex stage refuses by name" )
        try
        {
            // the CPU reference of the quarter turn
            TGraph rotate = MakeRotateGraph();
            CORE::CString problem;
            ASSERT_TRUE( rotate.Validate( problem ) );
            Ogre::Vector3 offset;
            ASSERT_TRUE( EvaluateOffset( rotate, MakeContext( Ogre::Vector3::ZERO ), offset ) );
            ASSERT_TRUE( Near( -1.0f, offset.x ) && Near( 1.0f, offset.y ) && Near( 0.0f, offset.z ) );

            CORE::CString text;
            ASSERT_TRUE( TCompiler::CompileToText( rotate, TGraph::STAGE_VERTEX, text, problem ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphRuntime tests: the vertex stage of the rotation:\n" << text );
            ASSERT_TRUE( text.HasSubstr( "# worldPositionOffset" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( "GUCEF_MG_RotateAboutAxis(" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( "out = GUCEF_MG_ToEngine(" ) >= 0 );
            // the pixel stage of a graph without surface outputs: every output takes its default
            ASSERT_TRUE( TCompiler::CompileToText( rotate, TGraph::STAGE_PIXEL, text, problem ) );

            // a scalar output is broadcast; the world position is an input of the vertex stage
            TGraph scalar;
            const Int32 position = OpWith( scalar, "worldPosition", Ids(), "kind", "absolute" );
            scalar.outputs[ "worldPositionOffset" ] = Op( scalar, "length", Ids( position ) );
            ASSERT_TRUE( TCompiler::CompileToText( scalar, TGraph::STAGE_VERTEX, text, problem ) );
            ASSERT_TRUE( text.HasSubstr( "vec3_splat(" ) >= 0 && text.HasSubstr( "input:worldPosition" ) >= 0 );
            UInt32 needs = 0;
            CORE::CString::StringSet textures;
            ASSERT_TRUE( TCompiler::GetVertexStageNeeds( scalar, TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, needs, textures, problem ) );
            ASSERT_TRUE( 0 != ( needs & ( 1u << TCompiler::VERTEX_INPUT_WORLD_POSITION ) ) && textures.empty() );
            ASSERT_TRUE( TCompiler::GetVertexStageNeeds( scalar, TCompiler::VERTEX_OUTPUT_POSITION_OS, needs, textures, problem ) && 0 == needs );
            Ogre::Vector3 broadcast;
            ASSERT_TRUE( EvaluateOffset( scalar, MakeContext( Ogre::Vector3( 3.0f, 4.0f, 0.0f ) ), broadcast ) );
            ASSERT_TRUE( Near( 5.0f, broadcast.x ) && Near( 5.0f, broadcast.y ) && Near( 5.0f, broadcast.z ) );

            // ddx in the cone of the offset: refused by the graph and by the compiler
            TGraph derivative;
            derivative.outputs[ "worldPositionOffset" ] = Op( derivative, "ddx", Ids( OpWith( derivative, "worldPosition", Ids(), "kind", "absolute" ) ) );
            problem.Clear();
            ASSERT_FALSE( derivative.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "ddx" ) >= 0 );
            problem.Clear();
            ASSERT_FALSE( TCompiler::CompileToText( derivative, TGraph::STAGE_VERTEX, text, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "ddx" ) >= 0 );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetVertexStageNeeds( derivative, TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "ddx" ) >= 0 );

            // speedTreeWind: a block that is not there is a constant 0
            TGraph tree;
            const Float32 block[ 4 ] = { 1.0f, 0.0f, 0.0f, 1.0f };
            const Int32 treePosition = K3( tree, 0.0f, 1.0f, 0.0f );
            const Int32 treeNormal = K3( tree, 0.0f, 0.0f, 1.0f );
            const Int32 wind = tree.AddConstant( block, 4 );
            TIds treeIn = Ids( treePosition, treeNormal, wind, K1( tree, 0.5f ) );
            treeIn.push_back( tree.AddConstant( block, 4 ) );
            tree.outputs[ "worldPositionOffset" ] = tree.AddNode( "speedTreeWind", treeIn, 3 );
            ASSERT_TRUE( TCompiler::CompileToText( tree, TGraph::STAGE_VERTEX, text, problem ) );
            ASSERT_TRUE( text.HasSubstr( "GUCEF_MG_TreeWind(" ) >= 0 );

            TGraph custom;
            CORE::CDataNode code;
            code.SetAttribute( "code", "return Unknown( 0, 1, 0 );" );
            code.SetAttribute( "language", "hlsl" );
            code.SetAttribute( "outputWidth", 3 );
            custom.outputs[ "worldPositionOffset" ] = custom.AddNode( "custom", Ids(), 3, &code );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetVertexStageNeeds( custom, TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "custom" ) >= 0 && problem.HasSubstr( "Unknown" ) >= 0 );

            // the code that can be read, and the position of a decal
            code.SetAttribute( "code", "return float3( 0, 1, 0 ) * 2;" );
            custom.nodes[ custom.outputs[ "worldPositionOffset" ] ].attributes = code;
            ASSERT_TRUE( TCompiler::GetVertexStageNeeds( custom, TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, needs, textures, problem ) );
            TGraph decal;
            decal.outputs[ "worldPositionOffset" ] = Op( decal, "decalPosition", Ids() );
            ASSERT_TRUE( TCompiler::GetVertexStageNeeds( decal, TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, needs, textures, problem ) );

            TGraph size;
            ASSERT_TRUE( size.AddTexture( "wind", "2d", false ) );
            const Int32 sized = size.AddNode( "textureSize", Ids( size.AddTextureNode( "wind" ) ), 2 );
            size.outputs[ "worldPositionOffset" ] = Op( size, "append", Ids( sized, K1( size, 0.0f ) ) );
            problem.Clear();
            ASSERT_TRUE( TCompiler::GetVertexStageNeeds( size, TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, needs, textures, problem ) );
            ASSERT_TRUE( 1 == textures.size() );

            // the colour of the scene is none of the vertex stage
            TGraph scene;
            scene.outputs[ "worldPositionOffset" ] = scene.AddNode( "sceneColor", Ids(), 3 );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetVertexStageNeeds( scene, TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, needs, textures, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "sceneColor" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Writes a document with a data store codec into a resource of a memory archive */
bool
StoreResource( COgreIOAccessArchive& archive, const CORE::CString& name, const CORE::CDataNode& document, const CORE::CString& codecName )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDynamicBuffer* content = GUCEF_NEW CORE::CDynamicBuffer( true );
    CORE::IOAccessPtr resource( GUCEF_NEW CORE::CDynamicBufferAccess( content, true ) );
    if ( !codec->StoreDataTree( &document, resource.GetPointerAlways() ) )
        return false;
    resource->Setpos( 0 );
    return archive.AddResource( name.STL_String(), resource );
}

/*-------------------------------------------------------------------------*/

void
TestLibrary( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "MaterialGraphLibrary: a graph loads from a .gupmatgraph.json resource and from the same document through a second codec chosen by the last extension; refused graphs and unknown codecs say why" )
        try
        {
            TGraph graph = MakeRotateGraph();
            graph.name = "rotate";
            CORE::CDataNode document;
            ASSERT_TRUE( graph.Serialize( document ) );
            TGraph derivative;
            derivative.outputs[ "worldPositionOffset" ] = Op( derivative, "ddx", Ids( OpWith( derivative, "worldPosition", Ids(), "kind", "absolute" ) ) );
            CORE::CDataNode refused;
            ASSERT_TRUE( derivative.Serialize( refused ) );

            Ogre::Archive* ogreArchive = Ogre::ArchiveManager::getSingleton().load( "materialgraphs", "GucefIOAccess", true );
            COgreIOAccessArchive* archive = COgreIOAccessArchive::FromArchive( ogreArchive, "GucefIOAccess" );
            ASSERT_TRUE( GUCEF_NULL != archive );
            if ( GUCEF_NULL == archive )
                throw std::exception();
            ASSERT_TRUE( StoreResource( *archive, "Rotate.gupmatgraph.json", document, "json" ) );
            // the binary data node codec of CORE: the last extension names it, the 'json' before it does not count
            ASSERT_TRUE( StoreResource( *archive, "Rotate.json.gupmatgraph.dnc", document, "dnc" ) );
            ASSERT_TRUE( StoreResource( *archive, "Derivative.gupmatgraph.json", refused, "json" ) );
            ASSERT_TRUE( StoreResource( *archive, "Rotate.gupmatgraph.nosuchcodec", document, "json" ) );
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "materialgraphs", "GucefIOAccess", TestGroup, true );

            TLibrary library;
            CORE::CString problem;
            const TGraph* fromJson = library.Get( "Rotate.gupmatgraph.json", problem );
            const TGraph* fromBinary = library.Get( "Rotate.json.gupmatgraph.dnc", problem, TestGroup );
            ASSERT_TRUE( GUCEF_NULL != fromJson && GUCEF_NULL != fromBinary );
            if ( GUCEF_NULL == fromJson || GUCEF_NULL == fromBinary )
                throw std::exception();
            ASSERT_TRUE( library.IsLoaded( "Rotate.gupmatgraph.json" ) && library.IsLoaded( "Rotate.json.gupmatgraph.dnc" ) );
            ASSERT_TRUE( fromJson->nodes.size() == graph.nodes.size() && fromBinary->nodes.size() == graph.nodes.size() );
            ASSERT_TRUE( "rotate" == fromJson->name && "rotate" == fromBinary->name );
            Ogre::Vector3 a, b;
            ASSERT_TRUE( EvaluateOffset( *fromJson, MakeContext( Ogre::Vector3::ZERO ), a ) && EvaluateOffset( *fromBinary, MakeContext( Ogre::Vector3::ZERO ), b ) );
            ASSERT_TRUE( Near( -1.0f, a.x ) && Near( 1.0f, a.y ) && Near( -1.0f, b.x ) && Near( 1.0f, b.y ) );
            ASSERT_TRUE( fromJson == library.Get( "Rotate.gupmatgraph.json", problem ) );

            problem.Clear();
            ASSERT_TRUE( GUCEF_NULL == library.Get( "Derivative.gupmatgraph.json", problem ) );
            ASSERT_TRUE( problem.HasSubstr( "ddx" ) >= 0 );
            problem.Clear();
            ASSERT_TRUE( GUCEF_NULL == library.Get( "Derivative.gupmatgraph.json", problem ) && !problem.IsNULLOrEmpty() );
            problem.Clear();
            ASSERT_TRUE( GUCEF_NULL == library.Get( "Rotate.gupmatgraph.nosuchcodec", problem ) );
            ASSERT_TRUE( problem.HasSubstr( "nosuchcodec" ) >= 0 );
            problem.Clear();
            ASSERT_TRUE( GUCEF_NULL == library.Get( "Missing.gupmatgraph.json", problem ) && !problem.IsNULLOrEmpty() );
            ASSERT_FALSE( library.Add( "Derivative", derivative, problem ) );
            ASSERT_TRUE( library.Add( "Added", graph, problem ) && library.IsLoaded( "Added" ) );
            library.Remove( "Added" );
            ASSERT_FALSE( library.IsLoaded( "Added" ) );
            library.Clear();
            ASSERT_FALSE( library.IsLoaded( "Rotate.gupmatgraph.json" ) );
            Ogre::ResourceGroupManager::getSingleton().removeResourceLocation( "materialgraphs", TestGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Draws the scene twice (the first frame generates the programs) and checks a quad against its CPU position */
bool
CheckQuads( CGraphScene& scene, const GUCEF::vector< Ogre::Vector3 >& expected, const char* what, const Ogre::String& material )
{GUCEF_TRACE;

    bool isRight = true;
    for ( size_t i=0; i<expected.size(); ++i )
        isRight = scene.SeesQuadAt( expected[ i ], what ) && isRight;
    if ( !isRight )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphRuntime tests: the vertex program of " << material << ":\n" << GeneratedVertexProgram( material ) );
    return isRight;
}

/*-------------------------------------------------------------------------*/

void
TestConstantOffsets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph: a constant offset (0, 0.5, 0) and the quarter turn of RotateAboutAxis move a quad where the CPU evaluator puts it" )
        try
        {
            TGraph lift;
            lift.outputs[ "worldPositionOffset" ] = K3( lift, 0.0f, 0.5f, 0.0f );
            ASSERT_TRUE( AddGraphMaterial( "MG/Lift", lift ) );
            ASSERT_TRUE( AddGraphMaterial( "MG/Rotate", MakeRotateGraph() ) );
            // a parameter with the default (0, 0.5, 0) that the material sets to (0.25, -0.75, 0)
            TGraph parameter;
            const Float32 defaults[ 3 ] = { 0.0f, 0.5f, 0.0f };
            ASSERT_TRUE( parameter.AddParameter( "lift", "float3", defaults, 3 ) );
            parameter.outputs[ "worldPositionOffset" ] = parameter.AddParameterNode( "lift" );
            ASSERT_TRUE( AddGraphMaterial( "MG/Parameter", parameter, " graph_param \"lift=0.25 -0.75 0\"" ) );

            CGraphScene scene( "pluginglueOGRE_TestApp/MaterialGraphConstant" );
            const Ogre::Vector3 positions[ 3 ] = { Ogre::Vector3( -4.0f, 0.0f, 0.0f ), Ogre::Vector3( 4.0f, 0.0f, 0.0f ), Ogre::Vector3( 0.0f, -4.0f, 0.0f ) };
            scene.AddEntity( QuadMesh, "MG/Lift", positions[ 0 ] );
            scene.AddEntity( QuadMesh, "MG/Rotate", positions[ 1 ] );
            scene.AddEntity( QuadMesh, "MG/Parameter", positions[ 2 ] );
            scene.Draw();
            scene.Draw();
            Ogre::Vector3 parameterOffset;
            const Float32 given[ 3 ] = { 0.25f, -0.75f, 0.0f };
            ASSERT_TRUE( EvaluateOffset( parameter, MakeContext( positions[ 2 ] ), parameterOffset, "lift", given, 3 ) );
            ASSERT_TRUE( Near( 0.25f, parameterOffset.x ) && Near( -0.75f, parameterOffset.y ) );
            ASSERT_TRUE( CheckQuads( scene, GUCEF::vector< Ogre::Vector3 >( 1, positions[ 2 ] + parameterOffset ), "graph_param", "MG/Parameter" ) );
            Ogre::Vector3 liftOffset, rotateOffset;
            ASSERT_TRUE( EvaluateOffset( lift, MakeContext( positions[ 0 ] ), liftOffset ) && Near( 0.5f, liftOffset.y ) );
            ASSERT_TRUE( EvaluateOffset( MakeRotateGraph(), MakeContext( positions[ 1 ] ), rotateOffset ) );
            ASSERT_TRUE( scene.SeesQuadAt( positions[ 0 ] + liftOffset, "constant (0, 0.5, 0)" ) );
            ASSERT_TRUE( scene.SeesQuadAt( positions[ 1 ] + rotateOffset, "RotateAboutAxis quarter turn" ) );
            const TTransform* transform = FindTransform( "MG/Lift" );
            ASSERT_TRUE( GUCEF_NULL != transform && transform->IsGraphApplied() && !transform->IsSkinningTakenOver() );
            if ( GUCEF_NULL == transform || !transform->IsGraphApplied() )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphRuntime tests: the vertex program of MG/Lift:\n" << GeneratedVertexProgram( "MG/Lift" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestTime( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph: sin of the real and of the game time of the registry clock, set with SetTime and SetGameTime, moves a quad as the CPU evaluator does" )
        try
        {
            TRegistry& registry = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
            registry.SetIsAdvancingWithFrames( false );
            ASSERT_FALSE( registry.IsAdvancingWithFrames() );

            TGraph graph;
            const Int32 real = Op( graph, "mul", Ids( Op( graph, "sin", Ids( OpWith( graph, "time", Ids(), "kind", "real" ) ) ), K1( graph, 2.0f ) ) );
            const Int32 game = Op( graph, "mul", Ids( Op( graph, "sin", Ids( OpWith( graph, "time", Ids(), "kind", "game" ) ) ), K1( graph, 2.0f ) ) );
            graph.outputs[ "worldPositionOffset" ] = Op( graph, "append", Ids( real, game, K1( graph, 0.0f ) ) );
            ASSERT_TRUE( AddGraphMaterial( "MG/Time", graph ) );

            CGraphScene scene( "pluginglueOGRE_TestApp/MaterialGraphTime" );
            const Ogre::Vector3 position( 0.0f, 0.0f, 0.0f );
            scene.AddEntity( QuadMesh, "MG/Time", position );
            const Float32 times[ 3 ][ 2 ] = { { 0.7f, 2.3f }, { 2.0f, -0.4f }, { 4.4f, 5.9f } };
            for ( UInt32 i=0; i<3; ++i )
            {
                registry.SetTime( times[ i ][ 0 ] );
                registry.SetGameTime( times[ i ][ 1 ] );
                scene.Draw();
                scene.Draw();
                ASSERT_TRUE( Near( times[ i ][ 0 ], (Float32) registry.GetTime() ) && Near( times[ i ][ 1 ], (Float32) registry.GetGameTime() ) );
                Ogre::Vector3 offset;
                ASSERT_TRUE( EvaluateOffset( graph, MakeContext( position, times[ i ][ 0 ], times[ i ][ 1 ] ), offset ) );
                ASSERT_TRUE( Near( 2.0f * sinf( times[ i ][ 0 ] ), offset.x ) && Near( 2.0f * sinf( times[ i ][ 1 ] ), offset.y ) );
                ASSERT_TRUE( CheckQuads( scene, GUCEF::vector< Ogre::Vector3 >( 1, position + offset ), "sin( time )", "MG/Time" ) );
            }
            // Advance moves both clocks
            registry.Advance( 0.5 );
            ASSERT_TRUE( Near( 4.9f, (Float32) registry.GetTime() ) && Near( 6.4f, (Float32) registry.GetGameTime() ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestTreeWind( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph: speedTreeWind with one block and with all of them moves a quad as the CPU evaluator does" )
        try
        {
            TRegistry& registry = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
            registry.SetIsAdvancingWithFrames( false );
            static const Float32 blocks[ 8 ][ 4 ] =
            {
                { 0.0f, 4.0f, 0.0f, 0.5f }, { 0.25f, 0.3f, 0.1f, 1.5f }, { 0.0f, 2.0f, 0.0f, 0.3f }, { 0.8f, 0.4f, 0.3f, 0.0f },
                { 1.0f, 2.0f, 0.0f, 0.4f }, { 2.0f, 0.2f, 0.7f, 0.0f }, { 0.3f, 3.0f, 0.2f, 0.5f }, { 2.0f, 0.1f, 0.4f, 0.0f }
            };
            static const Float32 windValue[ 4 ] = { 1.0f, 0.0f, 0.2f, 1.4f };
            for ( UInt32 count=1; count<=8; count+=7 )
            {
                TGraph graph;
                TIds in = Ids( K3( graph, 1.5f, 3.0f, 0.5f ), K3( graph, 0.0f, 0.6f, 0.8f ), graph.AddConstant( windValue, 4 ), OpWith( graph, "time", Ids(), "kind", "real" ) );
                for ( UInt32 b=0; b<count; ++b )
                    in.push_back( graph.AddConstant( blocks[ b ], 4 ) );
                graph.outputs[ "worldPositionOffset" ] = graph.AddNode( "speedTreeWind", in, 3 );
                const Ogre::String material = 1 == count ? "MG/TreeWind1" : "MG/TreeWind8";
                ASSERT_TRUE( AddGraphMaterial( material, graph ) );
                CGraphScene scene( ( "pluginglueOGRE_TestApp/MaterialGraph" + material ).c_str() );
                const Ogre::Vector3 position( 0.0f, 0.0f, 0.0f );
                scene.AddEntity( QuadMesh, material, position );
                for ( UInt32 t=0; t<3; ++t )
                {
                    const Float32 time = 0.4f + 1.7f * (Float32) t;
                    registry.SetTime( time );
                    scene.Draw();
                    scene.Draw();
                    Ogre::Vector3 offset;
                    ASSERT_TRUE( EvaluateOffset( graph, MakeContext( position, time, 0.0f ), offset ) );
                    ASSERT_TRUE( offset.length() > 0.1f );
                    ASSERT_TRUE( CheckQuads( scene, GUCEF::vector< Ogre::Vector3 >( 1, position + offset ), "speedTreeWind", material ) );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** offset = ( n( p * 0.37 ), n( p * 0.37 + c ), 0 ) * 1.5 of the object position p, n the 3D noise of a function or a 2D Unity noise */
TGraph
MakeNoiseGraph( const char* function )
{GUCEF_TRACE;

    TGraph graph;
    const Int32 pivot = OpWith( graph, "objectPosition", Ids(), "kind", "pivot" );
    const Int32 scaled = Op( graph, "mul", Ids( pivot, K1( graph, 0.37f ) ) );
    const Int32 moved = Op( graph, "add", Ids( scaled, K3( graph, 5.2f, 1.3f, 7.7f ) ) );
    Int32 first = -1, second = -1;
    const CORE::CString name( function );
    if ( name.StartsWith( "unity" ) )
    {
        const Int32 uvA = OpWith( graph, "swizzle", Ids( scaled ), "mask", "xy" );
        const Int32 uvB = OpWith( graph, "swizzle", Ids( moved ), "mask", "xy" );
        if ( "unityVoronoi" == name )
        {
            const Int32 a = Op( graph, "unityVoronoi", Ids( uvA, K1( graph, 2.0f ), K1( graph, 3.0f ) ) );
            first = OpWith( graph, "swizzle", Ids( a ), "mask", "x" );
            second = OpWith( graph, "swizzle", Ids( a ), "mask", "y" );
        }
        else
        {
            first = Op( graph, function, Ids( uvA, K1( graph, 4.0f ) ) );
            second = Op( graph, function, Ids( uvB, K1( graph, 4.0f ) ) );
        }
    }
    else
    {
        CORE::CDataNode attributes;
        attributes.SetAttribute( "function", function );
        attributes.SetAttribute( "levels", 2 );
        attributes.SetAttribute( "scale", 1.3f );
        first = Op( graph, "noise", Ids( scaled ), &attributes );
        second = Op( graph, "noise", Ids( moved ), &attributes );
    }
    const Int32 offset = Op( graph, "append", Ids( first, second, K1( graph, 0.0f ) ) );
    graph.outputs[ "worldPositionOffset" ] = Op( graph, "mul", Ids( offset, K1( graph, 1.5f ) ) );
    return graph;
}

/*-------------------------------------------------------------------------*/

void
TestNoise( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph: the noise functions of the object position give the GPU the offsets of the CPU evaluator" )
        try
        {
            const char* functions[] = { "simplex", "perlinGradient", "fastGradient", "gradient", "value", "voronoi", "unityGradientNoise", "unitySimpleNoise", "unityVoronoi" };
            const Ogre::Vector3 positions[ 3 ] = { Ogre::Vector3( -6.0f, -2.0f, 0.0f ), Ogre::Vector3( 0.0f, 1.3f, 0.0f ), Ogre::Vector3( 5.0f, -0.7f, 1.0f ) };
            for ( UInt32 f=0; f<sizeof( functions ) / sizeof( functions[ 0 ] ); ++f )
            {
                const TGraph graph = MakeNoiseGraph( functions[ f ] );
                const Ogre::String material = Ogre::String( "MG/Noise/" ) + functions[ f ];
                ASSERT_TRUE( AddGraphMaterial( material, graph ) );
                CGraphScene scene( ( "pluginglueOGRE_TestApp/MaterialGraph" + material ).c_str() );
                GUCEF::vector< Ogre::Vector3 > expected;
                Float32 spread = 0.0f;
                for ( UInt32 i=0; i<3; ++i )
                {
                    scene.AddEntity( QuadMesh, material, positions[ i ] );
                    Ogre::Vector3 offset;
                    ASSERT_TRUE( EvaluateOffset( graph, MakeContext( positions[ i ] ), offset ) );
                    expected.push_back( positions[ i ] + offset );
                    spread += fabsf( offset.x - 0.75f ) + fabsf( offset.y - 0.75f );
                }
                scene.Draw();
                scene.Draw();
                // the noise is not flat
                ASSERT_TRUE( spread > 0.05f );
                if ( !CORE::CString( functions[ f ] ).StartsWith( "unitySimple" ) && !CORE::CString( functions[ f ] ).StartsWith( "unityVoronoi" ) )
                {
                    ASSERT_TRUE( CheckQuads( scene, expected, functions[ f ], material ) );
                    continue;
                }
                // Unity's lattice hash is frac( sin( x ) * 43758.5453 ) (Voronoi: * 46839.32): it magnifies the error of
                // the sin of the GPU, as in Unity itself, so the GPU gives values of the range of the noise that the CPU
                // matches only roughly: the quads are drawn within the range of the offsets
                for ( UInt32 i=0; i<3; ++i )
                {
                    const Ogre::Vector3 middle = positions[ i ] + Ogre::Vector3( 0.75f, 0.75f, 0.0f );
                    Float32 dx = 0.0f, dy = 0.0f;
                    ASSERT_TRUE( scene.MeasureFrom( middle, WindowRadius + 12, dx, dy ) );
                    Float32 px = 0.0f, py = 0.0f, qx = 0.0f, qy = 0.0f;
                    scene.Project( positions[ i ], px, py );
                    scene.Project( positions[ i ] + Ogre::Vector3( 0.75f, 0.0f, 0.0f ), qx, qy );
                    const Float32 halfRange = fabsf( qx - px ) + 1.0f;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphRuntime tests: " << functions[ f ] << ": the GPU draws the quad " << dx << ", " << dy
                        << " pixels from the middle of the range (half range " << halfRange << " pixels)" );
                    ASSERT_TRUE( fabsf( dx ) <= halfRange && fabsf( dy ) <= halfRange );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestCollectionsAndWind( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph: a collection value of the registry and the wind of CWindSettings (gucef:wind) changed at run time move a quad as the CPU evaluator does" )
        try
        {
            TRegistry& registry = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
            PLUGINGLUE::OGRE::CWindSettings& wind = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetWindSettings();

            // offset = direction.xyz * strength + ( 0, lift, 0 )
            TGraph graph;
            const UInt32 direction = graph.AddCollection( TRegistry::WindCollectionName, "direction", "float4" );
            const UInt32 strength = graph.AddCollection( TRegistry::WindCollectionName, "strength", "float" );
            const UInt32 lift = graph.AddCollection( "MG/TestCollection", "lift", "float" );
            const Int32 windOffset = Op( graph, "mul", Ids( OpWith( graph, "swizzle", Ids( graph.AddCollectionNode( direction ) ), "mask", "xyz" ), graph.AddCollectionNode( strength ) ) );
            const Int32 liftOffset = Op( graph, "mul", Ids( K3( graph, 0.0f, 1.0f, 0.0f ), graph.AddCollectionNode( lift ) ) );
            graph.outputs[ "worldPositionOffset" ] = Op( graph, "add", Ids( windOffset, liftOffset ) );
            ASSERT_TRUE( AddGraphMaterial( "MG/Wind", graph ) );

            const UInt32 revision = registry.GetRevision();
            wind.SetStrength( 1.5f );
            wind.SetDirection( MATH::TFloat32Vector3D( 2.0f, 0.0f, 0.0f ) );
            registry.SetScalar( "MG/TestCollection", "lift", 0.5f );
            ASSERT_TRUE( registry.GetRevision() > revision );
            Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( registry.GetValue( TRegistry::WindCollectionName, "direction", value ) && Near( 1.0f, value[ 0 ] ) && Near( 0.0f, value[ 3 ] ) );
            ASSERT_TRUE( registry.GetValue( TRegistry::WindCollectionName, "strength", value ) && Near( 1.5f, value[ 0 ] ) );
            ASSERT_FALSE( registry.GetValue( "MG/TestCollection", "nothing", value ) );

            CGraphScene scene( "pluginglueOGRE_TestApp/MaterialGraphWind" );
            const Ogre::Vector3 position( 0.0f, 0.0f, 0.0f );
            scene.AddEntity( QuadMesh, "MG/Wind", position );
            const Float32 directions[ 3 ][ 3 ] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { -3.0f, 4.0f, 0.0f } };
            const Float32 lifts[ 3 ] = { 0.5f, 0.25f, -1.0f };
            for ( UInt32 i=0; i<3; ++i )
            {
                wind.SetDirection( MATH::TFloat32Vector3D( directions[ i ][ 0 ], directions[ i ][ 1 ], directions[ i ][ 2 ] ) );
                registry.SetScalar( "MG/TestCollection", "lift", lifts[ i ] );
                scene.Draw();
                scene.Draw();
                Ogre::Vector3 offset;
                ASSERT_TRUE( EvaluateOffset( graph, MakeContext( position ), offset ) );
                const Ogre::Vector3 unit = Ogre::Vector3( directions[ i ][ 0 ], directions[ i ][ 1 ], directions[ i ][ 2 ] ).normalisedCopy();
                ASSERT_TRUE( Near( 1.5f * unit.x, offset.x ) && Near( 1.5f * unit.y + lifts[ i ], offset.y ) );
                ASSERT_TRUE( CheckQuads( scene, GUCEF::vector< Ogre::Vector3 >( 1, position + offset ), "wind direction and collection", "MG/Wind" ) );
            }
            // a zero direction keeps the direction
            wind.SetDirection( MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f ) );
            ASSERT_TRUE( Near( -0.6f, wind.GetDirection().x ) && Near( 0.8f, wind.GetDirection().y ) );
            wind.SetStrength( 0.0f );
            wind.SetDirection( MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPositionOS( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph: positionOS, the world position taken to the space of the object plus (0, 1, 0), replaces the vertex before the transform: the turned quad moves one metre along its own y axis" )
        try
        {
            CORE::CDataNode attributes;
            attributes.SetAttribute( "from", "world" );
            attributes.SetAttribute( "to", "local" );
            attributes.SetAttribute( "kind", "position" );
            TGraph graph;
            const Int32 local = Op( graph, "transform", Ids( OpWith( graph, "worldPosition", Ids(), "kind", "absolute" ) ), &attributes );
            graph.outputs[ "positionOS" ] = Op( graph, "add", Ids( local, K3( graph, 0.0f, 1.0f, 0.0f ) ) );
            ASSERT_TRUE( AddGraphMaterial( "MG/PositionOS", graph ) );

            CGraphScene scene( "pluginglueOGRE_TestApp/MaterialGraphPositionOS" );
            const Ogre::Vector3 position( 2.0f, -1.0f, 0.0f );
            scene.AddEntity( QuadMesh, "MG/PositionOS", position );
            scene.Draw();
            scene.Draw();

            // the CPU at the centre of the quad: the object is turned about z
            const Ogre::Quaternion turn( Ogre::Radian( QuadTurn ), Ogre::Vector3::UNIT_Z );
            Ogre::Matrix3 rotation;
            turn.ToRotationMatrix( rotation );
            TEvaluator::SContext context = MakeContext( position );
            for ( UInt32 r=0; r<3; ++r )
                for ( UInt32 c=0; c<3; ++c )
                    context.objectToWorld[ r ][ c ] = rotation[ r ][ c ];
            CNoTextures sampler;
            TEvaluator evaluator( graph, sampler );
            Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            UInt32 width = 0;
            ASSERT_TRUE( evaluator.Evaluate( "positionOS", context, out, width ) && 3 == width && evaluator.GetProblems().empty() );
            ASSERT_TRUE( Near( 0.0f, out[ 0 ] ) && Near( 1.0f, out[ 1 ] ) && Near( 0.0f, out[ 2 ] ) );
            const Ogre::Vector3 expected = position + turn * Ogre::Vector3( out[ 0 ], out[ 1 ], out[ 2 ] );
            ASSERT_TRUE( CheckQuads( scene, GUCEF::vector< Ogre::Vector3 >( 1, expected ), "positionOS", "MG/PositionOS" ) );
            const TTransform* transform = FindTransform( "MG/PositionOS" );
            ASSERT_TRUE( GUCEF_NULL != transform && transform->IsGraphApplied() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestUnrealAxes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph: Unreal axes (x -Z, y +X, z +Y) and 100 units per metre: the offset (0, 0, 50) + (0, 0, 0.1 * object y) moves a quad 0.5 + 0.1 * X metres up" )
        try
        {
            TGraph graph;
            const Float32 unrealAxes[ 9 ] = { 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
            graph.SetSourceAxes( unrealAxes );
            graph.unitsPerMetre = 100.0f;
            const Int32 pivotY = OpWith( graph, "swizzle", Ids( OpWith( graph, "objectPosition", Ids(), "kind", "pivot" ) ), "mask", "00y" );
            graph.outputs[ "worldPositionOffset" ] = Op( graph, "add", Ids( K3( graph, 0.0f, 0.0f, 50.0f ), Op( graph, "mul", Ids( pivotY, K1( graph, 0.1f ) ) ) ) );
            CORE::CString problem;
            ASSERT_TRUE( graph.Validate( problem ) && !graph.HasIdentityAxes() );
            ASSERT_TRUE( AddGraphMaterial( "MG/Unreal", graph ) );

            CGraphScene scene( "pluginglueOGRE_TestApp/MaterialGraphUnreal" );
            const Ogre::Vector3 positions[ 2 ] = { Ogre::Vector3( -4.0f, 0.0f, 0.0f ), Ogre::Vector3( 4.0f, -1.0f, 2.0f ) };
            GUCEF::vector< Ogre::Vector3 > expected;
            for ( UInt32 i=0; i<2; ++i )
            {
                scene.AddEntity( QuadMesh, "MG/Unreal", positions[ i ] );
                Ogre::Vector3 offset;
                ASSERT_TRUE( EvaluateOffset( graph, MakeContext( positions[ i ] ), offset ) );
                ASSERT_TRUE( Near( 0.0f, offset.x ) && Near( 0.5f + 0.1f * positions[ i ].x, offset.y ) && Near( 0.0f, offset.z ) );
                expected.push_back( positions[ i ] + offset );
            }
            scene.Draw();
            scene.Draw();
            ASSERT_TRUE( CheckQuads( scene, expected, "Unreal axes", "MG/Unreal" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
AddInstance( TBatchFile::SBatch& batch, const Ogre::Vector3& position, Float32 scale )
{GUCEF_TRACE;

    const Float32 p[ 3 ] = { position.x, position.y, position.z };
    const Float32 rotation[ 4 ] = { 0.0f, 0.0f, sinf( 0.5f * QuadTurn ), cosf( 0.5f * QuadTurn ) };
    const Float32 scales[ 3 ] = { scale, scale, scale };
    batch.AddInstance( p, rotation, scales );
}

/*-------------------------------------------------------------------------*/

void
TestInstancedWind( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform graph, instanced: the offset of the per instance pivot moves the instances within wind_disable 25 metres as the CPU evaluator does and leaves those beyond it" )
        try
        {
            // offset = ( 0, 1 + 0.25 * pivot.x, 0 )
            TGraph graph;
            const Int32 pivotX = OpWith( graph, "swizzle", Ids( OpWith( graph, "objectPosition", Ids(), "kind", "pivot" ) ), "mask", "0x0" );
            graph.outputs[ "worldPositionOffset" ] = Op( graph, "add", Ids( Op( graph, "mul", Ids( pivotX, K1( graph, 0.25f ) ) ), K3( graph, 0.0f, 1.0f, 0.0f ) ) );
            ASSERT_TRUE( AddGraphMaterial( "MG/Instanced", graph, " wind_disable 25" ) );
            Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( QuadMesh, TestGroup )->clone( "pluginglueOGRE_TestApp/MaterialGraphInstanced.mesh", TestGroup );
            mesh->getSubMesh( 0 )->setMaterialName( "MG/Instanced", TestGroup );

            CGraphScene scene( "pluginglueOGRE_TestApp/MaterialGraphInstanced" );
            Ogre::SceneNode* batchNode = scene.GetSceneManager().getRootSceneNode()->createChildSceneNode();
            TBuilder builder;
            builder.SetCellSize( 256.0f );
            TBatchFile::SBatch batch;
            batch.name = "wind";
            batch.mesh = mesh->getName();
            // four instances that look as large as a quad in the plane z = 0: at 10 and 20 metres they move, at 40 and 60 they do not
            const Float32 distances[ 4 ] = { 10.0f, 20.0f, 40.0f, 60.0f };
            const Float32 planeX[ 4 ] = { -7.5f, -2.5f, 2.5f, 7.5f };
            GUCEF::vector< Ogre::Vector3 > expected;
            for ( UInt32 i=0; i<4; ++i )
            {
                const Float32 factor = distances[ i ] / CameraDistance;
                const Ogre::Vector3 pivot( planeX[ i ] * factor, 0.0f, CameraDistance - distances[ i ] );
                AddInstance( batch, pivot, factor );
                Ogre::Vector3 offset;
                ASSERT_TRUE( EvaluateOffset( graph, MakeContext( pivot ), offset ) );
                ASSERT_TRUE( Near( 1.0f + 0.25f * pivot.x, offset.y ) );
                const bool isMoved = pivot.distance( Ogre::Vector3( 0.0f, 0.0f, CameraDistance ) ) <= 25.0f;
                ASSERT_TRUE( isMoved == ( i < 2 ) );
                expected.push_back( isMoved ? pivot + offset : pivot );
            }
            TBatchFile::ComputeOriginAndBounds( batch );
            CORE::CString problem;
            ASSERT_TRUE( builder.Build( scene.GetSceneManager(), *batchNode, batch, TestGroup, problem ) );
            ASSERT_TRUE( 1 == builder.GetBatchCount() && 4 == builder.GetInstanceCount() );
            scene.Draw();
            scene.Draw();
            const Ogre::String instanced = "MG/Instanced/instanced1";
            ASSERT_TRUE( CheckQuads( scene, expected, "instanced wind", instanced ) );
            const TTransform* transform = FindTransform( instanced );
            ASSERT_TRUE( GUCEF_NULL != transform && transform->IsInstanced() && transform->IsGraphApplied() && 25.0f == transform->GetWindDisableDistance() );
            builder.Clear();
            Ogre::MeshManager::getSingleton().remove( mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Whether an entity is skinned by its vertex program in the scheme of the shader generator */
bool
IsSkinnedOnGpu( Ogre::Entity& entity )
{GUCEF_TRACE;

    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    const Ogre::String scheme = materials.getActiveScheme();
    materials.setActiveScheme( Ogre::MSN_SHADERGEN );
    const bool isSkinned = entity.isHardwareAnimationEnabled();
    materials.setActiveScheme( scheme );
    return isSkinned;
}

/*-------------------------------------------------------------------------*/

void
TestSkinning( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GUCEF_Transform with hardware skinning: without a graph it draws the pixels of Ogre's own skinning, with a graph the offset comes after the skinning" )
        try
        {
            const char* types[ 2 ] = { "linear", "dual_quaternion" };
            for ( UInt32 t=0; t<2; ++t )
            {
                const Ogre::String skinning = Ogre::String( "    hardware_skinning 1 1 " ) + types[ t ] + "\n";
                const Ogre::String prefix = Ogre::String( "MG/Skin/" ) + types[ t ];
                MakeMaterial( prefix + "/Ogre", skinning );
                MakeMaterial( prefix + "/Transform", skinning + "    gucef_transform lod_dither false" );
                // the offset (1.5, 0.25 * pivot.x, 0) in the world: after the quarter turn of the bone it stays along x, and
                // the pivot is the node of the entity, not the first bone (whose matrix is the world matrix of the renderable)
                TGraph graph;
                const Int32 pivotX = OpWith( graph, "swizzle", Ids( OpWith( graph, "objectPosition", Ids(), "kind", "pivot" ) ), "mask", "0x0" );
                graph.outputs[ "worldPositionOffset" ] = Op( graph, "add", Ids( K3( graph, 1.5f, 0.0f, 0.0f ), Op( graph, "mul", Ids( pivotX, K1( graph, 0.25f ) ) ) ) );
                ASSERT_TRUE( AddGraphMaterial( prefix + "/Graph", graph, Ogre::String(), skinning ) );

                CGraphScene scene( ( "pluginglueOGRE_TestApp/MaterialGraph" + prefix ).c_str() );
                const Ogre::Vector3 position( -1.0f, 0.5f, 0.0f );
                Ogre::Entity* entity = scene.AddEntity( SkinMesh, prefix + "/Ogre", position );
                ASSERT_TRUE( entity->hasSkeleton() );
                Ogre::Bone* bone = entity->getSkeleton()->getBone( "root" );
                bone->setManuallyControlled( true );
                bone->setOrientation( Ogre::Quaternion( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Z ) );
                bone->setPosition( 0.0f, 2.0f, 0.0f );
                scene.Draw();
                scene.Draw();
                const GUCEF::vector< UInt8 > ogre = scene.GetPixels();
                ASSERT_TRUE( IsSkinnedOnGpu( *entity ) );

                entity->setMaterialName( prefix + "/Transform", TestGroup );
                scene.Draw();
                scene.Draw();
                const TTransform* transform = FindTransform( prefix + "/Transform" );
                ASSERT_TRUE( GUCEF_NULL != transform && transform->IsSkinningTakenOver() && !transform->IsGraphApplied() );
                ASSERT_TRUE( IsSkinnedOnGpu( *entity ) );
                UInt32 red = 0, different = 0;
                for ( size_t i=0; i<ogre.size(); ++i )
                {
                    if ( 0 == i % 4 && ogre[ i ] > 200 )
                        ++red;
                    if ( abs( (int) ogre[ i ] - (int) scene.GetPixels()[ i ] ) > 1 )
                        ++different;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphRuntime tests: " << types[ t ] << " skinning: " << red << " red pixels, " << different << " values differ from Ogre's skinning by more than 1" );
                ASSERT_TRUE( red > 300 );
                ASSERT_TRUE( 0 == different );
                // skinned: the bone turns the quad a quarter and lifts it 2 metres in the turned node
                const Ogre::Vector3 skinned = position + Ogre::Quaternion( Ogre::Radian( QuadTurn ), Ogre::Vector3::UNIT_Z ) * Ogre::Vector3( 0.0f, 2.0f, 0.0f );
                ASSERT_TRUE( scene.SeesQuadAt( skinned, "skinning without a graph" ) );

                entity->setMaterialName( prefix + "/Graph", TestGroup );
                scene.Draw();
                scene.Draw();
                transform = FindTransform( prefix + "/Graph" );
                ASSERT_TRUE( GUCEF_NULL != transform && transform->IsSkinningTakenOver() && transform->IsGraphApplied() );
                Ogre::Vector3 offset;
                ASSERT_TRUE( EvaluateOffset( graph, MakeContext( position ), offset ) );
                // skin then offset: the centre moves 1.5 along x; offset then skin would turn the offset to y
                ASSERT_TRUE( CheckQuads( scene, GUCEF::vector< Ogre::Vector3 >( 1, skinned + offset ), "skinning then offset", prefix + "/Graph" ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMaterialGraphRuntimeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.MaterialGraphRuntime" );

    TestCompilerWithoutGpu();

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "MaterialGraphRuntime: the Ogre systems with the OpenGL 3+ render system, a headless window, the shader generator and the json codec" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MaterialGraphRuntime tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestLibrary();
        TestConstantOffsets();
        TestTime();
        TestTreeWind();
        TestNoise();
        TestCollectionsAndWind();
        TestPositionOS();
        TestUnrealAxes();
        TestInstancedWind();
        TestSkinning();
        PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry().SetIsAdvancingWithFrames( true );
    }
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/
