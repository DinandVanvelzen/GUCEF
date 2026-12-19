/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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
#include <limits>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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
#include "TestSkeletonDefinition.h"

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

static MATH::TFloat32Transform3D
MakeBind( Float32 x, Float32 y, Float32 z, Float32 angleAboutZ = 0.0f, Float32 scale = 1.0f )
{
    MATH::TFloat32Transform3D bind;
    bind.position = MATH::TFloat32Vector3D( x, y, z );
    bind.rotation = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, sinf( angleAboutZ * 0.5f ), cosf( angleAboutZ * 0.5f ) );
    bind.scale = MATH::TFloat32Vector3D( scale, scale, scale );
    return bind;
}

/*-------------------------------------------------------------------------*/

/** hips(0) - spine(1) - head(2), hips - leg(3), and a second root prop(4) with its child tip(5) */
static void
FillCharacter( CSkeletonDefinitionBuilder& builder )
{
    builder.SetId( "test/character" );
    builder.AddBone( "hips", -1, MakeBind( 0.0f, 1.0f, 0.0f ) );
    builder.AddBone( "spine", 0, MakeBind( 0.0f, 0.2f, 0.0f, 0.3f ) );
    builder.AddBone( "head", 1, MakeBind( 0.0f, 0.5f, 0.0f, -0.2f ) );
    builder.AddBone( "leg", 0, MakeBind( 0.1f, -0.4f, 0.0f, 3.0f ) );
    builder.AddBone( "prop", -1, MakeBind( 1.0f, 0.0f, 0.0f, 0.0f, 2.0f ) );
    builder.AddBone( "tip", 4, MakeBind( 0.0f, 0.1f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

static bool
SameSkeleton( const CSkeletonDefinition& a, const CSkeletonDefinition& b )
{
    if ( a.GetBoneCount() != b.GetBoneCount() || !( a.GetId() == b.GetId() ) || a.GetContentHash() != b.GetContentHash() )
        return false;
    for ( UInt32 i=0; i<a.GetBoneCount(); ++i )
    {
        const CSkeletonDefinition::SBone& x = a.GetBone( i );
        const CSkeletonDefinition::SBone& y = b.GetBone( i );
        if ( !( x.name == y.name ) || x.parent != y.parent || !( x.roleHint == y.roleHint ) ||
             !( x.bindLocal.position == y.bindLocal.position ) || !( x.bindLocal.rotation == y.bindLocal.rotation ) ||
             !( x.bindLocal.scale == y.bindLocal.scale ) || !( x.inverseBind == y.inverseBind ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static UInt64
HashOfSingleBone( const CORE::CString& name, const MATH::TFloat32Transform3D& bind )
{
    CSkeletonDefinitionBuilder builder;
    builder.AddBone( name, -1, bind );
    CSkeletonDefinition skeleton;
    return builder.Build( skeleton ) ? skeleton.GetContentHash() : 0;
}

/*-------------------------------------------------------------------------*/

/** A character with a role hint and an inverse bind matrix of its own */
static bool
BuildDecoratedCharacter( CSkeletonDefinition& skeleton )
{
    CSkeletonDefinitionBuilder builder;
    FillCharacter( builder );
    builder.SetRoleHint( 0, "Hips" );
    MATH::TFloat32Matrix4D inverseBind = MATH::TFloat32Matrix4D::Identity();
    inverseBind( 0, 3 ) = 0.123456789f;
    builder.SetInverseBind( 2, inverseBind );
    return builder.Build( skeleton );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSkeletonDefinitionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: An empty definition has no bones" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( 0 == skeleton.GetBoneCount() );
        ASSERT_TRUE( GUCEF_NULL == skeleton.GetParentArray() );
        ASSERT_TRUE( -1 == skeleton.FindBone( "hips" ) );
        CSkeletonDefinitionBuilder builder;
        CSkeletonDefinition built;
        ASSERT_TRUE( builder.Build( built ) );
        ASSERT_TRUE( built.GetContentHash() == skeleton.GetContentHash() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Parent-first input keeps its order, several roots are allowed" )
    try
    {
        CSkeletonDefinitionBuilder builder;
        FillCharacter( builder );
        CSkeletonDefinition skeleton;
        CSkeletonDefinitionBuilder::TUInt32Vector oldToNew;
        CSkeletonDefinitionBuilder::SBuildReport report;
        ASSERT_TRUE( builder.Build( skeleton, oldToNew, &report ) );
        ASSERT_FALSE( report.reordered );
        ASSERT_TRUE( 6 == skeleton.GetBoneCount() );
        ASSERT_TRUE( 6 == oldToNew.size() && 6 == report.newToOld.size() );
        for ( UInt32 i=0; i<6; ++i )
        {
            ASSERT_TRUE( i == oldToNew[ i ] );
            ASSERT_TRUE( skeleton.GetParentArray()[ i ] == skeleton.GetBone( i ).parent );
            ASSERT_TRUE( skeleton.GetBone( i ).parent < static_cast< Int32 >( i ) );
        }
        ASSERT_TRUE( -1 == skeleton.GetBone( 0 ).parent && -1 == skeleton.GetBone( 4 ).parent );
        ASSERT_TRUE( 3 == skeleton.FindBone( "leg" ) );
        ASSERT_TRUE( -1 == skeleton.FindBone( "tail" ) );
        ASSERT_TRUE( CORE::CString( "test/character" ) == skeleton.GetId() );

        CSkeletonDefinition::TUInt32Vector subtree;
        skeleton.GetSubtree( 0, subtree );
        ASSERT_TRUE( 4 == subtree.size() && 0 == subtree[ 0 ] && 1 == subtree[ 1 ] && 2 == subtree[ 2 ] && 3 == subtree[ 3 ] );
        skeleton.GetSubtree( 1, subtree );
        ASSERT_TRUE( 2 == subtree.size() && 1 == subtree[ 0 ] && 2 == subtree[ 1 ] );
        skeleton.GetSubtree( 4, subtree );
        ASSERT_TRUE( 2 == subtree.size() && 4 == subtree[ 0 ] && 5 == subtree[ 1 ] );
        skeleton.GetSubtree( 6, subtree );
        ASSERT_TRUE( subtree.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Bones in any order are reordered parent-first and the permutation is returned" )
    try
    {
        // children before their parents, non-ASCII name included
        const char* const names[ 6 ] = { "head", "tip", "spine", "hips", "prop", "b\xC3\xA9n" };
        const Int32 parents[ 6 ] = { 2, 4, 3, -1, -1, 3 };
        CSkeletonDefinitionBuilder::TStringVector nameVector;
        CSkeletonDefinitionBuilder::TInt32Vector parentVector;
        CSkeletonDefinitionBuilder::TTransformVector bindVector;
        for ( UInt32 i=0; i<6; ++i )
        {
            nameVector.push_back( names[ i ] );
            parentVector.push_back( parents[ i ] );
            bindVector.push_back( MakeBind( static_cast< Float32 >( i ), 0.0f, 0.0f ) );
        }
        CSkeletonDefinitionBuilder builder;
        ASSERT_TRUE( builder.SetBones( nameVector, parentVector, bindVector ) );
        CSkeletonDefinition skeleton;
        CSkeletonDefinitionBuilder::TUInt32Vector oldToNew;
        CSkeletonDefinitionBuilder::SBuildReport report;
        ASSERT_TRUE( builder.Build( skeleton, oldToNew, &report ) );
        ASSERT_TRUE( report.reordered );
        ASSERT_TRUE( 6 == skeleton.GetBoneCount() && 6 == oldToNew.size() );
        for ( UInt32 i=0; i<6; ++i )
        {
            const UInt32 index = oldToNew[ i ];
            ASSERT_TRUE( index < 6 );
            ASSERT_TRUE( i == report.newToOld[ index ] );
            const CSkeletonDefinition::SBone& bone = skeleton.GetBone( index );
            ASSERT_TRUE( bone.name == nameVector[ i ] );
            ASSERT_TRUE( bone.bindLocal.position.x == static_cast< Float32 >( i ) );
            ASSERT_TRUE( bone.parent == ( parents[ i ] < 0 ? -1 : static_cast< Int32 >( oldToNew[ parents[ i ] ] ) ) );
            ASSERT_TRUE( bone.parent < static_cast< Int32 >( index ) );
            ASSERT_TRUE( static_cast< Int32 >( index ) == skeleton.FindBone( nameVector[ i ] ) );
        }
        // depth-first from the roots in input order: hips spine head b(en) prop tip
        const UInt32 expected[ 6 ] = { 3, 2, 0, 5, 4, 1 };
        for ( UInt32 i=0; i<6; ++i )
            ASSERT_TRUE( expected[ i ] == report.newToOld[ i ] );

        parentVector.pop_back();
        ASSERT_FALSE( builder.SetBones( nameVector, parentVector, bindVector ) );
        ASSERT_TRUE( 6 == builder.GetBoneCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Invalid input is refused and leaves the output unchanged" )
    try
    {
        CSkeletonDefinitionBuilder good;
        FillCharacter( good );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( good.Build( skeleton ) );
        const UInt64 hash = skeleton.GetContentHash();

        for ( UInt32 variant=0; variant<8; ++variant )
        {
            CSkeletonDefinitionBuilder builder;
            MATH::TFloat32Transform3D bind;
            builder.AddBone( "root", -1, bind );
            switch ( variant )
            {
                case 0: builder.AddBone( "root", 0, bind ); break;
                case 1: builder.AddBone( "", 0, bind ); break;
                case 2: builder.AddBone( "a", 7, bind ); break;
                case 3: builder.AddBone( "a", -2, bind ); break;
                case 4: builder.AddBone( "a", 1, bind ); break;
                case 5: builder.AddBone( "a", 2, bind ); builder.AddBone( "b", 1, bind ); builder.AddBone( "c", 2, bind ); break;
                case 6: bind.position.y = std::numeric_limits< Float32 >::quiet_NaN(); builder.AddBone( "a", 0, bind ); break;
                default: bind.rotation = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ); builder.AddBone( "a", 0, bind ); break;
            }
            CSkeletonDefinitionBuilder::TUInt32Vector oldToNew;
            CSkeletonDefinitionBuilder::SBuildReport report;
            ASSERT_FALSE( builder.Build( skeleton, oldToNew, &report ) );
            ASSERT_FALSE( report.error.IsNULLOrEmpty() );
            ASSERT_TRUE( oldToNew.empty() );
            ASSERT_TRUE( 6 == skeleton.GetBoneCount() && hash == skeleton.GetContentHash() );
        }

        // a rotation that is not of unit length is normalised
        CSkeletonDefinitionBuilder builder;
        MATH::TFloat32Transform3D bind;
        bind.rotation = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 3.0f );
        builder.AddBone( "root", -1, bind );
        ASSERT_TRUE( builder.Build( skeleton ) );
        ASSERT_TRUE( fabsf( skeleton.GetBone( 0 ).bindLocal.rotation.w - 1.0f ) < 1.0e-6f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: The content hash is stable and sensitive to names, parents and bind transforms" )
    try
    {
        CSkeletonDefinitionBuilder builder;
        FillCharacter( builder );
        CSkeletonDefinition first;
        CSkeletonDefinition second;
        ASSERT_TRUE( builder.Build( first ) );
        builder.SetId( "another/id" );
        builder.SetRoleHint( 1, "Spine" );
        ASSERT_TRUE( builder.Build( second ) );
        ASSERT_TRUE( first.GetContentHash() == second.GetContentHash() );

        const MATH::TFloat32Transform3D bind = MakeBind( 1.0f, 2.0f, 3.0f, 0.5f );
        const UInt64 hash = HashOfSingleBone( "a", bind );
        ASSERT_TRUE( 0 != hash );
        ASSERT_TRUE( hash == HashOfSingleBone( "a", bind ) );
        ASSERT_TRUE( hash != HashOfSingleBone( "b", bind ) );
        MATH::TFloat32Transform3D changed = bind;
        changed.position.z += 0.001f;
        ASSERT_TRUE( hash != HashOfSingleBone( "a", changed ) );
        changed = bind;
        changed.rotation = MakeBind( 0.0f, 0.0f, 0.0f, 0.6f ).rotation;
        ASSERT_TRUE( hash != HashOfSingleBone( "a", changed ) );
        changed = bind;
        changed.scale.y = 1.5f;
        ASSERT_TRUE( hash != HashOfSingleBone( "a", changed ) );
        ASSERT_TRUE( HashOfSingleBone( "a", MakeBind( 0.0f, 0.0f, 0.0f ) ) == HashOfSingleBone( "a", MakeBind( -0.0f, 0.0f, 0.0f ) ) );

        // the parent
        CSkeletonDefinitionBuilder chain;
        chain.AddBone( "a", -1, bind );
        chain.AddBone( "b", 0, bind );
        CSkeletonDefinitionBuilder roots;
        roots.AddBone( "a", -1, bind );
        roots.AddBone( "b", -1, bind );
        ASSERT_TRUE( chain.Build( first ) && roots.Build( second ) );
        ASSERT_TRUE( first.GetContentHash() != second.GetContentHash() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Inverse bind matrices are computed, supplied ones are kept and mismatches reported" )
    try
    {
        CSkeletonDefinitionBuilder builder;
        FillCharacter( builder );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( builder.Build( skeleton ) );
        GUCEF::vector< MATH::TFloat32Matrix4D > model;
        for ( UInt32 i=0; i<skeleton.GetBoneCount(); ++i )
        {
            const CSkeletonDefinition::SBone& bone = skeleton.GetBone( i );
            const MATH::TFloat32Matrix4D local = bone.bindLocal.ToMatrix();
            model.push_back( bone.parent < 0 ? local : model[ bone.parent ] * local );
            ASSERT_TRUE( ( model[ i ] * bone.inverseBind ).Equals( MATH::TFloat32Matrix4D::Identity(), 1.0e-5f, 1.0e-5f ) );
        }

        CSkeletonDefinitionBuilder::TUInt32Vector oldToNew;
        CSkeletonDefinitionBuilder::SBuildReport report;
        ASSERT_TRUE( builder.SetInverseBind( 2, skeleton.GetBone( 2 ).inverseBind ) );
        CSkeletonDefinition matching;
        ASSERT_TRUE( builder.Build( matching, oldToNew, &report ) );
        ASSERT_TRUE( report.inverseBindMismatches.empty() );

        MATH::TFloat32Matrix4D off = skeleton.GetBone( 2 ).inverseBind;
        off( 1, 3 ) += 0.25f;
        ASSERT_TRUE( builder.SetInverseBind( 2, off ) );
        ASSERT_TRUE( builder.Build( matching, oldToNew, &report ) );
        ASSERT_TRUE( 1 == report.inverseBindMismatches.size() && 2 == report.inverseBindMismatches[ 0 ] );
        ASSERT_TRUE( off == matching.GetBone( 2 ).inverseBind );
        ASSERT_FALSE( builder.SetInverseBind( 6, off ) );
        ASSERT_FALSE( builder.SetRoleHint( 6, "x" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Copies, clones and shared pointers carry the same data" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildDecoratedCharacter( skeleton ) );
        CSkeletonDefinition copy( skeleton );
        ASSERT_TRUE( SameSkeleton( skeleton, copy ) );
        CSkeletonDefinition assigned;
        assigned = skeleton;
        ASSERT_TRUE( SameSkeleton( skeleton, assigned ) );

        CORE::CTSharedPtr< CSkeletonDefinition, MT::CMutex > shared( static_cast< CSkeletonDefinition* >( skeleton.Clone() ) );
        TSkeletonDefinitionPtr immutable( shared );
        ASSERT_TRUE( !immutable.IsNULL() && SameSkeleton( skeleton, *immutable ) );
        ASSERT_TRUE( CORE::CString( "GUCEF::ANIMATION::CSkeletonDefinition" ) == immutable->GetClassTypeName() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: DataNode round trip" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildDecoratedCharacter( skeleton ) );
        CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode node( "skeleton", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( skeleton.Serialize( node, settings ) );
        CSkeletonDefinition back;
        ASSERT_TRUE( back.Deserialize( node, settings ) );
        ASSERT_TRUE( SameSkeleton( skeleton, back ) );

        node.SetAttribute( "version", static_cast< CORE::UInt32 >( CSkeletonDefinition::FormatVersion + 1 ) );
        CSkeletonDefinition untouched( skeleton );
        ASSERT_FALSE( untouched.Deserialize( node, settings ) );
        ASSERT_TRUE( SameSkeleton( skeleton, untouched ) );
        CORE::CDataNode empty( "skeleton", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( untouched.Deserialize( empty, settings ) );
        ASSERT_TRUE( SameSkeleton( skeleton, untouched ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: JSON round trip through the codec" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        ASSERT_TRUE( CAnimationJsonCodec::IsAvailable() );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildDecoratedCharacter( skeleton ) );

        CAnimationJsonCodec codec;
        CORE::CDynamicBuffer buffer;
        {
            CORE::CDynamicBufferAccess out( &buffer, false );
            ASSERT_TRUE( codec.WriteSkeleton( skeleton, out ) );
        }
        ASSERT_TRUE( buffer.GetDataSize() > 0 );
        CORE::CDynamicBufferAccess in( buffer );
        CSkeletonDefinition back;
        ASSERT_TRUE( codec.ReadSkeleton( in, back ) );
        ASSERT_TRUE( SameSkeleton( skeleton, back ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Hand written JSON with bones in any order, invalid data refused" )
    try
    {
        ASSERT_TRUE( LoadJsonCodecForTests() );
        const CORE::CString text(
            "{ \"format\": \"gucskel\", \"version\": 1, \"bones\": ["
            " { \"name\": \"child\", \"parent\": 1, \"position\": { \"x\": 0, \"y\": 0.5, \"z\": 0 },"
            "   \"rotation\": { \"x\": 0, \"y\": 0, \"z\": 0, \"w\": 1 }, \"scale\": { \"x\": 1, \"y\": 1, \"z\": 1 }, \"roleHint\": \"Spine\" },"
            " { \"name\": \"root\", \"parent\": -1, \"position\": { \"x\": 0, \"y\": 1, \"z\": 0 },"
            "   \"rotation\": { \"x\": 0, \"y\": 0, \"z\": 0, \"w\": 1 }, \"scale\": { \"x\": 1, \"y\": 1, \"z\": 1 } } ] }" );
        CORE::CDynamicBuffer buffer;
        buffer.CopyFrom( text.ByteSize() - 1, text.C_String() );
        CORE::CDynamicBufferAccess in( buffer );
        CAnimationJsonCodec codec;
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( codec.ReadSkeleton( in, skeleton ) );
        ASSERT_TRUE( 2 == skeleton.GetBoneCount() );
        ASSERT_TRUE( CORE::CString( "root" ) == skeleton.GetBone( 0 ).name );
        ASSERT_TRUE( 0 == skeleton.GetBone( 1 ).parent );
        ASSERT_TRUE( CORE::CString( "Spine" ) == skeleton.GetBone( 1 ).roleHint );
        // computed from the bind pose: the child sits 1.5 above the origin
        ASSERT_TRUE( fabsf( skeleton.GetBone( 1 ).inverseBind( 1, 3 ) + 1.5f ) < 1.0e-6f );

        const char* const invalid[ 3 ] = { "{ \"format\": \"gucskel\", \"version\": 1 }",
                                           "{ \"format\": \"gucskel\", \"version\": 1, \"bones\": [ { \"name\": \"a\", \"parent\": -1 } ] }",
                                           "{ \"format\": \"something\", \"version\": 1, \"bones\": [] }" };
        for ( UInt32 i=0; i<3; ++i )
        {
            const CORE::CString badText( invalid[ i ] );
            CORE::CDynamicBuffer badBuffer;
            badBuffer.CopyFrom( badText.ByteSize() - 1, badText.C_String() );
            CORE::CDynamicBufferAccess badIn( badBuffer );
            ASSERT_FALSE( codec.ReadSkeleton( badIn, skeleton ) );
            ASSERT_TRUE( 2 == skeleton.GetBoneCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
