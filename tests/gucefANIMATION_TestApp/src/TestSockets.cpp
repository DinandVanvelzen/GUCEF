/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestAnimationSupport.h"

#include "TestRigSupport.h"

#include "TestSockets.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b )
{
    return fabsf( a - b ) < 1e-4f;
}

/*-------------------------------------------------------------------------*/

static bool
SameTransform( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b )
{
    return Near( a.position.x, b.position.x ) && Near( a.position.y, b.position.y ) && Near( a.position.z, b.position.z ) &&
           Near( a.rotation.x, b.rotation.x ) && Near( a.rotation.y, b.rotation.y ) && Near( a.rotation.z, b.rotation.z ) && Near( a.rotation.w, b.rotation.w ) &&
           Near( a.scale.x, b.scale.x ) && Near( a.scale.y, b.scale.y ) && Near( a.scale.z, b.scale.z );
}

/*-------------------------------------------------------------------------*/

static bool
SameSets( const CSocketSet& a, const CSocketSet& b )
{
    if ( !( a.id == b.id ) || !( a.profileId == b.profileId ) || a.sockets.size() != b.sockets.size() )
        return false;
    for ( size_t i=0; i<a.sockets.size(); ++i )
    {
        const CSocketSet::SSocket& x = a.sockets[ i ];
        const CSocketSet::SSocket& y = b.sockets[ i ];
        if ( !( x.name == y.name ) || !( x.bone == y.bone ) || !( x.role == y.role ) || !( x.profileId == y.profileId ) ||
             x.scaleByBounds != y.scaleByBounds || !SameTransform( x.offset, y.offset ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CSocketSet::SSocket
MakeSocket( const char* name, const char* bone, const char* role, Float32 y = 0.0f )
{
    CSocketSet::SSocket socket;
    socket.name = name;
    socket.bone = bone;
    socket.role = role;
    socket.offset.position.y = y;
    return socket;
}

/*-------------------------------------------------------------------------*/

static CSocketSet
MakeSample( void )
{
    CSocketSet set;
    set.id = "sample";
    set.profileId = "humanoid";
    CSocketSet::SSocket hand = MakeSocket( "hand_r", "", "RightHand", 0.08f );
    hand.offset.rotation.z = 0.70710678f;
    hand.offset.rotation.w = 0.70710678f;
    hand.offset.scale.x = 2.0f;
    set.SetSocket( hand );
    CSocketSet::SSocket muzzle = MakeSocket( "muzzle", "barrel_tip", "" );
    muzzle.scaleByBounds = true;
    muzzle.offset.position.z = 0.5f;
    set.SetSocket( muzzle );
    set.SetSocket( MakeSocket( "feet", "", "" ) );
    CSocketSet::SSocket other = MakeSocket( "other", "", "Head" );
    other.profileId = "quadruped";
    set.SetSocket( other );
    return set;
}

/*-------------------------------------------------------------------------*/

/** A skeleton of Hips (root, at 1 up), Spine (0.5 up of Hips, turned 90 degrees about Z), Head (0.5 up of Spine) */
static bool
BuildSkeleton( CSkeletonDefinition& skeleton )
{
    CSkeletonDefinitionBuilder builder;
    MATH::TFloat32Transform3D hips;
    hips.position.y = 1.0f;
    builder.AddBone( "Hips", -1, hips );
    MATH::TFloat32Transform3D spine;
    spine.position.y = 0.5f;
    spine.rotation.z = 0.70710678f;
    spine.rotation.w = 0.70710678f;
    builder.AddBone( "Spine", 0, spine );
    MATH::TFloat32Transform3D head;
    head.position.y = 0.5f;
    builder.AddBone( "Head", 1, head );
    return builder.Build( skeleton );
}

/*-------------------------------------------------------------------------*/

static void
BuildMapping( const CSkeletonDefinition& skeleton, CRigMapping& mapping )
{
    mapping.SetSkeleton( skeleton );
    CRigMapping::SBinding& binding = mapping.GetOrAddBinding( "humanoid" );
    binding.roles[ "Hips" ] = "Hips";
    binding.roles[ "Chest" ] = "Spine";
    binding.roles[ "Head" ] = "Head";
}

/*-------------------------------------------------------------------------*/

static bool
WriteAndRead( const CSocketSet& in, CSocketSet& out )
{
    const CAnimationJsonCodec codec;
    CORE::CDynamicBuffer data;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( !codec.WriteSocketSet( in, access ) )
            return false;
    }
    CORE::CDynamicBufferAccess access( data );
    return codec.ReadSocketSet( access, out );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSocketSetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SocketSet: SetSocket replaces by name, RemoveSocket and FindSocket" )
    try
    {
        CSocketSet set;
        set.SetSocket( MakeSocket( "a", "bone", "", 1.0f ) );
        set.SetSocket( MakeSocket( "b", "", "Head" ) );
        set.SetSocket( MakeSocket( "a", "", "Chest", 2.0f ) );
        ASSERT_TRUE( 2 == set.sockets.size() );
        ASSERT_TRUE( GUCEF_NULL != set.FindSocket( "a" ) && set.FindSocket( "a" )->role == "Chest" && set.FindSocket( "a" )->bone.IsNULLOrEmpty() );
        ASSERT_TRUE( GUCEF_NULL == set.FindSocket( "zz" ) );
        ASSERT_TRUE( set.RemoveSocket( "a" ) && !set.RemoveSocket( "a" ) );
        ASSERT_TRUE( 1 == set.sockets.size() && set.sockets[ 0 ].name == "b" );
        CORE::CString problem;
        ASSERT_TRUE( set.Validate( problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketSet: The DataNode form round trips, with only non-default members written" )
    try
    {
        const CSocketSet set = MakeSample();
        const CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode tree;
        ASSERT_TRUE( set.Serialize( tree, settings ) );
        CSocketSet read;
        ASSERT_TRUE( read.Deserialize( tree, settings ) );
        ASSERT_TRUE( SameSets( set, read ) );

        const CORE::CDataNode* socketsNode = tree.FindChild( "sockets" );
        ASSERT_TRUE( GUCEF_NULL != socketsNode );
        // the socket "feet": no offset, no bone, no role
        const CORE::CDataNode* feet = GUCEF_NULL;
        for ( CORE::CDataNode::const_iterator i = socketsNode->ConstBegin(); i != socketsNode->ConstEnd(); ++i )
            if ( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString( "", true ) == "feet" )
                feet = *i;
        ASSERT_TRUE( GUCEF_NULL != feet );
        ASSERT_TRUE( GUCEF_NULL == feet->FindChild( "offset" ) && GUCEF_NULL == feet->FindChild( "bone" ) && GUCEF_NULL == feet->FindChild( "role" ) );
        ASSERT_TRUE( feet->GetAttributeValueOrChildValueByName( "scaleByBounds" ).IsNULLOrEmpty() );

        CSocketSet clone;
        CORE::CICloneable* cloned = set.Clone();
        ASSERT_TRUE( GUCEF_NULL != cloned );
        clone = *static_cast< CSocketSet* >( cloned );
        GUCEF_DELETE cloned;
        ASSERT_TRUE( SameSets( set, clone ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketSet: The JSON form round trips" )
    try
    {
        if ( !LoadJsonCodecForTests() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestSockets: The JSON data store codec is not available, skipping" );
        }
        else
        {
            const CSocketSet set = MakeSample();
            CSocketSet read;
            ASSERT_TRUE( WriteAndRead( set, read ) );
            ASSERT_TRUE( SameSets( set, read ) );

            CSocketSet humanoid;
            CSocketSet::CreateHumanoidDefaults( humanoid );
            CSocketSet readHumanoid;
            ASSERT_TRUE( WriteAndRead( humanoid, readHumanoid ) );
            ASSERT_TRUE( SameSets( humanoid, readHumanoid ) );

            // a hand written document where the offset holds only a position
            const char* const text = "{ \"format\": \"gucsockets\", \"version\": 1, \"id\": \"t\","
                                     "  \"sockets\": [ { \"name\": \"a\", \"bone\": \"Hips\", \"offset\": { \"position\": { \"x\": 1, \"y\": 2, \"z\": 3 } } } ] }";
            CORE::CDataNode tree;
            ASSERT_TRUE( ParseJsonText( text, tree ) );
            CSocketSet tolerant;
            ASSERT_TRUE( tolerant.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 1 == tolerant.sockets.size() );
            const MATH::TFloat32Transform3D& offset = tolerant.sockets[ 0 ].offset;
            ASSERT_TRUE( Near( 1.0f, offset.position.x ) && Near( 2.0f, offset.position.y ) && Near( 3.0f, offset.position.z ) );
            ASSERT_TRUE( offset.rotation == MATH::TFloat32Quaternion() && offset.scale == MATH::TFloat32Vector3D::One() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketSet: A DataNode with only a position in the offset is read, an invalid member is not" )
    try
    {
        const CORE::CDataNodeSerializableSettings settings;
        CSocketSet set;
        set.id = "t";
        set.SetSocket( MakeSocket( "a", "Hips", "", 0.0f ) );
        set.sockets[ 0 ].offset.position.x = 4.0f;
        set.sockets[ 0 ].offset.rotation.z = 0.70710678f;
        set.sockets[ 0 ].offset.rotation.w = 0.70710678f;
        CORE::CDataNode tree;
        ASSERT_TRUE( set.Serialize( tree, settings ) );

        // remove the rotation and scale children of the offset
        CORE::CDataNode* offsetNode = const_cast< CORE::CDataNode* >( tree.FindChild( "sockets" )->FindChild( "socket" )->FindChild( "offset" ) );
        ASSERT_TRUE( GUCEF_NULL != offsetNode );
        offsetNode->DelChild( "rotation" );
        offsetNode->DelChild( "scale" );
        CSocketSet read;
        ASSERT_TRUE( read.Deserialize( tree, settings ) );
        ASSERT_TRUE( Near( 4.0f, read.sockets[ 0 ].offset.position.x ) );
        ASSERT_TRUE( read.sockets[ 0 ].offset.rotation == MATH::TFloat32Quaternion() && read.sockets[ 0 ].offset.scale == MATH::TFloat32Vector3D::One() );

        // a present but invalid position
        CORE::CDataNode* positionNode = const_cast< CORE::CDataNode* >( offsetNode->FindChild( "position" ) );
        ASSERT_TRUE( GUCEF_NULL != positionNode );
        positionNode->DelChild( "x" );
        positionNode->DelAttribute( "x" );
        positionNode->SetAttribute( "y", CORE::CString( "abc" ) );
        CSocketSet before = MakeSample();
        const CSocketSet copy = before;
        ASSERT_FALSE( before.Deserialize( tree, settings ) );
        ASSERT_TRUE( SameSets( copy, before ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketSet: Invalid documents are rejected and leave the set unchanged" )
    try
    {
        const CORE::CDataNodeSerializableSettings settings;
        CSocketSet set = MakeSample();
        const CSocketSet copy = set;

        CSocketSet good;
        good.id = "g";
        good.SetSocket( MakeSocket( "a", "Hips", "" ) );
        good.SetSocket( MakeSocket( "b", "Head", "" ) );
        CORE::CDataNode goodTree;
        ASSERT_TRUE( good.Serialize( goodTree, settings ) );

        {   // wrong format
            CORE::CDataNode tree( goodTree );
            tree.SetAttribute( "format", CORE::CString( "bonemask" ) );
            ASSERT_FALSE( set.Deserialize( tree, settings ) );
            ASSERT_TRUE( SameSets( copy, set ) );
        }
        {   // a version that does not exist
            CORE::CDataNode tree( goodTree );
            tree.SetAttribute( "version", (UInt32) 99 );
            ASSERT_FALSE( set.Deserialize( tree, settings ) );
            ASSERT_TRUE( SameSets( copy, set ) );
        }
        {   // duplicate names
            CORE::CDataNode tree( goodTree );
            CORE::CDataNode::const_iterator it = tree.FindChild( "sockets" )->ConstBegin();
            ++it;
            CORE::CDataNode* second = const_cast< CORE::CDataNode* >( *it );
            ASSERT_TRUE( GUCEF_NULL != second );
            second->SetAttribute( "name", CORE::CString( "a" ) );
            ASSERT_FALSE( set.Deserialize( tree, settings ) );
            ASSERT_TRUE( SameSets( copy, set ) );
        }
        {   // bone and role
            CORE::CDataNode tree( goodTree );
            CORE::CDataNode* first = const_cast< CORE::CDataNode* >( *tree.FindChild( "sockets" )->ConstBegin() );
            first->SetAttribute( "role", CORE::CString( "Head" ) );
            ASSERT_FALSE( set.Deserialize( tree, settings ) );
            ASSERT_TRUE( SameSets( copy, set ) );
        }

        CSocketSet invalid;
        invalid.SetSocket( MakeSocket( "x", "Hips", "Head" ) );
        CORE::CString problem;
        ASSERT_FALSE( invalid.Validate( problem ) );
        CORE::CDataNode tree;
        ASSERT_FALSE( invalid.Serialize( tree, settings ) );
        CSocketSet noName;
        noName.sockets.push_back( MakeSocket( "", "Hips", "" ) );
        ASSERT_FALSE( noName.Validate( problem ) );
        CSocketSet duplicate;
        duplicate.sockets.push_back( MakeSocket( "x", "Hips", "" ) );
        duplicate.sockets.push_back( MakeSocket( "x", "Head", "" ) );
        ASSERT_FALSE( duplicate.Validate( problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketSet: Resolve by bone, by role, origin sockets, scaleByBounds and missing targets" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildSkeleton( skeleton ) );
        CRigMapping mapping;
        BuildMapping( skeleton, mapping );

        CSocketSet set;
        set.profileId = "humanoid";
        set.SetSocket( MakeSocket( "byBone", "Head", "", 0.1f ) );
        set.SetSocket( MakeSocket( "byRole", "", "Chest", 0.2f ) );
        set.SetSocket( MakeSocket( "origin", "", "", 0.3f ) );
        CSocketSet::SSocket scaled = MakeSocket( "scaled", "", "Head", 1.0f );
        scaled.scaleByBounds = true;
        set.SetSocket( scaled );

        CSocketSet::TResolvedSocketVector resolved;
        CORE::CString problems;
        ASSERT_TRUE( set.Resolve( skeleton, &mapping, 2.0f, resolved, &problems ) );
        ASSERT_TRUE( problems.IsNULLOrEmpty() );
        ASSERT_TRUE( 4 == resolved.size() );
        ASSERT_TRUE( 2 == resolved[ 0 ].boneIndex && resolved[ 0 ].name == "byBone" && Near( 0.1f, resolved[ 0 ].offset.position.y ) );
        ASSERT_TRUE( 1 == resolved[ 1 ].boneIndex );
        ASSERT_TRUE( -1 == resolved[ 2 ].boneIndex && Near( 0.3f, resolved[ 2 ].offset.position.y ) );
        ASSERT_TRUE( 2 == resolved[ 3 ].boneIndex && Near( 2.0f, resolved[ 3 ].offset.position.y ) );

        // the profile of a socket overrides the one of the set
        CSocketSet::SSocket wrongProfile = MakeSocket( "wrong", "", "Head" );
        wrongProfile.profileId = "quadruped";
        CSocketSet bad;
        bad.profileId = "humanoid";
        bad.SetSocket( MakeSocket( "missingBone", "NoSuchBone", "" ) );
        bad.SetSocket( MakeSocket( "missingRole", "", "LeftHand" ) );
        bad.SetSocket( wrongProfile );
        bad.SetSocket( MakeSocket( "fine", "Hips", "" ) );
        ASSERT_FALSE( bad.Resolve( skeleton, &mapping, 1.0f, resolved, &problems ) );
        ASSERT_TRUE( 1 == resolved.size() && resolved[ 0 ].name == "fine" && 0 == resolved[ 0 ].boneIndex );
        ASSERT_TRUE( problems.HasSubstr( "socket 'missingBone':" ) >= 0 && problems.HasSubstr( "socket 'missingRole':" ) >= 0 && problems.HasSubstr( "socket 'wrong':" ) >= 0 );
        ASSERT_TRUE( problems.HasSubstr( "socket 'fine'" ) < 0 );

        // roles without a mapping
        ASSERT_FALSE( set.Resolve( skeleton, GUCEF_NULL, 1.0f, resolved, GUCEF_NULL ) );
        ASSERT_TRUE( 2 == resolved.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketSet: GetModelTransform combines the model transform of the bone with the offset" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildSkeleton( skeleton ) );
        CRigMapping mapping;
        BuildMapping( skeleton, mapping );

        CPose local;
        skeleton.GetBindPose( local );
        CModelSpacePose model( skeleton.GetBoneCount() );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, local, model ) );

        CSocketSet set;
        set.profileId = "humanoid";
        set.SetSocket( MakeSocket( "head", "", "Head", 0.25f ) );
        set.SetSocket( MakeSocket( "origin", "", "", 0.5f ) );
        CSocketSet::TResolvedSocketVector resolved;
        ASSERT_TRUE( set.Resolve( skeleton, &mapping, 1.0f, resolved ) );
        ASSERT_TRUE( 2 == resolved.size() );

        const MATH::TFloat32Transform3D expected = MATH::TFloat32Transform3D::Combine( model.GetTransform( 2 ), resolved[ 0 ].offset );
        const MATH::TFloat32Transform3D actual = CSocketSet::GetModelTransform( model, resolved[ 0 ] );
        ASSERT_TRUE( SameTransform( expected, actual ) );
        // Hips at y 1, Spine 0.5 up turned 90 degrees about Z, Head 0.5 up in the frame of the Spine (toward -X), offset 0.25 along the same frame
        ASSERT_TRUE( Near( -0.75f, actual.position.x ) && Near( 1.5f, actual.position.y ) && Near( 0.0f, actual.position.z ) );

        ASSERT_TRUE( SameTransform( resolved[ 1 ].offset, CSocketSet::GetModelTransform( model, resolved[ 1 ] ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SocketSet: The humanoid defaults validate, round trip and resolve on a humanoid rig" )
    try
    {
        CSocketSet set;
        CSocketSet::CreateHumanoidDefaults( set );
        CORE::CString problem;
        ASSERT_TRUE( set.Validate( problem ) );
        ASSERT_TRUE( set.profileId == "humanoid" && set.id == "humanoid.default" && 7 == set.sockets.size() );
        ASSERT_TRUE( GUCEF_NULL != set.FindSocket( CSocketSet::HandLeft ) && set.FindSocket( CSocketSet::HandLeft )->role == "LeftHand" );
        ASSERT_TRUE( Near( 0.08f, set.FindSocket( CSocketSet::HandRight )->offset.position.y ) );
        ASSERT_TRUE( Near( 0.35f, set.FindSocket( CSocketSet::Overhead )->offset.position.y ) && set.FindSocket( CSocketSet::Overhead )->role == "Head" );
        ASSERT_TRUE( set.FindSocket( CSocketSet::Feet )->IsOnOrigin() );

        const CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode tree;
        ASSERT_TRUE( set.Serialize( tree, settings ) );
        CSocketSet read;
        ASSERT_TRUE( read.Deserialize( tree, settings ) );
        ASSERT_TRUE( SameSets( set, read ) );

        CTestRig rig;
        STestBodyOptions options;
        options.generic = false;
        TTestRoleMap expected;
        AddTestBody( rig, options, expected );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMapping mapping;
        mapping.SetSkeleton( skeleton );
        CRigMapping::SBinding& binding = mapping.GetOrAddBinding( "humanoid" );
        for ( TTestRoleMap::const_iterator i = expected.begin(); i != expected.end(); ++i )
            if ( (*i).first.HasSubstr( "#" ) < 0 )
                binding.roles[ (*i).first ] = (*i).second;

        CSocketSet::TResolvedSocketVector resolved;
        CORE::CString problems;
        ASSERT_TRUE( set.Resolve( skeleton, &mapping, 1.0f, resolved, &problems ) );
        ASSERT_TRUE( 7 == resolved.size() );
        ASSERT_TRUE( resolved[ 0 ].boneIndex >= 0 && resolved[ 1 ].boneIndex >= 0 && resolved[ 0 ].boneIndex != resolved[ 1 ].boneIndex );
        ASSERT_TRUE( resolved[ 2 ].boneIndex == resolved[ 3 ].boneIndex );
        ASSERT_TRUE( -1 == resolved[ 6 ].boneIndex );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
