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

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#include "animpluginOGRE_COgreClipImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H
#include "animpluginOGRE_COgrePoseApplier.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREDEBUGSKELETONDATA_H
#include "animpluginOGRE_COgreDebugSkeletonData.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREDEBUGSKELETONDATA_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREDEBUGSKELETONDATA_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "TestAllocationCounter.h"
#include "TestOgreAnimSupport.h"
#include "TestPoseApplier.h"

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

const Float32 Tolerance = 1.0e-4f;

/** The skeleton of the cooked creature as a definition, and its clip "Sway" bound to it */
bool
ImportCreature( Ogre::Skeleton& skeleton, TSkeletonDefinitionPtr& definition, TClipBindingPtr& binding, TRotationBlendMode& mode )
{
    CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
    definition = ShareConst( imported );
    if ( !COgreSkeletonImporter::Import( skeleton, *imported ) || !skeleton.hasAnimation( CreatureClipName ) )
        return false;
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( ShareConst( clip ) );
    COgreClipImporter::SImportInfo info;
    if ( !COgreClipImporter::Import( *skeleton.getAnimation( CreatureClipName ), skeleton, *clip, imported, &info ) )
        return false;
    mode = info.rotationBlendMode;
    CClipBinding* clipBinding = GUCEF_NEW CClipBinding();
    binding = ShareConst( clipBinding );
    return clipBinding->Bind( clipPtr, definition );
}

/*-------------------------------------------------------------------------*/

/** A definition of the creature with other bone names, or with Tail1 under Spine */
bool
BuildVariant( bool renamed, CSkeletonDefinition& out )
{
    CSkeletonDefinitionBuilder builder;
    builder.SetId( renamed ? "renamed" : "reparented" );
    for ( UInt32 b=0; b<TestBoneCount; ++b )
    {
        MATH::TFloat32Transform3D local;
        local.position = MATH::TFloat32Transform3D::TPositionVector( TestBoneLocals[ b ][ 0 ], TestBoneLocals[ b ][ 1 ], TestBoneLocals[ b ][ 2 ] );
        const CORE::CString name = renamed ? "Bone" + CORE::UInt32ToString( b ) : CORE::CString( TestBoneNames[ b ] );
        const Int32 parent = ( !renamed && 3 == b ) ? 1 : TestBoneParents[ b ];
        builder.AddBone( name, parent, local );
    }
    return builder.Build( out );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPoseApplierTests( void )
{GUCEF_TRACE;

    UseOgreGroup( CreatureGroup, GetCreatureFolder(), false );
    Ogre::SkeletonPtr skeleton;
    try
    {
        skeleton = Ogre::static_pointer_cast< Ogre::Skeleton >( Ogre::SkeletonManager::getSingleton().load( CreatureSkeletonName, CreatureGroup ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PoseApplier test: the cooked skeleton does not load: " << e.getDescription() );
    }
    Ogre::SkeletonInstance* instance = GUCEF_NULL;
    if ( skeleton )
    {
        instance = OGRE_NEW Ogre::SkeletonInstance( skeleton );
        instance->load();
    }

    GUCEF_TESTFW_TESTCASE( "PoseApplier: a pose applied to a SkeletonInstance gives derived transforms equal to the model space pose" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != instance );
        TSkeletonDefinitionPtr definition;
        TClipBindingPtr binding;
        TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP;
        if ( GUCEF_NULL != instance && ImportCreature( *skeleton, definition, binding, mode ) )
        {
            COgrePoseApplier applier;
            ASSERT_TRUE( applier.Bind( definition, instance ) );
            ASSERT_TRUE( TestBoneCount == applier.GetBoundBoneCount() && instance == applier.GetSkeleton() );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
                ASSERT_TRUE( GUCEF_NULL != applier.GetOgreBone( b ) && applier.GetOgreBone( b )->isManuallyControlled() );

            CClipBinding::SState state;
            binding->PrepareState( state );
            CPose pose( definition->GetBoneCount() );
            CModelSpacePose model( definition->GetBoneCount() );
            COgreDebugSkeletonData fromPose;
            COgreDebugSkeletonData fromOgre;
            const Float32 times[ 3 ] = { 0.3f, 1.0f, 1.7f };
            for ( UInt32 i=0; i<3; ++i )
            {
                ASSERT_TRUE( binding->Sample( times[ i ], state, pose, GUCEF_NULL, mode ) );
                ASSERT_TRUE( applier.Apply( pose ) );
                ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( *definition, pose, model ) );
                for ( UInt32 b=0; b<definition->GetBoneCount(); ++b )
                {
                    const Ogre::Bone* bone = applier.GetOgreBone( b );
                    const MATH::TFloat32Vector4D& p = model.GetTranslations()[ b ];
                    ASSERT_TRUE( NearVector( ToMathVector( bone->_getDerivedPosition() ), MATH::TFloat32Vector3D( p.x, p.y, p.z ), Tolerance ) );
                    ASSERT_TRUE( NearRotation( ToMathQuaternion( bone->_getDerivedOrientation() ), model.GetRotations()[ b ], Tolerance ) );
                }

                // the debug data of both sources agree, a segment per bone with a parent
                ASSERT_TRUE( fromPose.Update( *definition, pose ) && fromOgre.Update( applier ) );
                ASSERT_TRUE( TestBoneCount == fromPose.GetJointCount() && TestBoneCount == fromOgre.GetJointCount() );
                ASSERT_TRUE( TestBoneCount - 1 == fromPose.GetSegments().size() && TestBoneCount - 1 == fromOgre.GetSegments().size() );
                for ( UInt32 j=0; j<TestBoneCount; ++j )
                    ASSERT_TRUE( fromOgre.IsJointValid( j ) && NearVector( fromPose.GetJointPositions()[ j ], fromOgre.GetJointPositions()[ j ], Tolerance ) );
            }

            // once warm, applying a pose and refreshing the debug data allocate nothing
            StartCountingAllocations();
            for ( UInt32 i=0; i<8; ++i )
            {
                binding->Sample( 0.25f * (Float32) i, state, pose, GUCEF_NULL, mode );
                applier.Apply( pose );
                instance->getBone( "Tail2" )->_getDerivedPosition();
                fromOgre.Update( applier );
            }
            const UInt32 allocations = StopCountingAllocations();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PoseApplier test: " << allocations << " allocations in 8 warm applications" );
            ASSERT_TRUE( 0 == allocations );

            // a pose of another bone count is refused
            CPose wrong( definition->GetBoneCount() + 1 );
            ASSERT_FALSE( applier.Apply( wrong ) );

            // unbinding hands the bones back to Ogre at their initial state
            applier.Unbind();
            ASSERT_FALSE( applier.IsBound() || instance->hasManualBones() );
            ASSERT_TRUE( instance->getBone( "Tail1" )->getOrientation().equals( Ogre::Quaternion::IDENTITY, Ogre::Radian( 1.0e-4f ) ) );
        }
        else
        {
            ASSERT_TRUE( false );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseApplier: bones are matched by name, by handle as fallback, and refused under another parent" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != instance );
        if ( GUCEF_NULL != instance )
        {
            CSkeletonDefinition* renamed = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr renamedPtr( ShareConst( renamed ) );
            ASSERT_TRUE( BuildVariant( true, *renamed ) );
            COgrePoseApplier applier;
            ASSERT_TRUE( applier.Bind( renamedPtr, instance ) );
            ASSERT_TRUE( TestBoneCount == applier.GetBoundBoneCount() );
            for ( UInt32 b=0; b<TestBoneCount; ++b )
                ASSERT_TRUE( GUCEF_NULL != applier.GetOgreBone( b ) && (unsigned short) b == applier.GetOgreBone( b )->getHandle() );
            applier.Unbind();

            // Tail1 under Spine: it and its child Tail2 drive nothing, the rest binds
            CSkeletonDefinition* reparented = GUCEF_NEW CSkeletonDefinition();
            const TSkeletonDefinitionPtr reparentedPtr( ShareConst( reparented ) );
            ASSERT_TRUE( BuildVariant( false, *reparented ) );
            ASSERT_TRUE( applier.Bind( reparentedPtr, instance ) );
            ASSERT_TRUE( 3 == applier.GetBoundBoneCount() );
            ASSERT_TRUE( GUCEF_NULL == applier.GetOgreBone( (UInt32) reparented->FindBone( "Tail1" ) ) );
            ASSERT_TRUE( GUCEF_NULL == applier.GetOgreBone( (UInt32) reparented->FindBone( "Tail2" ) ) );
            ASSERT_FALSE( instance->getBone( "Tail1" )->isManuallyControlled() );
            applier.Unbind();

            // nothing to bind to
            ASSERT_FALSE( applier.Bind( TSkeletonDefinitionPtr(), instance ) );
            ASSERT_FALSE( applier.Bind( reparentedPtr, GUCEF_NULL ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseApplier: held bones are not written and go back to their initial state, released bones are written again, without allocations" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != instance );
        TSkeletonDefinitionPtr definition;
        TClipBindingPtr binding;
        TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP;
        if ( GUCEF_NULL != instance && ImportCreature( *skeleton, definition, binding, mode ) )
        {
            COgrePoseApplier applier;
            ASSERT_TRUE( applier.Bind( definition, instance ) );
            ASSERT_TRUE( 0 == applier.GetHeldBoneCount() );
            CClipBinding::SState state;
            binding->PrepareState( state );
            CPose pose( definition->GetBoneCount() );
            ASSERT_TRUE( binding->Sample( 1.0f, state, pose, GUCEF_NULL, mode ) );
            ASSERT_TRUE( applier.Apply( pose ) );
            // at 1 s Tail1 is turned away from its initial orientation
            const Ogre::Bone* tail1 = instance->getBone( "Tail1" );
            ASSERT_FALSE( tail1->getOrientation().equals( tail1->getInitialOrientation(), Ogre::Radian( 1.0e-3f ) ) );

            // Tail1 and Tail2 are held: they go back to the initial state at once and the next pose leaves them alone
            CSkeletonDefinition::TUInt32Vector held;
            held.push_back( 3 );
            held.push_back( 4 );
            held.push_back( 99 );
            ASSERT_TRUE( 2 == applier.SetHeldBones( held ) && 2 == applier.GetHeldBoneCount() );
            ASSERT_TRUE( tail1->getOrientation().equals( tail1->getInitialOrientation(), Ogre::Radian( 1.0e-4f ) ) );
            ASSERT_TRUE( binding->Sample( 1.7f, state, pose, GUCEF_NULL, mode ) );
            ASSERT_TRUE( applier.Apply( pose ) );
            ASSERT_TRUE( tail1->getOrientation().equals( tail1->getInitialOrientation(), Ogre::Radian( 1.0e-4f ) ) );
            ASSERT_TRUE( instance->getBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( pose.GetTranslations()[ 0 ].x, pose.GetTranslations()[ 0 ].y, pose.GetTranslations()[ 0 ].z ), 1.0e-3f ) );

            // holding and releasing allocates nothing
            StartCountingAllocations();
            for ( UInt32 i=0; i<4; ++i )
            {
                applier.SetHeldBones( held );
                applier.SetHeldBones( CSkeletonDefinition::TUInt32Vector() );
            }
            const UInt32 allocations = StopCountingAllocations();
            ASSERT_TRUE( 0 == allocations );

            // released, the bones follow the pose again
            ASSERT_TRUE( 0 == applier.GetHeldBoneCount() );
            ASSERT_TRUE( applier.Apply( pose ) );
            ASSERT_TRUE( NearRotation( ToMathQuaternion( tail1->getOrientation() ), pose.GetRotations()[ 3 ], 1.0e-3f ) );
            applier.Unbind();
        }
        else
        {
            ASSERT_TRUE( false );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    OGRE_DELETE instance;
    skeleton.reset();
    DropOgreGroup( CreatureGroup );
}

/*-------------------------------------------------------------------------*/

void
PerformAnimatedEntityTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "AnimatedEntity: binding switches the AnimationStates off and a player drives the bones; root motion moves the node" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "creature", CreatureMeshName, CreatureGroup );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( entity );
        ASSERT_TRUE( entity->hasSkeleton() );

        // Ogre's own playback of the cooked clip is on before binding
        Ogre::AnimationState* state = entity->getAnimationState( CreatureClipName );
        state->setEnabled( true );
        TSkeletonDefinitionPtr definition;
        TClipBindingPtr binding;
        TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP;
        ASSERT_TRUE( ImportCreature( *entity->getMesh()->getSkeleton(), definition, binding, mode ) );

        COgreAnimatedEntity animated;
        ASSERT_TRUE( animated.Bind( entity, definition ) );
        ASSERT_FALSE( state->getEnabled() );
        ASSERT_TRUE( entity->_isAnimated() );

        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( binding ) );
        player.SetLoopMode( ANIMATIONLOOPMODE_LOOP );
        player.SetRotationBlendMode( mode );
        animated.SetPlayer( &player );
        ASSERT_TRUE( animated.Update( 1.0f ) );
        // at 1 s Tail1 is turned 40 degrees about +X and Hip is at ( 0, 1.2, 0.3 )
        Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        ASSERT_TRUE( NearRotation( ToMathQuaternion( skeleton->getBone( "Tail1" )->getOrientation() ), SampleSourceClip( 3, 1.0f ).rotation, 1.0e-3f ) );
        ASSERT_TRUE( skeleton->getBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 1.2f, 0.3f ), 1.0e-3f ) );
        ASSERT_TRUE( animated.Update( 0.5f ) );
        ASSERT_TRUE( NearRotation( ToMathQuaternion( skeleton->getBone( "Tail1" )->getOrientation() ), SampleSourceClip( 3, 1.5f ).rotation, 1.0e-3f ) );

        // root motion: 2 m along +X per second, extracted by the player and applied to the node of the entity
        CAnimationClip* walk = GUCEF_NEW CAnimationClip();
        const TAnimationClipPtr walkPtr( ShareConst( walk ) );
        walk->GetInfo().name = "walk";
        walk->GetInfo().duration = 1.0f;
        walk->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
        CRotationTrack still;
        ASSERT_TRUE( still.SetConstant( MATH::TFloat32Quaternion() ) && walk->AddRotationTrack( "Tail1", still ) );
        Float32 xz[ 22 ];
        Float32 y[ 11 ];
        Float32 yaw[ 11 ];
        for ( UInt32 f=0; f<11; ++f )
        {
            xz[ 2 * f ] = 0.2f * (Float32) f;
            xz[ 2 * f + 1 ] = 0.0f;
            y[ f ] = 0.0f;
            yaw[ f ] = 0.0f;
        }
        ASSERT_TRUE( walk->GetRootMotion().Set( 10.0f, 11, xz, y, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) );
        CClipBinding* walkBinding = GUCEF_NEW CClipBinding();
        const TClipBindingPtr walkBindingPtr( ShareConst( walkBinding ) );
        ASSERT_TRUE( walkBinding->Bind( walkPtr, definition ) );
        CAnimationPlayer walker;
        ASSERT_TRUE( walker.Bind( walkBindingPtr ) );
        walker.SetLoopMode( ANIMATIONLOOPMODE_LOOP );
        walker.SetRootMotionMode( ROOTMOTIONMODE_EXTRACT );
        animated.SetPlayer( &walker );
        animated.SetApplyRootMotion( true );
        ASSERT_TRUE( animated.Update( 0.5f ) );
        ASSERT_TRUE( node->getPosition().positionEquals( Ogre::Vector3( 1.0f, 0.0f, 0.0f ), 1.0e-3f ) );
        // in the frame of the node: turned a quarter about +Y, +X of the clip is -Z of the world
        node->yaw( Ogre::Degree( 90 ) );
        ASSERT_TRUE( animated.Update( 0.25f ) );
        ASSERT_TRUE( node->getPosition().positionEquals( Ogre::Vector3( 1.0f, 0.0f, -0.5f ), 1.0e-3f ) );

        // once warm, an update allocates nothing
        StartCountingAllocations();
        for ( UInt32 i=0; i<8; ++i )
            animated.Update( 1.0f / 60.0f );
        const UInt32 allocations = StopCountingAllocations();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AnimatedEntity test: " << allocations << " allocations in 8 warm updates" );
        ASSERT_TRUE( 0 == allocations );

        animated.Unbind();
        ASSERT_FALSE( animated.IsBound() || skeleton->hasManualBones() );
        ASSERT_FALSE( animated.Update( 0.1f ) );

        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( CreatureGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimatedEntity test: " << e.getDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimatedEntity: the bones that the skeleton definition removes at the LOD of the entity are not driven, the LOD offset of the cooked mesh shifts the LOD" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* entity = sceneManager->createEntity( "creatureLod", CreatureMeshName, CreatureGroup );
        Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( entity );
        ASSERT_TRUE( entity->hasSkeleton() );

        // the definition removes Tail1 and Tail2 at the LOD 1 of the source
        CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
        TSkeletonDefinitionPtr definition( ShareConst( imported ) );
        ASSERT_TRUE( COgreSkeletonImporter::Import( *entity->getMesh()->getSkeleton(), *imported ) );
        CSkeletonDefinition::TUInt32Vector removed;
        removed.push_back( 3 );
        removed.push_back( 4 );
        ASSERT_TRUE( imported->SetLodRemovedBones( 1, removed ) );
        CAnimationClip* clip = GUCEF_NEW CAnimationClip();
        const TAnimationClipPtr clipPtr( ShareConst( clip ) );
        TRotationBlendMode mode = ROTATIONBLENDMODE_NLERP;
        COgreClipImporter::SImportInfo info;
        ASSERT_TRUE( COgreClipImporter::Import( *entity->getMesh()->getSkeleton()->getAnimation( CreatureClipName ), *entity->getMesh()->getSkeleton(), *clip, imported, &info ) );
        mode = info.rotationBlendMode;
        CClipBinding* clipBinding = GUCEF_NEW CClipBinding();
        const TClipBindingPtr binding( ShareConst( clipBinding ) );
        ASSERT_TRUE( clipBinding->Bind( clipPtr, definition ) );

        COgreAnimatedEntity animated;
        ASSERT_TRUE( animated.Bind( entity, definition ) );
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( binding ) );
        player.SetLoopMode( ANIMATIONLOOPMODE_LOOP );
        player.SetRotationBlendMode( mode );
        animated.SetPlayer( &player );
        Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        const Ogre::Bone* tail1 = skeleton->getBone( "Tail1" );

        // the mesh shows the LOD 0 of the source: Tail1 follows the clip
        ASSERT_TRUE( 0 == animated.GetLodOffset() && 0 == entity->getCurrentLodIndex() );
        ASSERT_TRUE( animated.Update( 1.0f ) );
        ASSERT_TRUE( 0 == animated.GetApplier().GetHeldBoneCount() );
        ASSERT_FALSE( tail1->getOrientation().equals( tail1->getInitialOrientation(), Ogre::Radian( 1.0e-3f ) ) );

        // the mesh holds the LODs of the source from the LOD 1: its level 0 is the LOD 1 and does not evaluate Tail1 and Tail2
        animated.SetLodOffset( 1 );
        ASSERT_TRUE( 1 == animated.GetLodOffset() );
        ASSERT_TRUE( animated.Update( 0.25f ) );
        ASSERT_TRUE( 2 == animated.GetApplier().GetHeldBoneCount() );
        ASSERT_TRUE( tail1->getOrientation().equals( tail1->getInitialOrientation(), Ogre::Radian( 1.0e-4f ) ) );
        ASSERT_TRUE( skeleton->getBone( "Tail2" )->getOrientation().equals( skeleton->getBone( "Tail2" )->getInitialOrientation(), Ogre::Radian( 1.0e-4f ) ) );

        // a level without a list of bones evaluates every bone
        animated.SetLodOffset( 5 );
        ASSERT_TRUE( animated.Update( 0.25f ) );
        ASSERT_TRUE( 0 == animated.GetApplier().GetHeldBoneCount() );

        // once warm, an update at a LOD allocates nothing
        animated.SetLodOffset( 1 );
        animated.Update( 0.01f );
        StartCountingAllocations();
        for ( UInt32 i=0; i<8; ++i )
            animated.Update( 1.0f / 60.0f );
        const UInt32 allocations = StopCountingAllocations();
        ASSERT_TRUE( 0 == allocations );

        animated.Unbind();
        sceneManager->destroyEntity( entity );
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( CreatureGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimatedEntity LOD test: " << e.getDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
