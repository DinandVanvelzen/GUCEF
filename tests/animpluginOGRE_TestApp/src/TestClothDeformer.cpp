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
#include <string.h>
#include <stdexcept>

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CCLOTHCONVERTER_H
#include "AssetConverterLib_CClothConverter.h"
#define ASSETCONVERTERLIB_CCLOTHCONVERTER_H
#endif /* ASSETCONVERTERLIB_CCLOTHCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H
#include "animpluginOGRE_COgreClothDeformer.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHDEFORMER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H
#include "animpluginOGRE_COgreDataNodeFile.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H
#include "animpluginOGRE_COgreClothRenderable.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H ? */

#include "TestOgreAnimSupport.h"
#include "TestAttachmentData.h"
#include "TestClothDeformer.h"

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

const char* const ClothMeshName = "gucefTestClothSheet.mesh";

bool
NearValues( const GUCEF::vector< Float32 >& a, const GUCEF::vector< Float32 >& b, Float32 tolerance )
{
    if ( a.size() != b.size() )
        return false;
    for ( size_t i=0; i<a.size(); ++i )
        if ( fabsf( a[ i ] - b[ i ] ) > tolerance )
            return false;
    return true;
}

/**
 *  Puts the node of 'entity' at ( 3, 0, -1 ), binds 'animated' and 'deformer' with Hip 0.5 up and 0.25 forward of its bind pose, and compares the vertices
 *  in the buffer of the clone with an independent solver over 'frames' frames; 'vertexCount' is the number of render vertices
 */
bool
RunAgainstIndependentSolver( COgreClothDeformer& deformer, COgreAnimatedEntity& animated, Ogre::Entity& entity, const TSkeletonDefinitionPtr& skeleton, const CClothDefinition& definition, UInt32 vertexCount, UInt32 frames, CORE::CString& problem )
{
    Ogre::SceneNode* node = entity.getParentSceneNode();
    node->setPosition( 3.0f, 0.0f, -1.0f );
    node->_update( true, true );
    CPose local;
    skeleton->GetBindPose( local );
    local.SetTranslation( 0, MATH::TFloat32Vector3D( 0.0f, 1.5f, 0.25f ) );
    if ( !animated.Bind( &entity, skeleton ) || !animated.ApplyPose( local ) || !deformer.Bind( entity, definition, skeleton, problem ) )
        return false;

    CModelSpacePose model;
    model.Reserve( skeleton->GetBoneCount() );
    MATH::TFloat32Transform3D world;
    world.position = MATH::TFloat32Transform3D::TPositionVector( 3.0f, 0.0f, -1.0f );
    CClothSolver expected;
    if ( !CTransformHierarchySolver::LocalToModel( *skeleton, local, model ) || !expected.Bind( definition, *skeleton, problem ) )
        return false;
    CClothSolver::TFloatVector skinnedPositions, skinnedNormals, expectedPositions, expectedNormals;
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        skinnedPositions.push_back( definition.GetContent().simPositions[ v * 3 ] );
        skinnedPositions.push_back( definition.GetContent().simPositions[ v * 3 + 1 ] + 0.5f );
        skinnedPositions.push_back( definition.GetContent().simPositions[ v * 3 + 2 ] + 0.25f );
        skinnedNormals.push_back( 0.0f ); skinnedNormals.push_back( 1.0f ); skinnedNormals.push_back( 0.0f );
    }
    expected.Reset( model, world );
    bool isEqual = true;
    for ( UInt32 f=0; f<frames; ++f )
    {
        if ( !deformer.Update( 1.0f / 60.0f ) )
            return false;
        if ( f > 0 )
            expected.Step( 1.0f / 60.0f, model, world );
        COgreClothRenderable::TFloat32Vector bufferPositions, bufferNormals;
        isEqual = isEqual && expected.ResolveRender( skinnedPositions, skinnedNormals, expectedPositions, expectedNormals ) && deformer.GetRenderable().Read( bufferPositions, bufferNormals ) &&
                  NearValues( bufferPositions, expectedPositions, 1.0e-4f ) && NearValues( bufferNormals, expectedNormals, 1.0e-4f ) && NearValues( deformer.GetSkinnedPositions(), skinnedPositions, 1.0e-4f );
    }
    return isEqual;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformClothDeformerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ClothDeformer: a cooked cloth file reads back with both codecs, a damaged file and a wrong name are refused by name" )
    try
    {
        CClothDefinition definition;
        definition.SetContent( MakeSheet( ClothMeshName ) );
        CORE::CString problem;
        ASSERT_TRUE( definition.IsValid( problem ) );
        ASSERT_TRUE( 9 == definition.GetRenderVertexCount() );

        ASSETCONVERTER::CConversionReport report;
        CORE::CDynamicBuffer text( 1024, true ), binary( 1024, true );
        ASSERT_TRUE( ASSETCONVERTER::CClothConverter::ToFile( definition, text, report, "test", "Sheet.gupcloth.json" ) );
        ASSERT_TRUE( ASSETCONVERTER::CClothConverter::ToFile( definition, binary, report, "test", "Sheet.gupcloth.dnc" ) );

        CORE::CDataNode expected;
        ASSERT_TRUE( definition.Serialize( expected ) );
        CORE::CDataNode documentText, documentBinary;
        ASSERT_TRUE( COgreDataNodeFile::Parse( text.GetConstBufferPtr(), text.GetDataSize(), "dir/Sheet.gupcloth.json", "gupcloth", documentText, problem ) );
        ASSERT_TRUE( COgreDataNodeFile::Parse( binary.GetConstBufferPtr(), binary.GetDataSize(), "dir/Sheet.gupcloth.dnc", "gupcloth", documentBinary, problem ) );
        CClothDefinition fromText, fromBinary;
        ASSERT_TRUE( fromText.Deserialize( documentText, problem ) && fromBinary.Deserialize( documentBinary, problem ) );
        CORE::CDataNode treeText, treeBinary;
        ASSERT_TRUE( fromText.Serialize( treeText ) && fromBinary.Serialize( treeBinary ) );
        ASSERT_TRUE( treeText == expected && treeBinary == expected );
        ASSERT_TRUE( 1 == fromText.GetContent().colliders.size() && 9 == fromText.GetContent().simBones.size() && "Hip" == fromText.GetContent().colliders[ 0 ].boneName );

        // refusals: no codec, other kind, unknown codec, a cut file
        CORE::CDataNode scratch;
        ASSERT_FALSE( COgreDataNodeFile::Parse( text.GetConstBufferPtr(), text.GetDataSize(), "Sheet.gupcloth", "gupcloth", scratch, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "Sheet.gupcloth" ) >= 0 && problem.HasSubstr( "codec" ) >= 0 );
        ASSERT_FALSE( COgreDataNodeFile::Parse( text.GetConstBufferPtr(), text.GetDataSize(), "Sheet.guphair.json", "gupcloth", scratch, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "gupcloth" ) >= 0 );
        ASSERT_FALSE( COgreDataNodeFile::Parse( text.GetConstBufferPtr(), text.GetDataSize(), "Sheet.gupcloth.nosuchcodec", "gupcloth", scratch, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "nosuchcodec" ) >= 0 );
        ASSERT_FALSE( COgreDataNodeFile::Parse( text.GetConstBufferPtr(), text.GetDataSize() / 2, "Sheet.gupcloth.json", "gupcloth", scratch, problem ) );
        // a document of another format does not read as a cloth
        CClothDefinition other;
        CORE::CDataNode wrong;
        wrong.SetAttribute( "format", "hair" );
        ASSERT_FALSE( other.Deserialize( wrong, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothDeformer: the vertices in the buffer equal an independent solver run on the same pose, the original SubEntity is hidden, the collider follows its bone and is unbound again" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::MeshPtr creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        Ogre::SkeletonPtr creatureSkeleton = creature->getSkeleton();
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *creatureSkeleton );
        ASSERT_TRUE( !skeleton.IsNULL() && TestBoneCount == skeleton->GetBoneCount() );
        const UInt16 hipHandle = creatureSkeleton->getBone( "Hip" )->getHandle();

        // the cooked document has the name of the mesh, without the extension of its file
        const CClothDefinition::SContent sheet = MakeSheet( "gucefTestClothSheet" );
        CClothDefinition definition;
        definition.SetContent( sheet );
        Ogre::MeshPtr mesh = MakeSheetMesh( ClothMeshName, sheet, hipHandle, true, false );
        Ogre::Entity* entity = sceneManager->createEntity( "sheetEntity", mesh );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->setPosition( 3.0f, 0.0f, -1.0f );
        node->attachObject( entity );
        node->_update( true, true );

        COgreAnimatedEntity animated;
        ASSERT_TRUE( animated.Bind( entity, skeleton ) );
        CPose local;
        skeleton->GetBindPose( local );
        local.SetTranslation( 0, MATH::TFloat32Vector3D( 0.0f, 1.5f, 0.25f ) );        // Hip 0.5 up and 0.25 forward of its bind pose
        ASSERT_TRUE( animated.ApplyPose( local ) );

        COgreClothDeformer deformer;
        ASSERT_FALSE( deformer.IsBound() );
        CORE::CString problem;
        ASSERT_TRUE( deformer.Bind( *entity, definition, skeleton, problem ) );
        ASSERT_TRUE( deformer.IsBound() && deformer.GetRenderable().IsCreated() );

        // the original SubEntity is hidden, the clone is drawn from the same node
        Ogre::Entity* clone = deformer.GetRenderable().GetEntity();
        ASSERT_TRUE( GUCEF_NULL != clone && clone != entity && node == clone->getParentSceneNode() && 1 == clone->getNumSubEntities() );
        ASSERT_FALSE( entity->getSubEntity( 0 )->isVisible() );
        ASSERT_TRUE( clone->getSubEntity( 0 )->isVisible() && deformer.GetRenderable().IsSourceHidden() && 9 == deformer.GetRenderable().GetVertexCount() );
        ASSERT_FALSE( clone->hasSkeleton() );

        // the independent run: the pose from the local pose with the hierarchy solver, the skin from the one moving bone ( 0, 0.5, 0.25 ), the solver of its own
        CModelSpacePose model;
        model.Reserve( skeleton->GetBoneCount() );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( *skeleton, local, model ) );
        MATH::TFloat32Transform3D world;
        world.position = MATH::TFloat32Transform3D::TPositionVector( 3.0f, 0.0f, -1.0f );
        CClothSolver expected, withoutColliders;
        CClothDefinition bare;
        CClothDefinition::SContent bareContent = sheet;
        bareContent.colliders.clear();
        bare.SetContent( bareContent );
        ASSERT_TRUE( expected.Bind( definition, *skeleton, problem ) && withoutColliders.Bind( bare, *skeleton, problem ) );
        CClothSolver::TFloatVector skinnedPositions, skinnedNormals, expectedPositions, expectedNormals, plainPositions, plainNormals;
        for ( UInt32 v=0; v<9; ++v )
        {
            skinnedPositions.push_back( sheet.simPositions[ v * 3 ] );
            skinnedPositions.push_back( sheet.simPositions[ v * 3 + 1 ] + 0.5f );
            skinnedPositions.push_back( sheet.simPositions[ v * 3 + 2 ] + 0.25f );
            skinnedNormals.push_back( 0.0f ); skinnedNormals.push_back( 1.0f ); skinnedNormals.push_back( 0.0f );
        }

        const Float32 frame = 1.0f / 60.0f;
        Float32 maxMoved = 0.0f, maxCollider = 0.0f;
        for ( UInt32 f=0; f<40; ++f )
        {
            ASSERT_TRUE( deformer.Update( frame ) );
            if ( 0 == f )
            {
                expected.Reset( model, world );
                withoutColliders.Reset( model, world );
            }
            else
            {
                expected.Step( frame, model, world );
                withoutColliders.Step( frame, model, world );
            }
            ASSERT_TRUE( expected.ResolveRender( skinnedPositions, skinnedNormals, expectedPositions, expectedNormals ) );
            ASSERT_TRUE( withoutColliders.ResolveRender( skinnedPositions, skinnedNormals, plainPositions, plainNormals ) );

            // what the solver resolved is what is in the vertex buffer of the clone
            COgreClothRenderable::TFloat32Vector bufferPositions, bufferNormals;
            ASSERT_TRUE( deformer.GetRenderable().Read( bufferPositions, bufferNormals ) );
            ASSERT_TRUE( NearValues( bufferPositions, expectedPositions, 1.0e-4f ) );
            ASSERT_TRUE( NearValues( bufferNormals, expectedNormals, 1.0e-4f ) );
            ASSERT_TRUE( NearValues( deformer.GetSkinnedPositions(), skinnedPositions, 1.0e-4f ) );
            for ( size_t i=0; i<expectedPositions.size(); ++i )
            {
                maxMoved = fmaxf( maxMoved, fabsf( expectedPositions[ i ] - skinnedPositions[ i ] ) );
                maxCollider = fmaxf( maxCollider, fabsf( expectedPositions[ i ] - plainPositions[ i ] ) );
            }
        }
        // the cloth moved off the skin (gravity on the free vertices) and the collider of the bone moved it further
        ASSERT_TRUE( maxMoved > 0.01f );
        ASSERT_TRUE( maxCollider > 0.005f );

        // the clone leaves with the deformer, the original SubEntity shows again
        const Ogre::String cloneName = clone->getName();
        deformer.Unbind();
        ASSERT_FALSE( deformer.IsBound() );
        ASSERT_TRUE( entity->getSubEntity( 0 )->isVisible() );
        ASSERT_FALSE( sceneManager->hasEntity( cloneName ) );
        animated.Unbind();
        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothDeformer: a cloth that does not fit the entity is refused by name and leaves the entity as it was" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::MeshPtr creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        Ogre::SkeletonPtr creatureSkeleton = creature->getSkeleton();
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *creatureSkeleton );
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt16 hipHandle = creatureSkeleton->getBone( "Hip" )->getHandle();
        const CClothDefinition::SContent sheet = MakeSheet( ClothMeshName );

        Ogre::MeshPtr mesh = MakeSheetMesh( "gucefTestClothRefused.mesh", sheet, hipHandle, true, false );
        Ogre::Entity* entity = sceneManager->createEntity( "refusedEntity", mesh );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
        COgreClothDeformer deformer;
        CORE::CString problem;
        CClothDefinition definition;

        // another mesh than the one the cloth was made for
        definition.SetContent( sheet );
        ASSERT_FALSE( deformer.Bind( *entity, definition, skeleton, problem ) );
        ASSERT_TRUE( problem.HasSubstr( ClothMeshName ) >= 0 && problem.HasSubstr( "gucefTestClothRefused.mesh" ) >= 0 );

        // a render vertex count that is not the one of the submeshes
        CClothDefinition::SContent content = MakeSheet( "gucefTestClothRefused.mesh" );
        content.renderToSim.resize( 4 );
        definition.SetContent( content );
        ASSERT_FALSE( deformer.Bind( *entity, definition, skeleton, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "render vertices" ) >= 0 );

        // a bone the skeleton lacks
        content = MakeSheet( "gucefTestClothRefused.mesh" );
        content.boneNames[ 0 ] = "NoSuchBone";
        definition.SetContent( content );
        ASSERT_FALSE( deformer.Bind( *entity, definition, skeleton, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "NoSuchBone" ) >= 0 );

        // a submesh the mesh lacks
        content = MakeSheet( "gucefTestClothRefused.mesh" );
        content.renderSubMeshes[ 0 ] = 5;
        definition.SetContent( content );
        ASSERT_FALSE( deformer.Bind( *entity, definition, skeleton, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "submesh 5" ) >= 0 );

        // nothing of that touched the entity
        ASSERT_TRUE( entity->getSubEntity( 0 )->isVisible() && !deformer.IsBound() && !deformer.GetRenderable().IsCreated() );
        ASSERT_FALSE( deformer.Update( 0.016f ) );

        // an entity without skeleton
        Ogre::MeshPtr bare = MakeSheetMesh( "gucefTestClothBare.mesh", sheet, hipHandle, false, false );
        Ogre::Entity* bareEntity = sceneManager->createEntity( "bareEntity", bare );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( bareEntity );
        definition.SetContent( MakeSheet( "gucefTestClothBare.mesh" ) );
        ASSERT_FALSE( deformer.Bind( *bareEntity, definition, skeleton, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "no skeleton" ) >= 0 );

        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( mesh );
        Ogre::MeshManager::getSingleton().remove( bare );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothDeformer: a mesh in the vertex layout of Ogre is drawn by a clone that Ogre skins with a bone at the identity, the vertices equal the independent solver and the skinning of Ogre leaves them as written" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::MeshPtr creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        Ogre::SkeletonPtr creatureSkeleton = creature->getSkeleton();
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *creatureSkeleton );
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt16 hipHandle = creatureSkeleton->getBone( "Hip" )->getHandle();

        const char* const name = "gucefTestClothOgreLayout.mesh";
        const CClothDefinition::SContent sheet = MakeSheet( name );
        CClothDefinition definition;
        definition.SetContent( sheet );
        Ogre::MeshPtr mesh = MakeOgreLayoutSheetMesh( name, sheet, hipHandle, true, false, 1 );
        Ogre::Entity* entity = sceneManager->createEntity( "ogreLayoutEntity", mesh );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->setPosition( 3.0f, 0.0f, -1.0f );
        node->attachObject( entity );
        node->_update( true, true );

        COgreAnimatedEntity animated;
        ASSERT_TRUE( animated.Bind( entity, skeleton ) );
        CPose local;
        skeleton->GetBindPose( local );
        local.SetTranslation( 0, MATH::TFloat32Vector3D( 0.0f, 1.5f, 0.25f ) );        // Hip 0.5 up and 0.25 forward of its bind pose
        ASSERT_TRUE( animated.ApplyPose( local ) );

        COgreClothDeformer deformer;
        CORE::CString problem;
        ASSERT_TRUE( deformer.Bind( *entity, definition, skeleton, problem ) );
        if ( !deformer.IsBound() )
            throw std::runtime_error( "the deformer did not bind to the mesh in the layout of Ogre" );

        // the clone is skinned by Ogre with a skeleton of one bone that is at the identity; every vertex has that bone as its only influence
        Ogre::Entity* clone = deformer.GetRenderable().GetEntity();
        ASSERT_TRUE( GUCEF_NULL != clone && clone->hasSkeleton() && deformer.GetRenderable().HasIdentitySkeleton() );
        ASSERT_TRUE( 1 == clone->getSkeleton()->getNumBones() && 1 == clone->getMesh()->getSubMesh( 0 )->blendIndexToBoneIndexMap.size() && 0 == clone->getMesh()->getSubMesh( 0 )->blendIndexToBoneIndexMap[ 0 ] );
        const Ogre::VertexData& cloneData = *clone->getMesh()->getSubMesh( 0 )->vertexData;
        GUCEF::vector< UInt8 > cloneBlend( 20 * 9, 0xAA );
        cloneData.vertexBufferBinding->getBuffer( 1 )->readData( 0, cloneBlend.size(), &cloneBlend[ 0 ] );
        bool isIdentityInfluence = true;
        for ( UInt32 v=0; v<9; ++v )
        {
            const Float32* weights = reinterpret_cast< const Float32* >( &cloneBlend[ v * 20 + 4 ] );
            for ( UInt32 k=0; k<4; ++k )
                isIdentityInfluence = isIdentityInfluence && 0 == cloneBlend[ v * 20 + k ] && weights[ k ] == ( 0 == k ? 1.0f : 0.0f );
        }
        ASSERT_TRUE( isIdentityInfluence );
        // the source mesh is as it was: the bone Hip through its map
        ASSERT_TRUE( 1 == mesh->getSubMesh( 0 )->blendIndexToBoneIndexMap.size() && hipHandle == mesh->getSubMesh( 0 )->blendIndexToBoneIndexMap[ 0 ] );
        ASSERT_FALSE( entity->getSubEntity( 0 )->isVisible() );

        // the skin of the source through its map: Hip is 0.5 up and 0.25 forward of its bind pose
        ASSERT_TRUE( deformer.Update( 1.0f / 60.0f ) );
        CClothSolver::TFloatVector skinnedPositions, skinnedNormals, expectedPositions, expectedNormals;
        for ( UInt32 v=0; v<9; ++v )
        {
            skinnedPositions.push_back( sheet.simPositions[ v * 3 ] );
            skinnedPositions.push_back( sheet.simPositions[ v * 3 + 1 ] + 0.5f );
            skinnedPositions.push_back( sheet.simPositions[ v * 3 + 2 ] + 0.25f );
            skinnedNormals.push_back( 0.0f ); skinnedNormals.push_back( 1.0f ); skinnedNormals.push_back( 0.0f );
        }
        ASSERT_TRUE( NearValues( deformer.GetSkinnedPositions(), skinnedPositions, 1.0e-4f ) );

        // the independent solver on the same pose
        CModelSpacePose model;
        model.Reserve( skeleton->GetBoneCount() );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( *skeleton, local, model ) );
        MATH::TFloat32Transform3D world;
        world.position = MATH::TFloat32Transform3D::TPositionVector( 3.0f, 0.0f, -1.0f );
        CClothSolver expected;
        ASSERT_TRUE( expected.Bind( definition, *skeleton, problem ) );
        expected.Reset( model, world );
        const Float32 frame = 1.0f / 60.0f;
        for ( UInt32 f=0; f<20; ++f )
        {
            if ( f > 0 )
            {
                ASSERT_TRUE( deformer.Update( frame ) );
                expected.Step( frame, model, world );
            }
            ASSERT_TRUE( expected.ResolveRender( skinnedPositions, skinnedNormals, expectedPositions, expectedNormals ) );
            COgreClothRenderable::TFloat32Vector bufferPositions, bufferNormals;
            ASSERT_TRUE( deformer.GetRenderable().Read( bufferPositions, bufferNormals ) );
            ASSERT_TRUE( NearValues( bufferPositions, expectedPositions, 1.0e-4f ) && NearValues( bufferNormals, expectedNormals, 1.0e-4f ) );
        }

        // what Ogre does with the clone: the one bone is at the identity and the skinning of Ogre on the CPU gives the vertices as they were written
        clone->_updateAnimation();
        Ogre::Affine3 boneMatrix;
        clone->getSkeleton()->_getBoneMatrices( &boneMatrix );
        ASSERT_TRUE( ( boneMatrix * Ogre::Vector3( 1.0f, 2.0f, 3.0f ) ).positionEquals( Ogre::Vector3( 1.0f, 2.0f, 3.0f ), 1.0e-6f ) && ( boneMatrix * Ogre::Vector3( 0.0f, 0.0f, 0.0f ) ).positionEquals( Ogre::Vector3::ZERO, 1.0e-6f ) );
        Ogre::VertexData* skinnedByOgre = clone->getSubEntity( 0 )->_getSkelAnimVertexData();
        ASSERT_TRUE( GUCEF_NULL != skinnedByOgre );
        if ( GUCEF_NULL != skinnedByOgre )
        {
            const Ogre::VertexElement* element = skinnedByOgre->vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
            const Ogre::HardwareVertexBufferSharedPtr buffer = skinnedByOgre->vertexBufferBinding->getBuffer( element->getSource() );
            GUCEF::vector< UInt8 > bytes( buffer->getSizeInBytes() );
            buffer->readData( 0, bytes.size(), &bytes[ 0 ] );
            COgreClothRenderable::TFloat32Vector written, writtenNormals;
            ASSERT_TRUE( deformer.GetRenderable().Read( written, writtenNormals ) );
            bool isAsWritten = true;
            for ( UInt32 v=0; v<9; ++v )
            {
                Float32 p[ 3 ];
                memcpy( p, &bytes[ v * buffer->getVertexSize() + element->getOffset() ], 12 );
                isAsWritten = isAsWritten && fabsf( p[ 0 ] - written[ v * 3 ] ) < 1.0e-4f && fabsf( p[ 1 ] - written[ v * 3 + 1 ] ) < 1.0e-4f && fabsf( p[ 2 ] - written[ v * 3 + 2 ] ) < 1.0e-4f;
            }
            ASSERT_TRUE( isAsWritten );
        }

        // the skeleton of the clone leaves with it
        const Ogre::String cloneSkeletonName = clone->getMesh()->getSkeletonName(), cloneGroup = clone->getMesh()->getGroup();
        ASSERT_TRUE( Ogre::SkeletonManager::getSingleton().resourceExists( cloneSkeletonName, cloneGroup ) );
        deformer.Unbind();
        ASSERT_FALSE( Ogre::SkeletonManager::getSingleton().resourceExists( cloneSkeletonName, cloneGroup ) );
        ASSERT_TRUE( entity->getSubEntity( 0 )->isVisible() );
        animated.Unbind();
        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothDeformer: a source vertex buffer that cannot be read is refused by name before anything is made, in the bind of the deformer and in the creation of the renderable" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::MeshPtr creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        Ogre::SkeletonPtr creatureSkeleton = creature->getSkeleton();
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *creatureSkeleton );
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt16 hipHandle = creatureSkeleton->getBone( "Hip" )->getHandle();

        const char* const name = "gucefTestClothUnreadable.mesh";
        const CClothDefinition::SContent sheet = MakeSheet( name );
        CClothDefinition definition;
        definition.SetContent( sheet );
        Ogre::MeshPtr mesh = MakeOgreLayoutSheetMesh( name, sheet, hipHandle, false, false, 1 );
        Ogre::Entity* entity = sceneManager->createEntity( "unreadableEntity", mesh );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );

        COgreClothDeformer deformer;
        CORE::CString problem;
        ASSERT_FALSE( deformer.Bind( *entity, definition, skeleton, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "source 0" ) >= 0 && problem.HasSubstr( "submesh 0" ) >= 0 && problem.HasSubstr( name ) >= 0 && problem.HasSubstr( "cannot be read" ) >= 0 );
        ASSERT_TRUE( !deformer.IsBound() && !deformer.GetRenderable().IsCreated() && entity->getSubEntity( 0 )->isVisible() );

        // the renderable alone refuses the same way and leaves no mesh, skeleton or entity behind
        COgreClothRenderable renderable;
        COgreClothRenderable::TUInt32Vector subMeshes( 1, 0 );
        problem.Clear();
        ASSERT_FALSE( renderable.Create( *entity, subMeshes, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "source 0" ) >= 0 && problem.HasSubstr( name ) >= 0 );
        ASSERT_TRUE( !renderable.IsCreated() && !renderable.HasIdentitySkeleton() && entity->getSubEntity( 0 )->isVisible() );
        ASSERT_TRUE( 1 == sceneManager->getRootSceneNode()->numChildren() && 1 == static_cast< Ogre::SceneNode* >( sceneManager->getRootSceneNode()->getChild( 0 ) )->numAttachedObjects() );

        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        Ogre::MeshManager::getSingleton().remove( mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ClothDeformer: submeshes that use the shared vertex data of the mesh are one set of render vertices, in the layout of GUCEF_Skinning and in that of Ogre, and equal the independent solver" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::MeshPtr creature = Ogre::MeshManager::getSingleton().load( CreatureMeshName, CreatureGroup );
        Ogre::SkeletonPtr creatureSkeleton = creature->getSkeleton();
        const TSkeletonDefinitionPtr skeleton = ImportSkeleton( *creatureSkeleton );
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt16 hipHandle = creatureSkeleton->getBone( "Hip" )->getHandle();

        // the layout of GUCEF_Skinning, one submesh on the shared vertex data
        {
            const char* const name = "gucefTestClothSharedGucef.mesh";
            const CClothDefinition::SContent sheet = MakeSheet( name );
            CClothDefinition definition;
            definition.SetContent( sheet );
            Ogre::MeshPtr mesh = MakeSheetMesh( name, sheet, hipHandle, true, true );
            Ogre::Entity* entity = sceneManager->createEntity( "sharedGucefEntity", mesh );
            sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
            COgreAnimatedEntity animated;
            COgreClothDeformer deformer;
            CORE::CString problem;
            ASSERT_TRUE( RunAgainstIndependentSolver( deformer, animated, *entity, skeleton, definition, 9, 10, problem ) );
            Ogre::Entity* clone = deformer.GetRenderable().GetEntity();
            if ( GUCEF_NULL == clone )
                throw std::runtime_error( "no clone for the shared vertex data of the layout of GUCEF_Skinning" );
            ASSERT_TRUE( GUCEF_NULL != clone->getMesh()->sharedVertexData && clone->getMesh()->getSubMesh( 0 )->useSharedVertices && GUCEF_NULL == clone->getMesh()->getSubMesh( 0 )->vertexData );
            ASSERT_TRUE( 9 == deformer.GetRenderable().GetVertexCount() && !clone->hasSkeleton() && !entity->getSubEntity( 0 )->isVisible() );
            deformer.Unbind();
            ASSERT_TRUE( entity->getSubEntity( 0 )->isVisible() );
            animated.Unbind();
            sceneManager->destroyEntity( entity );
            Ogre::MeshManager::getSingleton().remove( mesh );
        }

        // the layout of Ogre, two submeshes on the shared vertex data and the map of the mesh: the vertices are counted once
        {
            const char* const name = "gucefTestClothSharedOgre.mesh";
            CClothDefinition::SContent sheet = MakeSheet( name );
            sheet.renderSubMeshes.clear();
            sheet.renderSubMeshes.push_back( 0 );
            sheet.renderSubMeshes.push_back( 1 );
            CClothDefinition definition;
            definition.SetContent( sheet );
            Ogre::MeshPtr mesh = MakeOgreLayoutSheetMesh( name, sheet, hipHandle, true, true, 2 );
            ASSERT_TRUE( 2 == mesh->getNumSubMeshes() && mesh->getSubMesh( 0 )->useSharedVertices && mesh->getSubMesh( 1 )->useSharedVertices && 1 == mesh->sharedBlendIndexToBoneIndexMap.size() );
            Ogre::Entity* entity = sceneManager->createEntity( "sharedOgreEntity", mesh );
            sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
            COgreAnimatedEntity animated;
            COgreClothDeformer deformer;
            CORE::CString problem;
            ASSERT_TRUE( RunAgainstIndependentSolver( deformer, animated, *entity, skeleton, definition, 9, 10, problem ) );
            Ogre::Entity* clone = deformer.GetRenderable().GetEntity();
            if ( GUCEF_NULL == clone )
                throw std::runtime_error( "no clone for the shared vertex data of the layout of Ogre" );
            const Ogre::MeshPtr& cloneMesh = clone->getMesh();
            ASSERT_TRUE( 2 == cloneMesh->getNumSubMeshes() && cloneMesh->getSubMesh( 0 )->useSharedVertices && cloneMesh->getSubMesh( 1 )->useSharedVertices && GUCEF_NULL != cloneMesh->sharedVertexData );
            ASSERT_TRUE( 9 == cloneMesh->sharedVertexData->vertexCount && 9 == deformer.GetRenderable().GetVertexCount() );
            // the triangles of the two submeshes are those of the source
            ASSERT_TRUE( mesh->getSubMesh( 0 )->indexData->indexCount == cloneMesh->getSubMesh( 0 )->indexData->indexCount && mesh->getSubMesh( 1 )->indexData->indexCount == cloneMesh->getSubMesh( 1 )->indexData->indexCount && cloneMesh->getSubMesh( 0 )->indexData->indexCount > 0 );
            // the skeleton of one bone at the identity, through the map of the mesh
            ASSERT_TRUE( clone->hasSkeleton() && deformer.GetRenderable().HasIdentitySkeleton() && 1 == cloneMesh->sharedBlendIndexToBoneIndexMap.size() && 0 == cloneMesh->sharedBlendIndexToBoneIndexMap[ 0 ] );
            ASSERT_TRUE( !entity->getSubEntity( 0 )->isVisible() && !entity->getSubEntity( 1 )->isVisible() && clone->getSubEntity( 0 )->isVisible() && clone->getSubEntity( 1 )->isVisible() );
            // the source mesh is as it was
            ASSERT_TRUE( 1 == mesh->sharedBlendIndexToBoneIndexMap.size() && hipHandle == mesh->sharedBlendIndexToBoneIndexMap[ 0 ] );
            deformer.Unbind();
            ASSERT_TRUE( entity->getSubEntity( 0 )->isVisible() && entity->getSubEntity( 1 )->isVisible() );
            animated.Unbind();
            sceneManager->destroyEntity( entity );
            Ogre::MeshManager::getSingleton().remove( mesh );
        }
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
