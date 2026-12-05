/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#include "AssetConverterLib_CAssetSkeletonBuilder.h"
#define ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCLIPBUILDER_H
#include "AssetConverterLib_CAssetClipBuilder.h"
#define ASSETCONVERTERLIB_CASSETCLIPBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETCLIPBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#include "AssetConverterLib_CAssetAnimationExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#include "AssetConverterLib_CPackIndexClipRecords.h"
#define ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H
#include "AssetConverterLib_CAssetMuscleClipBuilder.h"
#define ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETMUSCLECLIPBUILDER_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterAnimation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32Matrix4D TMatrix;

const Float32 Pi = 3.14159265358979f;

TQuaternion
About( UInt32 axis, Float32 degrees )
{
    const Float32 half = degrees * Pi / 360.0f;
    const Float32 s = sinf( half );
    return TQuaternion::FromXYZW( 0 == axis ? s : 0.0f, 1 == axis ? s : 0.0f, 2 == axis ? s : 0.0f, cosf( half ) );
}

UInt32
AddNode( CAssetScene& scene, const char* name, Int32 parent, Float32 x, Float32 y, Float32 z )
{
    const UInt32 node = scene.AddNode( name, parent );
    scene.nodes[ node ].transform.position = TVector( x, y, z );
    return node;
}

UInt32
AddSkin( CAssetScene& scene, const char* name, const GUCEF::vector< UInt32 >& joints )
{
    CAssetSkin skin;
    skin.name = name;
    skin.joints = joints;
    for ( size_t j=0; j<joints.size(); ++j )
        skin.inverseBindMatrices.push_back( scene.GetWorldMatrix( joints[ j ] ).Inverse() );
    scene.skins.push_back( skin );
    return (UInt32) scene.skins.size() - 1;
}

CAssetAnimationChannel
Channel( UInt32 node, TAnimationPath path, TAnimationInterpolation interpolation, const Float32* times, UInt32 keys, const Float32* values, UInt32 valueCount )
{
    CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = path;
    channel.interpolation = interpolation;
    channel.times.assign( times, times + keys );
    channel.values.assign( values, values + valueCount );
    return channel;
}

void
PushRotation( GUCEF::vector< Float32 >& values, const TQuaternion& q )
{
    values.push_back( q.x );
    values.push_back( q.y );
    values.push_back( q.z );
    values.push_back( q.w );
}

/** A humanoid in metres with a tail of eight joints behind the hips: a T pose facing +Z */
void
BuildTailedHumanoid( CAssetScene& scene )
{
    const UInt32 hips = AddNode( scene, "Hips", -1, 0.0f, 1.0f, 0.0f );
    const UInt32 spine = AddNode( scene, "Spine", hips, 0.0f, 0.1f, 0.0f );
    const UInt32 chest = AddNode( scene, "Chest", spine, 0.0f, 0.15f, 0.0f );
    const UInt32 neck = AddNode( scene, "Neck", chest, 0.0f, 0.25f, 0.0f );
    AddNode( scene, "Head", neck, 0.0f, 0.1f, 0.0f );
    for ( Int32 side=1; side>=-1; side-=2 )
    {
        const CORE::CString prefix = side > 0 ? "Left" : "Right";
        const UInt32 shoulder = AddNode( scene, ( prefix + "Shoulder" ).C_String(), chest, 0.05f * side, 0.2f, 0.0f );
        const UInt32 upper = AddNode( scene, ( prefix + "UpperArm" ).C_String(), shoulder, 0.1f * side, 0.0f, 0.0f );
        const UInt32 lower = AddNode( scene, ( prefix + "LowerArm" ).C_String(), upper, 0.28f * side, 0.0f, 0.0f );
        AddNode( scene, ( prefix + "Hand" ).C_String(), lower, 0.26f * side, 0.0f, 0.0f );
        const UInt32 leg = AddNode( scene, ( prefix + "UpperLeg" ).C_String(), hips, 0.09f * side, -0.05f, 0.0f );
        const UInt32 shin = AddNode( scene, ( prefix + "LowerLeg" ).C_String(), leg, 0.0f, -0.45f, 0.0f );
        const UInt32 foot = AddNode( scene, ( prefix + "Foot" ).C_String(), shin, 0.0f, -0.45f, 0.0f );
        AddNode( scene, ( prefix + "Toes" ).C_String(), foot, 0.0f, -0.05f, 0.12f );
    }
    Int32 parent = (Int32) hips;
    for ( UInt32 i=1; i<=8; ++i )
        parent = (Int32) AddNode( scene, ( "Tail" + CORE::UInt32ToString( i ) ).C_String(), parent, 0.0f, -0.02f, -0.15f );
    GUCEF::vector< UInt32 > joints;
    for ( UInt32 n=0; n<scene.nodes.size(); ++n )
        joints.push_back( n );
    AddSkin( scene, "Body", joints );
}

TVector
ModelPosition( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CAnimationClip& clip, Float32 time, const char* bone )
{
    ANIMATION::CClipBinding::TInt32Vector targets;
    ANIMATION::CClipBinding::ResolveTargets( clip, skeleton, GUCEF_NULL, targets );
    ANIMATION::CPose pose( skeleton.GetBoneCount() );
    ANIMATION::CModelSpacePose model( skeleton.GetBoneCount() );
    skeleton.GetBindPose( pose );
    ANIMATION::CTrackSampler::SampleClip( clip, time, &targets[ 0 ], GUCEF_NULL, pose );
    ANIMATION::CTransformHierarchySolver::LocalToModel( skeleton, pose, model );
    const Int32 index = skeleton.FindBone( bone );
    return index < 0 ? TVector( 1000.0f, 1000.0f, 1000.0f ) : model.GetTranslation( (UInt32) index );
}

bool
IsAt( const TVector& found, const TVector& wanted, Float32 tolerance )
{
    const bool near = ( found - wanted ).GetLength() < tolerance;
    if ( !near )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestAssetConverterAnimation: at " << found.x << " " << found.y << " " << found.z << " instead of " << wanted.x << " " << wanted.y << " " << wanted.z );
    return near;
}

bool
LoadClip( const CORE::CString& vfsPath, ANIMATION::CAnimationClip& clip )
{
    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( vfsPath, "rb", false );
    return !resource.IsNULL() && ANIMATION::CGucAnimBinaryCodec().ReadClip( *resource->GetAccess().GetPointerAlways(), clip );
}

bool
HasOnlyTag( const CORE::CString::StringVector& tags, const char* wanted )
{
    return 1 == tags.size() && CORE::CString( wanted ) == tags[ 0 ];
}


void
AddNumbers( CORE::CDataNode& node, const char* name, const Float32* numbers, UInt32 count )
{
    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        array->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( numbers[ i ] ) );
}

/** A muscle space clip entry in the rig facts of a scene */
CORE::CDataNode*
AddMuscleClip( CAssetScene& scene, const char* name, Float32 start, Float32 stop )
{
    CORE::CDataNode* clips = scene.rig.FindOrAddChild( "humanoid", GUCEF_DATATYPE_OBJECT )->FindOrAddChild( "clips", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* clip = clips->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    clip->SetAttribute( "name", CORE::CString( name ) );
    clip->SetAttribute( "sampleRate", 30.0f );
    clip->SetAttribute( "loop", true );
    clip->SetAttribute( "start", start );
    clip->SetAttribute( "stop", stop );
    clip->AddChild( "curves", GUCEF_DATATYPE_ARRAY );
    return clip;
}

/** A curve of two keys that goes linearly from one value to another */
void
AddLine( CORE::CDataNode& clip, const char* name, Float32 t0, Float32 v0, Float32 t1, Float32 v1 )
{
    CORE::CDataNode* curve = clip.FindChild( "curves" )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    curve->SetAttribute( "name", CORE::CString( name ) );
    const Float32 slope = ( v1 - v0 ) / ( t1 - t0 );
    const Float32 times[ 2 ] = { t0, t1 };
    const Float32 values[ 2 ] = { v0, v1 };
    const Float32 slopes[ 2 ] = { slope, slope };
    AddNumbers( *curve, "times", times, 2 );
    AddNumbers( *curve, "values", values, 2 );
    AddNumbers( *curve, "inSlopes", slopes, 2 );
    AddNumbers( *curve, "outSlopes", slopes, 2 );
}

/** The angle in degrees of the rotation of a role at a time; -1 when the clip has no track of the role */
Float32
RoleAngle( const ANIMATION::CAnimationClip& clip, const char* role, Float32 time )
{
    const Int32 entry = clip.FindTrack( role, ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
    if ( entry < 0 )
        return -1.0f;
    const Float32 w = fabsf( ANIMATION::CTrackSampler::SampleRotation( *clip.GetRotationTrack( (UInt32) entry ), time ).w );
    return 2.0f * acosf( w > 1.0f ? 1.0f : w ) * 180.0f / Pi;
}

UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const char* text )
{
    UInt32 count = 0;
    const CConversionReportEntry* entry = report.FindEntry( "walk.stub" );
    for ( size_t i=0; GUCEF_NULL != entry && i<entry->items.size(); ++i )
        if ( kind == entry->items[ i ].kind && entry->items[ i ].message.HasSubstr( text ) >= 0 )
            ++count;
    return count;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterAnimationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.Animation" );

    GUCEF_TESTFW_TESTCASE( "Skeleton: skins of one armature make one definition, other armatures their own; the binding pose is that of the inverse bind matrices" )
    try
    {
        CAssetScene scene;
        const UInt32 armature = AddNode( scene, "Armature", -1, 0.0f, 0.0f, 0.0f );
        scene.nodes[ armature ].transform.scale = TVector( 0.01f, 0.01f, 0.01f );
        const UInt32 root = AddNode( scene, "Root", armature, 0.0f, 100.0f, 0.0f );
        const UInt32 gap = AddNode( scene, "Gap", root, 0.0f, 10.0f, 0.0f );
        const UInt32 chest = AddNode( scene, "Bone", gap, 0.0f, 20.0f, 0.0f );
        const UInt32 head = AddNode( scene, "Bone", chest, 0.0f, 30.0f, 0.0f );
        const UInt32 hair = AddNode( scene, "Hair", head, 0.0f, 5.0f, 0.0f );
        const UInt32 prop = AddNode( scene, "Prop", -1, 3.0f, 0.0f, 0.0f );

        GUCEF::vector< UInt32 > joints;
        joints.push_back( prop );
        AddSkin( scene, "PropSkin", joints );
        joints.clear();
        joints.push_back( hair );
        AddSkin( scene, "HairSkin", joints );
        joints.clear();
        joints.push_back( chest );
        joints.push_back( root );
        joints.push_back( head );
        AddSkin( scene, "BodySkin", joints );
        joints.clear();
        joints.push_back( head );
        const UInt32 face = AddSkin( scene, "FaceSkin", joints );
        // the face binds in a space of its own, a metre to the side: the shared joint brings it back
        TMatrix aside = TMatrix::Identity();
        aside.SetTranslation( TVector( 1.0f, 0.0f, 0.0f ) );
        scene.skins[ face ].inverseBindMatrices[ 0 ] = scene.skins[ face ].inverseBindMatrices[ 0 ] * aside.Inverse();
        CORE::CDataNode* roles = scene.rig.FindOrAddChild( "roles", GUCEF_DATATYPE_OBJECT );
        roles->SetAttribute( "Root", CORE::CString( "Hips" ) );

        CAssetSkeletonBuilder::TSkinGroupVector groups;
        CAssetSkeletonBuilder::GroupSkins( scene, groups );
        ASSERT_TRUE( 2 == groups.size() && 3 == groups[ 0 ].size() && 1 == groups[ 1 ].size() );
        ASSERT_TRUE( 2 == groups[ 0 ][ 0 ] && 0 == groups[ 1 ][ 0 ] );

        ANIMATION::CSkeletonDefinition skeleton;
        CAssetSkeletonBuilder::TJointVector sources;
        CConversionReport report;
        report.SelectAsset( "x" );
        ASSERT_TRUE( CAssetSkeletonBuilder::Build( scene, groups[ 0 ], "pack/x.gucskel.json", skeleton, sources, &report ) );
        ASSERT_TRUE( 4 == skeleton.GetBoneCount() && 4 == sources.size() );
        const Int32 rootBone = skeleton.FindBone( "Root" );
        const Int32 chestBone = skeleton.FindBone( "Bone" );
        const Int32 headBone = skeleton.FindBone( "Bone_2" );
        const Int32 hairBone = skeleton.FindBone( "Hair" );
        ASSERT_TRUE( 0 == rootBone && chestBone > rootBone && headBone > chestBone && hairBone > headBone );
        if ( 0 == rootBone && chestBone > 0 && headBone > 0 && hairBone > 0 )
        {
            ASSERT_TRUE( "Hips" == skeleton.GetBone( 0 ).roleHint );
            ASSERT_TRUE( -1 == skeleton.GetBone( 0 ).parent && chestBone == skeleton.GetBone( headBone ).parent );
            // the root carries the scale of the armature, the node between belongs to the offset of the joint below it
            ASSERT_TRUE( Near( skeleton.GetBone( 0 ).bindLocal.scale.x, 0.01f, 1e-6f ) && Near( skeleton.GetBone( 0 ).bindLocal.position.y, 1.0f ) );
            ASSERT_TRUE( Near( skeleton.GetBone( chestBone ).bindLocal.position.y, 30.0f, 1e-2f ) );
            ASSERT_TRUE( 1 == sources[ chestBone ].offsetNodes.size() && gap == sources[ chestBone ].offsetNodes[ 0 ] && chest == sources[ chestBone ].node );
            ASSERT_TRUE( Near( skeleton.GetBone( headBone ).bindLocal.position.x, 0.0f, 1e-2f ) && Near( skeleton.GetBone( headBone ).bindLocal.position.y, 30.0f, 1e-2f ) );
        }

        // a clip: the keys of a joint below a node that is no joint are carried through it, with the interpolation of the source
        CAssetAnimation animation;
        animation.name = "Nod";
        animation.frameRate = 30.0f;
        const Float32 times[] = { 0.0f, 1.0f };
        GUCEF::vector< Float32 > cubic;
        for ( UInt32 key=0; key<2; ++key )
        {
            PushRotation( cubic, TQuaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f ) );
            PushRotation( cubic, About( 0, 40.0f * key ) );
            PushRotation( cubic, TQuaternion::FromXYZW( 0 == key ? 0.8f : 0.0f, 0.0f, 0.0f, 0.0f ) );
        }
        animation.channels.push_back( Channel( chest, ANIMATIONPATH_ROTATION, ANIMATIONINTERPOLATION_CUBICSPLINE, times, 2, &cubic[ 0 ], (UInt32) cubic.size() ) );
        const Float32 moves[] = { 0.0f, 30.0f, 0.0f, 0.0f, 40.0f, 0.0f };
        animation.channels.push_back( Channel( head, ANIMATIONPATH_TRANSLATION, ANIMATIONINTERPOLATION_STEP, times, 2, moves, 6 ) );
        const Float32 slides[] = { 0.0f, 0.0f, 0.0f, 5.0f, 0.0f, 0.0f };
        animation.channels.push_back( Channel( gap, ANIMATIONPATH_TRANSLATION, ANIMATIONINTERPOLATION_LINEAR, times, 2, slides, 6 ) );
        scene.nodes[ hair ].transform.position = TVector( 0.0f, 7.0f, 0.0f );     // rests away from the binding pose
        scene.animations.push_back( animation );

        ANIMATION::CAnimationClip clip;
        CConversionReport clipReport;
        clipReport.SelectAsset( "x" );
        ASSERT_TRUE( CAssetClipBuilder::Build( scene, scene.animations[ 0 ], skeleton, sources, groups[ 0 ], clip, &clipReport ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_SKELETON == clip.GetInfo().space && skeleton.GetContentHash() == clip.GetInfo().skeletonHash );
        const Int32 rotation = clip.FindTrack( "Bone", ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
        const Int32 translation = clip.FindTrack( "Bone_2", ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION );
        const Int32 rest = clip.FindTrack( "Hair", ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( rotation >= 0 && translation >= 0 && rest >= 0 );
        if ( rotation >= 0 && translation >= 0 && rest >= 0 )
        {
            ASSERT_TRUE( ANIMATION::ANIMATIONTRACKENCODING_KEYED_CUBIC == clip.GetRotationTrack( rotation )->GetEncoding() );
            ASSERT_TRUE( ANIMATION::ANIMATIONTRACKENCODING_KEYED_STEP == clip.GetVectorTrack( translation )->GetEncoding() );
            ASSERT_TRUE( ANIMATION::ANIMATIONTRACKENCODING_CONSTANT == clip.GetVectorTrack( rest )->GetEncoding() );
            // the glTF cubic spline halfway: values 1/2 each, tangents 1/8 and -1/8 of the key spacing
            const TQuaternion end = About( 0, 40.0f );
            const TQuaternion wanted = TQuaternion::FromXYZW( 0.5f * end.x + 0.125f * 0.8f, 0.0f, 0.0f, 0.5f + 0.5f * end.w ).Normalized();
            const TQuaternion found = ANIMATION::CTrackSampler::SampleRotation( *clip.GetRotationTrack( rotation ), 0.5f );
            ASSERT_TRUE( Near( found.x, wanted.x, 1e-4f ) && Near( found.w, wanted.w, 1e-4f ) );
            // in the space of the bone the offset of the node between is part of the local transform
            ASSERT_TRUE( Near( ANIMATION::CTrackSampler::SampleVector( *clip.GetVectorTrack( translation ), 0.75f ).y, 30.0f, 1e-3f ) );
            ASSERT_TRUE( IsAt( ModelPosition( skeleton, clip, 0.0f, "Hair" ), TVector( 0.0f, 1.0f + 0.1f + 0.2f + 0.3f + 0.07f, 0.0f ), 1e-4f ) );
        }
        const CConversionReportEntry* entry = clipReport.FindEntry( "x" );
        ASSERT_TRUE( GUCEF_NULL != entry && entry->GetItemCount( REPORTITEM_APPROXIMATION ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Export: a humanoid with a tail gives a role space clip per profile, the yaw split off the first one is not in the tail clip" )
    try
    {
        MakeWorkFolder( "animtail" );
        CAssetScene scene;
        BuildTailedHumanoid( scene );
        scene.provenance.packId = "tail";
        CAssetAnimation animation;
        animation.name = "Turn/Left";
        animation.frameRate = 30.0f;
        Float32 times[ 5 ];
        GUCEF::vector< Float32 > values;
        for ( UInt32 k=0; k<5; ++k )
        {
            times[ k ] = 0.25f * k;
            PushRotation( values, About( 1, 22.5f * k ) );
        }
        animation.channels.push_back( Channel( 0, ANIMATIONPATH_ROTATION, ANIMATIONINTERPOLATION_LINEAR, times, 5, &values[ 0 ], (UInt32) values.size() ) );
        scene.animations.push_back( animation );
        // a second one of the same name
        scene.animations.push_back( animation );

        CConversionReport report;
        report.SelectAsset( "hero.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::AppliesTo( scene ) );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animtail", "hero.stub", "rec", report ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.FileExists( "work/animtail/hero.gucskel.json" ) && vfs.FileExists( "work/animtail/hero.rigmap.proposed.json" ) );
        ASSERT_FALSE( vfs.FileExists( "work/animtail/hero.rigmap.json" ) );
        ASSERT_TRUE( vfs.FileExists( "work/animtail/hero.clips/Turn_Left.gucanim" ) && vfs.FileExists( "work/animtail/hero.clips/Turn_Left_2.gucanim" ) );
        ASSERT_TRUE( vfs.FileExists( "work/animtail/hero.clips/Turn_Left.serpent.gucanim" ) );
        const CORE::CDataNode* facts = scene.rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 4 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );

        ANIMATION::CAnimationClip body;
        ANIMATION::CAnimationClip tail;
        ASSERT_TRUE( LoadClip( "work/animtail/hero.clips/Turn_Left.gucanim", body ) && LoadClip( "work/animtail/hero.clips/Turn_Left.serpent.gucanim", tail ) );
        ASSERT_TRUE( "humanoid" == body.GetInfo().profileId && "serpent" == tail.GetInfo().profileId );
        // each clip has the tags the vocabulary of its own profile suggests for the take "Turn/Left"
        ASSERT_TRUE( HasOnlyTag( body.GetInfo().tags, "humanoid/locomotion/turn" ) );
        ASSERT_TRUE( HasOnlyTag( tail.GetInfo().tags, "serpent/locomotion/turn" ) );
        // and the records of the pack index get them from the facts of the sidecar
        CORE::CDataNode sidecar( "sidecar", GUCEF_DATATYPE_OBJECT );
        sidecar.AddChild( "rig", GUCEF_DATATYPE_OBJECT )->AddChild( *facts );
        CPackIndexResource source;
        source.path = "hero.stub";
        source.id = "hero";
        CPackIndexResource::TResourceVector records;
        CPackIndexClipRecords::FromSidecar( sidecar, source, "work/animtail", "tail", records );
        ASSERT_TRUE( 4 == records.size() );
        UInt32 humanoidRecords = 0;
        UInt32 serpentRecords = 0;
        for ( size_t i=0; i<records.size(); ++i )
        {
            humanoidRecords += HasOnlyTag( records[ i ].tags, "humanoid/locomotion/turn" ) ? 1 : 0;
            serpentRecords += HasOnlyTag( records[ i ].tags, "serpent/locomotion/turn" ) ? 1 : 0;
        }
        ASSERT_TRUE( 2 == humanoidRecords && 2 == serpentRecords );
        ASSERT_TRUE( Near( body.GetRootMotion().Sample( 1.0f ).yaw, 0.5f * Pi, 1e-3f ) && tail.GetRootMotion().IsEmpty() );
        // the tail only turned with the hips: without their yaw it holds still
        const Int32 first = tail.FindTrack( "Body", ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION, 0 );
        ASSERT_TRUE( first >= 0 );
        if ( first >= 0 )
            ASSERT_TRUE( Near( fabsf( ANIMATION::CTrackSampler::SampleRotation( *tail.GetRotationTrack( first ), 1.0f ).Dot( ANIMATION::CTrackSampler::SampleRotation( *tail.GetRotationTrack( first ), 0.0f ) ) ), 1.0f, 1e-4f ) );

        // switched off by the settings
        CORE::CDataNode* own = scene.settings.FindOrAddChild( CAssetAnimationExporter::SettingsName, GUCEF_DATATYPE_OBJECT );
        own->SetAttribute( "export", false );
        ASSERT_FALSE( CAssetAnimationExporter::AppliesTo( scene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Export: tags come from the name of the take; a skeleton space clip has those of a mapped rig only, a name that says nothing gives none" )
    try
    {
        MakeWorkFolder( "animtags" );
        CAssetScene scene;
        BuildTailedHumanoid( scene );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        GUCEF::vector< Float32 > values;
        PushRotation( values, About( 1, 0.0f ) );
        PushRotation( values, About( 1, 45.0f ) );
        CAssetAnimation animation;
        animation.frameRate = 30.0f;
        animation.channels.push_back( Channel( 0, ANIMATIONPATH_ROTATION, ANIMATIONINTERPOLATION_LINEAR, times, 2, &values[ 0 ], (UInt32) values.size() ) );
        animation.name = "Armature|Dodge_Roll_Back";
        scene.animations.push_back( animation );
        animation.name = "Take001";
        scene.animations.push_back( animation );
        // moves the tail only, nothing the first profile of the mapping covers: a skeleton space clip
        animation.name = "Swim";
        animation.channels[ 0 ].targetNode = (UInt32) scene.nodes.size() - 8;
        scene.animations.push_back( animation );

        CConversionReport report;
        report.SelectAsset( "hero.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animtags", "hero.stub", "rec", report ) );
        ANIMATION::CAnimationClip dodge;
        ANIMATION::CAnimationClip unnamed;
        ASSERT_TRUE( LoadClip( "work/animtags/hero.clips/Armature_Dodge_Roll_Back.gucanim", dodge ) && LoadClip( "work/animtags/hero.clips/Take001.gucanim", unnamed ) );
        ASSERT_TRUE( HasOnlyTag( dodge.GetInfo().tags, "humanoid/combat/dodge-roll" ) );
        ASSERT_TRUE( unnamed.GetInfo().tags.empty() );
        ANIMATION::CAnimationClip swim;
        ASSERT_TRUE( LoadClip( "work/animtags/hero.clips/Swim.gucanim", swim ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_SKELETON == swim.GetInfo().space && HasOnlyTag( swim.GetInfo().tags, "humanoid/locomotion/swim" ) );

        // a rig no profile fits: nothing names a vocabulary
        MakeWorkFolder( "animtagsunmapped" );
        CAssetScene box;
        const UInt32 root = AddNode( box, "Crate", -1, 0.0f, 0.0f, 0.0f );
        GUCEF::vector< UInt32 > joints;
        joints.push_back( root );
        joints.push_back( AddNode( box, "Lid", (Int32) root, 0.0f, 1.0f, 0.0f ) );
        AddSkin( box, "Crate", joints );
        animation.name = "Open";                  // a word of the humanoid vocabulary
        animation.channels[ 0 ].targetNode = joints[ 1 ];
        box.animations.push_back( animation );
        CConversionReport boxReport;
        boxReport.SelectAsset( "crate.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( box, "work/animtagsunmapped", "crate.stub", "rec", boxReport ) );
        ANIMATION::CAnimationClip open;
        ASSERT_TRUE( LoadClip( "work/animtagsunmapped/crate.clips/Open.gucanim", open ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_SKELETON == open.GetInfo().space && open.GetInfo().tags.empty() );
        const CORE::CDataNode* facts = box.rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) )
            ASSERT_TRUE( GUCEF_NULL == (*facts->FindChild( "clips" )->ConstBegin())->FindChild( "tags" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Muscle clips: a curve restricted to a time range keeps its values, cuts cubic segments exactly and keeps held values held" )
    try
    {
        ANIMATION::CMuscleSpaceDecoder::SCurve curve;
        curve.name = "x";
        const Float32 times[] = { 0.5f, 1.5f, 2.0f };
        const Float32 values[] = { 0.0f, 1.0f, -1.0f };
        const Float32 inSlopes[] = { 0.0f, -1.0f, 0.0f };
        const Float32 outSlopes[] = { 3.0f, 0.0f, 0.0f };
        curve.times.assign( times, times + 3 );
        curve.values.assign( values, values + 3 );
        curve.inSlopes.assign( inSlopes, inSlopes + 3 );
        curve.outSlopes.assign( outSlopes, outSlopes + 3 );
        curve.stepped.assign( 3, 0 );
        curve.stepped[ 1 ] = 1;

        const Float32 ranges[ 4 ][ 2 ] = { { 0.75f, 1.25f }, { 0.0f, 3.0f }, { 1.0f, 1.75f }, { 0.0f, 0.25f } };
        for ( UInt32 r=0; r<4; ++r )
        {
            ANIMATION::CMuscleSpaceDecoder::SCurve cut;
            ASSERT_TRUE( CAssetMuscleClipBuilder::CutCurve( curve, ranges[ r ][ 0 ], ranges[ r ][ 1 ], cut ) );
            const Float32 length = ranges[ r ][ 1 ] - ranges[ r ][ 0 ];
            ASSERT_TRUE( cut.GetKeyCount() >= 2 && Near( cut.times.front(), 0.0f ) && Near( cut.times.back(), length ) );
            bool same = true;
            for ( UInt32 i=0; i<=60; ++i )
            {
                const Float32 t = length * i / 60.0f;
                same = same && Near( cut.Evaluate( t ), curve.Evaluate( ranges[ r ][ 0 ] + t ), 1e-3f );
            }
            ASSERT_TRUE( same );
        }
        ANIMATION::CMuscleSpaceDecoder::SCurve untouched;
        ASSERT_FALSE( CAssetMuscleClipBuilder::CutCurve( curve, 1.0f, 1.0f, untouched ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Muscle clips: without an avatar a role space clip with tags, root motion, scalar goals, an approximation in the report and a pack index record" )
    try
    {
        MakeWorkFolder( "animmuscle" );
        CAssetScene scene;
        scene.provenance.packId = "moves";
        CORE::CDataNode* walk = AddMuscleClip( scene, "Walk_Forward", 0.5f, 1.5f );
        AddLine( *walk, "Spine Front-Back", 0.0f, 0.0f, 2.0f, 1.0f );
        AddLine( *walk, "RootT.x", 0.0f, 0.0f, 2.0f, 0.0f );
        AddLine( *walk, "RootT.y", 0.0f, 1.0f, 2.0f, 1.0f );
        AddLine( *walk, "RootT.z", 0.0f, 0.0f, 2.0f, 4.0f );
        AddLine( *walk, "LeftFootT.x", 0.0f, 0.0f, 2.0f, 1.0f );
        // values of an animator that turn nothing
        CORE::CDataNode* other = AddMuscleClip( scene, "Glow", 0.0f, 1.0f );
        AddLine( *other, "GlowAmount", 0.0f, 0.0f, 1.0f, 1.0f );

        CConversionReport report;
        report.SelectAsset( "walk.stub" );
        ASSERT_TRUE( CAssetMuscleClipBuilder::HasClips( scene ) && CAssetAnimationExporter::AppliesTo( scene ) );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animmuscle", "walk.stub", "rec", report ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_FALSE( vfs.FileExists( "work/animmuscle/walk.gucskel.json" ) );
        ASSERT_FALSE( vfs.FileExists( "work/animmuscle/walk.clips/Glow.gucanim" ) );
        ANIMATION::CAnimationClip clip;
        ASSERT_TRUE( LoadClip( "work/animmuscle/walk.clips/Walk_Forward.gucanim", clip ) );
        const ANIMATION::CAnimationClipInfo& info = clip.GetInfo();
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_ROLE == info.space && "humanoid" == info.profileId && info.loop );
        ASSERT_TRUE( Near( info.duration, 1.0f, 1e-3f ) && Near( info.frameRate, 30.0f, 1e-2f ) );
        ASSERT_TRUE( HasOnlyTag( info.tags, "humanoid/locomotion/walk" ) && "rec" == info.licence && "moves/walk.stub#Walk_Forward" == info.source );
        // the range starts half way into the curves: a quarter of the muscle, up to three quarters, of the default 40 degrees
        ASSERT_TRUE( Near( RoleAngle( clip, "Spine", 0.0f ), 10.0f, 0.2f ) && Near( RoleAngle( clip, "Spine", 1.0f ), 30.0f, 0.2f ) );
        // the body moved forward: split off as root motion, the hips stay where they are in the first frame
        ASSERT_TRUE( Near( clip.GetRootMotion().Sample( 1.0f ).z, 2.0f, 1e-2f ) );
        const Int32 hips = clip.FindTrack( "Hips", ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( hips >= 0 );
        if ( hips >= 0 )
            ASSERT_TRUE( Near( ANIMATION::CTrackSampler::SampleVector( *clip.GetVectorTrack( (UInt32) hips ), 1.0f ).z, 1.0f, 1e-2f ) );
        ASSERT_TRUE( clip.FindTrack( "LeftFootT.x", ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR ) >= 0 );

        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "without an avatar" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "no curve of a muscle" ) );

        const CORE::CDataNode* facts = scene.rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode& fact = *(*facts->FindChild( "clips" )->ConstBegin());
            ASSERT_TRUE( "muscle" == fact.GetAttributeValueOrChildValueByName( "source" ).AsString() );
            ASSERT_TRUE( "defaultLimits" == fact.GetAttributeValueOrChildValueByName( "decode" ).AsString() );
            ASSERT_TRUE( fact.GetAttributeValueOrChildValueByName( "skeleton" ).AsString().IsNULLOrEmpty() );
            CORE::CDataNode sidecar( "sidecar", GUCEF_DATATYPE_OBJECT );
            sidecar.AddChild( "rig", GUCEF_DATATYPE_OBJECT )->AddChild( *facts );
            CPackIndexResource source;
            source.path = "walk.stub";
            source.id = "walk";
            CPackIndexResource::TResourceVector records;
            CPackIndexClipRecords::FromSidecar( sidecar, source, "work/animmuscle", "moves", records );
            ASSERT_TRUE( 1 == records.size() );
            if ( 1 == records.size() )
            {
                ASSERT_TRUE( CPackIndexClipRecords::IsClip( records[ 0 ] ) && HasOnlyTag( records[ 0 ].tags, "humanoid/locomotion/walk" ) );
                ASSERT_TRUE( "role" == records[ 0 ].stats[ "clipSpace" ].AsString() && "humanoid" == records[ 0 ].stats[ "rigProfile" ].AsString() );
                ASSERT_TRUE( "defaultLimits" == records[ 0 ].stats[ "muscleDecode" ].AsString() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Muscle clips: the limits of an avatar replace those of the muscle table, found by the role of its bone or the role hints" )
    try
    {
        MakeWorkFolder( "animavatar" );
        CAssetScene scene;
        CORE::CDataNode* nod = AddMuscleClip( scene, "Nod", 0.0f, 0.0f );
        AddLine( *nod, "Spine Front-Back", 0.0f, 0.0f, 1.0f, 1.0f );
        AddLine( *nod, "Neck Nod Down-Up", 0.0f, 0.0f, 1.0f, 1.0f );
        AddLine( *nod, "Head Nod Down-Up", 0.0f, 0.0f, 1.0f, 1.0f );
        scene.rig.FindOrAddChild( "roles", GUCEF_DATATYPE_OBJECT )->SetAttribute( "bip_neck", CORE::CString( "Neck" ) );
        CORE::CDataNode* bones = scene.rig.FindChild( "humanoid" )->AddChild( "avatar", GUCEF_DATATYPE_OBJECT )->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        const Float32 minimum[] = { -1.0f, -2.0f, -50.0f };
        const Float32 maximum[] = { 1.0f, 2.0f, 60.0f };
        const char* const names[] = { "bip_spine", "bip_neck", "bip_head" };
        for ( UInt32 b=0; b<3; ++b )
        {
            CORE::CDataNode* bone = bones->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            bone->SetAttribute( "bone", CORE::CString( names[ b ] ) );
            if ( 0 == b )
                bone->SetAttribute( "role", CORE::CString( "Spine" ) );
            if ( 2 == b )
            {
                bone->SetAttribute( "role", CORE::CString( "Head" ) );
                continue;                   // the default limits
            }
            CORE::CDataNode* limit = bone->AddChild( "limit", GUCEF_DATATYPE_OBJECT );
            AddNumbers( *limit, "min", minimum, 3 );
            AddNumbers( *limit, "max", maximum, 3 );
        }

        CConversionReport report;
        report.SelectAsset( "walk.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animavatar", "walk.stub", "rec", report ) );
        ANIMATION::CAnimationClip clip;
        ASSERT_TRUE( LoadClip( "work/animavatar/walk.clips/Nod.gucanim", clip ) );
        ASSERT_TRUE( Near( RoleAngle( clip, "Spine", 1.0f ), 60.0f, 0.2f ) && Near( RoleAngle( clip, "Neck", 1.0f ), 60.0f, 0.2f ) );
        ASSERT_TRUE( Near( RoleAngle( clip, "Head", 1.0f ), 40.0f, 0.2f ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "limits of the avatar (6 muscle(s)" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "without an avatar" ) );
        const CORE::CDataNode* facts = scene.rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( "avatarLimits" == (*facts->FindChild( "clips" )->ConstBegin())->GetAttributeValueOrChildValueByName( "decode" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Export: file names hold no separators or reserved characters" )
    try
    {
        ASSERT_TRUE( "a_b_c_d" == CAssetAnimationExporter::MakeFileName( "a/b\\c|d", "clip" ) );
        ASSERT_TRUE( "clip" == CAssetAnimationExporter::MakeFileName( "  ", "clip" ) );
        ASSERT_TRUE( "clip.." == CAssetAnimationExporter::MakeFileName( "..", "clip" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
