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

#include <string.h>

#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreRenderQueue.h"
#include "OgreRenderSystem.h"
#include "OgreSceneManager.h"
#include "OgreSubItem.h"
#include "OgreTextureGpu.h"
#include "OgreViewport.h"
#include "CommandBuffer/OgreCbDrawCall.h"
#include "CommandBuffer/OgreCbShaderBuffer.h"
#include "CommandBuffer/OgreCbPipelineStateObject.h"
#include "CommandBuffer/OgreCommandBuffer.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorNode.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/OgreCompositorShadowNode.h"
#include "Compositor/OgreCompositorShadowNodeDef.h"
#include "Compositor/OgreCompositorWorkspace.h"
#include "Compositor/OgreCompositorWorkspaceDef.h"
#include "Compositor/Pass/OgreCompositorPass.h"
#include "Compositor/Pass/OgreCompositorPassProvider.h"
#include "Compositor/Pass/PassScene/OgreCompositorPassScene.h"
#include "Compositor/Pass/PassScene/OgreCompositorPassSceneDef.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreIndirectBufferPacked.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"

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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextEffects.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextIndirectPass.h"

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

typedef PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs             THlmsPbs;
typedef PLUGINGLUE::OGRENEXT::COgreNextMaterialExtension   TExtension;

const char* const FieldDatablock = "pluginglueOGRENEXT_TestApp/IndirectField";
const char* const GroundDatablock = "pluginglueOGRENEXT_TestApp/IndirectGround";
const char* const FieldWorkspace = "pluginglueOGRENEXT_TestApp/IndirectWorkspace";
const char* const FieldNode = "pluginglueOGRENEXT_TestApp/IndirectNode";
const char* const FieldShadowNode = "pluginglueOGRENEXT_TestApp/IndirectShadowNode";
const char* const FieldPassId = "gucef_test_instance_field";

/*-------------------------------------------------------------------------*/

/** What the pass draws: instances of the mesh of one item, placed by values of the parameter buffer, their number in an own indirect buffer */
class CInstanceFieldSource
{
    public:

    static const UInt32 MaxInstances = 16;

    CInstanceFieldSource( void )
        : item( GUCEF_NULL )
        , parameterOffset( 0 )
        , indirectBuffer( GUCEF_NULL )
        , colourDraws( 0 )
        , casterDraws( 0 )
    {GUCEF_TRACE;}

    Ogre::Item* item;
    UInt32 parameterOffset;     /**< the place of the values of the draw, the instances are behind it */
    Ogre::IndirectBufferPacked* indirectBuffer;
    UInt32 colourDraws;
    UInt32 casterDraws;
};

/*-------------------------------------------------------------------------*/

class CInstanceFieldPassDef : public Ogre::CompositorPassDef
{
    public:

    CInstanceFieldPassDef( Ogre::CompositorTargetDef* parentTargetDef )
        : Ogre::CompositorPassDef( Ogre::PASS_CUSTOM, parentTargetDef )
        , isCaster( false )
        , shadowNode()
    {GUCEF_TRACE;}

    bool isCaster;                  /**< whether the pass is one of a shadow node */
    Ogre::IdString shadowNode;      /**< the shadow maps that a colour pass reads */
};

/*-------------------------------------------------------------------------*/

/** Draws the source with a shader of the PBS from a command buffer of its own */
class CInstanceFieldPass : public Ogre::CompositorPass
{
    public:

    CInstanceFieldPass( const CInstanceFieldPassDef* definition, Ogre::Camera* defaultCamera, Ogre::CompositorNode* parentNode, const Ogre::RenderTargetViewDef* rtv, CInstanceFieldSource& source )
        : Ogre::CompositorPass( definition, parentNode )
        , m_definition( definition )
        , m_defaultCamera( defaultCamera )
        , m_source( source )
        , m_commands()
        , m_noShader( 0, Ogre::HLMS_MAX, Ogre::HlmsPso() )
    {GUCEF_TRACE;

        initialize( rtv );
    }

    virtual ~CInstanceFieldPass() {GUCEF_TRACE;}

    virtual void analyzeBarriers( const bool bClearBarriers ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Ogre::CompositorPass::analyzeBarriers( bClearBarriers );
        const Ogre::CompositorShadowNode* shadowNode = GetShadowNode();
        if ( GUCEF_NULL != shadowNode )
        {
            const Ogre::TextureGpuVec& maps = shadowNode->getContiguousShadowMapTex();
            for ( size_t m=0; m<maps.size(); ++m )
                resolveTransition( maps[ m ], Ogre::ResourceLayout::Texture, Ogre::ResourceAccess::Read, 1u << Ogre::PixelShader );
        }
        GetHlms().analyzeBarriers( mBarrierSolver, mResourceTransitions, GetCamera(), m_definition->isCaster );
    }

    virtual void execute( const Ogre::Camera* lodCamera ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        profilingBegin();
        notifyPassEarlyPreExecuteListeners();

        const bool isCaster = m_definition->isCaster;
        Ogre::Camera* camera = GetCamera();
        Ogre::SceneManager* sceneManager = camera->getSceneManager();
        Ogre::Viewport* viewport = sceneManager->getCurrentViewport0();
        THlmsPbs& hlms = GetHlms();

        // the state of the scene manager that a scene pass sets for the preparation of the HLMS
        if ( !isCaster )
            sceneManager->_setCurrentShadowNode( GetShadowNode() );
        notifyPassPreExecuteListeners();
        setViewportSizeToViewport( 0, viewport );
        camera->_notifyViewport( viewport );
        viewport->_setupAspectRatio( camera );
        analyzeBarriers( true );
        executeResourceTransitions();
        setRenderPassDescToCurrent();
        sceneManager->_setForwardPlusEnabledInPass( false );
        sceneManager->_setPrePassMode( Ogre::PrePassNone, Ogre::TextureGpuVec(), GUCEF_NULL, GUCEF_NULL );
        sceneManager->_setRefractions( GUCEF_NULL, GUCEF_NULL );
        sceneManager->_setCurrentCompositorPass( this );
        viewport->_updateCullPhase01( camera, camera, camera, 0, 0, false );

        // the shader and the values of the draw, before the render pass starts
        m_commands.setCurrentRenderSystem( mParentNode->getRenderSystem() );
        const Ogre::HlmsCache passCache = hlms.preparePassHash( sceneManager->getCurrentShadowNode(), isCaster, false, sceneManager );
        Ogre::Renderable* renderable = m_source.item->getSubItem( 0 );
        const Ogre::QueuedRenderable queued( 0, renderable, m_source.item );
        const Ogre::HlmsCache* shader = hlms.getMaterial( &m_noShader, passCache, queued, isCaster );
        *m_commands.addCommand< Ogre::CbPipelineStateObject >() = Ogre::CbPipelineStateObject( &shader->pso );
        const Ogre::uint32 baseDraw = hlms.fillBuffersForV2( shader, queued, isCaster, 0, &m_commands );

        Ogre::VertexArrayObject* vao = renderable->getVaos( isCaster ? Ogre::VpShadow : Ogre::VpNormal )[ 0 ];
        Ogre::VaoManager* vaoManager = mParentNode->getRenderSystem()->getVaoManager();
        *m_commands.addCommand< Ogre::CbVao >() = Ogre::CbVao( vao );
        *m_commands.addCommand< Ogre::CbIndirectBuffer >() = Ogre::CbIndirectBuffer( m_source.indirectBuffer );
        const int level = vaoManager->supportsIndirectBuffers() ? 2 : ( vaoManager->supportsBaseInstance() ? 1 : 0 );
        Ogre::CbDrawCallIndexed* draw = m_commands.addCommand< Ogre::CbDrawCallIndexed >();
        *draw = Ogre::CbDrawCallIndexed( level, vao, reinterpret_cast< void* >( static_cast< ptrdiff_t >( m_source.indirectBuffer->_getFinalBufferStart() ) ) );
        draw->numDraws = 1;
        hlms.preCommandBufferExecution( &m_commands );

        // the instances of the indirect draw count from 0: the shader finds the values of the draw with this number
        const Float32 drawValues[ 4 ] = { (Float32) baseDraw, 0.0f, 0.0f, 0.0f };
        hlms.GetParameterBuffer().Write( m_source.parameterOffset, drawValues, 1 );
        hlms.UploadChanges();

        mParentNode->getRenderSystem()->executeRenderPassDescriptorDelayedActions();
        m_commands.execute();
        hlms.postCommandBufferExecution( &m_commands );
        // the render queue has nothing to draw: this ends what the culling started
        viewport->_updateRenderPhase02( camera, camera, 0, 0 );
        ( isCaster ? m_source.casterDraws : m_source.colourDraws ) += 1;

        sceneManager->_setCurrentCompositorPass( GUCEF_NULL );
        if ( !isCaster )
            sceneManager->_setCurrentShadowNode( GUCEF_NULL );
        notifyPassPosExecuteListeners();
        profilingEnd();
    }

    private:

    THlmsPbs& GetHlms( void ) const
    {GUCEF_TRACE;

        return *THlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    }

    Ogre::CompositorShadowNode* GetShadowNode( void ) const
    {GUCEF_TRACE;

        return m_definition->isCaster ? GUCEF_NULL : mParentNode->getWorkspace()->findShadowNode( m_definition->shadowNode );
    }

    /** The camera of the scene pass that draws to the same shadow map, or the one of the workspace */
    Ogre::Camera* GetCamera( void ) const
    {GUCEF_TRACE;

        if ( m_definition->isCaster )
        {
            const Ogre::CompositorPassVec& passes = mParentNode->_getPasses();
            for ( size_t p=0; p<passes.size(); ++p )
            {
                const Ogre::CompositorPassDef* definition = passes[ p ]->getDefinition();
                if ( Ogre::PASS_SCENE == passes[ p ]->getType() && definition->mShadowMapIdx == m_definition->mShadowMapIdx )
                    return static_cast< Ogre::CompositorPassScene* >( passes[ p ] )->getCamera();
            }
        }
        return m_defaultCamera;
    }

    const CInstanceFieldPassDef* m_definition;
    Ogre::Camera* m_defaultCamera;
    CInstanceFieldSource& m_source;
    Ogre::CommandBuffer m_commands;
    const Ogre::HlmsCache m_noShader;
};

/*-------------------------------------------------------------------------*/

class CInstanceFieldPassProvider : public Ogre::CompositorPassProvider
{
    public:

    CInstanceFieldPassProvider( CInstanceFieldSource& source )
        : m_source( source )
    {GUCEF_TRACE;}

    virtual ~CInstanceFieldPassProvider() {GUCEF_TRACE;}

    virtual Ogre::CompositorPassDef* addPassDef( Ogre::CompositorPassType, Ogre::IdString, Ogre::CompositorTargetDef* parentTargetDef, Ogre::CompositorNodeDef* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return OGRE_NEW CInstanceFieldPassDef( parentTargetDef );
    }

    virtual Ogre::CompositorPass* addPass( const Ogre::CompositorPassDef* definition, Ogre::Camera* defaultCamera, Ogre::CompositorNode* parentNode, const Ogre::RenderTargetViewDef* rtvDef, Ogre::SceneManager* ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return OGRE_NEW CInstanceFieldPass( static_cast< const CInstanceFieldPassDef* >( definition ), defaultCamera, parentNode, rtvDef, m_source );
    }

    private:

    CInstanceFieldSource& m_source;
};

/*-------------------------------------------------------------------------*/

/** A workspace with a scene pass and the pass of the field behind it, in the picture and in the shadow map */
void
MakeFieldWorkspace( Ogre::CompositorManager2* compositor )
{GUCEF_TRACE;

    MakeMaterialTestShadowNode( FieldShadowNode );
    compositor->validateAllNodes();
    Ogre::CompositorShadowNodeDef* shadowNode = compositor->getShadowNodeDefinitionNonConst( FieldShadowNode );
    for ( size_t t=0; t<shadowNode->getNumTargetPasses(); ++t )
    {
        Ogre::CompositorTargetDef* target = shadowNode->getTargetPass( t );
        Ogre::CompositorPassDefVec& passes = target->getCompositorPassesNonConst();
        const size_t passCount = passes.size();
        for ( size_t p=0; p<passCount; ++p )
        {
            if ( Ogre::PASS_SCENE != passes[ p ]->getType() )
                continue;
            const Ogre::uint32 mapIndex = passes[ p ]->mShadowMapIdx;
            passes[ p ]->setAllStoreActions( Ogre::StoreAction::Store );
            CInstanceFieldPassDef* field = static_cast< CInstanceFieldPassDef* >( target->addPass( Ogre::PASS_CUSTOM, FieldPassId ) );
            field->isCaster = true;
            field->mShadowMapIdx = mapIndex;
            field->setAllLoadActions( Ogre::LoadAction::Load );
            field->setAllStoreActions( Ogre::StoreAction::Store );
            break;
        }
    }

    Ogre::CompositorNodeDef* node = compositor->addNodeDefinition( FieldNode );
    node->addTextureSourceName( "WindowRT", 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
    node->setNumTargetPass( 1 );
    Ogre::CompositorTargetDef* target = node->addTargetPass( "WindowRT" );
    target->setNumPasses( 2 );
    Ogre::CompositorPassSceneDef* scene = static_cast< Ogre::CompositorPassSceneDef* >( target->addPass( Ogre::PASS_SCENE ) );
    scene->mShadowNode = FieldShadowNode;
    scene->setAllClearColours( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 1.0f ) );
    scene->setAllLoadActions( Ogre::LoadAction::Clear );
    scene->setAllStoreActions( Ogre::StoreAction::Store );
    CInstanceFieldPassDef* field = static_cast< CInstanceFieldPassDef* >( target->addPass( Ogre::PASS_CUSTOM, FieldPassId ) );
    field->shadowNode = FieldShadowNode;
    field->setAllLoadActions( Ogre::LoadAction::Load );
    field->setAllStoreActions( Ogre::StoreAction::Store );
    compositor->addWorkspaceDefinition( FieldWorkspace )->connectExternal( 0, node->getName(), 0 );
}

/*-------------------------------------------------------------------------*/

/** The shader pieces of the field: the values of the draw and the place of the instance come from the parameter buffer */
TExtension
MakeFieldExtension( UInt32 parameterOffset )
{GUCEF_TRACE;

    const CORE::CString offset = CORE::UInt32ToString( parameterOffset );
    TExtension extension;
    extension.SetProperty( "gucef_parameters", 1 );
    extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_preExecution",
        "uint gucefTestInstance = inVs_drawId;\n"
        "uint gucefTestDraw = uint( readOnlyFetch( gucefParameterBuf, " + offset + " ).x );\n"
        "float4 gucefTestPlace = readOnlyFetch( gucefParameterBuf, int( gucefTestInstance ) + " + offset + " + 1 );\n"
        "#undef inVs_drawId\n"
        "#define inVs_drawId gucefTestDraw\n" );
    extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_preTransform", "worldPos.xyz += gucefTestPlace.xyz;\n" );
    return extension;
}

/*-------------------------------------------------------------------------*/

/** Whether a lit instance is at the place: its diffuse colour is red, the reflection of the light on it white */
bool
IsInstance( const CMaterialTestScene& scene, Ogre::Real x, Ogre::Real y )
{GUCEF_TRACE;

    return scene.Byte( x, y, 0 ) > 60 && scene.Byte( x, y, 1 ) * 2 < scene.Byte( x, y, 0 );
}

/*-------------------------------------------------------------------------*/

void
TestIndirectPass( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Indirect draw: a custom pass draws instances with a shader of the PBS from its own indirect buffer, lit and shadowed in the picture and as casters in the shadow map" )
        try
        {
            THlmsPbs* hlms = CMaterialTestPbs::Register( true );
            Ogre::Root& root = Ogre::Root::getSingleton();
            Ogre::VaoManager* vaoManager = root.getRenderSystem()->getVaoManager();
            Ogre::CompositorManager2* compositor = root.getCompositorManager2();
            CInstanceFieldSource source;
            CInstanceFieldPassProvider provider( source );
            Ogre::CompositorPassProvider* oldProvider = compositor->getCompositorPassProvider();
            compositor->setCompositorPassProvider( &provider );
            MakeFieldWorkspace( compositor );
            {
                MakeMaterialTestDatablock( GroundDatablock, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
                Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( FieldDatablock, Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
                source.parameterOffset = hlms->GetParameterBuffer().Allocate( 1 + CInstanceFieldSource::MaxInstances );
                ASSERT_TRUE( 0 != source.parameterOffset );
                hlms->SetMaterialExtension( *datablock, MakeFieldExtension( source.parameterOffset ) );

                CMaterialTestScene scene( true, FieldWorkspace );
                scene.AddItem( GroundDatablock, Ogre::Vector3::ZERO, 10.0f );
                source.item = scene.AddItem( FieldDatablock, Ogre::Vector3( 0.0f, 0.0f, 0.5f ), 0.4f );
                // the scene passes do not draw the item, the pass of the field does
                source.item->setVisibilityFlags( 0 );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 1.0f, 0.0f, -1.0f ), 3.0f );

                Float32 places[ 4 * CInstanceFieldSource::MaxInstances ];
                memset( places, 0, sizeof( places ) );
                places[ 0 ] = -1.5f; places[ 1 ] = 1.0f;
                places[ 4 ] = 0.5f;  places[ 5 ] = 1.0f;
                places[ 8 ] = -1.5f; places[ 9 ] = -1.0f;
                places[ 12 ] = 0.5f; places[ 13 ] = -1.0f;
                hlms->GetParameterBuffer().Write( source.parameterOffset + 1, places, CInstanceFieldSource::MaxInstances );

                Ogre::VertexArrayObject* vao = source.item->getSubItem( 0 )->getVaos( Ogre::VpNormal )[ 0 ];
                Ogre::CbDrawIndexed command;
                command.primCount = vao->getPrimitiveCount();
                command.instanceCount = 3;
                command.firstVertexIndex = (Ogre::uint32) ( vao->getIndexBuffer()->_getFinalBufferStart() + vao->getPrimitiveStart() );
                command.baseVertex = (Ogre::uint32) vao->getBaseVertexBuffer()->_getFinalBufferStart();
                command.baseInstance = 0;
                source.indirectBuffer = vaoManager->createIndirectBuffer( sizeof( command ), Ogre::BT_DEFAULT, &command, false );
                ASSERT_TRUE( source.item->getSubItem( 0 )->getVaos( Ogre::VpShadow )[ 0 ] == vao );

                scene.Draw();
                const Int32 ground = scene.Byte( -0.4f, 0.0f, 0 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Indirect tests on " << renderer << ": ground " << ground << "," << scene.Byte( -0.4f, 0.0f, 1 ) << ", instance " << scene.Byte( -1.6f, 1.05f, 0 ) << "," << scene.Byte( -1.6f, 1.05f, 1 )
                    << ", shadow " << scene.Byte( -1.0f, 1.0f, 0 ) );
                ASSERT_TRUE( source.colourDraws > 0 && source.casterDraws > 0 );
                ASSERT_TRUE( ground > 60 );
                // three instances in the colour of the datablock and in the light, the fourth is not in the count of the indirect buffer
                ASSERT_TRUE( IsInstance( scene, -1.6f, 1.05f ) );
                ASSERT_TRUE( IsInstance( scene, 0.55f, 1.05f ) );
                ASSERT_TRUE( IsInstance( scene, -1.6f, -1.05f ) );
                ASSERT_TRUE( scene.Byte( 0.55f, -1.05f, 1 ) > 60 && scene.Byte( 0.0f, 0.0f, 1 ) > 60 );
                // their shadows are 0.5 beside them on the ground
                ASSERT_TRUE( scene.Byte( -1.0f, 1.0f, 1 ) < 10 && scene.Byte( 1.0f, 1.0f, 1 ) < 10 && scene.Byte( -1.0f, -1.0f, 1 ) < 10 && scene.Byte( 1.0f, -1.0f, 1 ) > 60 );

                // the number of the indirect buffer decides, no command is made again
                command.instanceCount = 4;
                // a render system without indirect draws of the GPU (Metal) reads the commands from memory
                if ( vaoManager->supportsIndirectBuffers() )
                    source.indirectBuffer->upload( &command, 0, sizeof( command ) );
                else
                    memcpy( source.indirectBuffer->getSwBufferPtr(), &command, sizeof( command ) );
                scene.Draw();
                ASSERT_TRUE( IsInstance( scene, 0.55f, -1.05f ) && scene.Byte( 1.0f, -1.0f, 1 ) < 10 );
                vaoManager->destroyIndirectBuffer( source.indirectBuffer );
            }
            compositor->removeWorkspaceDefinition( FieldWorkspace );
            compositor->removeNodeDefinition( FieldNode );
            compositor->removeShadowNodeDefinition( FieldShadowNode );
            compositor->setCompositorPassProvider( oldProvider );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Indirect tests on " << renderer << ": " << e.getFullDescription() );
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
PerformOgreNextIndirectPassTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.IndirectPass" );

    RunOnMaterialTestRenderers( "Indirect", TestIndirectPass );
}

/*-------------------------------------------------------------------------*/
