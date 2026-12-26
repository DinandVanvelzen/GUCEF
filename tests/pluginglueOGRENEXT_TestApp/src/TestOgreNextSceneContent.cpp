/*
 *  pluginglueOGRENEXT_TestApp: tests of the look of a scene: exposure, tone mapping, bloom and volumes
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
#include <OgreDecal.h>
#include <OgreForwardPlusBase.h>
#include <OgreTextureGpuManager.h>
#include <OgreArchiveManager.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreRenderSystem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreHardwareVertexBuffer.h>
#include <OgreMesh.h>
#include <OgreMesh2.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreSubMesh.h>
#include <OgreTextureBox.h>
#include <OgreTimer.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

#ifndef GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#include "gucefMATERIAL_CLightProbeSampler.h"
#define GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#endif /* GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H
#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H
#include "pluginglueOGRENEXT_COgreNextBakedLighting.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H
#include "pluginglueOGRENEXT_COgreNextDecals.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H
#include "pluginglueOGRENEXT_COgreNextInstanceBuilder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H
#include "pluginglueOGRENEXT_COgreNextInstanceField.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#include "pluginglueOGRENEXT_COgreNextLightProfiles.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#include "pluginglueOGRENEXT_COgreNextSceneBinder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#include "TestOgreNextEffects.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSceneContent.h"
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

typedef PLUGINGLUE::OGRENEXT::COgreNextBakedLighting     TBakedLighting;
typedef MATERIAL::CBakedLightingDefinition   TBakeDefinition;
typedef MATERIAL::CBakedLightingData         TBakeData;
typedef SFX::CInstanceBatchFile         TBatchFile;
typedef PLUGINGLUE::OGRENEXT::COgreNextInstanceBuilder   TInstanceBuilder;
typedef PLUGINGLUE::OGRENEXT::COgreNextLightProfiles     TLightProfiles;
typedef MATERIAL::CLightProfile              TLightProfile;
typedef Ogre::Vector3                                    TVector;

const char* const PlaneMesh = "pluginglueOGRENEXT_TestApp/MaterialPlane";
const char* const TwoSetsMesh = "pluginglueOGRENEXT_TestApp/ContentTwoSets";
const char* const WhiteDatablock = "pluginglueOGRENEXT_TestApp/ContentWhite";
const char* const RedDatablock = "pluginglueOGRENEXT_TestApp/ContentRed";

/*-------------------------------------------------------------------------*/

CMaterialTestPbs&
GetPbs( void )
{GUCEF_TRACE;

    return *static_cast< CMaterialTestPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
}

/*-------------------------------------------------------------------------*/

TBakeDefinition::CPage
MakePage( TBakeDefinition::ELightmapEncoding encoding, const char* texture, const char* direction = "" )
{GUCEF_TRACE;

    TBakeDefinition::CPage page;
    page.encoding = encoding;
    page.texture = texture;
    page.direction = direction;
    page.width = 4;
    page.height = 4;
    return page;
}

/*-------------------------------------------------------------------------*/

TBakeDefinition::CBinding
MakeBinding( Ogre::Item& item, const char* node, Int32 page, Float32 scale = 1.0f, Float32 biasU = 0.0f, Float32 biasV = 0.0f, UInt32 uvSet = 0 )
{GUCEF_TRACE;

    item.getParentSceneNode()->setName( node );
    TBakeDefinition::CBinding binding;
    binding.node = node;
    binding.page = page;
    binding.uvSet = uvSet;
    binding.scaleBias[ 0 ] = binding.scaleBias[ 1 ] = scale;
    binding.scaleBias[ 2 ] = biasU;
    binding.scaleBias[ 3 ] = biasV;
    return binding;
}

/*-------------------------------------------------------------------------*/

TBakeDefinition::CLight
MakeLight( Ogre::Light& light, const char* node, TBakeDefinition::EBakeMode mode, Int32 channel )
{GUCEF_TRACE;

    light.getParentSceneNode()->setName( node );
    TBakeDefinition::CLight entry;
    entry.node = node;
    entry.bakeMode = mode;
    entry.shadowChannel = channel;
    return entry;
}

/*-------------------------------------------------------------------------*/

/** A plane with two texture coordinate sets, the first one is 0 everywhere */
Ogre::Item*
AddTwoSetsPlane( Ogre::SceneManager& sceneManager, const TVector& position, Ogre::Real size )
{GUCEF_TRACE;

    const Ogre::String& group = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( TwoSetsMesh, group );
    if ( !mesh )
    {
        const Ogre::String oldName = Ogre::String( TwoSetsMesh ) + "Old";
        Ogre::v1::MeshPtr old = Ogre::v1::MeshManager::getSingleton().createPlane( oldName, group, Ogre::Plane( TVector::UNIT_Z, 0.0f ), 1.0f, 1.0f, 1, 1, true, 2 );
        Ogre::v1::VertexData* vertices = old->getSubMesh( 0 )->vertexData[ Ogre::VpNormal ];
        const Ogre::v1::VertexElement* element = vertices->vertexDeclaration->findElementBySemantic( Ogre::VES_TEXTURE_COORDINATES, 0 );
        Ogre::v1::HardwareVertexBufferSharedPtr buffer = vertices->vertexBufferBinding->getBuffer( element->getSource() );
        UInt8* data = static_cast< UInt8* >( buffer->lock( Ogre::v1::HardwareBuffer::HBL_NORMAL ) );
        for ( size_t v=0; v<vertices->vertexCount; ++v, data+=buffer->getVertexSize() )
        {
            float* uv = GUCEF_NULL;
            element->baseVertexPointerToElement( data, &uv );
            uv[ 0 ] = uv[ 1 ] = 0.0f;
        }
        buffer->unlock();
        mesh = Ogre::MeshManager::getSingleton().createByImportingV1( TwoSetsMesh, group, old.get(), true, true, true );
        mesh->load();
        old->unload();
        Ogre::v1::MeshManager::getSingleton().remove( oldName );
    }
    Ogre::Item* item = sceneManager.createItem( mesh );
    item->setDatablock( WhiteDatablock );
    Ogre::SceneNode* node = sceneManager.getRootSceneNode()->createChildSceneNode();
    node->setPosition( position );
    node->setScale( size, size, size );
    node->attachObject( item );
    return item;
}

/*-------------------------------------------------------------------------*/

/** A pixel of a linear colour */
bool
Shows( const CMaterialTestScene& scene, Ogre::Real x, Ogre::Real y, Float32 r, Float32 g, Float32 b, Int32 tolerance = 1 )
{GUCEF_TRACE;

    return scene.Is( x, y, (Int32) ( r * 255.0f + 0.5f ), (Int32) ( g * 255.0f + 0.5f ), (Int32) ( b * 255.0f + 0.5f ), tolerance );
}

/*-------------------------------------------------------------------------*/

/** Two planes, the second one on a node that is moved and turned below the first */
class CPairImporter : public PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
{
    public:

    CPairImporter( void )
        : PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter()
        , importCount( 0 )
    {GUCEF_TRACE;}

    virtual ~CPairImporter() {GUCEF_TRACE;}

    virtual bool ImportScene( const CORE::CString& sceneName, const CORE::CString&, Ogre::SceneManager& sceneManager, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode& staticRoot, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++importCount;
        Ogre::Item* first = sceneManager.createItem( PlaneMesh, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, Ogre::SCENE_STATIC );
        staticRoot.attachObject( first );
        first->setDatablock( WhiteDatablock );
        Ogre::SceneNode* above = dynamicRoot.createChildSceneNode( Ogre::SCENE_DYNAMIC, TVector( 0.0f, 1.0f, 0.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_Z ) );
        above->setScale( 0.2f, 0.4f, 1.0f );
        Ogre::Item* second = sceneManager.createItem( PlaneMesh, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        second->setDatablock( WhiteDatablock );
        above->attachObject( second );
        problem = "it is broken";
        return "pair.scene.json" == sceneName;
    }

    UInt32 importCount;
};

/*-------------------------------------------------------------------------*/

TBatchFile::SBatch
MakeBatch( const char* name, const char* mesh )
{GUCEF_TRACE;

    TBatchFile::SBatch batch;
    batch.name = name;
    batch.mesh = mesh;
    batch.castShadows = true;
    return batch;
}

/*-------------------------------------------------------------------------*/

void
AddInstance( TBatchFile::SBatch& batch, const TVector& position, const Ogre::Quaternion& rotation, const TVector& scale )
{GUCEF_TRACE;

    const Float32 p[ 3 ] = { position.x, position.y, position.z }, r[ 4 ] = { rotation.x, rotation.y, rotation.z, rotation.w }, s[ 3 ] = { scale.x, scale.y, scale.z };
    batch.AddInstance( p, r, s );
}

/*-------------------------------------------------------------------------*/

UInt32
CountItems( Ogre::SceneManager* sceneManager )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( Ogre::SceneManager::MovableObjectIterator i=sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME ); i.hasMoreElements(); i.getNext() )
        ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Scene content tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------*/

void
TestLightmaps( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a known texel is on a known pixel, objects with different pages stay in one draw, the direction and the occlusion apply, and all is as before after it" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            group.AddPage( "steps.oitd", 4, Ogre::ColourValue( 0.1f, 0.1f, 0.3f, 1.0f ), Ogre::ColourValue( 0.2f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.2f, 0.0f, 0.0f ) );
            // another format than the first page
            group.AddPage( "even.oitd", 4, Ogre::ColourValue( 0.4f, 0.2f, 0.6f, 1.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PFG_RGBA8_UNORM );
            group.AddPage( "direction.oitd", 4, Ogre::ColourValue( 1.0f, 0.5f, 0.5f, 0.9f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PFG_RGBA8_UNORM );
            group.AddPage( "small.oitd", 2, Ogre::ColourValue( 0.4f, 0.2f, 0.6f, 1.0f ) );
            {
                CMaterialTestScene scene( false );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                Ogre::HlmsPbsDatablock* occluded = MakeMaterialTestDatablock( RedDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                occluded->setSpecular( TVector::ZERO );
                occluded->setTexture( (Ogre::uint8) ( Ogre::PBSM_DETAIL0 + CMaterialTestPbs::OcclusionDetailMap ), MakeMaterialTestTexture( "ContentOcclusion", 128, 128, 128, 255 ) );
                CMaterialTestPbs::SetOcclusionStrength( *occluded, 1.0f );
                Ogre::Item* items[ 5 ];
                items[ 0 ] = scene.AddItem( WhiteDatablock, TVector( -1.2f, 1.2f, 0.0f ), 2.0f );
                items[ 1 ] = AddTwoSetsPlane( *scene.GetSceneManager(), TVector( 1.2f, 1.2f, 0.0f ), 2.0f );
                items[ 2 ] = scene.AddItem( WhiteDatablock, TVector( -1.2f, -1.2f, 0.0f ), 2.0f );
                items[ 3 ] = scene.AddItem( WhiteDatablock, TVector( 1.2f, -1.2f, 0.0f ), 2.0f );
                items[ 4 ] = scene.AddItem( RedDatablock, TVector( 0.0f, 0.0f, 0.0f ), 0.36f );
                scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f ) * Ogre::Math::PI, Ogre::ColourValue( 0.2f, 0.2f, 0.2f ) * Ogre::Math::PI, TVector::UNIT_Y );

                TBakeDefinition definition;
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_LINEAR, "steps.oitd" ) );
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL, "even.oitd", "direction.oitd" ) );
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_LINEAR, "even.oitd" ) );
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_UNREAL_HQ, "steps.oitd" ) );
                definition.bindings.push_back( MakeBinding( *items[ 0 ], "ContentA", 0 ) );
                definition.bindings.push_back( MakeBinding( *items[ 1 ], "ContentB", 0, 0.5f, 0.5f, 0.5f, 1 ) );
                definition.bindings.push_back( MakeBinding( *items[ 2 ], "ContentC", 1 ) );
                definition.bindings.push_back( MakeBinding( *items[ 3 ], "ContentD", 3 ) );
                definition.bindings.push_back( MakeBinding( *items[ 4 ], "ContentE", 2 ) );
                // the axes x, y and z of the bake are z, x and y of the scene
                const Float32 basis[ 9 ] = { 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f };
                for ( UInt32 i=0; i<9; ++i )
                    definition.sourceBasis[ i ] = basis[ i ];

                Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
                renderSystem->setMetricsRecordingEnabled( true );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -1.2f, 1.2f, 0.2f, 0.2f, 0.2f ) && Shows( scene, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f ) );
                scene.Draw();
                const size_t drawsBefore = renderSystem->getMetrics().mDrawCount;

                const Ogre::HlmsPbs::AmbientLightMode modes[ 3 ] = { Ogre::HlmsPbs::AmbientAutoNormal, Ogre::HlmsPbs::AmbientHemisphereNormal, Ogre::HlmsPbs::AmbientSh };
                TBakedLighting baked( *hlms );
                CORE::CString problem;
                ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) );
                if ( !baked.IsApplied() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests: " << problem );
                ASSERT_TRUE( 4 == baked.GetObjectCount() );
                for ( UInt32 mode=0; mode<3; ++mode )
                {
                    hlms->setAmbientLightMode( modes[ mode ] );
                    scene.Draw();
                    scene.Draw();
                    ASSERT_TRUE( 0 != mode || renderSystem->getMetrics().mDrawCount == drawsBefore );
                    for ( UInt32 y=0; y<4; ++y )
                    {
                        for ( UInt32 x=0; x<4; ++x )
                            ASSERT_TRUE( Shows( scene, -2.2f + 0.25f + 0.5f * (Ogre::Real) x, 2.2f - 0.25f - 0.5f * (Ogre::Real) y, 0.1f + 0.2f * (Float32) x, 0.1f + 0.2f * (Float32) y, 0.3f, 4 ) );
                    }
                    ASSERT_TRUE( Shows( scene, 0.7f, 1.7f, 0.5f, 0.5f, 0.3f, 4 ) && Shows( scene, 1.7f, 0.7f, 0.7f, 0.7f, 0.3f, 4 ) );
                    // the direction of the bake x is the normal of the wall: 0.5 + 0.5 over the balance 0.9
                    ASSERT_TRUE( Shows( scene, -1.2f, -1.2f, 0.4f / 0.9f, 0.2f / 0.9f, 0.6f / 0.9f, 2 ) );
                    ASSERT_TRUE( 0 != mode || Shows( scene, 1.2f, -1.2f, 0.2f, 0.2f, 0.2f ) );
                    ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0.2f, 0.1f, 0.3f, 2 ) );
                }
                hlms->setAmbientLightMode( Ogre::HlmsPbs::AmbientAutoNormal );
                baked.SetIntensity( TVector( 0.5f, 1.0f, 0.0f ) );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -2.2f + 0.25f, 2.2f - 0.25f, 0.05f, 0.1f, 0.0f, 2 ) );

                definition.pages[ 2 ].texture = "small.oitd";
                ASSERT_FALSE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) );
                ASSERT_TRUE( !baked.IsApplied() && problem.HasSubstr( "sizes" ) >= 0 && 0 == hlms->GetObjectData().GetCount() );
                definition.pages[ 2 ].texture = "missing.oitd";
                ASSERT_FALSE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -1.2f, 1.2f, 0.2f, 0.2f, 0.2f ) && Shows( scene, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f ) );
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefBakedDirection" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The specular part of the BRDF of the PBS at a point of the plane z = 0 of a scene, times the cosine, for a colour of 1 in front */
Float32
SpecularAt( const TVector& place, const TVector& light, Float32 perceptualRoughness, Float32 f0 )
{GUCEF_TRACE;

    const TVector view = ( TVector( 0.0f, 0.0f, 6.0f ) - place ).normalisedCopy();
    const TVector half = ( light + view ).normalisedCopy();
    const Float32 alpha = perceptualRoughness * perceptualRoughness, squared = alpha * alpha;
    const Float32 divisor = half.z * half.z * ( squared - 1.0f ) + 1.0f;
    const Float32 masking = light.z * sqrtf( view.z * view.z * ( 1.0f - squared ) + squared ) + view.z * sqrtf( light.z * light.z * ( 1.0f - squared ) + squared );
    return squared / ( divisor * divisor ) * 0.5f / ( masking * Ogre::Math::PI ) * ( f0 + ( 1.0f - f0 ) * powf( 1.0f - view.dotProduct( half ), 5.0f ) ) * light.z;
}

/*-------------------------------------------------------------------------*/

void
TestLightmapSpecular( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: the dominant direction gives the specular light of a directional light, wider and weaker when less of the light comes from one side, with the scale of its page, the ambient occlusion mask and a factor" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            const TVector light = TVector( 0.3f, 0.2f, 1.0f ).normalisedCopy();
            const Float32 roughness = 0.4f, f0 = 0.3f, colour = 0.25f;
            CContentGroup group;
            group.AddPage( "light.oitd", 4, Ogre::ColourValue( colour, colour * 0.5f, 0.0f, 1.0f ) );
            group.AddPage( "bright.oitd", 4, Ogre::ColourValue( colour * 4.0f, colour * 2.0f, 0.0f, 1.0f ) );
            group.AddPage( "narrow.oitd", 4, Ogre::ColourValue( 0.5f + 0.5f * light.x, 0.5f + 0.5f * light.y, 0.5f + 0.5f * light.z, 0.8f ) );
            group.AddPage( "wide.oitd", 4, Ogre::ColourValue( 0.5f + 0.125f * light.x, 0.5f + 0.125f * light.y, 0.5f + 0.125f * light.z, 0.8f ) );
            group.AddPage( "mask.oitd", 4, Ogre::ColourValue( 0.5f, 1.0f, 1.0f, 1.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PFG_RGBA8_UNORM );
            {
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* shiny = MakeMaterialTestDatablock( RedDatablock, TVector::ZERO );
                shiny->setSpecular( TVector( 1.0f, 1.0f, 1.0f ) );
                shiny->setFresnel( TVector( f0, f0, f0 ), false );
                shiny->setRoughness( roughness );
                Ogre::Item* item = scene.AddItem( RedDatablock, TVector::ZERO, 4.0f );
                scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue::Black, Ogre::ColourValue::Black, TVector::UNIT_Y );
                TBakeDefinition definition;
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL, "light.oitd", "narrow.oitd" ) );
                definition.bindings.push_back( MakeBinding( *item, "ContentShiny", 0 ) );
                TBakedLighting baked( *hlms );
                CORE::CString problem;
                const Ogre::Real places[ 5 ][ 2 ] = { { 0.0f, 0.0f }, { 0.9f, 0.6f }, { 1.4f, 0.0f }, { -1.2f, -1.2f }, { 0.4f, 1.5f } };
                for ( UInt32 variant=0; variant<6; ++variant )
                {
                    // the length of the direction: all light from one side, a quarter of that, twice the scale of the page and the mask on the first
                    definition.pages[ 0 ].texture = 1 == variant ? "bright.oitd" : "light.oitd";
                    definition.pages[ 0 ].direction = 1 == variant ? "wide.oitd" : "narrow.oitd";
                    definition.pages[ 0 ].directionScale = 2 == variant ? 2.0f : 1.0f;
                    definition.pages[ 0 ].aoMask = 3 == variant ? "mask.oitd" : "";
                    definition.directionalSpecular = 4 == variant ? 0.5f : ( 5 == variant ? 0.0f : 1.0f );
                    ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) );
                    scene.Draw();
                    const Float32 length = 1 == variant ? 0.125f : ( 2 == variant ? 1.0f : 0.5f );
                    const Float32 wider = 1.0f - ( 1.0f - roughness ) * sqrtf( std::min( 2.0f * length, 1.0f ) );
                    Float32 largest = 0.0f;
                    for ( UInt32 p=0; p<5; ++p )
                    {
                        const TVector place( places[ p ][ 0 ], places[ p ][ 1 ], 0.0f );
                        Float32 expected = 2.0f * Ogre::Math::PI * length * colour * ( 1 == variant ? 4.0f : 1.0f ) / 0.8f * SpecularAt( place, light, wider, f0 ) * definition.directionalSpecular;
                        if ( 3 == variant )
                        {
                            const Float32 view = ( TVector( 0.0f, 0.0f, 6.0f ) - place ).normalisedCopy().z, open = 128.0f / 255.0f;
                            expected *= std::min( std::max( powf( view + open, powf( 2.0f, -16.0f * roughness * roughness - 1.0f ) ) - 1.0f + open, 0.0f ), 1.0f );
                        }
                        largest = std::max( largest, expected );
                        ASSERT_TRUE( Shows( scene, places[ p ][ 0 ], places[ p ][ 1 ], std::min( expected, 1.0f ), std::min( expected * 0.5f, 1.0f ), 0.0f, 3 ) );
                    }
                    ASSERT_TRUE( 5 == variant || largest > 0.05f );
                }
                baked.SetDirectionalSpecular( 1.0f );
                scene.Draw();
                ASSERT_TRUE( scene.Byte( 0.9f, 0.6f, 0 ) > 20 );
                // the same light from a light source
                const Int32 fromMap = scene.Byte( 0.4f, 1.5f, 0 );
                baked.Remove();
                Ogre::Light* source = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, -light, Ogre::Math::PI * colour / 0.8f );
                source->setDiffuseColour( 1.0f, 0.5f, 0.0f );
                source->setSpecularColour( 1.0f, 0.5f, 0.0f );
                scene.Draw();
                ASSERT_TRUE( scene.Byte( 0.4f, 1.5f, 0 ) >= fromMap - 2 && scene.Byte( 0.4f, 1.5f, 0 ) <= fromMap + 2 );
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefBakedAmbientOcclusion" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestShadowMasks( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a channel of the mask shades its light on the objects that have it, with and without shadow maps, and a baked light is hidden" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            // blue goes from 0 to 1 in the columns
            group.AddPage( "mask.oitd", 4, Ogre::ColourValue( 1.0f, 0.5f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 1.0f / 3.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PFG_RGBA8_UNORM );
            for ( UInt32 withShadows=0; withShadows<2; ++withShadows )
            {
                CMaterialTestScene scene( 0 != withShadows );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                Ogre::Item* masked = scene.AddItem( WhiteDatablock, TVector( -1.2f, 0.0f, 0.0f ), 2.0f );
                Ogre::Item* other = scene.AddItem( WhiteDatablock, TVector( 1.2f, 0.0f, 0.0f ), 2.0f );
                const TVector straight( 0.0f, 0.0f, -1.0f );
                Ogre::Light* red = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, straight, 2.0f );
                Ogre::Light* green = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, straight, 2.0f );
                Ogre::Light* blue = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, straight, 2.0f );
                red->setDiffuseColour( 1.0f, 0.0f, 0.0f );
                green->setDiffuseColour( 0.0f, 1.0f, 0.0f );
                blue->setDiffuseColour( 0.0f, 0.0f, 1.0f );
                scene.Draw();
                const Int32 lit = scene.Byte( -1.2f, 0.0f, 0 );
                ASSERT_TRUE( lit > 80 && scene.Is( -1.2f, 0.0f, lit, lit, lit, 0 ) && scene.Is( 1.2f, 0.0f, lit, lit, lit, 0 ) );

                TBakeDefinition definition;
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_SHADOWMASK, "mask.oitd" ) );
                definition.bindings.push_back( MakeBinding( *masked, "ContentA", -1 ) );
                definition.bindings.push_back( MakeBinding( *other, "ContentB", -1 ) );
                for ( UInt32 i=0; i<2; ++i )
                {
                    definition.bindings[ i ].shadowPage = 0;
                    definition.bindings[ i ].shadowScaleBias[ 0 ] = definition.bindings[ i ].shadowScaleBias[ 1 ] = 1.0f;
                    definition.bindings[ i ].channelLights[ 1 ] = "ContentGreen";
                }
                definition.bindings[ 0 ].channelLights[ 2 ] = "ContentRed";
                definition.lights.push_back( MakeLight( *red, "ContentRed", TBakeDefinition::BAKEMODE_MIXED, 2 ) );
                definition.lights.push_back( MakeLight( *green, "ContentGreen", TBakeDefinition::BAKEMODE_MIXED, 1 ) );
                definition.lights.push_back( MakeLight( *blue, "ContentBlue", TBakeDefinition::BAKEMODE_BAKED, -1 ) );
                TBakedLighting baked( *hlms );
                CORE::CString problem;
                ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) && 2 == baked.GetObjectCount() );
                scene.Draw();
                const Int32 half = ( lit * 128 + 127 ) / 255;
                for ( UInt32 x=0; x<4; ++x )
                    ASSERT_TRUE( scene.Is( -2.2f + 0.25f + 0.5f * (Ogre::Real) x, 0.0f, (Int32) ( (UInt32) lit * x / 3 ), half, 0, 4 ) );
                ASSERT_TRUE( scene.Is( 0.5f, 0.0f, lit, half, 0, 2 ) && !blue->getVisible() );
                baked.Remove();
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.2f, 0.0f, lit, lit, lit, 0 ) && blue->getVisible() );
            }
            {
                // a spot light and a point light in the clusters, each with a channel of its own
                CMaterialTestScene scene( false );
                scene.GetSceneManager()->setForwardClustered( true, 4, 4, 4, 8, 0, 0, 0.5f, 50.0f );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                Ogre::Item* masked = scene.AddItem( WhiteDatablock, TVector( -1.2f, 0.0f, 0.0f ), 2.0f );
                scene.AddItem( WhiteDatablock, TVector( 1.2f, 0.0f, 0.0f ), 2.0f );
                Ogre::Light* spot = scene.AddLight( Ogre::Light::LT_SPOTLIGHT, TVector( 0.0f, 0.0f, 3.0f ), TVector( 0.0f, 0.0f, -1.0f ), 12.0f );
                spot->setSpotlightRange( Ogre::Degree( 5.0f ), Ogre::Degree( 120.0f ), 0.0f );
                spot->setDiffuseColour( 1.0f, 0.0f, 0.0f );
                Ogre::Light* point = scene.AddLight( Ogre::Light::LT_POINT, TVector( 0.0f, 0.0f, 3.0f ), TVector( 0.0f, 0.0f, -1.0f ), 12.0f );
                point->setDiffuseColour( 0.0f, 1.0f, 0.0f );
                spot->setCastShadows( false );
                point->setCastShadows( false );
                spot->setAttenuation( 1000.0f, 0.0f, 0.0f, 0.5f );
                point->setAttenuation( 1000.0f, 0.0f, 0.0f, 0.5f );
                scene.Draw();
                Int32 lit[ 4 ][ 2 ];
                for ( UInt32 x=0; x<4; ++x )
                {
                    lit[ x ][ 0 ] = scene.Byte( -1.95f + 0.5f * (Ogre::Real) x, 0.0f, 0 );
                    lit[ x ][ 1 ] = scene.Byte( -1.95f + 0.5f * (Ogre::Real) x, 0.0f, 1 );
                }
                const Int32 right[ 2 ] = { scene.Byte( 1.2f, 0.0f, 0 ), scene.Byte( 1.2f, 0.0f, 1 ) };
                ASSERT_TRUE( lit[ 0 ][ 0 ] > 40 && lit[ 0 ][ 1 ] > 40 );
                TBakeDefinition definition;
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_SHADOWMASK, "mask.oitd" ) );
                definition.bindings.push_back( MakeBinding( *masked, "ContentC", -1 ) );
                definition.bindings[ 0 ].shadowPage = 0;
                definition.bindings[ 0 ].shadowScaleBias[ 0 ] = definition.bindings[ 0 ].shadowScaleBias[ 1 ] = 1.0f;
                definition.bindings[ 0 ].channelLights[ 1 ] = "ContentPoint";
                definition.bindings[ 0 ].channelLights[ 2 ] = "ContentSpot";
                definition.lights.push_back( MakeLight( *spot, "ContentSpot", TBakeDefinition::BAKEMODE_MIXED, 2 ) );
                definition.lights.push_back( MakeLight( *point, "ContentPoint", TBakeDefinition::BAKEMODE_MIXED, 1 ) );
                TBakedLighting baked( *hlms );
                CORE::CString problem;
                ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) && 2 == hlms->GetLightProfiles().GetLightCount() );
                scene.Draw();
                for ( UInt32 x=0; x<4; ++x )
                    ASSERT_TRUE( scene.Is( -1.95f + 0.5f * (Ogre::Real) x, 0.0f, (Int32) ( (UInt32) lit[ x ][ 0 ] * x / 3 ), lit[ x ][ 1 ] * 128 / 255, 0, 3 ) );
                ASSERT_TRUE( scene.Is( 1.2f, 0.0f, right[ 0 ], right[ 1 ], 0, 1 ) );
                baked.Remove();
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.95f, 0.0f, lit[ 0 ][ 0 ], lit[ 0 ][ 1 ], 0, 1 ) && 0 == hlms->GetLightProfiles().GetLightCount() );
                ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefLightRecordInfo" ) );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestInstanceBatches( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Instance batches: every instance of a file is drawn at its place below the parent, with the materials of the batch, a mesh or a scene as its shape, and its place in the lightmap" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            group.AddPage( "steps.oitd", 4, Ogre::ColourValue( 0.1f, 0.1f, 0.3f, 1.0f ), Ogre::ColourValue( 0.2f, 0.0f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.2f, 0.0f, 0.0f ) );
            {
                CMaterialTestScene scene( false );
                Ogre::SceneManager& sceneManager = *scene.GetSceneManager();
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                MakeMaterialTestDatablock( RedDatablock, TVector( 1.0f, 0.0f, 0.0f ) )->setSpecular( TVector::ZERO );
                sceneManager.setAmbientLight( Ogre::ColourValue( 0.8f, 0.8f, 0.8f ) * Ogre::Math::PI, Ogre::ColourValue( 0.8f, 0.8f, 0.8f ) * Ogre::Math::PI, TVector::UNIT_Y );
                scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, 0.0f ), 0.1f );    // makes the mesh
                const UInt32 itemsBefore = CountItems( &sceneManager );

                // through the file: 3 small planes in a row, the last one turned upright
                TBatchFile file;
                file.batches.push_back( MakeBatch( "Stones", PlaneMesh ) );
                TBatchFile::SBatch& stones = file.batches.back();
                stones.materials.push_back( RedDatablock );
                stones.origin[ 0 ] = 0.5;
                for ( UInt32 i=0; i<3; ++i )
                    AddInstance( stones, TVector( (Ogre::Real) i - 1.5f, 0.0f, 0.0f ), Ogre::Quaternion( Ogre::Degree( 2 == i ? 90.0f : 0.0f ), TVector::UNIT_Z ), TVector( 0.8f, 0.2f, 1.0f ) );
                file.batches.push_back( MakeBatch( "Empty", "no.mesh" ) );
                CORE::CDynamicBuffer buffer;
                CORE::CDynamicBufferAccess access( buffer );
                CORE::CString problem;
                ASSERT_TRUE( file.Save( access ) );
                access.Setpos( 0 );
                TBatchFile read;
                ASSERT_TRUE( read.Load( access, problem ) && 2 == read.batches.size() );

                Ogre::SceneNode* parent = sceneManager.getRootSceneNode()->createChildSceneNode();
                parent->setPosition( 0.0f, 1.5f, 0.0f );
                CPairImporter importer;
                TInstanceBuilder builder( &importer );
                const char* const internal = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME.c_str();
                for ( size_t b=0; b<read.batches.size(); ++b )
                    ASSERT_TRUE( builder.Build( sceneManager, parent, read.batches[ b ], internal, problem ) );
                ASSERT_TRUE( 2 == builder.GetBatchCount() && 0 == builder.FindBatch( "Stones" ) && -1 == builder.FindBatch( "None" ) && 3 == builder.GetInstanceCount( 0 ) && 0 == builder.GetInstanceCount( 1 ) );
                ASSERT_FALSE( builder.Build( sceneManager, parent, read.batches[ 0 ], internal, problem ) );
                TBatchFile::SBatch missing = read.batches[ 0 ];
                missing.name = "Missing";
                missing.mesh = "no.mesh";
                ASSERT_FALSE( builder.Build( sceneManager, parent, missing, internal, problem ) );
                ASSERT_TRUE( CountItems( &sceneManager ) == itemsBefore + 3 );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -1.35f, 1.5f, 0.8f, 0.0f, 0.0f ) && Shows( scene, 0.0f, 1.5f, 0.8f, 0.0f, 0.0f ) && Shows( scene, 1.0f, 1.85f, 0.8f, 0.0f, 0.0f ) );
                ASSERT_TRUE( Shows( scene, -1.0f, 1.85f, 0.0f, 0.0f, 0.0f ) && Shows( scene, 1.35f, 1.5f, 0.0f, 0.0f, 0.0f ) );

                // a scene as the mesh: the white plane with a slab above it that is turned, both with the size and turn of the instance
                TBatchFile::SBatch pairs = MakeBatch( "Pairs", "pair.scene.json" );
                pairs.visibleTo = 20.0f;
                AddInstance( pairs, TVector( -1.0f, -1.5f, 0.0f ), Ogre::Quaternion::IDENTITY, TVector( 0.5f, 0.5f, 0.5f ) );
                AddInstance( pairs, TVector( 1.0f, -1.5f, 0.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_Z ), TVector( 0.5f, 0.5f, 0.5f ) );
                AddInstance( pairs, TVector( 0.0f, -1.5f, -20.0f ), Ogre::Quaternion::IDENTITY, TVector( 8.0f, 8.0f, 1.0f ) );
                pairs.materials.push_back( "" );
                pairs.materials.push_back( RedDatablock );
                ASSERT_TRUE( builder.Build( sceneManager, GUCEF_NULL, pairs, internal, problem ) );
                const UInt32 pairBatch = (UInt32) builder.FindBatch( "Pairs" );
                ASSERT_TRUE( 2 == pairBatch && 3 == builder.GetInstanceCount( pairBatch ) && 2 == builder.GetItemsPerInstance( pairBatch ) && 1 == importer.importCount && CountItems( &sceneManager ) == itemsBefore + 9 );
                ASSERT_TRUE( GUCEF_NULL == builder.GetItem( pairBatch, 3, 0 ) && GUCEF_NULL == builder.GetItem( pairBatch, 0, 2 ) && GUCEF_NULL == builder.GetItem( 7, 0, 0 ) );
                // the items of the dynamic root come first
                const TVector slab = builder.GetItem( pairBatch, 1, 0 )->getParentSceneNode()->_getDerivedPositionUpdated();
                ASSERT_TRUE( slab.positionEquals( TVector( 0.5f, -1.5f, 0.0f ), 0.001f ) );
                scene.Draw();
                // the material slots follow the items: the second one is the big plane
                ASSERT_TRUE( Shows( scene, -1.0f, -1.5f, 0.8f, 0.0f, 0.0f ) && Shows( scene, 1.0f, -1.5f, 0.8f, 0.0f, 0.0f ) );
                ASSERT_TRUE( Shows( scene, -1.08f, -1.0f, 0.8f, 0.8f, 0.8f ) && Shows( scene, -1.0f, -0.9f, 0.0f, 0.0f, 0.0f ) );
                ASSERT_TRUE( Shows( scene, 0.5f, -1.42f, 0.8f, 0.8f, 0.8f ) );
                // the one behind is beyond its distance
                ASSERT_TRUE( Shows( scene, 0.0f, -0.4f, 0.0f, 0.0f, 0.0f ) );

                // each instance has a place of its own in the page
                TBakeDefinition definition;
                TBakeData data;
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_LINEAR, "steps.oitd" ) );
                definition.probesFile = "steps.gupprobes";
                TBakeDefinition::CBinding binding;
                binding.batch = "Stones";
                binding.page = 0;
                binding.scaleBias[ 0 ] = binding.scaleBias[ 1 ] = 0.0f;
                binding.scaleBias[ 2 ] = binding.scaleBias[ 3 ] = 0.125f;
                TBakeData::TFloatVector biases( 12, 0.0f );
                biases[ 4 ] = 0.5f;
                biases[ 8 ] = 0.75f;
                data.instanceBiases.push_back( biases );
                TBakeData::TBlockLocationVector fields, places;
                data.GetBlockLocations( fields, places );
                binding.instanceBiasesOffset = places[ 0 ].offset;
                binding.instanceBiasesLength = 12 * sizeof( Float32 );
                definition.bindings.push_back( binding );
                TBakedLighting baked( *hlms );
                ASSERT_TRUE( baked.Apply( sceneManager, definition, CContentGroup::GetName(), problem, &builder, &data ) );
                if ( !baked.IsApplied() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests: " << problem );
                ASSERT_TRUE( 3 == baked.GetObjectCount() );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -1.0f, 1.5f, 0.1f, 0.0f, 0.0f ) && Shows( scene, 0.0f, 1.5f, 0.5f, 0.0f, 0.0f ) && Shows( scene, 1.0f, 1.5f, 0.7f, 0.0f, 0.0f ) );
                baked.Remove();
                ASSERT_TRUE( baked.Apply( sceneManager, definition, CContentGroup::GetName(), problem ) && 0 == baked.GetObjectCount() );
                baked.Remove();

                builder.Clear();
                ASSERT_TRUE( CountItems( &sceneManager ) == itemsBefore && 0 == builder.GetBatchCount() );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, 0.0f, 1.5f, 0.0f, 0.0f, 0.0f ) );
                TInstanceBuilder withoutImporter;
                ASSERT_FALSE( withoutImporter.Build( sceneManager, GUCEF_NULL, pairs, internal, problem ) );
                pairs.mesh = "broken.scene.json";
                ASSERT_FALSE( builder.Build( sceneManager, GUCEF_NULL, pairs, internal, problem ) );
                ASSERT_TRUE( CountItems( &sceneManager ) == itemsBefore && problem == "it is broken" );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The picture of a scene, red green blue of each pixel */
void
ReadPicture( const CMaterialTestScene& scene, GUCEF::vector< Int32 >& picture )
{GUCEF_TRACE;

    const Ogre::Real width = 12.0f * 0.414213562f / (Ogre::Real) CMaterialTestScene::PictureSize;
    picture.clear();
    for ( UInt32 i=0; i<CMaterialTestScene::PictureSize * CMaterialTestScene::PictureSize; ++i )
        for ( UInt32 c=0; c<3; ++c )
            picture.push_back( scene.Byte( ( (Ogre::Real) ( i % CMaterialTestScene::PictureSize ) - 63.5f ) * width, ( (Ogre::Real) ( i / CMaterialTestScene::PictureSize ) - 63.5f ) * width, c ) );
}

/*-------------------------------------------------------------------------*/

/** The number of pixels that show something */
UInt32
CountLitPixels( const CMaterialTestScene& scene )
{GUCEF_TRACE;

    GUCEF::vector< Int32 > picture;
    ReadPicture( scene, picture );
    UInt32 count = 0;
    for ( size_t i=0; i<picture.size(); i+=3 )
        if ( picture[ i ] > 0 )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

void
TestInstanceFields( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Instance fields: a batch of many instances gives the same picture and shadows as items, leaves out the cells that are not seen, and fades with the distance" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( true );
                Ogre::SceneManager& sceneManager = *scene.GetSceneManager();
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                MakeMaterialTestDatablock( RedDatablock, TVector( 1.0f, 0.2f, 0.1f ) )->setSpecular( TVector::ZERO );
                sceneManager.setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f ) * Ogre::Math::PI, Ogre::ColourValue( 0.2f, 0.2f, 0.2f ) * Ogre::Math::PI, TVector::UNIT_Y );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.5f, -0.3f, -1.0f ), 1.5f );
                Ogre::Item* ground = scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, -1.0f ), 9.0f );
                Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
                renderSystem->setMetricsRecordingEnabled( true );
                const char* const internal = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME.c_str();

                TBatchFile::SBatch grass = MakeBatch( "Grass", PlaneMesh );
                grass.materials.push_back( RedDatablock );
                UInt32 random = 12345;
                const UInt32 instanceCount = 3000;
                for ( UInt32 i=0; i<instanceCount; ++i )
                {
                    Ogre::Real values[ 4 ];
                    for ( UInt32 v=0; v<4; ++v )
                    {
                        random = random * 1103515245 + 12345;
                        values[ v ] = (Ogre::Real) ( ( random >> 16 ) & 0x7FFF ) / 32768.0f;
                    }
                    // two thirds of them are beside the picture
                    AddInstance( grass, TVector( values[ 0 ] * 5.0f - 2.5f + ( 0 == i % 3 ? 0.0f : 30.0f ), values[ 1 ] * 5.0f - 2.5f, values[ 2 ] * -0.8f ), Ogre::Quaternion( Ogre::Radian( values[ 3 ] * 6.0f ), TVector::UNIT_Z ), TVector( 0.1f, 0.05f, 1.0f ) );
                }
                GUCEF::vector< Int32 > pictures[ 3 ];
                UInt32 instances[ 2 ] = { 0, 0 };
                scene.Draw();
                ReadPicture( scene, pictures[ 2 ] );
                for ( UInt32 way=0; way<2; ++way )
                {
                    TInstanceBuilder builder;
                    CORE::CString problem;
                    ASSERT_TRUE( (UInt32) TInstanceBuilder::DefaultFieldThreshold == builder.GetFieldThreshold() );
                    if ( 0 == way )
                        builder.KeepItems( "Grass" );
                    ASSERT_TRUE( builder.Build( sceneManager, GUCEF_NULL, grass, internal, problem ) && instanceCount == builder.GetInstanceCount( 0 ) );
                    const PLUGINGLUE::OGRENEXT::COgreNextInstanceField* field = builder.GetField( 0 );
                    ASSERT_TRUE( ( GUCEF_NULL == field ) == ( 0 == way ) && ( GUCEF_NULL == builder.GetItem( 0, 0, 0 ) ) == ( 1 == way ) );
                    ASSERT_TRUE( GUCEF_NULL == field || ( instanceCount == field->GetInstanceCount() && 47 == field->GetCellCount() ) );
                    scene.Draw();
                    renderSystem->_resetMetrics();
                    scene.Draw();
                    instances[ way ] = (UInt32) renderSystem->getMetrics().mInstanceCount;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": " << ( 0 == way ? "items" : "field" ) << ": " << instances[ way ] << " instances in " << (UInt32) renderSystem->getMetrics().mDrawCount << " draws" );
                    ReadPicture( scene, pictures[ way ] );
                    builder.SetVisible( false );
                    scene.Draw();
                    GUCEF::vector< Int32 > hidden;
                    ReadPicture( scene, hidden );
                    ASSERT_TRUE( hidden == pictures[ 2 ] );
                }
                UInt32 different = 0, drawn = 0;
                for ( size_t i=0; i<pictures[ 0 ].size(); ++i )
                {
                    if ( abs( pictures[ 0 ][ i ] - pictures[ 1 ][ i ] ) > 1 )
                        ++different;
                    if ( pictures[ 0 ][ i ] != pictures[ 2 ][ i ] )
                        ++drawn;
                }
                // the Metal driver of an Intel GPU covers a pixel at the edge of a blade in one of the two ways of placing it only
                #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
                const UInt32 differentAllowed = 12;
                #else
                const UInt32 differentAllowed = 0;
                #endif
                ASSERT_TRUE( different <= differentAllowed && drawn > 10000 );
                if ( 0 != different )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": " << different << " values of the pictures of items and of a field differ" );
                // the picture has a third of them; the shadow map can have those beside it
                ASSERT_TRUE( instances[ 1 ] >= 900 && instances[ 1 ] <= 2 * instanceCount - 900 && instances[ 0 ] >= 900 );
                renderSystem->setMetricsRecordingEnabled( false );

                // a wall that is 6 from the camera: from 3.5 to 7 it fades, so two sevenths of its pixels are left
                ground->setVisible( false );
                TBatchFile::SBatch wall = MakeBatch( "Wall", PlaneMesh );
                wall.visibleTo = 7.0f;
                for ( UInt32 i=0; i<4; ++i )
                    AddInstance( wall, TVector( 1 == i || 2 == i ? 0.75f : -0.75f, i < 2 ? 0.75f : -0.75f, 0.0f ), Ogre::Quaternion::IDENTITY, TVector( 1.5f, 1.5f, 1.5f ) );
                for ( UInt32 way=0; way<4; ++way )
                {
                    TInstanceBuilder builder;
                    CORE::CString problem;
                    builder.SetFieldThreshold( way < 2 ? 0 : 4 );
                    builder.SetFadeFraction( 0 == way % 2 ? 0.0f : 0.5f );
                    ASSERT_TRUE( builder.Build( sceneManager, GUCEF_NULL, wall, internal, problem ) && ( GUCEF_NULL != builder.GetField( 0 ) ) == ( way >= 2 ) );
                    ASSERT_TRUE( hlms->GetObjectData().GetCount() == way % 2 );
                    scene.Draw();
                    const Float32 part = (Float32) CountLitPixels( scene ) / ( 9.0f * 16384.0f / ( 4.970563f * 4.970563f ) );
                    ASSERT_TRUE( 0 == way % 2 ? fabsf( part - 1.0f ) < 0.05f : fabsf( part - 0.27f ) < 0.05f );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": the part of the pixels of the wall is " << part );
                }
                // and nearer than 6.1 it is left out: a disc with a radius of 1.1 in its middle
                wall.visibleFrom = 6.1f;
                for ( UInt32 way=0; way<2; ++way )
                {
                    TInstanceBuilder builder;
                    CORE::CString problem;
                    builder.SetFieldThreshold( 0 == way ? 0 : 4 );
                    builder.SetFadeFraction( 0.0f );
                    ASSERT_TRUE( builder.Build( sceneManager, GUCEF_NULL, wall, internal, problem ) && ( GUCEF_NULL != builder.GetField( 0 ) ) == ( 1 == way ) );
                    ASSERT_TRUE( 1 == hlms->GetObjectData().GetCount() );
                    scene.Draw();
                    const Float32 part = (Float32) CountLitPixels( scene ) / ( 9.0f * 16384.0f / ( 4.970563f * 4.970563f ) );
                    ASSERT_TRUE( fabsf( part - 0.578f ) < 0.05f );
                }
                ASSERT_TRUE( 0 == hlms->GetObjectData().GetCount() );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestLightProfiles( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Light profiles: spot and point lights have the intensities of their profile by the angle from their axis and about it, from a file too, and other lights keep theirs" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            group.AddText( "wide.gupies.json", "{ \"format\" : \"gupies\", \"version\" : 1, \"name\" : \"wide\", \"maxCandela\" : 100, \"verticalAngles\" : [ 0, 90 ], \"horizontalAngles\" : [ 0 ], \"candela\" : [ 1, 0 ] }" );
            {
                CMaterialTestScene scene( false );
                scene.GetSceneManager()->setForwardClustered( true, 4, 4, 4, 8, 0, 0, 0.5f, 50.0f );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, 0.0f ), 5.0f );
                Ogre::Light* spot = scene.AddLight( Ogre::Light::LT_SPOTLIGHT, TVector( 0.0f, 0.0f, 3.0f ), TVector( 0.0f, 0.0f, -1.0f ), 12.0f );
                spot->setCastShadows( false );
                spot->setSpotlightRange( Ogre::Degree( 5.0f ), Ogre::Degree( 120.0f ), 0.0f );
                spot->setAttenuation( 1000.0f, 0.0f, 0.0f, 0.5f );
                scene.Draw();
                Int32 without[ 9 ];
                for ( UInt32 i=0; i<9; ++i )
                    without[ i ] = scene.Byte( -2.0f + 0.5f * (Ogre::Real) i, 0.0f, 0 );
                ASSERT_TRUE( without[ 4 ] > 100 && without[ 0 ] > 30 && without[ 4 ] < 255 );

                TLightProfile profile;
                const Float32 angles[ 5 ] = { 0.0f, 10.0f, 20.0f, 30.0f, 180.0f }, intensities[ 5 ] = { 1.0f, 0.5f, 0.8f, 0.2f, 0.2f };
                profile.SetVerticalAngles( TLightProfile::TFloatVector( angles, angles + 5 ) );
                profile.SetIntensities( TLightProfile::TFloatVector( intensities, intensities + 5 ) );
                TLightProfiles& profiles = hlms->GetLightProfiles();
                CORE::CString problem;
                ASSERT_TRUE( profiles.Load( "wide.gupies.json", CContentGroup::GetName(), problem ) && profiles.Add( "bumpy", profile, problem ) );
                ASSERT_TRUE( profiles.Has( "bumpy" ) && profiles.Has( "wide.gupies.json" ) && !profiles.Has( "none" ) );
                scene.Draw();
                ASSERT_TRUE( abs( scene.Byte( 1.0f, 0.0f, 0 ) - without[ 6 ] ) <= 1 );
                for ( UInt32 p=0; p<2; ++p )
                {
                    ASSERT_TRUE( profiles.Assign( *spot, 0 == p ? "bumpy" : "wide.gupies.json" ) );
                    scene.Draw();
                    for ( UInt32 i=0; i<9; ++i )
                    {
                        // the middle of the pixel
                        const Ogre::Real width = 12.0f * 0.414213562f / 128.0f, x = ( floorf( ( -2.0f + 0.5f * (Ogre::Real) i ) / width ) + 0.5f ) * width;
                        const Float32 angle = atan2f( sqrtf( x * x + 0.25f * width * width ), 3.0f ) * 57.29577951f;
                        const Float32 expected = (Float32) without[ i ] * ( 0 == p ? profile.Evaluate( angle, 0.0f ) : 1.0f - angle / 90.0f );
                        const Int32 shown = scene.Byte( -2.0f + 0.5f * (Ogre::Real) i, 0.0f, 0 );
                        if ( fabsf( (Float32) shown - expected ) > 3.0f )
                        {
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": profile " << p << " has " << shown << " at " << angle << " degrees, expected " << expected );
                            ERRORHERE;
                        }
                    }
                }
                Ogre::Light* sun = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.0f, 0.0f, -1.0f ), 0.0f );
                ASSERT_FALSE( profiles.Assign( *sun, "bumpy" ) || profiles.Assign( *spot, "none" ) || profiles.Load( "none.gupies.json", CContentGroup::GetName(), problem ) || profiles.Load( "none.gupies.nocodec", CContentGroup::GetName(), problem ) );
                TLightProfile broken;
                ASSERT_FALSE( profiles.Add( "broken", broken, problem ) );
                ASSERT_TRUE( profiles.Assign( *spot, "" ) );
                scene.Draw();
                ASSERT_TRUE( abs( scene.Byte( 1.0f, 0.0f, 0 ) - without[ 6 ] ) <= 1 && 0 == profiles.GetLightCount() );

                // another intensity in each quarter about the axis, for a spot light and for a point light, which is turned about its axis
                TLightProfile quarters;
                const Float32 horizontal[ 4 ] = { 0.0f, 90.0f, 180.0f, 270.0f }, all[ 2 ] = { 0.0f, 180.0f };
                const Float32 levels[ 4 ] = { 1.0f, 0.6f, 0.3f, 0.8f };
                TLightProfile::TFloatVector values;
                for ( UInt32 i=0; i<8; ++i )
                    values.push_back( levels[ i / 2 ] );
                quarters.SetVerticalAngles( TLightProfile::TFloatVector( all, all + 2 ) );
                quarters.SetHorizontalAngles( TLightProfile::TFloatVector( horizontal, horizontal + 4 ) );
                quarters.SetIntensities( values );
                ASSERT_TRUE( profiles.Add( "quarters", quarters, problem ) );
                Ogre::Light* point = scene.AddLight( Ogre::Light::LT_POINT, TVector( 0.0f, 0.0f, 3.0f ), TVector( 0.0f, 0.0f, -1.0f ), 12.0f );
                point->setCastShadows( false );
                point->setAttenuation( 1000.0f, 0.0f, 0.0f, 0.5f );
                for ( UInt32 l=0; l<2; ++l )
                {
                    Ogre::Light& light = 0 == l ? *spot : *point;
                    spot->setVisible( 0 == l );
                    point->setVisible( 0 != l );
                    ASSERT_TRUE( profiles.Assign( light, "" ) );
                    scene.Draw();
                    const Float32 plain = (Float32) scene.Byte( 1.0f, 0.0f, 0 );
                    ASSERT_TRUE( profiles.Assign( light, "quarters" ) && 1 == profiles.GetLightCount() );
                    for ( UInt32 turn=0; turn<2; ++turn )
                    {
                        if ( 1 == turn )
                            light.getParentNode()->roll( Ogre::Degree( 90.0f ) );
                        scene.Draw();
                        const Ogre::Vector3 right = light.getParentNode()->_getDerivedOrientationUpdated() * TVector::UNIT_X;
                        const Ogre::Vector3 up = right.crossProduct( light.getDerivedDirection() );
                        const TVector places[ 4 ] = { TVector( 1.0f, 0.0f, 0.0f ), TVector( 0.0f, 1.0f, 0.0f ), TVector( -1.0f, 0.0f, 0.0f ), TVector( 0.0f, -1.0f, 0.0f ) };
                        for ( UInt32 i=0; i<4; ++i )
                        {
                            Float32 about = atan2f( places[ i ].dotProduct( up ), places[ i ].dotProduct( right ) ) * 57.29577951f;
                            const Float32 expected = plain * quarters.Evaluate( 20.0f, about < 0.0f ? about + 360.0f : about );
                            const Int32 shown = scene.Byte( places[ i ].x, places[ i ].y, 0 );
                            if ( fabsf( (Float32) shown - expected ) > 4.0f )
                            {
                                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": light " << l << " has " << shown << " at " << about << " degrees about its axis, expected " << expected );
                                ERRORHERE;
                            }
                        }
                    }
                    ASSERT_TRUE( profiles.Assign( light, "" ) );
                }
                profiles.Clear();
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** What the clustered grids of a scene keep */
class CLightGridState : public Ogre::ForwardPlusBase
{
    public:

    /** The number of grid buffers that are in use, and how many of them were cleared because there was nothing to put into them */
    static void Count( Ogre::SceneManager& sceneManager, UInt32& buffers, UInt32& cleared )
    {GUCEF_TRACE;

        buffers = cleared = 0;
        const CachedGridVec& grids = sceneManager.getForwardPlus()->*( &CLightGridState::mCachedGrid );
        for ( size_t g=0; g<grids.size(); ++g )
        {
            for ( size_t b=0; b<grids[ g ].gridBuffers.size(); ++b )
            {
                const CachedGridBuffer& buffer = grids[ g ].gridBuffers[ b ];
                if ( GUCEF_NULL != buffer.gridBuffer )
                {
                    ++buffers;
                    if ( buffer.isGridEmpty )
                        ++cleared;
                }
            }
        }
    }

    private:

    CLightGridState( void );                                     /**< not implemented */
    CLightGridState( const CLightGridState& src );               /**< not implemented */
    CLightGridState& operator=( const CLightGridState& src );    /**< not implemented */
};

/*-------------------------------------------------------------------------*/

void
TestLightGridWithoutLights( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Clustered light grid: without a light it is cleared once and kept, and the lights that come back are drawn in the frame they come back" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                Ogre::SceneManager& sceneManager = *scene.GetSceneManager();
                sceneManager.setForwardClustered( true, 4, 4, 4, 8, 0, 0, 0.5f, 50.0f );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                scene.AddItem( WhiteDatablock, TVector::ZERO, 5.0f );
                Ogre::Light* light = scene.AddLight( Ogre::Light::LT_POINT, TVector( -1.5f, 0.0f, 0.5f ), TVector( 0.0f, 0.0f, -1.0f ), 1.0f );
                light->setCastShadows( false );
                light->setAttenuation( 1.5f, 0.0f, 0.0f, 0.5f );

                // more frames of each kind than the buffers have regions
                const UInt32 frames = 5;
                UInt32 buffers = 0, cleared = 0;
                Int32 lit[ 2 ] = { 0, 0 };
                for ( UInt32 round=0; round<4; ++round )
                {
                    const UInt32 side = round % 2;
                    const Ogre::Real x = 0 == side ? -1.5f : 1.5f;
                    light->getParentNode()->setPosition( x, 0.0f, 0.5f );
                    light->setVisible( true );
                    for ( UInt32 f=0; f<frames; ++f )
                    {
                        scene.Draw();
                        if ( 0 == lit[ side ] )
                            lit[ side ] = scene.Byte( x, 0.0f, 0 );
                        CLightGridState::Count( sceneManager, buffers, cleared );
                        if ( lit[ side ] < 50 || abs( scene.Byte( x, 0.0f, 0 ) - lit[ side ] ) > 1 || 0 != scene.Byte( -x, 0.0f, 0 ) || 0 == buffers || 0 != cleared )
                        {
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": round " << round << " frame " << f << " with a light has " << scene.Byte( x, 0.0f, 0 )
                                    << " at the light and " << scene.Byte( -x, 0.0f, 0 ) << " on the other side, " << cleared << " of " << buffers << " grids are empty" );
                            ERRORHERE;
                        }
                    }
                    light->setVisible( false );
                    for ( UInt32 f=0; f<frames; ++f )
                    {
                        scene.Draw();
                        CLightGridState::Count( sceneManager, buffers, cleared );
                        if ( 0 != scene.Byte( x, 0.0f, 0 ) || 0 != scene.Byte( -x, 0.0f, 0 ) || 0 == buffers || cleared != buffers )
                        {
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": round " << round << " frame " << f << " without a light has " << scene.Byte( x, 0.0f, 0 )
                                    << " and " << scene.Byte( -x, 0.0f, 0 ) << ", " << cleared << " of " << buffers << " grids are empty" );
                            ERRORHERE;
                        }
                    }
                }
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** A field with light that differs from place to place and with the direction, and the definition that uses it */
void
MakeProbeField( TBakeData& data, TBakeDefinition& definition, bool isGrid )
{GUCEF_TRACE;

    TBakeData::CProbeField field;
    field.kind = isGrid ? TBakeData::BLOCKKIND_GRID : TBakeData::BLOCKKIND_SAMPLES;
    const Int32 dims[ 3 ] = { 3, 2, 1 };
    for ( UInt32 a=0; a<3; ++a )
    {
        field.gridDims[ a ] = dims[ a ];
        field.boundsMin[ a ] = 2 == a ? 0.0f : -2.0f;
        field.boundsMax[ a ] = 2 == a ? 0.0f : 2.0f;
    }
    for ( UInt32 p=0; p<6; ++p )
    {
        for ( UInt32 i=0; i<27; ++i )
            field.sh.push_back( 0 == i % 9 ? 0.6f + 0.3f * (Float32) ( ( p + i / 9 ) % 3 ) : ( i % 9 < 4 ? 0.1f * (Float32) ( ( p + i ) % 4 ) : 0.0f ) );
        if ( !isGrid )
        {
            field.positions.push_back( -2.0f + 2.0f * (Float32) ( p % 3 ) );
            field.positions.push_back( p < 3 ? -2.0f : 2.0f );
            field.positions.push_back( 0.0f );
            field.radii.push_back( 4.0f );
        }
    }
    data.fields.push_back( field );
    TBakeData::TBlockLocationVector places, others;
    data.GetBlockLocations( places, others );
    TBakeDefinition::CProbeField entry;
    entry.kind = isGrid ? TBakeDefinition::PROBEFIELDKIND_GRID : TBakeDefinition::PROBEFIELDKIND_SAMPLES;
    entry.offset = places[ 0 ].offset;
    entry.length = places[ 0 ].length;
    definition.probeFields.push_back( entry );
    definition.probesFile = "field.gupprobes";
}

/*-------------------------------------------------------------------------*/

void
TestLightProbes( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: the light of the probe field is on objects without a lightmap instead of the ambient light, for each place and each kind of field" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            group.AddPage( "even.oitd", 4, Ogre::ColourValue( 0.4f, 0.2f, 0.6f, 1.0f ) );
            {
                CMaterialTestScene scene( false );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                Ogre::Item* wall = scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, 0.0f ), 6.0f );
                Ogre::Item* lit = scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, 0.1f ), 0.8f );
                scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f ) * Ogre::Math::PI, Ogre::ColourValue( 0.2f, 0.2f, 0.2f ) * Ogre::Math::PI, TVector::UNIT_Y );
                const Ogre::HlmsPbs::AmbientLightMode modes[ 3 ] = { Ogre::HlmsPbs::AmbientAutoNormal, Ogre::HlmsPbs::AmbientHemisphereNormal, Ogre::HlmsPbs::AmbientSh };
                for ( UInt32 kind=0; kind<2; ++kind )
                {
                    TBakeDefinition definition;
                    TBakeData data;
                    MakeProbeField( data, definition, 0 == kind );
                    definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_LINEAR, "even.oitd" ) );
                    definition.bindings.push_back( MakeBinding( *lit, "ProbesLit", 0 ) );
                    MATERIAL::CLightProbeSampler sampler;
                    CORE::CString problem;
                    ASSERT_TRUE( sampler.SetField( data.fields[ 0 ], problem ) );
                    TBakedLighting baked( *hlms );
                    ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem, GUCEF_NULL, &data ) );
                    if ( !problem.IsNULLOrEmpty() )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests: " << problem );
                    ASSERT_TRUE( GUCEF_NULL != baked.GetProbes().GetVolume() && 0 == baked.GetProbes().GetReflectionProbeCount() );
                    ASSERT_TRUE( 0 != kind || 3 == baked.GetProbes().GetVolume()->getWidth() );
                    for ( UInt32 mode=0; mode<3; ++mode )
                    {
                        hlms->setAmbientLightMode( modes[ mode ] );
                        // turned walls have another normal
                        wall->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 1 == mode ? 30.0f : 0.0f ), TVector::UNIT_Y ) );
                        const TVector normal = wall->getParentSceneNode()->getOrientation() * TVector::UNIT_Z;
                        scene.Draw();
                        ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0.4f, 0.2f, 0.6f, 2 ) );
                        for ( UInt32 i=0; 1!=mode && i<5; ++i )
                        {
                            const Float32 place[ 3 ] = { -2.0f + 1.0f * (Float32) i, 1.5f - 0.7f * (Float32) i, 0.0f };
                            if ( 2 == i )
                                continue;
                            MATH::CSphericalHarmonicsL2 radiance;
                            Float32 expected[ 3 ];
                            sampler.Sample( place, radiance );
                            radiance.EvaluateIrradiance( (Float32) normal.x, (Float32) normal.y, (Float32) normal.z, expected );
                            ASSERT_TRUE( Shows( scene, place[ 0 ], place[ 1 ], expected[ 0 ], expected[ 1 ], expected[ 2 ], 0 == kind ? 3 : 5 ) );
                        }
                        if ( 1 == mode )
                        {
                            // the axis of the turn stays at its place
                            const Float32 place[ 3 ] = { 0.0f, 1.5f, 0.0f };
                            MATH::CSphericalHarmonicsL2 radiance;
                            Float32 expected[ 3 ];
                            sampler.Sample( place, radiance );
                            radiance.EvaluateIrradiance( (Float32) normal.x, (Float32) normal.y, (Float32) normal.z, expected );
                            ASSERT_TRUE( Shows( scene, 0.0f, 1.5f, expected[ 0 ], expected[ 1 ], expected[ 2 ], 3 ) );
                        }
                    }
                    ASSERT_TRUE( 0 == kind || hlms->IsInOtherLanguages( "gucefBakedVolume" ) );
                    hlms->setAmbientLightMode( Ogre::HlmsPbs::AmbientAutoNormal );
                    baked.Remove();
                }
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestReflectionProbes( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a mirror shows the cube of the probe around it, by the projection of the probe, the fall off, the order and the baked light" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            const Ogre::ColourValue faces[ 6 ] = { Ogre::ColourValue( 0.8f, 0.0f, 0.0f, 1.0f ), Ogre::ColourValue( 0.0f, 0.8f, 0.0f, 1.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.4f, 1.0f ),
                                                   Ogre::ColourValue( 0.0f, 0.4f, 0.4f, 1.0f ), Ogre::ColourValue( 0.4f, 0.4f, 0.0f, 1.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.8f, 1.0f ) };
            Ogre::ColourValue even[ 6 ];
            for ( UInt32 i=0; i<6; ++i )
                even[ i ] = Ogre::ColourValue( 0.6f, 0.4f, 0.2f, 1.0f );
            group.AddCube( "faces.oitd", faces );
            group.AddCube( "even.oitd", even );
            {
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* mirror = MakeMaterialTestDatablock( WhiteDatablock, TVector::ZERO );
                mirror->setFresnel( TVector( 1.0f, 1.0f, 1.0f ), false );
                mirror->setRoughness( 0.05f );
                scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, 0.0f ), 6.0f );
                TBakeDefinition definition;
                Ogre::SceneNode* root = scene.GetSceneManager()->getRootSceneNode();
                const TVector places[ 3 ] = { TVector( -1.2f, 0.0f, 0.0f ), TVector( 1.2f, 0.0f, 0.0f ), TVector( 1.2f, 1.5f, 0.0f ) };
                const char* const names[ 3 ] = { "ProbeBox", "ProbeSphere", "ProbeSmall" };
                for ( UInt32 i=0; i<3; ++i )
                {
                    Ogre::SceneNode* node = root->createChildSceneNode();
                    node->setPosition( places[ i ] );
                    node->setName( names[ i ] );
                    TBakeDefinition::CReflectionProbe probe;
                    probe.node = names[ i ];
                    probe.cube = 0 == i ? "faces.oitd" : "even.oitd";
                    probe.shape = 0 == i ? TBakeDefinition::REFLECTIONSHAPE_BOX : TBakeDefinition::REFLECTIONSHAPE_SPHERE;
                    probe.radius = 1 == i ? 1.0f : 0.8f;
                    probe.box[ 0 ] = probe.box[ 1 ] = probe.box[ 2 ] = 2.0f;
                    probe.blend = 0 == i ? 0.0f : 0.5f;
                    probe.boxProjection = 0 == i;
                    probe.captureOffset[ 2 ] = 0 == i ? 0.9f : 0.0f;
                    probe.intensity = 1 == i ? 0.5f : 1.0f;
                    probe.averageBrightness = 0.5f;
                    probe.mips = TBakeDefinition::MIPCONVENTION_FILAMENT;
                    definition.reflectionProbes.push_back( probe );
                }
                TBakedLighting baked( *hlms );
                CORE::CString problem;
                ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) );
                if ( !problem.IsNULLOrEmpty() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests: " << problem );
                ASSERT_TRUE( 3 == baked.GetProbes().GetReflectionProbeCount() && GUCEF_NULL == baked.GetProbes().GetVolume() );
                scene.Draw();
                // the box projection of rays that leave the wall almost along its normal, from both sides of the capture
                ASSERT_TRUE( Shows( scene, -0.5f, 0.0f, 0.8f, 0.0f, 0.0f, 6 ) && Shows( scene, -1.8f, 0.0f, 0.0f, 0.8f, 0.0f, 6 ) );
                ASSERT_TRUE( Shows( scene, 1.2f, 0.0f, 0.3f, 0.2f, 0.1f, 6 ) );
                // half way into the fall off
                ASSERT_TRUE( Shows( scene, 1.2f, -0.75f, 0.15f, 0.1f, 0.05f, 6 ) );
                ASSERT_TRUE( Shows( scene, 0.0f, 1.8f, 0.0f, 0.0f, 0.0f, 1 ) );
                // the small sphere is before the large one: 0.8 - 0.65 over 0.5, and of the rest the large one has 0.15 over 0.5
                const Float32 both = 0.3f + 0.7f * 0.3f * 0.5f;
                ASSERT_TRUE( Shows( scene, 1.2f, 0.85f, 0.6f * both, 0.4f * both, 0.2f * both, 10 ) );

                // the box without its projection shows the side that the wall faces: z is -z in the cube
                definition.reflectionProbes[ 0 ].boxProjection = false;
                ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem ) );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -0.5f, 0.0f, 0.0f, 0.0f, 0.8f, 6 ) );
                ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefBakedCubes" ) );
            }
            CMaterialTestPbs::Register( true );
            {
                // the reflections of a rough surface follow the baked light for a scene of Unreal
                hlms = static_cast< CMaterialTestPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* rough = MakeMaterialTestDatablock( WhiteDatablock, TVector::ZERO );
                rough->setFresnel( TVector( 1.0f, 1.0f, 1.0f ), false );
                scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, 0.0f ), 6.0f );
                Ogre::SceneNode* node = scene.GetSceneManager()->getRootSceneNode()->createChildSceneNode();
                node->setName( "ProbeWide" );
                TBakeDefinition definition;
                TBakeData data;
                MakeProbeField( data, definition, true );
                TBakeDefinition::CReflectionProbe probe;
                probe.node = "ProbeWide";
                probe.cube = "even.oitd";
                probe.shape = TBakeDefinition::REFLECTIONSHAPE_SPHERE;
                probe.radius = 20.0f;
                probe.averageBrightness = 0.4f;
                definition.reflectionProbes.push_back( probe );
                Int32 shown[ 2 ];
                CORE::CString problem;
                for ( UInt32 i=0; i<2; ++i )
                {
                    definition.source = 0 == i ? "unity" : "unreal";
                    TBakedLighting baked( *hlms );
                    ASSERT_TRUE( baked.Apply( *scene.GetSceneManager(), definition, CContentGroup::GetName(), problem, GUCEF_NULL, &data ) );
                    scene.Draw();
                    shown[ i ] = scene.Byte( -1.5f, 0.0f, 0 );
                }
                MATERIAL::CLightProbeSampler sampler;
                ASSERT_TRUE( sampler.SetField( data.fields[ 0 ], problem ) );
                MATH::CSphericalHarmonicsL2 radiance;
                const Float32 place[ 3 ] = { -1.5f, 0.0f, 0.0f };
                Float32 light[ 3 ];
                sampler.Sample( place, radiance );
                radiance.EvaluateIrradiance( 0.0f, 0.0f, 1.0f, light );
                const Float32 expected = (Float32) shown[ 0 ] * ( 0.3f * light[ 0 ] + 0.59f * light[ 1 ] + 0.11f * light[ 2 ] ) / 0.4f;
                ASSERT_TRUE( shown[ 0 ] > 20 && fabsf( expected - (Float32) shown[ 1 ] ) < 3.0f && fabsf( expected - (Float32) shown[ 0 ] ) > 6.0f );
                if ( fabsf( expected - (Float32) shown[ 1 ] ) >= 3.0f )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": " << shown[ 0 ] << " becomes " << shown[ 1 ] << ", expected " << expected );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** A decal of one of the colours of an array, which looks at the wall */
Ogre::Decal*
AddDecal( Ogre::SceneManager& sceneManager, Ogre::TextureGpu* colours, UInt32 slice, const TVector& position )
{GUCEF_TRACE;

    Ogre::SceneNode* node = sceneManager.getRootSceneNode()->createChildSceneNode();
    node->setPosition( position );
    node->setOrientation( Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ) );
    node->setScale( 1.0f, 1.0f, 1.0f );
    Ogre::Decal* decal = sceneManager.createDecal();
    decal->setDiffuseTextureRaw( colours, slice );
    decal->setRoughness( 1.0f );
    decal->setMetalness( 0.0f );
    node->attachObject( decal );
    return decal;
}

/*-------------------------------------------------------------------------*/

void
TestDecals( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Decals: the order, the opacity, the fades, the rectangle, what they change and the surfaces that leave them out" )
        try
        {
            typedef PLUGINGLUE::OGRENEXT::COgreNextDecals TDecals;
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );

            // the slices are green, blue, half grey, and red on the left with green on the right
            const Ogre::ColourValue colours[ 4 ] = { Ogre::ColourValue( 0.0f, 1.0f, 0.0f, 1.0f ), Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ), Ogre::ColourValue( 0.5f, 0.5f, 0.5f, 1.0f ), Ogre::ColourValue( 1.0f, 0.0f, 0.0f, 1.0f ) };
            Ogre::Image2 image;
            image.createEmptyImage( 4, 4, 4, Ogre::TextureTypes::Type2DArray, Ogre::PFG_RGBA8_UNORM );
            for ( UInt32 texel=0; texel<64; ++texel )
                image.setColourAt( 3 == texel / 16 && texel % 4 >= 2 ? colours[ 0 ] : colours[ texel / 16 ], texel % 4, texel / 4 % 4, texel / 16 );
            Ogre::TextureGpu* texture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( "ContentDecals", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
            texture->setResolution( 4, 4, 4 );
            texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
            texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
            texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
            image.uploadTo( texture, 0, 0 );
            {
                CMaterialTestScene scene( false );
                Ogre::SceneManager& manager = *scene.GetSceneManager();
                manager.setForwardClustered( true, 4, 4, 4, 8, 8, 0, 0.5f, 50.0f );
                manager.setDecalsDiffuse( texture );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                Ogre::Item* wall = scene.AddItem( WhiteDatablock, TVector( 0.0f, 0.0f, 0.0f ), 6.0f );
                // a light that shows the colours as they are, without the reflection that decals bring
                manager.setAmbientLight( Ogre::ColourValue::White * Ogre::Math::PI * 0.8f, Ogre::ColourValue::White * Ogre::Math::PI * 0.8f, TVector::UNIT_Y );

                Ogre::Decal* first = AddDecal( manager, texture, 0, TVector( 0.0f, 0.0f, 0.0f ) );
                Ogre::Decal* second = AddDecal( manager, texture, 1, TVector( 0.4f, 0.0f, 0.0f ) );
                Ogre::Decal* plain = AddDecal( manager, texture, 2, TVector( -0.4f, 0.0f, 0.0f ) );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -0.7f, 0.0f, 0.4f, 0.4f, 0.4f, 3 ) && Shows( scene, 1.5f, 0.0f, 0.8f, 0.8f, 0.8f, 3 ) );

                TDecals& decals = hlms->GetDecals();
                TDecals::CSettings low, high;
                low.sortOrder = -3;
                high.sortOrder = 7;
                for ( UInt32 turn=0; turn<2; ++turn )
                {
                    // the higher one is on top, whichever that is, and the one without settings is below both
                    ASSERT_TRUE( decals.Set( *first, 0 == turn ? high : low ) && decals.Set( *second, 0 == turn ? low : high ) && 2 == decals.GetCount() );
                    scene.Draw();
                    ASSERT_TRUE( Shows( scene, 0.2f, 0.0f, 0.0f, 0 == turn ? 0.8f : 0.0f, 0 == turn ? 0.0f : 0.8f, 3 ) );
                    ASSERT_TRUE( Shows( scene, -0.2f, 0.0f, 0.0f, 0.8f, 0.0f, 3 ) && Shows( scene, -0.7f, 0.0f, 0.4f, 0.4f, 0.4f, 3 ) && Shows( scene, 0.7f, 0.0f, 0.0f, 0.0f, 0.8f, 3 ) );
                }
                decals.Remove( *second );
                ASSERT_TRUE( GUCEF_NULL == decals.Get( *second ) && GUCEF_NULL != decals.Get( *first ) && 1 == decals.GetCount() );
                second->setVisible( false );
                plain->setVisible( false );

                TDecals::CSettings settings;
                settings.opacity = 0.25f;
                ASSERT_TRUE( decals.Set( *first, settings ) );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0.6f, 0.8f, 0.6f, 3 ) );
                // nothing but the roughness and the metalness
                settings.opacity = 1.0f;
                settings.affects = TDecals::AFFECTS_ROUGHNESS;
                decals.Set( *first, settings );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0.8f, 0.8f, 0.8f, 3 ) );
                settings.affects = TDecals::AFFECTS_ALL;
                // 6 units away: in the middle of the fade
                settings.drawDistance = 8.0f;
                settings.fadeScale = 0.5f;
                decals.Set( *first, settings );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0.4f, 0.8f, 0.4f, 3 ) );
                ASSERT_TRUE( fabsf( TDecals::GetFade( settings, 7.0f, 1.0f, 1.0f, 0.0f ) - 0.25f ) < 1.0e-5f );
                settings.drawDistance = 0.0f;
                settings.fadeScreenSize = 0.2f;
                ASSERT_TRUE( fabsf( TDecals::GetFade( settings, 10.0f, 0.75f, 0.5f, 0.0f ) - 0.5f ) < 1.0e-5f );
                settings.fadeScreenSize = 0.0f;
                settings.fadeStartDelay = 1.0f;
                settings.fadeDuration = 2.0f;
                ASSERT_TRUE( 1.0f == TDecals::GetFade( settings, 10.0f, 1.0f, 0.5f, 0.5f ) && fabsf( TDecals::GetFade( settings, 10.0f, 1.0f, 0.5f, 2.5f ) - 0.25f ) < 1.0e-5f );
                settings.fadeDuration = 0.0f;

                // a decal that is turned by 45 degrees, half way between the angles
                first->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 45.0f ), TVector::UNIT_X ) );
                settings.startAngle = 30.0f;
                settings.endAngle = 60.0f;
                decals.Set( *first, settings );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0.4f, 0.8f, 0.4f, 4 ) );
                settings.startAngle = settings.endAngle = 180.0f;
                first->getParentSceneNode()->setOrientation( Ogre::Quaternion( Ogre::Degree( 90.0f ), TVector::UNIT_X ) );

                settings.multiplies = true;
                first->setDiffuseTextureRaw( texture, 2 );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 0.5f, 0.0f ) );
                decals.Set( *first, settings );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0.4f, 0.2f, 0.0f, 3 ) && Shows( scene, 1.5f, 0.0f, 0.8f, 0.4f, 0.0f, 3 ) );
                settings.multiplies = false;
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) );

                // the right half of the picture
                first->setDiffuseTextureRaw( texture, 3 );
                decals.Set( *first, settings );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -0.35f, 0.0f, 0.8f, 0.0f, 0.0f, 3 ) && Shows( scene, 0.35f, 0.0f, 0.0f, 0.8f, 0.0f, 3 ) );
                settings.uvScale[ 0 ] = 0.1f;
                settings.uvOffset[ 0 ] = 0.8f;
                decals.Set( *first, settings );
                scene.Draw();
                ASSERT_TRUE( Shows( scene, -0.35f, 0.0f, 0.0f, 0.8f, 0.0f, 3 ) );

                // the layers and the object that has no decals
                PLUGINGLUE::OGRENEXT::COgreNextObjectData data;
                data.SetFlags( 2 * PLUGINGLUE::OGRENEXT::COgreNextObjectData::FLAG_DECAL_LAYER );
                const UInt32 record = hlms->GetObjectData().Create( data );
                PLUGINGLUE::OGRENEXT::COgreNextObjectDataBuffer::Assign( *wall->getSubItem( 0 ), record );
                for ( UInt32 i=0; i<3; ++i )
                {
                    settings.layers = 0 == i ? 1 : 3;
                    decals.Set( *first, settings );
                    if ( 2 == i )
                    {
                        data.SetFlags( data.GetFlags() | PLUGINGLUE::OGRENEXT::COgreNextObjectData::FLAG_NO_DECALS );
                        hlms->GetObjectData().Update( record, data );
                    }
                    scene.Draw();
                    ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 1 == i ? 0.0f : 0.8f, 0.8f, 1 == i ? 0.0f : 0.8f, 3 ) );
                }
                PLUGINGLUE::OGRENEXT::COgreNextObjectDataBuffer::Assign( *wall->getSubItem( 0 ), 0 );
                hlms->GetObjectData().Release( record );

                // a translucent surface has a decal that asks for it
                Ogre::HlmsPbsDatablock* glass = MakeMaterialTestDatablock( RedDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                glass->setSpecular( TVector::ZERO );
                glass->setTransparency( 0.999f, Ogre::HlmsPbsDatablock::Fade );
                wall->setDatablock( glass );
                for ( UInt32 i=0; i<2; ++i )
                {
                    settings.affectsTransparent = 0 != i;
                    decals.Set( *first, settings );
                    scene.Draw();
                    ASSERT_TRUE( Shows( scene, 0.0f, 0.0f, 0 == i ? 0.8f : 0.0f, 0.8f, 0 == i ? 0.8f : 0.0f, 4 ) );
                }
                wall->setDatablock( WhiteDatablock );
                glass->setTransparency( 1.0f, Ogre::HlmsPbsDatablock::None );
                ASSERT_TRUE( hlms->IsInOtherLanguages( "gucefDecalLast" ) );
                decals.Clear();
                manager.setDecalsDiffuse( GUCEF_NULL );
            }
            texture->getTextureManager()->destroyTexture( texture );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Whether one of the problems has 'text' */
bool
Tells( const PLUGINGLUE::OGRENEXT::COgreNextSceneBinder& binder, const char* text )
{GUCEF_TRACE;

    for ( size_t p=0; p<binder.GetProblems().size(); ++p )
        if ( binder.GetProblems()[ p ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The text of a document as json */
CORE::CString
MakeJson( const CORE::CIDataNodeSerializable& serializable )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDynamicBuffer buffer;
    CORE::CDynamicBufferAccess access( buffer );
    if ( serializable.Serialize( document, CORE::CDataNodeSerializableSettings() ) && CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && codec->StoreDataTree( &document, &access ) )
        return CORE::CString( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
TestSceneBinder( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene binder: the files that the user data of a scene names are applied, each one that cannot be is told, and nothing of them is left after it" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            group.AddPage( "even.oitd", 4, Ogre::ColourValue( 0.4f, 0.2f, 0.6f, 1.0f ) );
            group.AddText( "wide.gupies.json", "{ \"format\" : \"gupies\", \"version\" : 1, \"name\" : \"wide\", \"maxCandela\" : 100, \"verticalAngles\" : [ 0, 90 ], \"horizontalAngles\" : [ 0 ], \"candela\" : [ 1, 0 ] }" );
            group.AddText( "world.gupmpc.json", "{ \"format\" : \"gupmpc\", \"version\" : 1, \"name\" : \"world\", \"scalars\" : { \"Level\" : 0.25, \"Kept\" : 0.5 }, \"vectors\" : { \"Tint\" : [ 1, 0.5, 0.25, 1 ] } }" );
            {
                TBakeDefinition definition;
                definition.pages.push_back( MakePage( TBakeDefinition::LIGHTMAPENCODING_LINEAR, "even.oitd" ) );
                TBakeDefinition::CBinding binding;
                binding.node = "Wall";
                binding.page = 0;
                definition.bindings.push_back( binding );
                group.AddText( "yard.gupbake.json", MakeJson( definition ) );

                SFX::CLevelSequenceDefinition sub;
                sub.m_end = 2.0f;
                SFX::CLevelSequenceDefinition::SMaterialTrack track;
                track.collection = "world.gupmpc.json";
                track.parameter = "Level";
                track.keys.resize( 2 );
                track.keys[ 1 ].time = 2.0f;
                track.keys[ 1 ].value = 1.0f;
                sub.m_materials.push_back( track );
                group.AddText( "yard.part.gupseq.json", MakeJson( sub ) );
                SFX::CLevelSequenceDefinition sequence;
                sequence.m_end = 2.0f;
                sequence.m_autoPlay = true;
                sequence.m_restoreState = true;
                SFX::CLevelSequenceDefinition::SSubSequence place;
                place.end = 2.0f;
                place.file = "yard.part.gupseq.json";
                sequence.m_subSequences.push_back( place );
                group.AddText( "yard.main.gupseq.json", MakeJson( sequence ) );
                group.AddText( "yard.guplook.json", MakeJson( MATERIAL::CSceneLookDefinition() ) );

                TBatchFile file;
                file.batches.push_back( MakeBatch( "Stones", PlaneMesh ) );
                file.batches.back().materials.push_back( RedDatablock );
                AddInstance( file.batches.back(), TVector( -1.0f, 0.0f, 0.0f ), Ogre::Quaternion::IDENTITY, TVector( 0.8f, 0.8f, 1.0f ) );
                AddInstance( file.batches.back(), TVector( 1.0f, 0.0f, 0.0f ), Ogre::Quaternion::IDENTITY, TVector( 0.8f, 0.8f, 1.0f ) );
                CORE::CDynamicBuffer buffer;
                CORE::CDynamicBufferAccess access( buffer );
                ASSERT_TRUE( file.Save( access ) );
                group.AddFile( "yard.gupinst", buffer );
            }
            group.AddText( "yard.scene.gucef.json", "{ \"version\" : 1, \"userData\" : { \"sceneBakedLighting\" : \"yard.gupbake.json\", \"sequences\" : \"yard.main.gupseq.json;gone.gupseq.json\", \"sceneLook\" : \"yard.guplook.json\" }, "
                                                    "\"nodes\" : { \"Wind\" : { \"userData\" : { \"wind\" : \"2 0.5 0.1 0.9 0 0\" } }, \"Wind2\" : { \"userData\" : { \"wind\" : \"3 0.5 0.1 0.9 0 0\" } }, "
                                                    "\"Lamp\" : { \"userData\" : { \"lightProfile\" : \"wide.gupies.json\" } }, \"Dark\" : { \"userData\" : { \"lightProfile\" : \"gone.gupies.json\" } }, "
                                                    "\"Field\" : { \"userData\" : { \"instanceBatchFile\" : \"yard.gupinst\", \"instanceBatch\" : \"0\", \"instanceBatchFile_2\" : \"yard.gupinst\", \"instanceBatch_2\" : \"4\" } } } }" );
            {
                CMaterialTestScene scene( false );
                Ogre::SceneManager& sceneManager = *scene.GetSceneManager();
                sceneManager.setForwardClustered( true, 4, 4, 4, 8, 0, 0, 0.5f, 50.0f );
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) )->setSpecular( TVector::ZERO );
                MakeMaterialTestDatablock( RedDatablock, TVector( 1.0f, 0.0f, 0.0f ) )->setSpecular( TVector::ZERO );
                sceneManager.setAmbientLight( Ogre::ColourValue( 0.8f, 0.8f, 0.8f ) * Ogre::Math::PI, Ogre::ColourValue( 0.8f, 0.8f, 0.8f ) * Ogre::Math::PI, TVector::UNIT_Y );
                Ogre::SceneNode& root = *sceneManager.getRootSceneNode();
                scene.AddItem( WhiteDatablock, TVector( 0.0f, 1.2f, 0.0f ), 2.0f )->getParentSceneNode()->setName( "Wall" );
                Ogre::Light* lamp = scene.AddLight( Ogre::Light::LT_SPOTLIGHT, TVector( 0.0f, 0.0f, -3.0f ), TVector( 0.0f, 0.0f, -1.0f ), 1.0f );
                lamp->setCastShadows( false );
                lamp->getParentSceneNode()->setName( "Lamp" );
                root.createChildSceneNode()->setName( "Dark" );
                root.createChildSceneNode( Ogre::SCENE_DYNAMIC, TVector::ZERO, Ogre::Quaternion( Ogre::Degree( -90.0f ), TVector::UNIT_Y ) )->setName( "Wind" );
                root.createChildSceneNode()->setName( "Wind2" );
                root.createChildSceneNode( Ogre::SCENE_DYNAMIC, TVector( 0.0f, -1.5f, 0.0f ) )->setName( "Field" );
                const UInt32 itemsBefore = CountItems( &sceneManager );
                Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
                Ogre::TextureGpu* target = textures->createTexture( "pluginglueOGRENEXT_TestApp/BinderTarget", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
                target->setResolution( 64, 64 );
                target->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
                target->scheduleTransitionTo( Ogre::GpuResidency::Resident );
                PLUGINGLUE::OGRENEXT::COgreNextGraphMaterials& graphs = hlms->GetGraphMaterials();
                const Float32 own = 0.75f;
                graphs.SetCollectionValue( "world.gupmpc.json", "Kept", &own, 1 );
                {
                    PLUGINGLUE::OGRENEXT::COgreNextSceneBinder binder;
                    ASSERT_TRUE( binder.Load( "yard.scene.json", CContentGroup::GetName(), CContentGroup::GetName() ) );
                    binder.Apply( sceneManager, root, GUCEF_NULL, GUCEF_NULL );
                    for ( size_t p=0; p<binder.GetProblems().size(); ++p )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests: binder: " << binder.GetProblems()[ p ] );
                    ASSERT_TRUE( 5 == binder.GetProblems().size() && Tells( binder, "wind of the node Wind2" ) && Tells( binder, "gone.gupseq.json" ) && Tells( binder, "gone.gupies.json" ) &&
                                 Tells( binder, "no batch 4" ) && Tells( binder, "yard.guplook.json is left out: the application gave no target" ) );
                    Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
                    ASSERT_TRUE( "Wind" == binder.GetWindNode() && graphs.GetCollectionValue( "gucef:wind", "direction", value ) && value[ 0 ] > 0.999f && fabsf( value[ 2 ] ) < 0.001f );
                    ASSERT_TRUE( graphs.GetCollectionValue( "gucef:wind", "strength", value ) && 2.0f == value[ 0 ] );
                    ASSERT_TRUE( graphs.GetCollectionValue( "world.gupmpc.json", "Tint", value ) && 0.5f == value[ 1 ] );
                    ASSERT_TRUE( graphs.GetCollectionValue( "world.gupmpc.json", "Kept", value ) && 0.75f == value[ 0 ] );
                    ASSERT_TRUE( 1 == binder.GetProfileLightCount() && 1 == hlms->GetLightProfiles().GetLightCount() );
                    ASSERT_TRUE( GUCEF_NULL != binder.GetInstances() && 1 == binder.GetInstances()->GetBatchCount() && CountItems( &sceneManager ) == itemsBefore + 2 );
                    ASSERT_TRUE( GUCEF_NULL != binder.GetBakedLighting() && 1 == binder.GetBakedLighting()->GetObjectCount() && !binder.GetLook().IsCreated() );
                    ASSERT_TRUE( 1 == binder.GetSequenceCount() && GUCEF_NULL != binder.GetSequencePlayer( 0 ) && GUCEF_NULL == binder.GetSequencePlayer( 1 ) );
                    binder.Update( scene.GetCamera(), 1.0f );
                    ASSERT_TRUE( graphs.GetCollectionValue( "world.gupmpc.json", "Level", value ) && fabsf( value[ 0 ] - 0.5f ) < 0.001f );
                    scene.Draw();
                    ASSERT_TRUE( Shows( scene, 0.0f, 1.2f, 0.4f, 0.2f, 0.6f ) && Shows( scene, -1.0f, -1.5f, 0.8f, 0.0f, 0.0f ) && Shows( scene, 1.0f, -1.5f, 0.8f, 0.0f, 0.0f ) );

                    // again without another Load(): the scene has everything once
                    const UInt32 recordsBefore = hlms->GetObjectData().GetCount();
                    binder.Apply( sceneManager, root, GUCEF_NULL, GUCEF_NULL );
                    ASSERT_TRUE( 5 == binder.GetProblems().size() && 1 == binder.GetSequenceCount() && "Wind" == binder.GetWindNode() );
                    ASSERT_TRUE( CountItems( &sceneManager ) == itemsBefore + 2 && 1 == binder.GetProfileLightCount() && 1 == hlms->GetLightProfiles().GetLightCount() );
                    ASSERT_TRUE( 1 == binder.GetInstances()->GetBatchCount() && 1 == binder.GetBakedLighting()->GetObjectCount() && recordsBefore == hlms->GetObjectData().GetCount() );
                    scene.Draw();
                    ASSERT_TRUE( Shows( scene, 0.0f, 1.2f, 0.4f, 0.2f, 0.6f ) && Shows( scene, -1.0f, -1.5f, 0.8f, 0.0f, 0.0f ) && Shows( scene, 1.0f, -1.5f, 0.8f, 0.0f, 0.0f ) );

                    binder.Clear();
                    ASSERT_TRUE( CountItems( &sceneManager ) == itemsBefore && 0 == hlms->GetLightProfiles().GetLightCount() && binder.GetProblems().empty() && 0 == binder.GetSequenceCount() );
                    ASSERT_TRUE( graphs.GetCollectionValue( "gucef:wind", "strength", value ) && 0.0f == value[ 0 ] );
                    scene.Draw();
                    ASSERT_TRUE( Shows( scene, 0.0f, 1.2f, 0.8f, 0.8f, 0.8f ) && Shows( scene, -1.0f, -1.5f, 0.0f, 0.0f, 0.0f ) );

                    // with the look, and without the other features
                    binder.SetTarget( target, scene.GetCamera(), "" );
                    for ( UInt32 f=0; f<PLUGINGLUE::OGRENEXT::COgreNextSceneBinder::FEATURE_LOOK; ++f )
                    {
                        const PLUGINGLUE::OGRENEXT::COgreNextSceneBinder::EFeature feature = (PLUGINGLUE::OGRENEXT::COgreNextSceneBinder::EFeature) f;
                        ASSERT_TRUE( binder.IsEnabled( feature ) );
                        binder.Enable( feature, false );
                    }
                    ASSERT_TRUE( binder.Load( "yard.scene.json", CContentGroup::GetName(), CContentGroup::GetName() ) );
                    binder.Apply( sceneManager, root, GUCEF_NULL, GUCEF_NULL );
                    ASSERT_TRUE( binder.GetProblems().empty() && binder.GetLook().IsCreated() && CountItems( &sceneManager ) == itemsBefore && GUCEF_NULL == binder.GetBakedLighting() && 0 == binder.GetSequenceCount() );
                    binder.Update( scene.GetCamera(), 0.1f );
                    Ogre::Root::getSingleton().renderOneFrame();
                    Ogre::Image2 image;
                    image.convertFromTexture( target, 0, 0 );
                    ASSERT_TRUE( image.getColourAt( 32, 16, 0 ).r > 0.3f );
                }
                textures->destroyTexture( target );
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** A datablock whose shaders no other one of the number has */
void
MakeWarmUpDatablock( const char* name, UInt32 number )
{GUCEF_TRACE;

    Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( name, TVector( 0.2f * number, 1.0f, 0.5f ) );
    switch ( number )
    {
        case 1: datablock->setTwoSidedLighting( true, true, Ogre::CULL_NONE ); break;
        case 2: datablock->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow ); datablock->setClearCoat( 0.5f ); break;
        case 3: datablock->setReceiveShadows( false ); datablock->setBrdf( Ogre::PbsBrdf::BlinnPhong ); break;
        case 4: datablock->setBrdf( Ogre::PbsBrdf::CookTorrance ); break;
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

void
TestSceneWarmUp( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene warm up: the scene binder makes the shaders of what is behind the camera, hidden, too far away or static before it is seen, and the scene is as it was" )
        try
        {
            for ( UInt32 warm=0; warm<2; ++warm )
            {
                CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
                CContentGroup group;
                group.AddText( "warm.guplook.json", MakeJson( MATERIAL::CSceneLookDefinition() ) );
                group.AddText( "warm.scene.gucef.json", "{ \"version\" : 1, \"userData\" : { \"sceneLook\" : \"warm.guplook.json\" } }" );
                {
                    CMaterialTestScene scene( false );
                    Ogre::SceneManager& sceneManager = *scene.GetSceneManager();
                    static const char* const names[ 4 ] = { "pluginglueOGRENEXT_TestApp/Warm1", "pluginglueOGRENEXT_TestApp/Warm2", "pluginglueOGRENEXT_TestApp/Warm3", "pluginglueOGRENEXT_TestApp/Warm4" };
                    MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                    for ( UInt32 n=0; n<4; ++n )
                        MakeWarmUpDatablock( names[ n ], n + 1 );
                    scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.0f, 0.0f, -1.0f ), Ogre::Math::PI );
                    scene.AddItem( WhiteDatablock, TVector::ZERO, 1.0f );
                    Ogre::Item* behind = scene.AddItem( names[ 0 ], TVector( 0.0f, 0.0f, 12.0f ), 1.0f );
                    Ogre::Item* hidden = scene.AddItem( names[ 1 ], TVector( 1.5f, 0.0f, 0.0f ), 1.0f );
                    hidden->setVisible( false );
                    Ogre::Item* distant = scene.AddItem( names[ 2 ], TVector( -1.5f, 0.0f, 0.0f ), 1.0f );
                    distant->setRenderingDistance( 1.0f );
                    Ogre::Item* fixed = scene.AddItem( names[ 3 ], TVector( 40.0f, 0.0f, 0.0f ), 1.0f );
                    fixed->getParentSceneNode()->setStatic( true );
                    const Ogre::Aabb box = behind->getLocalAabb();

                    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
                    Ogre::TextureGpu* target = textures->createTexture( "pluginglueOGRENEXT_TestApp/WarmTarget", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
                    target->setResolution( 64, 64 );
                    target->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
                    target->scheduleTransitionTo( Ogre::GpuResidency::Resident );
                    {
                        PLUGINGLUE::OGRENEXT::COgreNextSceneBinder binder;
                        binder.Enable( PLUGINGLUE::OGRENEXT::COgreNextSceneBinder::FEATURE_WARM_UP, 1 == warm );
                        binder.GetLook().Enable( PLUGINGLUE::OGRENEXT::COgreNextSceneLook::FEATURE_INDIRECT_LIGHT, false );
                        binder.SetTarget( target, scene.GetCamera(), "" );
                        ASSERT_TRUE( binder.Load( "warm.scene.json", CContentGroup::GetName(), CContentGroup::GetName() ) );
                        binder.Apply( sceneManager, *sceneManager.getRootSceneNode(), GUCEF_NULL, GUCEF_NULL );
                        ASSERT_TRUE( binder.GetProblems().empty() && binder.GetLook().IsCreated() );
                        binder.Update( scene.GetCamera(), 0.1f );
                        Ogre::Root::getSingleton().renderOneFrame();
                        ASSERT_TRUE( binder.GetProblems().empty() );
                        const UInt32 before = hlms->GetShaderCount();
                        ASSERT_TRUE( behind->getLocalAabb() == box && fixed->getLocalAabb() == box && !hidden->getVisible() && 1.0f == distant->getRenderingDistance() );
                        Ogre::Image2 image;
                        image.convertFromTexture( target, 0, 0 );
                        const UInt32 right = 32 + (UInt32) ( 1.5f * 64.0f / 4.97f );
                        ASSERT_TRUE( image.getColourAt( 32, 32, 0 ).r > 0.3f && image.getColourAt( right, 32, 0 ).g < 0.05f );

                        // everything comes into view
                        hidden->setVisible( true );
                        distant->setRenderingDistance( 100.0f );
                        behind->getParentSceneNode()->setPosition( 0.0f, 1.5f, 0.0f );
                        fixed->getParentSceneNode()->setPosition( 0.0f, -1.5f, 0.0f );
                        sceneManager.notifyStaticDirty( fixed->getParentSceneNode() );
                        for ( UInt32 f=0; f<2; ++f )
                        {
                            binder.Update( scene.GetCamera(), 0.1f );
                            Ogre::Root::getSingleton().renderOneFrame();
                        }
                        const UInt32 made = hlms->GetShaderCount() - before;
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": " << made << " shaders are made when the objects come into view, " << ( 1 == warm ? "with" : "without" ) << " the warm up" );
                        ASSERT_TRUE( 1 == warm ? 0 == made : made >= 3 );
                        image.convertFromTexture( target, 0, 0 );
                        ASSERT_TRUE( image.getColourAt( right, 32, 0 ).g > 0.2f );
                    }
                    textures->destroyTexture( target );
                }
                CMaterialTestPbs::Register( true );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** Logs what a frame costs with items and with a field */
void
TestInstanceCost( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Instance batches: tens of thousands of instances are made and drawn as items and as a field" )
        try
        {
            CMaterialTestPbs::Register( true );
            {
                CMaterialTestScene scene( false );
                Ogre::SceneManager& sceneManager = *scene.GetSceneManager();
                MakeMaterialTestDatablock( WhiteDatablock, TVector( 1.0f, 1.0f, 1.0f ) );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( 0.0f, 0.0f, -1.0f ), Ogre::Math::PI );
                Ogre::Timer& timer = *Ogre::Root::getSingleton().getTimer();
                const char* const internal = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME.c_str();
                const UInt32 sides[ 3 ] = { 32, 100, 224 }, frames = 10;
                for ( UInt32 i=0; i<3; ++i )
                {
                    TBatchFile::SBatch batch = MakeBatch( "Many", PlaneMesh );
                    batch.materials.push_back( WhiteDatablock );
                    const Ogre::Real step = 4.0f / (Ogre::Real) sides[ i ];
                    for ( UInt32 n=0; n<sides[ i ] * sides[ i ]; ++n )
                        AddInstance( batch, TVector( ( n % sides[ i ] + 0.5f ) * step - 2.0f, ( n / sides[ i ] + 0.5f ) * step - 2.0f, 0.0f ), Ogre::Quaternion::IDENTITY, TVector( 0.5f * step, 0.5f * step, 1.0f ) );
                    for ( UInt32 way=0; way<2; ++way )
                    {
                        TInstanceBuilder builder;
                        CORE::CString problem;
                        builder.SetFieldThreshold( 0 == way ? 0 : 1 );
                        const Ogre::uint64 begin = timer.getMicroseconds();
                        ASSERT_TRUE( builder.Build( sceneManager, GUCEF_NULL, batch, internal, problem ) && ( GUCEF_NULL != builder.GetField( 0 ) ) == ( 1 == way ) );
                        const Ogre::uint64 built = timer.getMicroseconds();
                        scene.Draw();
                        scene.Draw();
                        const Ogre::uint64 first = timer.getMicroseconds();
                        for ( UInt32 f=0; f<frames; ++f )
                            scene.Draw();
                        const Ogre::uint64 end = timer.getMicroseconds();
                        builder.SetVisible( false );
                        scene.Draw();
                        const Ogre::uint64 empty = timer.getMicroseconds();
                        for ( UInt32 f=0; f<frames; ++f )
                            scene.Draw();
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene content tests on " << renderer << ": " << sides[ i ] * sides[ i ] << ( 0 == way ? " items" : " instances of a field" ) << ": "
                                << (Float32) ( built - begin ) / 1000.0f << " ms to make, " << (Float32) ( end - first ) / ( 1000.0f * frames ) << " ms per frame, "
                                << (Float32) ( timer.getMicroseconds() - empty ) / ( 1000.0f * frames ) << " ms when hidden" );
                    }
                }
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestSceneContentOnRenderer( const char* renderer )
{GUCEF_TRACE;

    if ( !LoadJsonCodec() )
        ERRORHERE;
    TestLightmaps( renderer );
    TestLightmapSpecular( renderer );
    TestShadowMasks( renderer );
    TestInstanceBatches( renderer );
    TestInstanceFields( renderer );
    TestInstanceCost( renderer );
    TestLightProfiles( renderer );
    TestLightGridWithoutLights( renderer );
    TestLightProbes( renderer );
    TestReflectionProbes( renderer );
    TestDecals( renderer );
    TestSceneBinder( renderer );
    TestSceneWarmUp( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextSceneContentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.SceneContent" );
    RunOnMaterialTestRenderers( "Scene content tests", TestSceneContentOnRenderer );
}

/*-------------------------------------------------------------------------*/
