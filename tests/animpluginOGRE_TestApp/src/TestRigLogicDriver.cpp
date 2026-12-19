/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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
#include <stdexcept>
#include <string.h>

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetRigLogic.h"
#include "AssetConverterLib_CRigLogicConverter.h"
#include "AssetConverterLib_CClothConverter.h"
#include "AssetConverterLib_CHairConverter.h"
#include "AssetConverterLib_CConversionReport.h"

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H
#include "animpluginOGRE_COgreRigLogicDriver.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRERIGLOGICDRIVER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H
#include "animpluginOGRE_COgreClothDeformer.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#include "animpluginOGRE_COgreHairAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#include "animpluginOGRE_COgreMorphWeightApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREMORPHWEIGHTAPPLIER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H
#include "pluginglueOGRECOMMON_COgreVfsArchive.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H ? */

#include "TestOgreAnimSupport.h"
#include "TestAttachmentData.h"
#include "TestRigLogicDriver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsNear( Float32 a, Float32 b, Float32 tolerance = 1.0e-5f )
{
    return fabs( a - b ) <= tolerance;
}

/**
 *  A rig of 3 joints (Hip, Head, Tail1 of the creature), 2 raw controls "rawA" and "rawB" and one RBF solver on rawA with two poses at 0 and 1
 *  (interpolative, Euclidean, linear kernel, radius 1): the weights are 1 - x and x. The second pose adds weight * scale 2 * output weight 0.5 to the
 *  one solver input (input 2), which the joint matrix reads: Hip gets 2 along x and 30 degrees about y per unit of rawA. The blend shape "Smile"
 *  reads the solver input too: its weight is 0.5 * rawA * 2 = rawA.
 */
ASSETCONVERTER::CAssetScene*
MakeRigScene( void )
{
    ASSETCONVERTER::CAssetScene* scene = new ASSETCONVERTER::CAssetScene();
    ASSETCONVERTER::CAssetSkin skin;
    skin.name = "skin";
    static const char* const names[ 3 ] = { "Hip", "Head", "Tail1" };
    for ( UInt32 n=0; n<3; ++n )
        skin.joints.push_back( scene->AddNode( names[ n ], n > 0 ? 0 : -1 ) );
    scene->skins.push_back( skin );

    ASSETCONVERTER::CAssetRigLogic rig;
    rig.name = "FaceRig";
    rig.skin = 0;
    rig.lodCount = 1;
    rig.guiControls.push_back( "CTRL_a" );
    rig.rawControls.push_back( "rawA" ); rig.rawControls.push_back( "rawB" );
    rig.blendShapes.push_back( "Smile" );
    rig.jointOfOutput.push_back( 1 ); rig.jointOfOutput.push_back( 0 ); rig.jointOfOutput.push_back( ASSETCONVERTER::CAssetRigLogic::NoJoint );
    for ( UInt32 j=0; j<9; ++j )
    {
        rig.neutralTranslations.push_back( 0.0f );
        rig.neutralRotations.push_back( 0.0f );
    }
    rig.guiToRaw.inputs.push_back( 0 ); rig.guiToRaw.outputs.push_back( 0 );
    rig.guiToRaw.from.push_back( 0.0f ); rig.guiToRaw.to.push_back( 1.0f ); rig.guiToRaw.slope.push_back( 1.0f ); rig.guiToRaw.cut.push_back( 0.0f );
    rig.rbfPoseControls.push_back( "poseUp" );
    rig.solverInputCount = 1;
    rig.jointRows = 27;
    rig.jointColumns = 3;
    ASSETCONVERTER::CAssetRigLogic::SJointGroup group;
    group.lods.push_back( 2 );
    group.inputs.push_back( 2 );
    group.outputs.push_back( 9 ); group.outputs.push_back( 13 );
    group.values.push_back( 2.0f ); group.values.push_back( 30.0f );
    group.joints.push_back( 1 );
    rig.jointGroups.push_back( group );
    rig.blendShapeLods.push_back( 1 );
    rig.blendShapeInputs.push_back( 2 );
    rig.blendShapeOutputs.push_back( 0 );
    ASSETCONVERTER::CAssetRigLogic::SRbfSolver solver;
    solver.name = "solver_up";
    solver.rawControls.push_back( 0 );
    solver.poses.push_back( 0 ); solver.poses.push_back( 1 );
    solver.targetValues.push_back( 0.0f ); solver.targetValues.push_back( 1.0f );
    solver.radius = 1.0f;
    solver.solverType = 1;
    solver.functionType = 2;
    rig.rbfSolvers.push_back( solver );
    ASSETCONVERTER::CAssetRigLogic::SRbfPose rest;
    rest.name = "rest";
    ASSETCONVERTER::CAssetRigLogic::SRbfPose up;
    up.name = "up";
    up.scale = 2.0f;
    up.outputControls.push_back( 2 );
    up.outputWeights.push_back( 0.5f );
    rig.rbfPoses.push_back( rest );
    rig.rbfPoses.push_back( up );
    rig.rbfLodSolvers.push_back( ASSETCONVERTER::CAssetRigLogic::TUInt16Vector( 1, 0 ) );
    scene->rigLogics.push_back( rig );
    return scene;
}

bool
MakeRigDefinition( CRigLogicDefinition& definition )
{
    ASSETCONVERTER::CAssetScene* scene = MakeRigScene();
    ASSETCONVERTER::CConversionReport report;
    const bool made = ASSETCONVERTER::CRigLogicConverter::ToDefinition( *scene, 0, definition, report, "test" );
    delete scene;
    return made;
}

/** A quad with the poses "Smile" and "Blink", no skeleton */
Ogre::MeshPtr
MakeMorphQuad( const char* name )
{
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, CreatureGroup );
    Ogre::SubMesh* sub = mesh->createSubMesh();
    sub->useSharedVertices = false;
    sub->vertexData = OGRE_NEW Ogre::VertexData();
    sub->vertexData->vertexCount = 4;
    sub->vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    const float positions[ 12 ] = { 0,0,0,  1,0,0,  1,1,0,  0,1,0 };
    Ogre::HardwareVertexBufferSharedPtr vb = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( 12, 4, Ogre::HBU_GPU_ONLY );
    vb->writeData( 0, sizeof( positions ), positions, true );
    sub->vertexData->vertexBufferBinding->setBinding( 0, vb );
    const Ogre::uint16 indices[ 6 ] = { 0,1,2,  0,2,3 };
    sub->indexData->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, 6, Ogre::HBU_GPU_ONLY );
    sub->indexData->indexBuffer->writeData( 0, sizeof( indices ), indices, true );
    sub->indexData->indexCount = 6;
    mesh->_setBounds( Ogre::AxisAlignedBox( 0,0,-1, 2,2,1 ) );
    mesh->_setBoundingSphereRadius( 3.0f );
    mesh->createPose( 1, "Smile" )->addVertex( 3, Ogre::Vector3( 0.0f, 0.3f, 0.0f ) );
    mesh->createPose( 1, "Blink" )->addVertex( 0, Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
    return mesh;
}

/** Stores a cooked file in the folder of the creature so the resource group finds it: the archives of Ogre list a folder once, so they are asked to look again */
bool
StoreInCreatureFolder( const CORE::CString& name, const CORE::CDynamicBuffer& bytes )
{
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( GetCreatureFolder() + "/" + name, bytes, 0, true ) )
        return false;

    Ogre::ArchiveManager::ArchiveMapIterator archives = Ogre::ArchiveManager::getSingleton().getArchiveIterator();
    while ( archives.hasMoreElements() )
    {
        Ogre::Archive* archive = archives.getNext();
        if ( GUCEF_NULL != archive && archive->getType() == "GucefVFS" )
            static_cast< PLUGINGLUE::OGRECOMMON::COgreVfsArchive* >( archive )->InvalidateListing();
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRigLogicDriverTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RigLogicDriver: the controls set by name drive the joints and the morph weights as the rig logic evaluates on the CPU" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::MeshPtr creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *creature->getSkeleton() );
        ASSERT_TRUE( !skeleton.IsNULL() );

        CRigLogicDefinition definition;
        ASSERT_TRUE( MakeRigDefinition( definition ) );
        Ogre::MeshPtr quad = MakeMorphQuad( "gucefTestDriverQuad.mesh" );
        Ogre::Entity* quadEntity = sceneManager->createEntity( "driverQuad", quad );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( quadEntity );
        COgreMorphWeightApplier morphs;
        ASSERT_TRUE( morphs.Attach( quadEntity ) );
        const Int32 smile = morphs.FindWeight( "Smile" );
        ASSERT_TRUE( smile >= 0 );

        COgreRigLogicDriver driver;
        ASSERT_FALSE( driver.IsBound() );
        CORE::CString problem;
        CPose local;
        skeleton->GetBindPose( local );
        ASSERT_FALSE( driver.Update( 0.016f, local ) );                 // not bound
        ASSERT_FALSE( driver.SetControl( "rawA", 0.5f ) );
        ASSERT_TRUE( driver.Bind( definition, skeleton, &morphs, problem ) );
        ASSERT_TRUE( driver.IsBound() && 1 == driver.GetDrivenBlendShapeCount() );

        // the same rig on the CPU, without the driver
        CRigLogicPoseModifier reference;
        struct SSink : public CIRigLogicWeightSink
        {
            Float32 shape;
            SSink( void ) : shape( -1.0f ) {}
            virtual void OnRigLogicWeights( const CRigLogicDefinition&, const Float32* s, UInt32 sc, const Float32*, UInt32 ) { if ( 1 == sc ) shape = s[ 0 ]; }
        } sink;
        ASSERT_TRUE( reference.SetDefinition( definition, problem ) && reference.Bind( *skeleton, GUCEF_NULL, problem ) );
        reference.SetWeightSink( &sink );

        const Float32 values[ 3 ] = { 0.5f, 1.0f, 0.0f };
        for ( UInt32 i=0; i<3; ++i )
        {
            skeleton->GetBindPose( local );
            CPose expectedLocal;
            skeleton->GetBindPose( expectedLocal );
            CModelSpacePose expectedModel;
            ASSERT_TRUE( driver.SetRawControl( "rawA", values[ i ] ) );
            ASSERT_TRUE( driver.Update( 0.016f, local ) );
            ASSERT_TRUE( reference.GetInstance().SetRawControl( "rawA", values[ i ] ) );
            CAnimationParameterBlock none;
            reference.Update( 0.016f, none );
            reference.Apply( expectedLocal, expectedModel, 1.0f );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
            {
                ASSERT_TRUE( NearVector( local.GetTranslation( b ), expectedLocal.GetTranslation( b ), 1.0e-5f ) );
                ASSERT_TRUE( NearRotation( local.GetRotation( b ), expectedLocal.GetRotation( b ), 1.0e-5f ) );
            }
            // the weight of the pose is the weight the rig logic gives the blend shape
            ASSERT_TRUE( IsNear( morphs.GetWeight( (UInt32) smile ), sink.shape ) );
        }

        // by hand: rawA 0 leaves everything; 1 moves Hip 2 along x and turns it 30 degrees about y ( x = sin 15 ), the weight is 1; 0.5 gives half of both
        driver.SetRawControl( "rawA", 1.0f );
        skeleton->GetBindPose( local );
        ASSERT_TRUE( driver.Update( 0.016f, local ) );
        ASSERT_TRUE( IsNear( local.GetTranslation( 0 ).x, 2.0f ) && IsNear( local.GetTranslation( 0 ).y, 1.0f ) && IsNear( local.GetRotation( 0 ).y, (Float32) sin( 15.0 * 3.14159265358979 / 180.0 ) ) );
        ASSERT_TRUE( IsNear( morphs.GetWeight( (UInt32) smile ), 1.0f ) );
        driver.SetRawControl( "rawA", 0.5f );
        skeleton->GetBindPose( local );
        ASSERT_TRUE( driver.Update( 0.016f, local ) );
        ASSERT_TRUE( IsNear( local.GetTranslation( 0 ).x, 1.0f ) && IsNear( local.GetRotation( 0 ).y, (Float32) sin( 7.5 * 3.14159265358979 / 180.0 ) ) && IsNear( morphs.GetWeight( (UInt32) smile ), 0.5f ) );
        // the bones that no group moves stay at their bind pose
        ASSERT_TRUE( IsNear( local.GetTranslation( 3 ).z, -0.3f ) && IsNear( local.GetRotation( 3 ).w, 1.0f ) );

        // the GUI control is the raw control through the table of the rig; an unknown control is refused
        ASSERT_TRUE( driver.SetGuiControl( "CTRL_a", 1.0f ) && !driver.SetControl( "noSuchControl", 1.0f ) && !driver.SetRawControl( "CTRL_a", 1.0f ) );
        skeleton->GetBindPose( local );
        ASSERT_TRUE( driver.Update( 0.016f, local ) && IsNear( local.GetTranslation( 0 ).x, 2.0f ) );

        // a pose of another bone count is refused; a rig of other joints than the skeleton has is refused by name
        CPose small;
        small.Reserve( 2 );
        ASSERT_FALSE( driver.Update( 0.016f, small ) );
        CSkeletonDefinitionBuilder builder;
        builder.SetId( "other" );
        builder.AddBone( "Other", -1, MATH::TFloat32Transform3D() );
        CSkeletonDefinition* otherSkeleton = GUCEF_NEW CSkeletonDefinition();
        const TSkeletonDefinitionPtr other( ShareConst( otherSkeleton ) );
        ASSERT_TRUE( builder.Build( *otherSkeleton ) );
        COgreRigLogicDriver refused;
        ASSERT_FALSE( refused.Bind( definition, other, &morphs, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "joints" ) >= 0 && !refused.IsBound() );

        driver.Unbind();
        ASSERT_FALSE( driver.IsBound() );
        morphs.Detach();
        sceneManager->destroyEntity( quadEntity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( quad );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigLogicDriver: the node properties of a scene node make the cloth, the hair and the rig logic of the entity through the cooked files, each update runs them in order" )
    try
    {
        // the cooked files of the node, in the resource group of the creature (the group is indexed after they are written)
        ASSETCONVERTER::CConversionReport report;
        Ogre::MeshPtr creature;
        {
            ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
            creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        }
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *creature->getSkeleton() );
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt16 hipHandle = creature->getSkeleton()->getBone( "Hip" )->getHandle();
        const char* const sheetMesh = "gucefTestNodeSheet.mesh";

        CClothDefinition cloth;
        cloth.SetContent( MakeSheet( sheetMesh ) );
        CHairStrandsDefinition hair;
        hair.SetContent( MakeBoundGroom( sheetMesh ) );
        CRigLogicDefinition rig;
        ASSERT_TRUE( MakeRigDefinition( rig ) );
        CORE::CDynamicBuffer clothBytes( 1024, true ), hairBytes( 1024, true ), rigBytes( 1024, true );
        ASSERT_TRUE( ASSETCONVERTER::CClothConverter::ToFile( cloth, clothBytes, report, "test", "Sheet.gupcloth.dnc" ) );
        ASSERT_TRUE( ASSETCONVERTER::CHairConverter::ToFile( hair, hairBytes, report, "test", "Groom.guphair.dnc" ) );
        ASSERT_TRUE( ASSETCONVERTER::CRigLogicConverter::ToFile( rig, rigBytes, report, "test", "Face.guprig.dnc" ) );
        ASSERT_TRUE( StoreInCreatureFolder( "Sheet.gupcloth.dnc", clothBytes ) && StoreInCreatureFolder( "Groom.guphair.dnc", hairBytes ) && StoreInCreatureFolder( "Face.guprig.dnc", rigBytes ) );
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );

        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        const CClothDefinition::SContent sheetContent = MakeSheet( sheetMesh );
        Ogre::MeshPtr mesh = MakeSheetMesh( sheetMesh, sheetContent, hipHandle, true, false );
        Ogre::Entity* entity = sceneManager->createEntity( "nodeEntity", mesh );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( entity );
        node->_update( true, true );
        // what the DotScene loader stores for a user data property of the type "str"
        node->getUserObjectBindings().setUserAny( "gucefCloth", Ogre::Any( Ogre::String( "Sheet.gupcloth.dnc" ) ) );
        node->getUserObjectBindings().setUserAny( "gucefHair", Ogre::Any( Ogre::String( "Groom.guphair.dnc" ) ) );
        node->getUserObjectBindings().setUserAny( "gucefRigLogic", Ogre::Any( Ogre::String( "Face.guprig.dnc" ) ) );

        COgreAnimatedEntity animated;
        ASSERT_TRUE( animated.Bind( entity, skeleton ) );
        CORE::CString::StringVector problems;
        ASSERT_TRUE( 3 == animated.AttachNodeProperties( CreatureGroup, problems ) && problems.empty() );
        ASSERT_TRUE( 1 == animated.GetClothCount() && 1 == animated.GetHairCount() && GUCEF_NULL != animated.GetRigLogic() );
        if ( GUCEF_NULL == animated.GetCloth( 0 ) || GUCEF_NULL == animated.GetHair( 0 ) || GUCEF_NULL == animated.GetRigLogic() )
            throw std::runtime_error( "the node properties made no cloth, hair or rig logic" );
        ASSERT_TRUE( GUCEF_NULL == animated.GetMorphWeights() );
        ASSERT_FALSE( entity->getSubEntity( 0 )->isVisible() );        // the cloth draws instead

        // the rig logic turns Hip 30 degrees about y and moves it 2 along x; the cloth and the hair follow the bones as the pose left them
        ASSERT_TRUE( animated.GetRigLogic()->SetRawControl( "rawA", 1.0f ) );
        CPose local;
        skeleton->GetBindPose( local );
        ASSERT_TRUE( animated.ApplyPose( local ) );
        animated.UpdateAttachments( 0.016f );
        ASSERT_TRUE( animated.GetEntity()->getSkeleton()->getBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( 2.0f, 1.0f, 0.0f ), 1.0e-4f ) );

        // the pinned row of the cloth is on the skin: ( 0, 1.2, 0 ) is on the axis of the turn at ( 2, 1.2, 0 ), ( 0.5, 1.2, 0 ) is turned to ( 2.43301, 1.2, -0.25 ),
        // ( 1, 1.2, 0 ) to ( 2.86603, 1.2, -0.5 )
        const COgreClothDeformer::TFloat32Vector& cloths = animated.GetCloth( 0 )->GetResolvedPositions();
        ASSERT_TRUE( 27 == cloths.size() );
        ASSERT_TRUE( IsNear( cloths[ 0 ], 2.0f, 1.0e-4f ) && IsNear( cloths[ 1 ], 1.2f, 1.0e-4f ) && IsNear( cloths[ 2 ], 0.0f, 1.0e-4f ) );
        ASSERT_TRUE( IsNear( cloths[ 3 ], 2.43301f, 1.0e-4f ) && IsNear( cloths[ 4 ], 1.2f, 1.0e-4f ) && IsNear( cloths[ 5 ], -0.25f, 1.0e-4f ) );
        ASSERT_TRUE( IsNear( cloths[ 6 ], 2.86603f, 1.0e-4f ) && IsNear( cloths[ 7 ], 1.2f, 1.0e-4f ) && IsNear( cloths[ 8 ], -0.5f, 1.0e-4f ) );
        // the vertex buffer of the clone has them
        COgreClothRenderable::TFloat32Vector bufferPositions, bufferNormals;
        ASSERT_TRUE( animated.GetCloth( 0 )->GetRenderable().Read( bufferPositions, bufferNormals ) && IsNear( bufferPositions[ 3 ], 2.43301f, 1.0e-4f ) && IsNear( bufferPositions[ 5 ], -0.25f, 1.0e-4f ) );

        // the hair of the front group sits on Head, which moved with Hip: ( 0, 1 + 0.1 i, 0 ) is on the axis of the turn at ( 2, 1 + 0.1 i, 0 ), ( 0.1, 1, 0 ) is at ( 2.0866, 1, -0.05 )
        const COgreHairAttacher::SGroupStrands& front = animated.GetHair( 0 )->GetGroup( 0 );
        ASSERT_TRUE( front.points.size() >= 15 );
        ASSERT_TRUE( IsNear( front.points[ 0 ], 2.0f, 1.0e-4f ) && IsNear( front.points[ 1 ], 1.0f, 1.0e-4f ) && IsNear( front.points[ 2 ], 0.0f, 1.0e-4f ) );
        ASSERT_TRUE( IsNear( front.points[ 4 ], 1.1f, 1.0e-4f ) );
        ASSERT_TRUE( IsNear( front.points[ 12 ], 2.0866f, 1.0e-4f ) && IsNear( front.points[ 13 ], 1.0f, 1.0e-4f ) && IsNear( front.points[ 14 ], -0.05f, 1.0e-4f ) );

        // removing what the properties made shows the original SubEntity again and takes the clone away
        const Ogre::String cloneName = animated.GetCloth( 0 )->GetRenderable().GetEntity()->getName();
        animated.DetachNodeProperties();
        ASSERT_TRUE( entity->getSubEntity( 0 )->isVisible() && !sceneManager->hasEntity( cloneName ) );
        ASSERT_TRUE( 0 == animated.GetClothCount() && 0 == animated.GetHairCount() && GUCEF_NULL == animated.GetRigLogic() );

        // what cannot be made is left out and named: a file that is not there, a file of another kind, a second rig logic
        node->getUserObjectBindings().setUserAny( "gucefCloth", Ogre::Any( Ogre::String( "Missing.gupcloth.dnc" ) ) );
        node->getUserObjectBindings().setUserAny( "gucefHair", Ogre::Any( Ogre::String( "Sheet.gupcloth.dnc" ) ) );
        node->getUserObjectBindings().setUserAny( "gucefRigLogic_2", Ogre::Any( Ogre::String( "Face.guprig.dnc" ) ) );
        problems.clear();
        // "gucefRigLogic" of the first attach is still on the node: it makes the rig logic, the numbered second one is refused
        ASSERT_TRUE( 1 == animated.AttachNodeProperties( CreatureGroup, problems ) );
        ASSERT_TRUE( 3 == problems.size() && problems[ 0 ].HasSubstr( "Missing.gupcloth.dnc" ) >= 0 && problems[ 1 ].HasSubstr( "guphair" ) >= 0 && problems[ 2 ].HasSubstr( "has one" ) >= 0 );
        ASSERT_TRUE( entity->getSubEntity( 0 )->isVisible() && 0 == animated.GetClothCount() && 0 == animated.GetHairCount() && GUCEF_NULL != animated.GetRigLogic() );

        animated.Unbind();
        ASSERT_TRUE( GUCEF_NULL == animated.GetRigLogic() );
        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
