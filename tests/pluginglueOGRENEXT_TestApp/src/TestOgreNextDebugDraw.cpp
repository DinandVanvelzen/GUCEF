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

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreManualObject2.h"
#include "OgreRenderSystem.h"
#include "OgreHlmsManager.h"
#include "OgreHlms.h"
#include "OgreHlmsDatablock.h"
#include "OgreParticleSystem.h"
#include "OgreParticleEmitter.h"
#include "OgreParticle.h"
#include "OgreAny.h"
#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H
#include "pluginglueOGRENEXT_COgreNextDebugDrawRenderer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H
#include "pluginglueOGRENEXT_COgreNextParticleStepping.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextDebugDraw.h"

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

typedef GEOMETRY::CDebugDrawList                        TList;
typedef PLUGINGLUE::OGRENEXT::COgreNextDebugDrawRenderer TRenderer;
typedef PLUGINGLUE::OGRENEXT::COgreNextParticleStepping TStepping;

const CORE::CString DebugDrawPluginGroup = "ogrenextdebugdraw";
const UInt8 XRay = TList::DRAWFLAG_XRAY;
const UInt8 Solid = TList::DRAWFLAG_SOLID;

/*-------------------------------------------------------------------------*/

/** Loads the support library with the NULL render system, the VFS plugin and the ParticleFX plugin of OgreNext, and initialises the Root with a window and the HLMS */
bool
LoadSystems( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", DebugDrawPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_ParticleFX", "OgreNextPlugin", false );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;

    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    if ( !rootSetup.InitialiseRoot( "Null" ) )
        return false;
    if ( GUCEF_NULL == Ogre::Root::getSingleton().createRenderWindow( "DebugDrawWindow", 64, 64, false ) )
        return false;
    return rootSetup.RegisterHlms();
}

/*-------------------------------------------------------------------------*/

void
UnloadSystems( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( DebugDrawPluginGroup );
    pluginControl.ClearMetaDataFromGroup( DebugDrawPluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** The systems and a scene manager, which go in the reverse order */
class CDrawFixture
{
    public:

    CDrawFixture( void )
        : m_sceneManager( GUCEF_NULL )
    {GUCEF_TRACE;
    }

    ~CDrawFixture()
    {GUCEF_TRACE;

        Destroy();
    }

    bool Create( void )
    {GUCEF_TRACE;

        if ( !LoadSystems() )
            return false;
        m_sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 0, "pluginglueOGRENEXT_DebugDraw" );
        return GUCEF_NULL != m_sceneManager;
    }

    void Destroy( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_sceneManager )
        {
            if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
                Ogre::Root::getSingleton().destroySceneManager( m_sceneManager );
            m_sceneManager = GUCEF_NULL;
            UnloadSystems();
        }
    }

    Ogre::SceneManager* GetSceneManager( void ) const { return m_sceneManager; }

    private:

    CDrawFixture( const CDrawFixture& src );
    CDrawFixture& operator=( const CDrawFixture& src );

    private:

    Ogre::SceneManager* m_sceneManager;
};

/*-------------------------------------------------------------------------*/

/** Ends the frame of the render system, which is what makes the buffers of the vertex array object manager writable again */
void
NextFrame( void )
{GUCEF_TRACE;

    Ogre::Root::getSingleton().getRenderSystem()->_update();
}

/*-------------------------------------------------------------------------*/

bool
RenderInNewFrame( TRenderer& renderer, const TList& list )
{GUCEF_TRACE;

    NextFrame();
    return renderer.Render( list );
}

/*-------------------------------------------------------------------------*/

void
ClearInNewFrame( TRenderer& renderer )
{GUCEF_TRACE;

    NextFrame();
    renderer.Clear();
}

/*-------------------------------------------------------------------------*/

/** What every kind of primitive needs, in two layers: a solid triangle and an x-ray segment (layer 0), a wire sphere and a solid x-ray sphere (layer 1) */
void
FillList( TList& list, Float32 shift )
{GUCEF_TRACE;

    list.Clear();
    list.AddTriangle( TList::TPoint( shift, 0.0f, 0.0f ), TList::TPoint( 1.0f + shift, 0.0f, 0.0f ), TList::TPoint( 0.0f, 1.0f, 0.0f ), 0xFF0000FF, 0, 0 );
    list.AddSegment( TList::TPoint( 0.0f, 0.0f, 0.0f ), TList::TPoint( 3.0f + shift, 2.0f, 1.0f ), 0x00FF00C8, 0, XRay );
    list.AddSphere( TList::TPoint( 2.0f, 2.0f, 2.0f + shift ), 1.0f, 0x0000FFFF, 1, 0 );
    list.AddSphere( TList::TPoint( -2.0f, 1.0f, 0.0f ), 0.5f, 0xFFFF00FF, 1, (UInt8) ( XRay | Solid ) );
}

/*-------------------------------------------------------------------------*/

/** The particles of a system in the order of their list: the positions */
void
GetPositions( Ogre::ParticleSystem& system, GUCEF::vector< Ogre::Vector3 >& positions )
{GUCEF_TRACE;

    positions.clear();
    Ogre::ParticleIterator iterator = system._getIterator();
    while ( !iterator.end() )
        positions.push_back( iterator.getNext()->mPosition );
}

/*-------------------------------------------------------------------------*/

/** A system with a point emitter that sends the particles in random directions, on a node */
Ogre::ParticleSystem*
MakeSystem( Ogre::SceneManager* sceneManager, Ogre::SceneNode*& node )
{GUCEF_TRACE;

    Ogre::ParticleSystem* system = sceneManager->createParticleSystem( 500 );
    Ogre::ParticleEmitter* emitter = system->addEmitter( "Point" );
    emitter->setParameter( "emission_rate", "100" );
    emitter->setParameter( "time_to_live", "10" );
    emitter->setParameter( "velocity", "10" );
    emitter->setParameter( "direction", "1 0 0" );
    emitter->setParameter( "angle", "180" );
    node = sceneManager->getRootSceneNode()->createChildSceneNode();
    node->attachObject( system );
    return system;
}

/*-------------------------------------------------------------------------*/

/** Counts the steps it is told about */
class CStepCounter : public PLUGINGLUE::OGRENEXT::CIOgreNextParticleStepObserver
{
    public:

    CStepCounter( void ) : m_steps( 0 ), m_seconds( 0.0f ) {}

    virtual void OnParticleStep( Ogre::ParticleSystem&, Float32 stepSeconds ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        ++m_steps;
        m_seconds += stepSeconds;
    }

    UInt32 GetSteps( void ) const { return m_steps; }
    Float32 GetSeconds( void ) const { return m_seconds; }

    private:

    UInt32 m_steps;
    Float32 m_seconds;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestDatablocks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: initialising makes the unlit datablocks of the three kinds of occlusion (depth written when solid, depth function greater for the hidden parts of x-ray primitives, less or equal for the rest, back faces culled for spheres) and the scene node, and shutting down takes them out again" )
        try
        {
            CDrawFixture fixture;
            ASSERT_TRUE( fixture.Create() );
            Ogre::SceneManager* sceneManager = fixture.GetSceneManager();
            Ogre::Hlms* unlit = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
            ASSERT_TRUE( GUCEF_NULL != unlit );
            const size_t children = sceneManager->getRootSceneNode()->numChildren();

            TRenderer renderer;
            ASSERT_FALSE( renderer.IsInitialized() );
            ASSERT_FALSE( renderer.Render( TList() ) );
            ASSERT_FALSE( renderer.Initialize( GUCEF_NULL ) );
            ASSERT_TRUE( renderer.Initialize( sceneManager ) );
            ASSERT_FALSE( renderer.Initialize( sceneManager ) );
            ASSERT_TRUE( renderer.IsInitialized() );
            ASSERT_TRUE( GUCEF_NULL != renderer.GetSceneNode() );
            ASSERT_TRUE( children + 1 == sceneManager->getRootSceneNode()->numChildren() );

            const TRenderer::EOcclusion kinds[ 3 ] = { TRenderer::OCCLUSION_SOLID, TRenderer::OCCLUSION_HIDDEN, TRenderer::OCCLUSION_VISIBLE };
            for ( UInt32 k=0; k<3; ++k )
            {
                for ( UInt32 spheres=0; spheres<2; ++spheres )
                {
                    const CORE::CString name = renderer.GetDatablockName( kinds[ k ], 0 != spheres );
                    ASSERT_FALSE( name.IsNULLOrEmpty() );
                    Ogre::HlmsDatablock* datablock = unlit->getDatablock( name.C_String() );
                    ASSERT_TRUE( GUCEF_NULL != datablock );
                    if ( GUCEF_NULL == datablock )
                        throw std::exception();
                    const Ogre::HlmsMacroblock* macroblock = datablock->getMacroblock();
                    ASSERT_TRUE( macroblock->mDepthCheck );
                    ASSERT_TRUE( macroblock->mDepthWrite == ( TRenderer::OCCLUSION_SOLID == kinds[ k ] ) );
                    ASSERT_TRUE( macroblock->mDepthFunc == ( TRenderer::OCCLUSION_HIDDEN == kinds[ k ] ? Ogre::CMPF_GREATER : Ogre::CMPF_LESS_EQUAL ) );
                    ASSERT_TRUE( macroblock->mCullMode == ( 0 != spheres ? Ogre::CULL_CLOCKWISE : Ogre::CULL_NONE ) );
                    ASSERT_TRUE( datablock->getBlendblock()->mSourceBlendFactor == Ogre::SBF_SOURCE_ALPHA && datablock->getBlendblock()->mDestBlendFactor == Ogre::SBF_ONE_MINUS_SOURCE_ALPHA );
                }
            }
            const CORE::CString solidName = renderer.GetDatablockName( TRenderer::OCCLUSION_SOLID, false );

            renderer.Shutdown();
            ASSERT_FALSE( renderer.IsInitialized() );
            ASSERT_TRUE( GUCEF_NULL == renderer.GetSceneNode() );
            ASSERT_TRUE( children == sceneManager->getRootSceneNode()->numChildren() );
            ASSERT_TRUE( GUCEF_NULL == unlit->getDatablock( solidName.C_String() ) );
            ASSERT_FALSE( renderer.Render( TList() ) );

            // a renderer that is not shut down is taken out when it is destroyed, and a scene node of the caller is the parent when there is one
            {
                Ogre::SceneNode* parent = sceneManager->getRootSceneNode()->createChildSceneNode();
                TRenderer second;
                ASSERT_TRUE( second.Initialize( sceneManager, parent ) );
                ASSERT_TRUE( 1 == parent->numChildren() );
                second.Render( TList() );
                sceneManager->destroySceneNode( parent );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBatches( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: segments, triangles and spheres go to the batches and the objects of their layer and kind of occlusion, x-ray primitives to two of them, and the alpha of the hidden parts follows the x-ray settings of the layer" )
        try
        {
            CDrawFixture fixture;
            ASSERT_TRUE( fixture.Create() );
            TRenderer renderer;
            ASSERT_TRUE( renderer.Initialize( fixture.GetSceneManager() ) );

            TList list;
            FillList( list, 0.0f );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( 0 == renderer.GetLabelCount() );

            // layer 0: one triangle without x-ray, one x-ray segment
            ASSERT_TRUE( 3 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_TRIANGLES ) );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 0, TRenderer::SECTION_HIDDEN_LINES ) );
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 0, TRenderer::SECTION_VISIBLE_LINES ) );
            // layer 1: a wire sphere (three circles) without x-ray, a solid sphere with it
            ASSERT_TRUE( 3 * 2 * TRenderer::WireSphereSegments == renderer.GetVertexCount( 1, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 1, TRenderer::SECTION_SOLID_SPHERES ) );
            ASSERT_TRUE( TRenderer::SolidSphereVertices == renderer.GetVertexCount( 1, TRenderer::SECTION_HIDDEN_SPHERES ) );
            ASSERT_TRUE( TRenderer::SolidSphereVertices == renderer.GetVertexCount( 1, TRenderer::SECTION_VISIBLE_SPHERES ) );
            // a layer that has nothing
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 2, TRenderer::SECTION_SOLID_TRIANGLES ) );

            // the objects: made for the kinds of occlusion that hold something, three sections each, in three consecutive render queue groups
            Ogre::ManualObject* solid0 = renderer.GetLayerObject( 0, TRenderer::OCCLUSION_SOLID );
            Ogre::ManualObject* hidden0 = renderer.GetLayerObject( 0, TRenderer::OCCLUSION_HIDDEN );
            Ogre::ManualObject* visible0 = renderer.GetLayerObject( 0, TRenderer::OCCLUSION_VISIBLE );
            ASSERT_TRUE( GUCEF_NULL != solid0 && GUCEF_NULL != hidden0 && GUCEF_NULL != visible0 );
            ASSERT_TRUE( GUCEF_NULL != renderer.GetLayerObject( 1, TRenderer::OCCLUSION_SOLID ) );
            ASSERT_TRUE( GUCEF_NULL == renderer.GetLayerObject( 2, TRenderer::OCCLUSION_SOLID ) );
            if ( GUCEF_NULL == solid0 || GUCEF_NULL == hidden0 || GUCEF_NULL == visible0 )
                throw std::exception();
            ASSERT_TRUE( 3 == solid0->getNumSections() && 3 == hidden0->getNumSections() && 3 == visible0->getNumSections() );
            ASSERT_TRUE( TRenderer::DefaultRenderQueueGroup == solid0->getRenderQueueGroup() );
            ASSERT_TRUE( TRenderer::DefaultRenderQueueGroup + 1 == hidden0->getRenderQueueGroup() );
            ASSERT_TRUE( TRenderer::DefaultRenderQueueGroup + 2 == visible0->getRenderQueueGroup() );
            ASSERT_TRUE( solid0->getParentSceneNode() == renderer.GetSceneNode() );

            // the two passes of an x-ray primitive are two datablocks: greater for the hidden parts, less or equal for those in view
            const Ogre::HlmsDatablock* hiddenBlock = hidden0->getSection( 2 )->getDatablock();
            const Ogre::HlmsDatablock* visibleBlock = visible0->getSection( 2 )->getDatablock();
            ASSERT_TRUE( GUCEF_NULL != hiddenBlock && GUCEF_NULL != visibleBlock && hiddenBlock != visibleBlock );
            ASSERT_TRUE( Ogre::CMPF_GREATER == hiddenBlock->getMacroblock()->mDepthFunc );
            ASSERT_TRUE( Ogre::CMPF_LESS_EQUAL == visibleBlock->getMacroblock()->mDepthFunc );
            ASSERT_TRUE( solid0->getSection( 0 )->getDatablock()->getMacroblock()->mDepthWrite );
            ASSERT_FALSE( hiddenBlock->getMacroblock()->mDepthWrite || visibleBlock->getMacroblock()->mDepthWrite );

            // the alpha of the hidden parts is the x-ray alpha of the renderer, 0.45 by default: 0xC8 is 200 of 255
            ASSERT_TRUE( 0xC8 == ( renderer.GetVertexColour( 0, TRenderer::SECTION_VISIBLE_LINES, 0 ) & 0xFF ) );
            ASSERT_TRUE( 90 == ( renderer.GetVertexColour( 0, TRenderer::SECTION_HIDDEN_LINES, 0 ) & 0xFF ) );
            ASSERT_TRUE( 0x00FF0000 == ( renderer.GetVertexColour( 0, TRenderer::SECTION_HIDDEN_LINES, 1 ) & 0xFFFFFF00 ) );
            ASSERT_TRUE( 0 == renderer.GetVertexColour( 0, TRenderer::SECTION_HIDDEN_LINES, 2 ) );

            // a layer of its own: 1 draws the hidden parts as the parts in view, 0 not at all
            renderer.SetLayerXRayAlpha( 0, 1.0f );
            ASSERT_TRUE( 1.0f == renderer.GetLayerXRayAlpha( 0 ) && 0.45f == renderer.GetLayerXRayAlpha( 1 ) );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( 0xC8 == ( renderer.GetVertexColour( 0, TRenderer::SECTION_HIDDEN_LINES, 0 ) & 0xFF ) );
            ASSERT_TRUE( 90 != ( renderer.GetVertexColour( 0, TRenderer::SECTION_HIDDEN_LINES, 0 ) & 0xFF ) );
            ASSERT_TRUE( 115 == ( renderer.GetVertexColour( 1, TRenderer::SECTION_HIDDEN_SPHERES, 0 ) & 0xFF ) );
            renderer.SetLayerXRayAlpha( 1, 0.0f );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 1, TRenderer::SECTION_HIDDEN_SPHERES ) );
            ASSERT_TRUE( TRenderer::SolidSphereVertices == renderer.GetVertexCount( 1, TRenderer::SECTION_VISIBLE_SPHERES ) );
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 0, TRenderer::SECTION_HIDDEN_LINES ) );
            renderer.SetLayerXRayAlpha( 0, -1.0f );
            renderer.SetLayerXRayAlpha( 1, -1.0f );
            ASSERT_TRUE( 0.45f == renderer.GetLayerXRayAlpha( 0 ) );

            // the x-ray pass of the hidden parts switched off
            renderer.SetXRayEnabled( false );
            ASSERT_FALSE( renderer.GetXRayEnabled() );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 0, TRenderer::SECTION_HIDDEN_LINES ) && 0 == renderer.GetVertexCount( 1, TRenderer::SECTION_HIDDEN_SPHERES ) );
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 0, TRenderer::SECTION_VISIBLE_LINES ) );
            renderer.SetXRayEnabled( true );

            // the x-ray alpha is kept within 0 and 1
            renderer.SetXRayAlpha( 3.0f );
            ASSERT_TRUE( 1.0f == renderer.GetXRayAlpha() );
            renderer.SetXRayAlpha( -3.0f );
            ASSERT_TRUE( 0.0f == renderer.GetXRayAlpha() );
            renderer.SetXRayAlpha( 0.45f );

            // labels are not drawn, only counted
            list.AddLabel( TList::TPoint( 0.0f, 0.0f, 0.0f ), "label", 0xFFFFFFFF, 0, 0 );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( 1 == renderer.GetLabelCount() );

            // the layer a primitive is in is the layer number modulo 32
            list.Clear();
            list.AddSegment( TList::TPoint( 0.0f, 0.0f, 0.0f ), TList::TPoint( 1.0f, 0.0f, 0.0f ), 0xFFFFFFFF, 31, 0 );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 31, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_TRIANGLES ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "DebugDraw tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBoundsVisibilityAndClear( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: the bounds of an object are the box of the frame and shrink with it, the render queue groups and the visibility can be changed, and Clear() draws nothing and keeps the buffers" )
        try
        {
            CDrawFixture fixture;
            ASSERT_TRUE( fixture.Create() );
            TRenderer renderer;
            ASSERT_TRUE( renderer.Initialize( fixture.GetSceneManager() ) );

            TList list;
            list.AddSegment( TList::TPoint( 0.0f, 0.0f, 0.0f ), TList::TPoint( 10.0f, 0.0f, 0.0f ), 0xFFFFFFFF, 0, 0 );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            Ogre::ManualObject* object = renderer.GetLayerObject( 0, TRenderer::OCCLUSION_SOLID );
            ASSERT_TRUE( GUCEF_NULL != object );
            if ( GUCEF_NULL == object )
                throw std::exception();
            Ogre::Aabb box = object->getLocalAabb();
            ASSERT_TRUE( fabsf( box.mCenter.x - 5.0f ) < 0.001f && fabsf( box.mHalfSize.x - 5.0f ) < 0.001f );
            ASSERT_TRUE( fabsf( box.mHalfSize.y ) < 0.001f );

            // the next frame is smaller: the box follows, the merge of the sections only grows
            list.Clear();
            list.AddSegment( TList::TPoint( 0.0f, 0.0f, 0.0f ), TList::TPoint( 2.0f, 0.0f, 0.0f ), 0xFFFFFFFF, 0, 0 );
            const UInt32 buffers = renderer.GetBufferCreationCount();
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( buffers == renderer.GetBufferCreationCount() );
            ASSERT_TRUE( object == renderer.GetLayerObject( 0, TRenderer::OCCLUSION_SOLID ) );
            box = object->getLocalAabb();
            ASSERT_TRUE( fabsf( box.mCenter.x - 1.0f ) < 0.001f && fabsf( box.mHalfSize.x - 1.0f ) < 0.001f );

            // the vertex and the room that the batch has
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( 6 == renderer.GetVertexCapacity( 0, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( 6 == renderer.GetVertexCapacity( 0, TRenderer::SECTION_SOLID_TRIANGLES ) );

            // the render queue groups: the first of three, kept where the group can still hold the last of them
            ASSERT_TRUE( TRenderer::DefaultRenderQueueGroup == renderer.GetRenderQueueGroup() );
            renderer.SetRenderQueueGroup( 200 );
            ASSERT_TRUE( 200 == renderer.GetRenderQueueGroup() && 200 == object->getRenderQueueGroup() );
            renderer.SetRenderQueueGroup( 255 );
            ASSERT_TRUE( 252 == renderer.GetRenderQueueGroup() && 252 == object->getRenderQueueGroup() );
            renderer.SetRenderQueueGroup( 10 );

            // visibility, also of objects that are made later
            ASSERT_TRUE( renderer.GetVisible() && object->getVisible() );
            renderer.SetVisible( false );
            ASSERT_FALSE( renderer.GetVisible() || object->getVisible() );
            list.AddTriangle( TList::TPoint( 0.0f, 0.0f, 0.0f ), TList::TPoint( 1.0f, 0.0f, 0.0f ), TList::TPoint( 0.0f, 1.0f, 0.0f ), 0xFFFFFFFF, 5, XRay );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( GUCEF_NULL != renderer.GetLayerObject( 5, TRenderer::OCCLUSION_VISIBLE ) );
            ASSERT_FALSE( renderer.GetLayerObject( 5, TRenderer::OCCLUSION_VISIBLE )->getVisible() );
            ASSERT_TRUE( 10 + 2 == renderer.GetLayerObject( 5, TRenderer::OCCLUSION_VISIBLE )->getRenderQueueGroup() );
            renderer.SetVisible( true );
            ASSERT_TRUE( object->getVisible() );

            // Clear(): nothing is drawn, the objects and their room stay
            const UInt32 afterFrames = renderer.GetBufferCreationCount();
            ClearInNewFrame( renderer );
            ASSERT_TRUE( afterFrames == renderer.GetBufferCreationCount() );
            ASSERT_TRUE( 0 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_LINES ) && 0 == renderer.GetVertexCount( 5, TRenderer::SECTION_VISIBLE_TRIANGLES ) );
            ASSERT_TRUE( object == renderer.GetLayerObject( 0, TRenderer::OCCLUSION_SOLID ) );
            ASSERT_TRUE( 6 == renderer.GetVertexCapacity( 0, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( object->getLocalAabb().mHalfSize.x < 0.0f );

            // and it draws again
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( afterFrames == renderer.GetBufferCreationCount() );
            ASSERT_TRUE( 2 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_LINES ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "DebugDraw tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestNoAllocationsOnceWarm( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: once warm, rendering a list that fits makes no buffers and allocates nothing, and a list that does not fit makes larger buffers once" )
        try
        {
            CDrawFixture fixture;
            ASSERT_TRUE( fixture.Create() );
            TRenderer renderer;
            ASSERT_TRUE( renderer.Initialize( fixture.GetSceneManager() ) );

            TList list;
            list.Reserve( 64, 64, 8, 4, 64 );
            for ( UInt32 i=0; i<3; ++i )
            {
                FillList( list, 0.01f * (Float32) i );
                ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            }
            const UInt32 buffers = renderer.GetBufferCreationCount();
            ASSERT_TRUE( buffers > 0 );
            // three objects per kind of occlusion that was used: layer 0 has all three, layer 1 all three
            ASSERT_TRUE( 6 * 3 == buffers );

            UInt32 allocations = 0;
            for ( UInt32 i=0; i<50; ++i )
            {
                // what changes from frame to frame: the places, and so the bounds, and what is in the list
                FillList( list, 0.01f * (Float32) ( i % 7 ) );
                if ( 0 != ( i & 1 ) )
                    list.ClearLayer( 1 );
                NextFrame();
                StartCountingAllocations();
                const bool rendered = renderer.Render( list );
                allocations += StopCountingAllocations();
                ASSERT_TRUE( rendered );
            }
            ASSERT_TRUE( buffers == renderer.GetBufferCreationCount() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DebugDraw tests: allocations of 50 warm calls of Render(): " << allocations );
            ASSERT_TRUE( 0 == allocations );

            // a list that does not fit makes the buffers of the object of the batch that grew, once: three sections
            FillList( list, 0.0f );
            for ( UInt32 i=0; i<600; ++i )
                list.AddSegment( TList::TPoint( 0.0f, 0.0f, 0.0f ), TList::TPoint( 1.0f, 1.0f, 0.0f ), 0xFFFFFFFF, 0, 0 );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( buffers + 3 == renderer.GetBufferCreationCount() );
            ASSERT_TRUE( 1200 == renderer.GetVertexCount( 0, TRenderer::SECTION_SOLID_LINES ) );
            ASSERT_TRUE( renderer.GetVertexCapacity( 0, TRenderer::SECTION_SOLID_LINES ) >= 1200 );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( buffers + 3 == renderer.GetBufferCreationCount() );

            // and fits again with a short list, without making buffers
            FillList( list, 0.0f );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( buffers + 3 == renderer.GetBufferCreationCount() );

            // a buffer is written once per frame: a second Render() in the same frame makes the buffers of the objects it writes again
            // (the objects of the two layers that the list draws in: six objects of three sections), and the next frame writes them in place
            const UInt32 beforeSecond = renderer.GetBufferCreationCount();
            ASSERT_TRUE( renderer.Render( list ) );
            ASSERT_TRUE( beforeSecond + 18 == renderer.GetBufferCreationCount() );
            ASSERT_TRUE( RenderInNewFrame( renderer, list ) );
            ASSERT_TRUE( beforeSecond + 18 == renderer.GetBufferCreationCount() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "DebugDraw tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestParticleStepping( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Particle stepping: a system advances in whole steps of 1/60 s with the rest kept, only while it is on a node, the observer sees every step, and the prewarm, the length and stopping the emitters work" )
        try
        {
            CDrawFixture fixture;
            ASSERT_TRUE( fixture.Create() );
            Ogre::SceneManager* sceneManager = fixture.GetSceneManager();
            Ogre::SceneNode* node = GUCEF_NULL;
            Ogre::ParticleSystem* system = MakeSystem( sceneManager, node );

            TStepping::TakeOver( *system );
            ASSERT_TRUE( 0.0f == system->getSpeedFactor() );
            ASSERT_TRUE( 0.0f == system->getNonVisibleUpdateTimeout() );

            // 6 steps of 1/60 s; the rest of the clock stays in the state, which the next call adds to
            TStepping::SState state( 7 );
            CStepCounter counter;
            TStepping::Advance( *system, state, 0.1f, &counter );
            ASSERT_TRUE( 6 == counter.GetSteps() );
            ASSERT_TRUE( fabsf( counter.GetSeconds() - 0.1f ) < 0.0001f );
            ASSERT_TRUE( fabsf( state.age - 0.1f ) < 0.0001f );
            ASSERT_TRUE( system->getNumParticles() > 0 );
            ASSERT_TRUE( 0.0f == system->getSpeedFactor() );

            TStepping::Advance( *system, state, 0.01f, &counter );
            ASSERT_TRUE( 6 == counter.GetSteps() );
            ASSERT_TRUE( fabsf( state.remainder - 0.01f ) < 0.0001f );
            TStepping::Advance( *system, state, 0.01f, &counter );
            ASSERT_TRUE( 7 == counter.GetSteps() );

            // no time passes for a time of 0 or less
            const UInt32 steps = counter.GetSteps();
            TStepping::Advance( *system, state, 0.0f, &counter );
            TStepping::Advance( *system, state, -1.0f, &counter );
            ASSERT_TRUE( steps == counter.GetSteps() );

            // a system that is on no node does not advance
            node->detachObject( system );
            const Float32 age = state.age;
            TStepping::Advance( *system, state, 1.0f, &counter );
            ASSERT_TRUE( steps == counter.GetSteps() && age == state.age );
            node->attachObject( system );

            // the length: the particle life of the emitter, the prewarm: the user data of the node
            ASSERT_TRUE( fabsf( TStepping::GetLength( *system ) - 10.0f ) < 0.0001f );
            ASSERT_TRUE( 0.0f == TStepping::GetPrewarm( node ) );
            ASSERT_TRUE( 0.0f == TStepping::GetPrewarm( GUCEF_NULL ) );
            node->getUserObjectBindings().setUserAny( TStepping::PrewarmUserDataKey, Ogre::Any( (Ogre::Real) 2.5f ) );
            ASSERT_TRUE( 2.5f == TStepping::GetPrewarm( node ) );
            system->getEmitter( 0 )->setParameter( "time_to_live", "500" );
            ASSERT_TRUE( TStepping::MaxLengthInSeconds == TStepping::GetLength( *system ) );

            // Restart() clears, reseeds and plays the prewarm
            CStepCounter prewarm;
            TStepping::Restart( *system, state, 7, 0.5f, &prewarm );
            ASSERT_TRUE( 30 == prewarm.GetSteps() );
            ASSERT_TRUE( fabsf( state.age - 0.5f ) < 0.0001f );
            ASSERT_TRUE( system->getNumParticles() > 0 );

            // the emitters off: nothing is born any more
            TStepping::StopEmitting( *system );
            ASSERT_FALSE( system->getEmitter( 0 )->getEnabled() );
            const size_t alive = system->getNumParticles();
            TStepping::Advance( *system, state, 1.0f );
            ASSERT_TRUE( system->getNumParticles() <= alive );

            sceneManager->destroyParticleSystem( system );
            sceneManager->destroySceneNode( node );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Particle stepping tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestParticleDeterminism( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Particle stepping: systems that start from the same seed have the same particles however the time is cut into frames, another seed has other particles, and the global random provider is left as it was found" )
        try
        {
            CDrawFixture fixture;
            ASSERT_TRUE( fixture.Create() );
            Ogre::SceneManager* sceneManager = fixture.GetSceneManager();
            Ogre::SceneNode* nodeA = GUCEF_NULL;
            Ogre::SceneNode* nodeB = GUCEF_NULL;
            Ogre::SceneNode* nodeC = GUCEF_NULL;
            Ogre::ParticleSystem* a = MakeSystem( sceneManager, nodeA );
            Ogre::ParticleSystem* b = MakeSystem( sceneManager, nodeB );
            Ogre::ParticleSystem* c = MakeSystem( sceneManager, nodeC );
            TStepping::TakeOver( *a );
            TStepping::TakeOver( *b );
            TStepping::TakeOver( *c );

            TStepping::SState stateA( 1234 );
            TStepping::SState stateB( 1234 );
            TStepping::SState stateC( 99 );
            TStepping::Restart( *a, stateA, 1234, 0.0f );
            TStepping::Restart( *b, stateB, 1234, 0.0f );
            TStepping::Restart( *c, stateC, 99, 0.0f );

            // one long frame against many short ones that sum to the same time
            TStepping::Advance( *a, stateA, 1.0f );
            for ( UInt32 i=0; i<100; ++i )
                TStepping::Advance( *b, stateB, 0.01f );
            TStepping::Advance( *c, stateC, 1.0f );

            GUCEF::vector< Ogre::Vector3 > positionsA, positionsB, positionsC;
            GetPositions( *a, positionsA );
            GetPositions( *b, positionsB );
            GetPositions( *c, positionsC );
            ASSERT_TRUE( positionsA.size() > 10 );
            ASSERT_TRUE( positionsA.size() == positionsB.size() );
            bool same = positionsA.size() == positionsB.size();
            for ( size_t i=0; same && i<positionsA.size(); ++i )
                same = fabsf( positionsA[ i ].x - positionsB[ i ].x ) < 0.001f && fabsf( positionsA[ i ].y - positionsB[ i ].y ) < 0.001f && fabsf( positionsA[ i ].z - positionsB[ i ].z ) < 0.001f;
            ASSERT_TRUE( same );
            ASSERT_TRUE( fabsf( stateA.age - stateB.age ) < 0.001f );

            // another seed: the particles go in other directions
            bool different = positionsC.size() != positionsA.size();
            for ( size_t i=0; !different && i<positionsA.size(); ++i )
                different = fabsf( positionsA[ i ].y - positionsC[ i ].y ) > 0.001f || fabsf( positionsA[ i ].z - positionsC[ i ].z ) > 0.001f;
            ASSERT_TRUE( different );

            // the random state of the SState moves with the steps, and a replay from the seed gives the state back
            TStepping::SState replay( 1234 );
            ASSERT_TRUE( replay.rngState != stateA.rngState );
            Ogre::SceneNode* nodeD = GUCEF_NULL;
            Ogre::ParticleSystem* d = MakeSystem( sceneManager, nodeD );
            TStepping::TakeOver( *d );
            TStepping::Advance( *d, replay, 1.0f );
            ASSERT_TRUE( replay.rngState == stateA.rngState && replay.rngStream == stateA.rngStream );

            // after the steps the provider of OgreNext is the default again: the unit random values are not those of the generator
            const Ogre::Real first = Ogre::Math::UnitRandom();
            const Ogre::Real second = Ogre::Math::UnitRandom();
            ASSERT_TRUE( first != second );

            sceneManager->destroyParticleSystem( a );
            sceneManager->destroyParticleSystem( b );
            sceneManager->destroyParticleSystem( c );
            sceneManager->destroyParticleSystem( d );
            sceneManager->destroySceneNode( nodeA );
            sceneManager->destroySceneNode( nodeB );
            sceneManager->destroySceneNode( nodeC );
            sceneManager->destroySceneNode( nodeD );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Particle stepping tests: " << e.getFullDescription().c_str() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The colours of a list on a target that keeps the values as the shaders write them */
static void
TestLinearLight( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DebugDrawRenderer: the colours of a list are drawn as they are, and decoded to linear light for a target that encodes when SetLinearLight() is on, for the layers that there are and for new ones" )
        try
        {
            CMaterialTestScene scene( false );
            TRenderer debugDraw;
            ASSERT_TRUE( debugDraw.Initialize( scene.GetSceneManager() ) );
            ASSERT_FALSE( debugDraw.GetLinearLight() );

            const Int32 shown[ 3 ] = { 0xBC, 0x80, 0x40 };
            Int32 linear[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                linear[ c ] = (Int32) ( MATH::SrgbToLinear( (Float32) shown[ c ] / 255.0f ) * 255.0f + 0.5f );

            TList list;
            list.AddTriangle( TList::TPoint( -2.0f, -1.0f, 0.0f ), TList::TPoint( 0.0f, -1.0f, 0.0f ), TList::TPoint( -1.0f, 1.0f, 0.0f ), 0xBC8040FF, 0, 0 );
            ASSERT_TRUE( debugDraw.Render( list ) );
            scene.Draw();
            ASSERT_TRUE( scene.Is( -1.0f, -0.5f, shown[ 0 ], shown[ 1 ], shown[ 2 ] ) );

            // layer 0 is there, layer 1 is made after the switch
            debugDraw.SetLinearLight( true );
            ASSERT_TRUE( debugDraw.GetLinearLight() );
            list.AddTriangle( TList::TPoint( 0.0f, -1.0f, 0.0f ), TList::TPoint( 2.0f, -1.0f, 0.0f ), TList::TPoint( 1.0f, 1.0f, 0.0f ), 0xBC8040FF, 1, 0 );
            ASSERT_TRUE( debugDraw.Render( list ) );
            scene.Draw();
            ASSERT_TRUE( scene.Is( -1.0f, -0.5f, linear[ 0 ], linear[ 1 ], linear[ 2 ] ) );
            ASSERT_TRUE( scene.Is( 1.0f, -0.5f, linear[ 0 ], linear[ 1 ], linear[ 2 ] ) );

            debugDraw.SetLinearLight( false );
            ASSERT_TRUE( debugDraw.Render( list ) );
            scene.Draw();
            ASSERT_TRUE( scene.Is( -1.0f, -0.5f, shown[ 0 ], shown[ 1 ], shown[ 2 ] ) );
            ASSERT_TRUE( scene.Is( 1.0f, -0.5f, shown[ 0 ], shown[ 1 ], shown[ 2 ] ) );
            debugDraw.Shutdown();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DebugDraw tests on " << renderer << ": " << e.getFullDescription() );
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
PerformDebugDrawTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.DebugDraw" );

    TestDatablocks();
    TestBatches();
    TestBoundsVisibilityAndClear();
    TestNoAllocationsOnceWarm();
    TestParticleStepping();
    TestParticleDeterminism();
    RunOnMaterialTestRenderers( "DebugDraw", TestLinearLight );
}

/*-------------------------------------------------------------------------*/
