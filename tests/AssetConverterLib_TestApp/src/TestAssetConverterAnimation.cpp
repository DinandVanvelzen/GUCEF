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

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#include "AssetConverterLib_CAssetAnimationGraph.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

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

#ifndef ASSETCONVERTERLIB_CASSETSOCKET_H
#include "AssetConverterLib_CAssetSocket.h"
#define ASSETCONVERTERLIB_CASSETSOCKET_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKET_H ? */

#ifndef ASSETCONVERTERLIB_CASSETNORMALISER_H
#include "AssetConverterLib_CAssetNormaliser.h"
#define ASSETCONVERTERLIB_CASSETNORMALISER_H
#endif /* ASSETCONVERTERLIB_CASSETNORMALISER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H
#include "AssetConverterLib_CAssetAnimationGraphExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#include "AssetConverterLib_CAssetSocketExporter.h"
#define ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#include "AssetConverterLib_CAssetRigDocumentExporter.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H ? */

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

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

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
    scene.m_nodes[ node ].transform.position = TVector( x, y, z );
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
    scene.m_skins.push_back( skin );
    return (UInt32) scene.m_skins.size() - 1;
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
    for ( UInt32 n=0; n<scene.m_nodes.size(); ++n )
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
    CORE::CDataNode* clips = scene.m_rig.FindOrAddChild( "humanoid", GUCEF_DATATYPE_OBJECT )->FindOrAddChild( "clips", GUCEF_DATATYPE_ARRAY );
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
        scene.m_nodes[ armature ].transform.scale = TVector( 0.01f, 0.01f, 0.01f );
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
        scene.m_skins[ face ].inverseBindMatrices[ 0 ] = scene.m_skins[ face ].inverseBindMatrices[ 0 ] * aside.Inverse();
        CORE::CDataNode* roles = scene.m_rig.FindOrAddChild( "roles", GUCEF_DATATYPE_OBJECT );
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
        scene.m_nodes[ hair ].transform.position = TVector( 0.0f, 7.0f, 0.0f );     // rests away from the binding pose
        scene.m_animations.push_back( animation );

        ANIMATION::CAnimationClip clip;
        CConversionReport clipReport;
        clipReport.SelectAsset( "x" );
        ASSERT_TRUE( CAssetClipBuilder::Build( scene, scene.m_animations[ 0 ], skeleton, sources, groups[ 0 ], clip, &clipReport ) );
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
        scene.m_provenance.packId = "tail";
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
        scene.m_animations.push_back( animation );
        // a second one of the same name
        scene.m_animations.push_back( animation );

        CConversionReport report;
        report.SelectAsset( "hero.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::AppliesTo( scene ) );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animtail", "hero.stub", "rec", report ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.FileExists( "work/animtail/hero.gucskel.json" ) && vfs.FileExists( "work/animtail/hero.rigmap.proposed.json" ) );
        ASSERT_FALSE( vfs.FileExists( "work/animtail/hero.rigmap.json" ) );
        ASSERT_TRUE( vfs.FileExists( "work/animtail/hero.clips/Turn_Left.gucanim" ) && vfs.FileExists( "work/animtail/hero.clips/Turn_Left_2.gucanim" ) );
        ASSERT_TRUE( vfs.FileExists( "work/animtail/hero.clips/Turn_Left.serpent.gucanim" ) );
        const CORE::CDataNode* facts = scene.m_rig.FindChild( CAssetAnimationExporter::FactsName );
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
        CORE::CDataNode* own = scene.m_settings.FindOrAddChild( CAssetAnimationExporter::SettingsName, GUCEF_DATATYPE_OBJECT );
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
        scene.m_animations.push_back( animation );
        animation.name = "Take001";
        scene.m_animations.push_back( animation );
        // moves the tail only, nothing the first profile of the mapping covers: a skeleton space clip
        animation.name = "Swim";
        animation.channels[ 0 ].targetNode = (UInt32) scene.m_nodes.size() - 8;
        scene.m_animations.push_back( animation );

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
        box.m_animations.push_back( animation );
        CConversionReport boxReport;
        boxReport.SelectAsset( "crate.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( box, "work/animtagsunmapped", "crate.stub", "rec", boxReport ) );
        ANIMATION::CAnimationClip open;
        ASSERT_TRUE( LoadClip( "work/animtagsunmapped/crate.clips/Open.gucanim", open ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_SKELETON == open.GetInfo().space && open.GetInfo().tags.empty() );
        const CORE::CDataNode* facts = box.m_rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) )
            ASSERT_TRUE( GUCEF_NULL == (*facts->FindChild( "clips" )->ConstBegin())->FindChild( "tags" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Export: the rig facts give the skeleton its translation retarget modes and retarget sources, and a skeleton space clip names its source skeleton and retarget source" )
    try
    {
        MakeWorkFolder( "animretarget" );
        CAssetScene scene;
        const UInt32 root = AddNode( scene, "Crate", -1, 0.0f, 0.0f, 0.0f );
        GUCEF::vector< UInt32 > joints;
        joints.push_back( root );
        const UInt32 lid = AddNode( scene, "Lid", (Int32) root, 0.0f, 1.0f, 0.0f );
        joints.push_back( lid );
        AddSkin( scene, "Crate", joints );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        GUCEF::vector< Float32 > values;
        PushRotation( values, About( 0, 0.0f ) );
        PushRotation( values, About( 0, 45.0f ) );
        CAssetAnimation animation;
        animation.frameRate = 30.0f;
        animation.channels.push_back( Channel( lid, ANIMATIONPATH_ROTATION, ANIMATIONINTERPOLATION_LINEAR, times, 2, &values[ 0 ], (UInt32) values.size() ) );
        animation.name = "Open";
        scene.m_animations.push_back( animation );
        animation.name = "Close";
        scene.m_animations.push_back( animation );

        CORE::CDataNode* modes = scene.m_rig.FindOrAddChild( "translationRetarget", GUCEF_DATATYPE_OBJECT );
        modes->SetAttribute( "Lid", CORE::CString( "animationScaled" ) );
        modes->SetAttribute( "Nowhere", CORE::CString( "skeleton" ) );
        CORE::CDataNode* sources = scene.m_rig.FindOrAddChild( "retargetSources", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* tpose = sources->AddChild( "tpose", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = tpose->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "bone", CORE::CString( "Lid" ) );
        const Float32 translation[ 3 ] = { 0.0f, 2.0f, 0.0f };
        const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        AddNumbers( *entry, "translation", translation, 3 );
        AddNumbers( *entry, "rotation", rotation, 4 );
        CORE::CDataNode* clipSources = scene.m_rig.FindOrAddChild( "clipRetargetSources", GUCEF_DATATYPE_OBJECT );
        clipSources->SetAttribute( "Open", CORE::CString( "tpose" ) );
        clipSources->SetAttribute( "Close", CORE::CString( "missing" ) );

        CConversionReport report;
        report.SelectAsset( "crate.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animretarget", "crate.stub", "rec", report ) );

        VFS::TBasicVfsResourcePtr file = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( "work/animretarget/crate.gucskel.json", "rb", false );
        ASSERT_TRUE( !file.IsNULL() );
        ANIMATION::CSkeletonDefinition skeleton;
        ASSERT_TRUE( ANIMATION::CAnimationJsonCodec().ReadSkeleton( *file->GetAccess().GetPointerAlways(), skeleton ) );
        ASSERT_TRUE( 2 == skeleton.GetBoneCount() );
        const Int32 lidBone = skeleton.FindBone( "Lid" );
        ASSERT_TRUE( lidBone >= 0 );
        ASSERT_TRUE( ANIMATION::TRANSLATIONRETARGET_ANIMATIONSCALED == skeleton.GetTranslationRetargetMode( (UInt32) lidBone ) );
        ASSERT_TRUE( ANIMATION::TRANSLATIONRETARGET_ANIMATION == skeleton.GetTranslationRetargetMode( (UInt32) skeleton.FindBone( "Crate" ) ) );
        const ANIMATION::CPose* pose = skeleton.FindRetargetSource( "tpose" );
        ASSERT_TRUE( GUCEF_NULL != pose && 2 == pose->GetBoneCount() );
        if ( GUCEF_NULL != pose )
            ASSERT_TRUE( IsAt( pose->GetTranslation( (UInt32) lidBone ), TVector( 0.0f, 2.0f, 0.0f ), 1.0e-6f ) );

        // the clips name the skeleton file; only a retarget source the skeleton has is named
        ANIMATION::CAnimationClip open;
        ANIMATION::CAnimationClip close;
        ASSERT_TRUE( LoadClip( "work/animretarget/crate.clips/Open.gucanim", open ) && LoadClip( "work/animretarget/crate.clips/Close.gucanim", close ) );
        ASSERT_TRUE( CORE::CString( "work/animretarget/crate.gucskel.json" ) == open.GetExtras().GetAttributeValueOrChildValueByName( ANIMATION::CTranslationRetarget::SourceSkeletonMember ).AsString() );
        ASSERT_TRUE( CORE::CString( "tpose" ) == open.GetExtras().GetAttributeValueOrChildValueByName( ANIMATION::CTranslationRetarget::RetargetSourceMember ).AsString() );
        ASSERT_TRUE( CORE::CString( "work/animretarget/crate.gucskel.json" ) == close.GetExtras().GetAttributeValueOrChildValueByName( ANIMATION::CTranslationRetarget::SourceSkeletonMember ).AsString() );
        ASSERT_TRUE( close.GetExtras().GetAttributeValueOrChildValueByName( ANIMATION::CTranslationRetarget::RetargetSourceMember ).AsString().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Export: the lodBoneRemoval rig fact gives the skeleton the bones each level of detail does not evaluate" )
    try
    {
        MakeWorkFolder( "animlodbones" );
        CAssetScene scene;
        const UInt32 root = AddNode( scene, "Crate", -1, 0.0f, 0.0f, 0.0f );
        GUCEF::vector< UInt32 > joints;
        joints.push_back( root );
        const UInt32 lid = AddNode( scene, "Lid", (Int32) root, 0.0f, 1.0f, 0.0f );
        joints.push_back( lid );
        const UInt32 handle = AddNode( scene, "Handle", (Int32) lid, 0.0f, 1.0f, 0.0f );
        joints.push_back( handle );
        AddSkin( scene, "Crate", joints );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        GUCEF::vector< Float32 > values;
        PushRotation( values, About( 0, 0.0f ) );
        PushRotation( values, About( 0, 45.0f ) );
        CAssetAnimation animation;
        animation.frameRate = 30.0f;
        animation.name = "Open";
        animation.channels.push_back( Channel( lid, ANIMATIONPATH_ROTATION, ANIMATIONINTERPOLATION_LINEAR, times, 2, &values[ 0 ], (UInt32) values.size() ) );
        scene.m_animations.push_back( animation );

        // level 0 removes nothing, level 1 removes the lid and the handle, level 2 names a bone the skeleton does not have
        CORE::CDataNode* removal = scene.m_rig.FindOrAddChild( "lodBoneRemoval", GUCEF_DATATYPE_ARRAY );
        removal->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* level1 = removal->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        level1->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( CORE::CString( "Lid" ) ) );
        level1->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( CORE::CString( "Handle" ) ) );
        CORE::CDataNode* level2 = removal->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        level2->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( CORE::CString( "Nowhere" ) ) );

        CConversionReport report;
        report.SelectAsset( "crate.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animlodbones", "crate.stub", "rec", report ) );

        VFS::TBasicVfsResourcePtr file = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( "work/animlodbones/crate.gucskel.json", "rb", false );
        ASSERT_TRUE( !file.IsNULL() );
        ANIMATION::CSkeletonDefinition skeleton;
        ASSERT_TRUE( ANIMATION::CAnimationJsonCodec().ReadSkeleton( *file->GetAccess().GetPointerAlways(), skeleton ) );
        ASSERT_TRUE( 3 == skeleton.GetBoneCount() && 2 == skeleton.GetLodCount() );
        ASSERT_TRUE( skeleton.GetLodRemovedBones( 0 ).empty() );
        const ANIMATION::CSkeletonDefinition::TUInt32Vector& removed = skeleton.GetLodRemovedBones( 1 );
        ASSERT_TRUE( 2 == removed.size() && removed[ 0 ] == (UInt32) skeleton.FindBone( "Lid" ) && removed[ 1 ] == (UInt32) skeleton.FindBone( "Handle" ) );
        ASSERT_TRUE( 1 <= report.GetItemCount( REPORTITEM_APPROXIMATION ) );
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
        scene.m_provenance.packId = "moves";
        CORE::CDataNode* walk = AddMuscleClip( scene, "Walk_Forward", 0.5f, 1.5f );
        AddLine( *walk, "Left Hand Down-Up", 0.0f, 0.0f, 2.0f, 1.0f );
        AddLine( *walk, "RootT.x", 0.0f, 0.0f, 2.0f, 0.0f );
        AddLine( *walk, "RootT.y", 0.0f, 1.0f, 2.0f, 1.0f );
        AddLine( *walk, "RootT.z", 0.0f, 0.0f, 2.0f, 4.0f );
        AddLine( *walk, "LeftFootT.x", 0.0f, 0.0f, 2.0f, 1.0f );
        AddLine( *walk, "LeftFootT.y", 0.0f, -1.0f, 2.0f, -1.0f );
        AddLine( *walk, "LeftFootT.z", 0.0f, 0.0f, 2.0f, 0.0f );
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
        // the range starts half way into the curves: a quarter of the muscle, up to three quarters, of the default 80 degrees
        ASSERT_TRUE( Near( RoleAngle( clip, "LeftHand", 0.0f ), 20.0f, 0.2f ) && Near( RoleAngle( clip, "LeftHand", 1.0f ), 60.0f, 0.2f ) );
        // the body moved forward: split off as root motion, the hips stay where they are in the first frame
        // (in heights of the hips: the curves are in heights of the centre of mass, 1.0102 m over hips at 0.95 m)
        const Float32 heights = 1.0102f / 0.95f;
        ASSERT_TRUE( Near( clip.GetRootMotion().Sample( 1.0f ).z, 2.0f * heights, 1e-2f ) );
        const Int32 hips = clip.FindTrack( "Hips", ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION );
        ASSERT_TRUE( hips >= 0 );
        if ( hips >= 0 )
            ASSERT_TRUE( Near( ANIMATION::CTrackSampler::SampleVector( *clip.GetVectorTrack( (UInt32) hips ), 1.0f ).z, 1.0f * heights, 1e-2f ) );
        ASSERT_TRUE( clip.FindTrack( "LeftFootT.x", ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR ) >= 0 );

        // the foot goals of the left foot: the offset of the foot from the root with the root motion taken out. The curves are
        // relative to the body, which carries the foot along in z, so that component keeps its value over the clip while x follows the curve (mirrored into role space); the right foot has no curves
        const ANIMATION::CScalarTrack* goalX = GUCEF_NULL;
        const ANIMATION::CScalarTrack* goalZ = GUCEF_NULL;
        const Int32 goalXEntry = clip.FindTrack( ANIMATION::CHumanoidFootIk::GetGoalTrackName( true, 0 ), ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR );
        const Int32 goalZEntry = clip.FindTrack( ANIMATION::CHumanoidFootIk::GetGoalTrackName( true, 2 ), ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR );
        ASSERT_TRUE( goalXEntry >= 0 && goalZEntry >= 0 && clip.FindTrack( ANIMATION::CHumanoidFootIk::GetGoalTrackName( true, 1 ), ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR ) >= 0 );
        ASSERT_TRUE( clip.FindTrack( ANIMATION::CHumanoidFootIk::GetGoalTrackName( false, 0 ), ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR ) < 0 );
        if ( goalXEntry >= 0 && goalZEntry >= 0 )
        {
            goalX = clip.GetScalarTrack( (UInt32) goalXEntry );
            goalZ = clip.GetScalarTrack( (UInt32) goalZEntry );
            ASSERT_TRUE( fabsf( ANIMATION::CTrackSampler::SampleScalar( *goalX, 1.0f ) - ANIMATION::CTrackSampler::SampleScalar( *goalX, 0.0f ) ) > 1e-3f );
            ASSERT_TRUE( Near( ANIMATION::CTrackSampler::SampleScalar( *goalZ, 1.0f ), ANIMATION::CTrackSampler::SampleScalar( *goalZ, 0.0f ), 2e-2f ) );
        }
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "foot IK goals" ) );

        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "without an avatar" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "no curve of a muscle" ) );

        const CORE::CDataNode* facts = scene.m_rig.FindChild( CAssetAnimationExporter::FactsName );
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
        scene.m_rig.FindOrAddChild( "roles", GUCEF_DATATYPE_OBJECT )->SetAttribute( "bip_neck", CORE::CString( "Neck" ) );
        CORE::CDataNode* bones = scene.m_rig.FindChild( "humanoid" )->AddChild( "avatar", GUCEF_DATATYPE_OBJECT )->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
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
        const CORE::CDataNode* facts = scene.m_rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( "avatarLimits" == (*facts->FindChild( "clips" )->ConstBegin())->GetAttributeValueOrChildValueByName( "decode" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Muscle clips: the pose of an avatar gives the directions of the bones the muscles turn" )
    try
    {
        // an avatar in a left-handed space (its left side is -X) whose left arm hangs 30 degrees below the side in the reference pose; 'broken' has no usable pose
        for ( UInt32 broken=0; broken<2; ++broken )
        {
            MakeWorkFolder( "animavatarpose" );
            CAssetScene scene;
            CORE::CDataNode* still = AddMuscleClip( scene, "Still", 0.0f, 0.0f );
            AddLine( *still, "Left Arm Down-Up", 0.0f, 0.4f, 1.0f, 0.4f );
            AddLine( *still, "Left Arm Front-Back", 0.0f, 0.3f, 1.0f, 0.3f );
            CORE::CDataNode* avatar = scene.m_rig.FindChild( "humanoid" )->AddChild( "avatar", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* bones = avatar->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* skeleton = avatar->AddChild( "skeleton", GUCEF_DATATYPE_ARRAY );
            class CBone { public: const char* name; const char* parent; const char* role; Float32 position[ 3 ]; };
            static const CBone table[] =
            {
                { "model", "", "", { 0.0f, 0.0f, 0.0f } },
                { "pelvis", "model", "Hips", { 0.0f, 1.0f, 0.0f } },
                { "back", "pelvis", "Spine", { 0.0f, 0.1f, 0.0f } },
                { "head", "back", "Head", { 0.0f, 0.6f, 0.0f } },
                { "arm_l", "back", "LeftUpperArm", { -0.2f, 0.4f, 0.0f } },
                { "elbow_l", "arm_l", "LeftLowerArm", { -0.25980762f, -0.15f, 0.0f } },
                { "hand_l", "elbow_l", "LeftHand", { -0.25980762f, -0.15f, 0.0f } },
                { "arm_r", "back", "RightUpperArm", { 0.2f, 0.4f, 0.0f } },
                { "elbow_r", "arm_r", "RightLowerArm", { 0.3f, 0.0f, 0.0f } },
                { "hand_r", "elbow_r", "RightHand", { 0.3f, 0.0f, 0.0f } },
                { "leg_l", "pelvis", "LeftUpperLeg", { -0.1f, -0.05f, 0.0f } },
                { "knee_l", "leg_l", "LeftLowerLeg", { 0.0f, -0.45f, 0.0f } },
                { "foot_l", "knee_l", "LeftFoot", { 0.0f, -0.42f, 0.0f } },
                { "leg_r", "pelvis", "RightUpperLeg", { 0.1f, -0.05f, 0.0f } },
                { "knee_r", "leg_r", "RightLowerLeg", { 0.0f, -0.45f, 0.0f } },
                { "foot_r", "knee_r", "RightFoot", { 0.0f, -0.42f, 0.0f } }
            };
            const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
            for ( size_t b=0; b<sizeof( table ) / sizeof( table[ 0 ] ); ++b )
            {
                CORE::CDataNode* pose = skeleton->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                pose->SetAttribute( "name", CORE::CString( 0 != broken && 3 == b ? "back" : table[ b ].name ) );    // two bones of one name
                pose->SetAttribute( "parent", CORE::CString( table[ b ].parent ) );
                AddNumbers( *pose, "position", table[ b ].position, 3 );
                AddNumbers( *pose, "rotation", rotation, 4 );
                if ( CORE::CString( table[ b ].role ).IsNULLOrEmpty() )
                    continue;
                CORE::CDataNode* bone = bones->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                bone->SetAttribute( "bone", CORE::CString( table[ b ].name ) );
                bone->SetAttribute( "role", CORE::CString( table[ b ].role ) );
            }

            CConversionReport report;
            report.SelectAsset( "walk.stub" );
            ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animavatarpose", "still.stub", "rec", report ) );
            ANIMATION::CAnimationClip clip;
            ASSERT_TRUE( LoadClip( "work/animavatarpose/still.clips/Still.gucanim", clip ) );
            // the muscles at their reference angles keep the arm where the avatar has it, 30 degrees below the direction of the profile
            ASSERT_TRUE( Near( RoleAngle( clip, "LeftUpperArm", 0.5f ), 0 == broken ? 30.0f : 0.0f, 0.2f ) );
            ASSERT_TRUE( ( 0 == broken ? 1u : 0u ) == CountReportItems( report, REPORTITEM_APPROXIMATION, "own) and its pose" ) );
            ASSERT_TRUE( ( 0 == broken ? 0u : 1u ) == CountReportItems( report, REPORTITEM_APPROXIMATION, "own) and the body of the muscle table" ) );
        }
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

    GUCEF_TESTFW_TESTCASE( "Animation graph: parameters and clip references are found by name, tokens round trip" )
    try
    {
        CAssetAnimationGraph graph;
        CAssetAnimationGraph::SParameter speed;
        speed.name = "speed";
        ASSERT_TRUE( 0 == graph.AddParameter( speed ) );
        ASSERT_TRUE( 0 == graph.AddParameter( speed ) );
        speed.type = "bool";
        ASSERT_TRUE( -1 == graph.AddParameter( speed ) );
        ASSERT_TRUE( 1 == graph.parameters.size() );
        ASSERT_TRUE( 0 == graph.AddClip( "A/x.uasset", "Run" ) );
        ASSERT_TRUE( 0 == graph.AddClip( "A/x.uasset", "Run" ) );
        ASSERT_TRUE( 1 == graph.AddClip( "A/x.uasset", "Walk" ) );
        ASSERT_TRUE( "@clip:12" == CAssetAnimationGraph::ClipToken( 12 ) );
        UInt32 index = 0;
        ASSERT_TRUE( CAssetAnimationGraph::ParseClipToken( "@clip:7", index ) && 7 == index );
        ASSERT_TRUE( !CAssetAnimationGraph::ParseClipToken( "@clip:", index ) );
        ASSERT_TRUE( !CAssetAnimationGraph::ParseClipToken( "clip:7", index ) );
        ASSERT_TRUE( !CAssetAnimationGraph::ParseClipToken( "@clip:7x", index ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph: the document has the clip paths in place of the tokens and is read by the runtime" )
    try
    {
        CAssetAnimationGraph graph;
        CAssetAnimationGraph::SParameter speed;
        speed.name = "speed";
        speed.hasRange = true;
        speed.minimum = 0.0f;
        speed.maximum = 600.0f;
        graph.AddParameter( speed );
        CORE::CDataNode* space = graph.AddNode( "bs", "blendSpace1D" );
        ASSERT_TRUE( GUCEF_NULL != space );
        if ( GUCEF_NULL != space )
        {
            space->SetAttribute( "parameter", "speed" );
            CORE::CDataNode* samples = space->AddChild( "samples", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* first = samples->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            first->SetAttribute( "clip", CAssetAnimationGraph::ClipToken( graph.AddClip( "", "Idle" ) ) );
            first->SetAttribute( "at", 0.0f );
            CORE::CDataNode* second = samples->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            second->SetAttribute( "clip", CAssetAnimationGraph::ClipToken( graph.AddClip( "", "Run" ) ) );
            second->SetAttribute( "at", 300.0f );
        }
        graph.root = "bs";

        CORE::CString::StringVector paths;
        paths.push_back( "/i/a.clips/Idle.gucanim" );
        paths.push_back( "/i/b.clips/Run.gucanim" );
        CORE::CDataNode document;
        CORE::CString problem;
        ASSERT_TRUE( graph.BuildDocument( paths, document, problem ) );
        ASSERT_TRUE( "animgraph" == document.GetAttributeValue( "format" ).AsString() );
        ASSERT_TRUE( 1 == document.GetAttributeValue( "version" ).AsInt32() );
        const CORE::CDataNode* parameters = document.FindChild( "parameters" );
        ASSERT_TRUE( GUCEF_NULL != parameters && 1 == parameters->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != parameters && 1 == parameters->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( Near( (*parameters->ConstBegin())->GetAttributeValue( "max" ).AsFloat32(), 600.0f, 1e-3f ) );
        const CORE::CDataNode* nodes = document.FindChild( "nodes" );
        ASSERT_TRUE( GUCEF_NULL != nodes && 1 == nodes->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != nodes && 1 == nodes->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* samples = (*nodes->ConstBegin())->FindChild( "samples" );
            ASSERT_TRUE( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() )
                ASSERT_TRUE( "/i/b.clips/Run.gucanim" == samples->GetLastChild()->GetAttributeValue( "clip" ).AsString() );
        }
        ANIMATION::CAnimationGraphDefinition definition;
        CORE::CString readProblem;
        ASSERT_TRUE( definition.Read( document, readProblem ) );

        CORE::CString::StringVector tooFew;
        tooFew.push_back( "/i/a.clips/Idle.gucanim" );
        CORE::CDataNode rejected;
        ASSERT_TRUE( !graph.BuildDocument( tooFew, rejected, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "@clip:1" ) > -1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph: a free node id is made by numbering" )
    try
    {
        CAssetAnimationGraph graph;
        ASSERT_TRUE( GUCEF_NULL != graph.AddNode( "s", "clip" ) );
        ASSERT_TRUE( GUCEF_NULL != graph.AddNode( "s#2", "clip" ) );
        ASSERT_TRUE( GUCEF_NULL == graph.AddNode( "s", "clip" ) );
        ASSERT_TRUE( GUCEF_NULL == graph.AddNode( "", "clip" ) );
        ASSERT_TRUE( "s#3" == graph.MakeUniqueNodeId( "s" ) );
        ASSERT_TRUE( "t" == graph.MakeUniqueNodeId( "t" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph: the sidecar carries the facts of the graphs of a scene" )
    try
    {
        CAssetScene scene;
        scene.m_name = "graphs";
        CAssetAnimationGraph graph;
        graph.name = "Locomotion";
        graph.units = "source:unreal";
        graph.AddClip( "", "Idle" );
        graph.AddClip( "other/x.uasset", "Run" );
        graph.drivenByGameLogic.push_back( "Speed" );
        scene.m_animationGraphs.push_back( graph );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        const CORE::CDataNode* graphs = parsed.FindChild( "animationGraphs" );
        ASSERT_TRUE( GUCEF_NULL != graphs && 1 == graphs->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != graphs && 1 == graphs->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* first = *graphs->ConstBegin();
            ASSERT_TRUE( "Locomotion" == first->GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( "source:unreal" == first->GetAttributeValueOrChildValueByName( "units" ).AsString() );
            const CORE::CDataNode* clips = first->FindChild( "clips" );
            ASSERT_TRUE( GUCEF_NULL != clips && 2 == clips->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != clips && 2 == clips->GetNrOfDirectChildNodes() )
                ASSERT_TRUE( "Run" == clips->GetLastChild()->GetAttributeValueOrChildValueByName( "animation" ).AsString() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph exporter: the clip path of an animation is predicted from the asset path and the file name rules" )
    try
    {
        const CORE::CString predicted = CAssetAnimationGraphExporter::PredictClipPath( "inter", "Content/Anim/BS_Run.uasset", "Deer Run/1" );
        const CORE::CString filePart = CAssetAnimationExporter::MakeFileName( "Deer Run/1", "clip0" ) + ".gucanim";
        ASSERT_TRUE( "inter/Content/Anim/BS_Run.clips/" + filePart == predicted );
        ASSERT_TRUE( filePart.HasChar( '/' ) < 0 );
        ASSERT_TRUE( CAssetAnimationGraphExporter::AppliesTo( CAssetScene() ) == false );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph exporter: a graph is written next to the asset with the clip paths of its clips, and the report references them" )
    try
    {
        MakeWorkFolder( "animgraphexport" );
        CAssetScene scene;
        CAssetAnimationGraph graph;
        graph.name = "Loco/Space";
        CAssetAnimationGraph::SParameter speed;
        speed.name = "speed";
        speed.hasRange = true;
        speed.minimum = 0.0f;
        speed.maximum = 600.0f;
        graph.AddParameter( speed );
        CORE::CDataNode* space = graph.AddNode( "bs", "blendSpace1D" );
        ASSERT_TRUE( GUCEF_NULL != space );
        if ( GUCEF_NULL != space )
        {
            space->SetAttribute( "parameter", "speed" );
            CORE::CDataNode* samples = space->AddChild( "samples", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* first = samples->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            first->SetAttribute( "clip", CAssetAnimationGraph::ClipToken( graph.AddClip( "Anim/a.uasset", "Idle" ) ) );
            first->SetAttribute( "at", 0.0f );
            CORE::CDataNode* second = samples->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            second->SetAttribute( "clip", CAssetAnimationGraph::ClipToken( graph.AddClip( "Anim/b.uasset", "Run" ) ) );
            second->SetAttribute( "at", 300.0f );
        }
        graph.root = "bs";
        scene.m_animationGraphs.push_back( graph );

        CConversionReport report;
        report.SelectAsset( "Anim/BS_Run.uasset" );
        ASSERT_TRUE( CAssetAnimationGraphExporter::AppliesTo( scene ) );
        ASSERT_TRUE( CAssetAnimationGraphExporter::Export( scene, "work/animgraphexport", "Anim/BS_Run.uasset", report ) );

        const CORE::CString path = "work/animgraphexport/Anim/BS_Run.animgraphs/Loco_Space.animgraph.json";
        ASSERT_TRUE( path == scene.m_animationGraphs[ 0 ].exportedPath );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Load( path, parsed ) );
        ANIMATION::CAnimationGraphDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( definition.Read( parsed, problem ) );
        const CORE::CDataNode* nodes = parsed.FindChild( "nodes" );
        ASSERT_TRUE( GUCEF_NULL != nodes && 1 == nodes->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != nodes && 1 == nodes->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* samples = (*nodes->ConstBegin())->FindChild( "samples" );
            ASSERT_TRUE( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != samples && 2 == samples->GetNrOfDirectChildNodes() )
            {
                ASSERT_TRUE( CAssetAnimationGraphExporter::PredictClipPath( "work/animgraphexport", "Anim/a.uasset", "Idle" ) == (*samples->ConstBegin())->GetAttributeValue( "clip" ).AsString() );
                ASSERT_TRUE( CAssetAnimationGraphExporter::PredictClipPath( "work/animgraphexport", "Anim/b.uasset", "Run" ) == samples->GetLastChild()->GetAttributeValue( "clip" ).AsString() );
            }
        }
        const CConversionReportEntry* entry = report.FindEntry( "Anim/BS_Run.uasset" );
        ASSERT_TRUE( GUCEF_NULL != entry && 1 == entry->files.size() );
        if ( GUCEF_NULL != entry && 1 == entry->files.size() )
            ASSERT_TRUE( 2 == entry->files[ 0 ].references.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph: program tokens round trip, a program is found by asset and name, the document has the program paths in place of the tokens" )
    try
    {
        CAssetAnimationGraph graph;
        ASSERT_TRUE( 0 == graph.AddProgram( "A/cr.uasset", "CR_Rig" ) );
        ASSERT_TRUE( 0 == graph.AddProgram( "A/cr.uasset", "CR_Rig" ) );
        ASSERT_TRUE( 1 == graph.AddProgram( "A/cr.uasset", "CR_Other" ) );
        ASSERT_TRUE( 2 == graph.programs.size() );
        ASSERT_TRUE( "@program:12" == CAssetAnimationGraph::ProgramToken( 12 ) );
        UInt32 index = 0;
        ASSERT_TRUE( CAssetAnimationGraph::ParseProgramToken( "@program:7", index ) && 7 == index );
        ASSERT_TRUE( !CAssetAnimationGraph::ParseProgramToken( "@program:", index ) );
        ASSERT_TRUE( !CAssetAnimationGraph::ParseProgramToken( "@clip:7", index ) );
        ASSERT_TRUE( !CAssetAnimationGraph::ParseProgramToken( "@program:7x", index ) );
        ASSERT_TRUE( !CAssetAnimationGraph::ParseClipToken( "@program:7", index ) );

        CORE::CDataNode* clip = graph.AddNode( "c", "clip" );
        ASSERT_TRUE( GUCEF_NULL != clip );
        if ( GUCEF_NULL != clip )
            clip->SetAttribute( "clip", CAssetAnimationGraph::ClipToken( graph.AddClip( "", "Idle" ) ) );
        CORE::CDataNode* rig = graph.AddNode( "r", "rigProgram" );
        ASSERT_TRUE( GUCEF_NULL != rig );
        if ( GUCEF_NULL != rig )
        {
            rig->SetAttribute( "input", "c" );
            rig->SetAttribute( "program", CAssetAnimationGraph::ProgramToken( 1 ) );
        }
        graph.root = "r";

        CORE::CString::StringVector clipPaths;
        clipPaths.push_back( "/i/a.clips/Idle.gucanim" );
        CORE::CString::StringVector programPaths;
        programPaths.push_back( "/i/cr.rigprogram.json" );
        programPaths.push_back( "/i/cr_other.rigprogram.json" );
        CORE::CDataNode document;
        CORE::CString problem;
        ASSERT_TRUE( graph.BuildDocument( clipPaths, programPaths, document, problem ) );
        const CORE::CDataNode* nodes = document.FindChild( "nodes" );
        ASSERT_TRUE( GUCEF_NULL != nodes && 2 == nodes->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != nodes && 2 == nodes->GetNrOfDirectChildNodes() )
        {
            ASSERT_TRUE( "/i/a.clips/Idle.gucanim" == (*nodes->ConstBegin())->GetAttributeValue( "clip" ).AsString() );
            ASSERT_TRUE( "/i/cr_other.rigprogram.json" == nodes->GetLastChild()->GetAttributeValue( "program" ).AsString() );
        }
        ANIMATION::CAnimationGraphDefinition definition;
        CORE::CString readProblem;
        ASSERT_TRUE( definition.Read( document, readProblem ) );

        // the old form without program paths refuses a graph that holds programs
        CORE::CDataNode rejected;
        ASSERT_TRUE( !graph.BuildDocument( clipPaths, rejected, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "@program:1" ) > -1 );

        CORE::CDataNode sidecar;
        graph.Serialize( sidecar );
        const CORE::CDataNode* programs = sidecar.FindChild( "programs" );
        ASSERT_TRUE( GUCEF_NULL != programs && 2 == programs->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != programs && 2 == programs->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( "CR_Other" == programs->GetLastChild()->GetAttributeValueOrChildValueByName( "program" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph exporter: the rig program path is predicted as the rig document exporter writes it, and the report references it" )
    try
    {
        MakeWorkFolder( "animgraphprogram" );
        CAssetScene scene;
        CAssetAnimationGraph graph;
        graph.name = "Rigged";
        CORE::CDataNode* clip = graph.AddNode( "c", "clip" );
        ASSERT_TRUE( GUCEF_NULL != clip );
        if ( GUCEF_NULL != clip )
            clip->SetAttribute( "clip", CAssetAnimationGraph::ClipToken( graph.AddClip( "Anim/a.uasset", "Idle" ) ) );
        CORE::CDataNode* rig = graph.AddNode( "r", "rigProgram" );
        ASSERT_TRUE( GUCEF_NULL != rig );
        if ( GUCEF_NULL != rig )
        {
            rig->SetAttribute( "input", "c" );
            rig->SetAttribute( "program", CAssetAnimationGraph::ProgramToken( graph.AddProgram( "Rigs/CR_Foot.uasset", "CR Foot" ) ) );
        }
        graph.root = "r";
        scene.m_animationGraphs.push_back( graph );

        CConversionReport report;
        report.SelectAsset( "Anim/ABP_Foot.uasset" );
        ASSERT_TRUE( CAssetAnimationGraphExporter::Export( scene, "work/animgraphprogram", "Anim/ABP_Foot.uasset", report ) );
        const CORE::CString predicted = CAssetRigDocumentExporter::PredictDocumentPath( "work/animgraphprogram", "Rigs/CR_Foot.uasset", CAssetRigDocument::KindRigProgram, "CR Foot", CORE::CString::Empty );
        ASSERT_TRUE( !predicted.IsNULLOrEmpty() && predicted.HasSubstr( ".rigprogram.json" ) > -1 );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Load( scene.m_animationGraphs[ 0 ].exportedPath, parsed ) );
        const CORE::CDataNode* nodes = parsed.FindChild( "nodes" );
        ASSERT_TRUE( GUCEF_NULL != nodes && 2 == nodes->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != nodes && 2 == nodes->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( predicted == nodes->GetLastChild()->GetAttributeValue( "program" ).AsString() );
        const CConversionReportEntry* entry = report.FindEntry( "Anim/ABP_Foot.uasset" );
        ASSERT_TRUE( GUCEF_NULL != entry && 1 == entry->files.size() );
        if ( GUCEF_NULL != entry && 1 == entry->files.size() )
        {
            ASSERT_TRUE( 2 == entry->files[ 0 ].references.size() );
            bool referencesProgram = false;
            for ( size_t r=0; r<entry->files[ 0 ].references.size(); ++r )
                referencesProgram = referencesProgram || predicted == entry->files[ 0 ].references[ r ];
            ASSERT_TRUE( referencesProgram );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation graph exporter: a clip of the asset itself uses the file the clip exporter recorded; a graph the runtime rejects is an error and writes nothing" )
    try
    {
        MakeWorkFolder( "animgraphown" );
        CAssetScene scene;
        CORE::CDataNode* facts = scene.m_rig.AddChild( CAssetAnimationExporter::FactsName, GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* clips = facts->AddChild( "clips", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* clipFacts = clips->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        clipFacts->SetAttribute( "file", "hero.clips/Walk_2.gucanim" );
        clipFacts->SetAttribute( "name", "Walk" );

        CAssetAnimationGraph graph;
        graph.name = "Own";
        CORE::CDataNode* clipNode = graph.AddNode( "c", "clip" );
        ASSERT_TRUE( GUCEF_NULL != clipNode );
        if ( GUCEF_NULL != clipNode )
            clipNode->SetAttribute( "clip", CAssetAnimationGraph::ClipToken( graph.AddClip( "", "Walk" ) ) );
        graph.root = "c";
        scene.m_animationGraphs.push_back( graph );

        CAssetAnimationGraph empty;
        empty.name = "Broken";
        CORE::CDataNode* space = empty.AddNode( "bs", "blendSpace1D" );
        if ( GUCEF_NULL != space )
            space->SetAttribute( "parameter", "x" );
        empty.root = "bs";
        scene.m_animationGraphs.push_back( empty );

        CConversionReport report;
        report.SelectAsset( "hero.stub" );
        ASSERT_FALSE( CAssetAnimationGraphExporter::Export( scene, "work/animgraphown", "hero.stub", report ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.FileExists( "work/animgraphown/hero.animgraphs/Own.animgraph.json" ) );
        ASSERT_FALSE( vfs.FileExists( "work/animgraphown/hero.animgraphs/Broken.animgraph.json" ) );
        ASSERT_TRUE( scene.m_animationGraphs[ 1 ].exportedPath.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == report.GetItemCount( REPORTITEM_ERROR ) );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Load( "work/animgraphown/hero.animgraphs/Own.animgraph.json", parsed ) );
        const CORE::CDataNode* nodes = parsed.FindChild( "nodes" );
        ASSERT_TRUE( GUCEF_NULL != nodes && 1 == nodes->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != nodes && 1 == nodes->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( "work/animgraphown/hero.clips/Walk_2.gucanim" == (*nodes->ConstBegin())->GetAttributeValue( "clip" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the normalisation converts a socket like the local transform of a child node" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem::Unreal();
        const UInt32 root = AddNode( scene, "root", -1, 0.0f, 0.0f, 0.0f );
        const UInt32 hand = AddNode( scene, "hand_r", (Int32) root, 0.0f, 0.0f, 100.0f );
        // a child node placed where the socket is
        const UInt32 probe = AddNode( scene, "probe", (Int32) hand, 10.0f, 0.0f, 0.0f );
        scene.m_nodes[ probe ].transform.rotation = About( 2, 90.0f );
        CAssetSocket socket;
        socket.name = "weapon_r";
        socket.node = hand;
        socket.translation[ 0 ] = 10.0f;
        socket.rotation[ 0 ] = scene.m_nodes[ probe ].transform.rotation.x;
        socket.rotation[ 1 ] = scene.m_nodes[ probe ].transform.rotation.y;
        socket.rotation[ 2 ] = scene.m_nodes[ probe ].transform.rotation.z;
        socket.rotation[ 3 ] = scene.m_nodes[ probe ].transform.rotation.w;
        scene.m_sockets.push_back( socket );

        CConversionReport report;
        report.SelectAsset( "sockets.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( 1 == scene.m_sockets.size() );
        const MATH::TFloat32Transform3D converted = scene.m_sockets[ 0 ].GetTransform();
        const MATH::TFloat32Transform3D& expected = scene.m_nodes[ probe ].transform;
        ASSERT_TRUE( fabsf( converted.position.x - expected.position.x ) < 1.0e-5f && fabsf( converted.position.y - expected.position.y ) < 1.0e-5f &&
                     fabsf( converted.position.z - expected.position.z ) < 1.0e-5f );
        // the translation is in metres now: 10 cm
        ASSERT_TRUE( fabsf( converted.position.x * converted.position.x + converted.position.y * converted.position.y + converted.position.z * converted.position.z - 0.01f ) < 1.0e-5f );
        const Float32 dot = converted.rotation.x * expected.rotation.x + converted.rotation.y * expected.rotation.y +
                            converted.rotation.z * expected.rotation.z + converted.rotation.w * expected.rotation.w;
        ASSERT_TRUE( fabsf( fabsf( dot ) - 1.0f ) < 1.0e-5f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the clip exporter writes the sockets of a skeleton as a socket set next to the skeleton, a socket below a node that is no joint is expressed in the joint above it" )
    try
    {
        MakeWorkFolder( "animsockets" );
        CAssetScene scene;
        scene.m_provenance.packId = "sockets";
        const UInt32 root = AddNode( scene, "root", -1, 0.0f, 1.0f, 0.0f );
        const UInt32 hand = AddNode( scene, "hand_r", (Int32) root, 0.5f, 0.0f, 0.0f );
        const UInt32 mount = AddNode( scene, "mount", (Int32) hand, 0.0f, 0.25f, 0.0f );
        GUCEF::vector< UInt32 > joints;
        joints.push_back( root );
        joints.push_back( hand );
        AddSkin( scene, "body", joints );

        CAssetSocket weapon;
        weapon.name = "weapon_r";
        weapon.node = hand;
        weapon.translation[ 0 ] = 0.1f;
        scene.m_sockets.push_back( weapon );
        CAssetSocket effect;
        effect.name = "fx_tip";
        effect.node = mount;
        effect.translation[ 2 ] = 0.5f;
        scene.m_sockets.push_back( effect );

        CConversionReport report;
        report.SelectAsset( "hero.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::AppliesTo( scene ) );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animsockets", "hero.stub", "rec", report ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.FileExists( "work/animsockets/hero.gucskel.json" ) && vfs.FileExists( "work/animsockets/hero.sockets.json" ) );

        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( "work/animsockets/hero.sockets.json", document ) );
        ANIMATION::CSocketSet set;
        ASSERT_TRUE( set.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 2 == set.sockets.size() );
        const ANIMATION::CSocketSet::SSocket* first = set.FindSocket( "weapon_r" );
        ASSERT_TRUE( GUCEF_NULL != first && "hand_r" == first->bone && fabsf( first->offset.position.x - 0.1f ) < 1.0e-5f );
        const ANIMATION::CSocketSet::SSocket* second = set.FindSocket( "fx_tip" );
        ASSERT_TRUE( GUCEF_NULL != second && "hand_r" == second->bone );
        if ( GUCEF_NULL != second )
            ASSERT_TRUE( fabsf( second->offset.position.y - 0.25f ) < 1.0e-5f && fabsf( second->offset.position.z - 0.5f ) < 1.0e-5f );

        const CConversionReportEntry* entry = report.FindEntry( "hero.stub" );
        bool referenced = false;
        if ( GUCEF_NULL != entry )
            for ( size_t f=0; f<entry->files.size(); ++f )
                if ( entry->files[ f ].path == "work/animsockets/hero.sockets.json" )
                    referenced = 1 == entry->files[ f ].references.size() && entry->files[ f ].references[ 0 ] == "work/animsockets/hero.gucskel.json";
        ASSERT_TRUE( referenced );
        const CORE::CDataNode* animation = scene.m_rig.FindChild( "animation" );
        const CORE::CDataNode* skeletons = GUCEF_NULL == animation ? GUCEF_NULL : animation->FindChild( "skeletons" );
        ASSERT_TRUE( GUCEF_NULL != skeletons && 1 == skeletons->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != skeletons && 1 == skeletons->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( 2 == (*skeletons->ConstBegin())->GetAttributeValue( "sockets" ).AsUInt32() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the sockets of a scene without joints are written as a socket set on the origin of the model, with the world transform of their node" )
    try
    {
        MakeWorkFolder( "originsockets" );
        CAssetScene scene;
        const UInt32 gun = AddNode( scene, "SM_Gun", -1, 1.0f, 0.0f, 0.0f );
        const UInt32 barrel = AddNode( scene, "barrel", (Int32) gun, 0.0f, 0.5f, 0.0f );
        CAssetSocket muzzle;
        muzzle.name = "Muzzle";
        muzzle.node = gun;
        muzzle.translation[ 2 ] = 0.06f;
        scene.m_sockets.push_back( muzzle );
        CAssetSocket tip;
        tip.name = "Tip";
        tip.node = barrel;
        tip.translation[ 0 ] = 0.25f;
        scene.m_sockets.push_back( tip );

        ASSERT_TRUE( CAssetSocketExporter::AppliesTo( scene ) && 2 == CAssetSocketExporter::CountOriginSockets( scene ) );
        ASSERT_TRUE( "work/originsockets/Props/gun.sockets.json" == CAssetSocketExporter::GetSocketsPath( "work/originsockets", "Props/gun.stub" ) );
        CConversionReport report;
        report.SelectAsset( "Props/gun.stub" );
        ASSERT_TRUE( 2 == CAssetSocketExporter::Export( scene, "work/originsockets", "Props/gun.stub", report ) );
        ASSERT_FALSE( report.HasFailures() );

        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( "work/originsockets/Props/gun.sockets.json", document ) );
        ANIMATION::CSocketSet set;
        ASSERT_TRUE( set.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 2 == set.sockets.size() );
        const ANIMATION::CSocketSet::SSocket* first = set.FindSocket( "Muzzle" );
        ASSERT_TRUE( GUCEF_NULL != first && first->IsOnOrigin() );
        if ( GUCEF_NULL != first )
            ASSERT_TRUE( fabsf( first->offset.position.x - 1.0f ) < 1.0e-5f && fabsf( first->offset.position.y ) < 1.0e-5f && fabsf( first->offset.position.z - 0.06f ) < 1.0e-5f );
        const ANIMATION::CSocketSet::SSocket* second = set.FindSocket( "Tip" );
        ASSERT_TRUE( GUCEF_NULL != second && second->IsOnOrigin() );
        if ( GUCEF_NULL != second )
            ASSERT_TRUE( fabsf( second->offset.position.x - 1.25f ) < 1.0e-5f && fabsf( second->offset.position.y - 0.5f ) < 1.0e-5f );
        const CConversionReportEntry* gunEntry = report.FindEntry( "Props/gun.stub" );
        bool listed = false;
        if ( GUCEF_NULL != gunEntry )
            for ( size_t f=0; f<gunEntry->files.size(); ++f )
                listed = listed || gunEntry->files[ f ].path == "work/originsockets/Props/gun.sockets.json";
        ASSERT_TRUE( listed );

        // no sockets, no file and no step
        CAssetScene bare;
        AddNode( bare, "plain", -1, 0.0f, 0.0f, 0.0f );
        ASSERT_FALSE( CAssetSocketExporter::AppliesTo( bare ) );
        CConversionReport bareReport;
        bareReport.SelectAsset( "plain.stub" );
        ASSERT_TRUE( 0 == CAssetSocketExporter::Export( bare, "work/originsockets", "plain.stub", bareReport ) );
        ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "work/originsockets/plain.sockets.json" ) );

        // a socket on a node that is not in the scene is left out
        CAssetScene broken;
        AddNode( broken, "plain", -1, 0.0f, 0.0f, 0.0f );
        CAssetSocket lost;
        lost.name = "Lost";
        lost.node = 42;
        broken.m_sockets.push_back( lost );
        CConversionReport brokenReport;
        brokenReport.SelectAsset( "broken.stub" );
        ASSERT_TRUE( 0 == CAssetSocketExporter::Export( broken, "work/originsockets", "broken.stub", brokenReport ) );
        ASSERT_TRUE( 1 == brokenReport.GetItemCount( REPORTITEM_WARNING ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: the sockets of a skinned asset that hang on no joint join the socket set of the skeleton, those below a joint stay with their bone" )
    try
    {
        MakeWorkFolder( "originmixed" );
        CAssetScene scene;
        scene.m_provenance.packId = "sockets";
        const UInt32 root = AddNode( scene, "root", -1, 0.0f, 1.0f, 0.0f );
        const UInt32 hand = AddNode( scene, "hand_r", (Int32) root, 0.5f, 0.0f, 0.0f );
        const UInt32 prop = AddNode( scene, "prop", -1, 2.0f, 0.0f, 0.0f );
        GUCEF::vector< UInt32 > joints;
        joints.push_back( root );
        joints.push_back( hand );
        AddSkin( scene, "body", joints );
        CAssetSocket weapon;
        weapon.name = "weapon_r";
        weapon.node = hand;
        weapon.translation[ 0 ] = 0.1f;
        scene.m_sockets.push_back( weapon );
        CAssetSocket mount;
        mount.name = "Mount";
        mount.node = prop;
        mount.translation[ 1 ] = 0.3f;
        scene.m_sockets.push_back( mount );

        ASSERT_TRUE( 1 == CAssetSocketExporter::CountOriginSockets( scene ) );
        CConversionReport report;
        report.SelectAsset( "hero.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/originmixed", "hero.stub", "rec", report ) );
        ASSERT_TRUE( 1 == CAssetSocketExporter::Export( scene, "work/originmixed", "hero.stub", report ) );
        ASSERT_FALSE( report.HasFailures() );

        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( "work/originmixed/hero.sockets.json", document ) );
        ANIMATION::CSocketSet set;
        ASSERT_TRUE( set.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 2 == set.sockets.size() );
        const ANIMATION::CSocketSet::SSocket* bound = set.FindSocket( "weapon_r" );
        ASSERT_TRUE( GUCEF_NULL != bound && "hand_r" == bound->bone );
        const ANIMATION::CSocketSet::SSocket* origin = set.FindSocket( "Mount" );
        ASSERT_TRUE( GUCEF_NULL != origin && origin->IsOnOrigin() );
        if ( GUCEF_NULL != origin )
            ASSERT_TRUE( fabsf( origin->offset.position.x - 2.0f ) < 1.0e-5f && fabsf( origin->offset.position.y - 0.3f ) < 1.0e-5f );

        // the file keeps its reference to the skeleton and is listed once
        const CConversionReportEntry* entry = report.FindEntry( "hero.stub" );
        UInt32 listed = 0;
        bool referenced = false;
        if ( GUCEF_NULL != entry )
            for ( size_t f=0; f<entry->files.size(); ++f )
                if ( entry->files[ f ].path == "work/originmixed/hero.sockets.json" )
                {
                    ++listed;
                    referenced = 1 == entry->files[ f ].references.size() && entry->files[ f ].references[ 0 ] == "work/originmixed/hero.gucskel.json";
                }
        ASSERT_TRUE( 1 == listed && referenced );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sockets: removing the node of a socket removes the socket, the others follow the node indices; the sidecar carries them" )
    try
    {
        CAssetScene scene;
        scene.m_name = "sockets";
        const UInt32 root = AddNode( scene, "root", -1, 0.0f, 0.0f, 0.0f );
        const UInt32 extra = AddNode( scene, "extra", (Int32) root, 0.0f, 0.0f, 0.0f );
        const UInt32 hand = AddNode( scene, "hand_r", (Int32) root, 0.0f, 0.0f, 0.0f );
        CAssetSocket gone;
        gone.name = "gone";
        gone.node = extra;
        scene.m_sockets.push_back( gone );
        CAssetSocket kept;
        kept.name = "kept";
        kept.node = hand;
        kept.translation[ 1 ] = 2.0f;
        scene.m_sockets.push_back( kept );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        const CORE::CDataNode* sockets = parsed.FindChild( "sockets" );
        ASSERT_TRUE( GUCEF_NULL != sockets && 2 == sockets->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != sockets && 2 == sockets->GetNrOfDirectChildNodes() )
        {
            ASSERT_TRUE( "hand_r" == sockets->GetLastChild()->GetAttributeValueOrChildValueByName( "node" ).AsString() );
            const CORE::CDataNode* translation = sockets->GetLastChild()->FindChild( "translation" );
            ASSERT_TRUE( GUCEF_NULL != translation && 3 == translation->GetNrOfDirectChildNodes() );
        }

        CAssetScene::TUInt32Set removed;
        removed.insert( extra );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removed ) );
        ASSERT_TRUE( 1 == scene.m_sockets.size() && "kept" == scene.m_sockets[ 0 ].name && 1 == scene.m_sockets[ 0 ].node );
        ASSERT_TRUE( "hand_r" == scene.m_nodes[ scene.m_sockets[ 0 ].node ].name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Events: events, state events, sync markers and extras of an animation reach the skeleton space clip and the role space clips; the sidecar counts them" )
    try
    {
        // a skeleton space clip
        MakeWorkFolder( "animevents" );
        CAssetScene scene;
        const UInt32 root = AddNode( scene, "Crate", -1, 0.0f, 0.0f, 0.0f );
        GUCEF::vector< UInt32 > joints;
        joints.push_back( root );
        const UInt32 lid = AddNode( scene, "Lid", (Int32) root, 0.0f, 1.0f, 0.0f );
        joints.push_back( lid );
        AddSkin( scene, "Crate", joints );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        GUCEF::vector< Float32 > values;
        PushRotation( values, About( 0, 0.0f ) );
        PushRotation( values, About( 0, 45.0f ) );
        CAssetAnimation animation;
        animation.name = "Open";
        animation.frameRate = 30.0f;
        animation.channels.push_back( Channel( lid, ANIMATIONPATH_ROTATION, ANIMATIONINTERPOLATION_LINEAR, times, 2, &values[ 0 ], (UInt32) values.size() ) );
        CAssetAnimationEvent step( 0.25f, "footstep" );
        step.intValue = 2;
        step.floatValue = 0.5f;
        step.stringValue = "left";
        animation.events.push_back( step );
        CAssetAnimationEvent state( 0.5f, "Window" );
        state.duration = 0.25f;
        animation.events.push_back( state );
        CAssetAnimationEvent late( 3.0f, "late" );
        animation.events.push_back( late );
        animation.events.push_back( CAssetAnimationEvent( -1.0f, "early" ) );
        animation.events.push_back( CAssetAnimationEvent( 0.5f, CORE::CString::Empty ) );
        animation.syncMarkers.push_back( CAssetSyncMarker( "LeftDown", 0.1f ) );
        animation.syncMarkers.push_back( CAssetSyncMarker( "RightDown", 0.6f ) );
        animation.extras.SetAttribute( "rateScale", 0.5f );
        animation.extras.AddChild( "origin", GUCEF_DATATYPE_OBJECT )->SetAttribute( "engine", CORE::CString( "test" ) );
        scene.m_animations.push_back( animation );

        CConversionReport report;
        report.SelectAsset( "crate.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( scene, "work/animevents", "crate.stub", "rec", report ) );
        ANIMATION::CAnimationClip clip;
        ASSERT_TRUE( LoadClip( "work/animevents/crate.clips/Open.gucanim", clip ) );
        const ANIMATION::CAnimationEventTrack& events = clip.GetEvents();
        // footstep, Window.begin, Window.end and the late event moved to the end; the two without time or name are gone
        ASSERT_TRUE( 4 == events.GetEventCount() );
        if ( 4 == events.GetEventCount() )
        {
            ASSERT_TRUE( "footstep" == events.GetEventName( 0 ) && Near( events.GetEvent( 0 ).time, 0.25f, 1e-5f ) && 2 == events.GetEvent( 0 ).intValue );
            ASSERT_TRUE( Near( events.GetEvent( 0 ).floatValue, 0.5f, 1e-5f ) && "left" == events.GetEventString( 0 ) );
            ASSERT_TRUE( "Window.begin" == events.GetEventName( 1 ) && Near( events.GetEvent( 1 ).time, 0.5f, 1e-5f ) );
            ASSERT_TRUE( "Window.end" == events.GetEventName( 2 ) && Near( events.GetEvent( 2 ).time, 0.75f, 1e-5f ) );
            ASSERT_TRUE( "late" == events.GetEventName( 3 ) && Near( events.GetEvent( 3 ).time, 1.0f, 1e-5f ) );
        }
        const ANIMATION::CSyncMarkerTrack& markers = clip.GetSyncMarkers();
        ASSERT_TRUE( 2 == markers.GetMarkerCount() );
        if ( 2 == markers.GetMarkerCount() )
            ASSERT_TRUE( "LeftDown" == markers.GetMarkerName( 0 ) && Near( markers.GetMarker( 1 ).time, 0.6f, 1e-5f ) );
        ASSERT_TRUE( Near( clip.GetExtras().GetAttributeValueOrChildValueByName( "rateScale" ).AsFloat32(), 0.5f, 1e-5f ) );
        ASSERT_TRUE( GUCEF_NULL != clip.GetExtras().FindChild( "origin" ) && GUCEF_NULL != clip.GetExtras().FindChild( "provenance" ) );

        // the facts of the clip and the summary of the sidecar count what the clip has
        const CORE::CDataNode* facts = scene.m_rig.FindChild( CAssetAnimationExporter::FactsName );
        ASSERT_TRUE( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != facts && GUCEF_NULL != facts->FindChild( "clips" ) && 1 == facts->FindChild( "clips" )->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode& fact = *(*facts->FindChild( "clips" )->ConstBegin());
            ASSERT_TRUE( 4 == fact.GetAttributeValueOrChildValueByName( "events" ).AsUInt32() && 2 == fact.GetAttributeValueOrChildValueByName( "syncMarkers" ).AsUInt32() );
        }
        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        const CORE::CDataNode* summary = sidecar.FindChild( "summary" );
        const CORE::CDataNode* summaryClips = GUCEF_NULL == summary ? GUCEF_NULL : summary->FindChild( "clips" );
        ASSERT_TRUE( GUCEF_NULL != summaryClips && 1 == summaryClips->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != summaryClips && 1 == summaryClips->GetNrOfDirectChildNodes() )
            ASSERT_TRUE( 5 == summaryClips->GetFirstChild()->GetAttributeValueOrChildValueByName( "events" ).AsUInt32() && 2 == summaryClips->GetFirstChild()->GetAttributeValueOrChildValueByName( "syncMarkers" ).AsUInt32() );

        // the events of a clip read back into an animation
        CAssetAnimation read;
        CAssetClipBuilder::ReadEvents( clip, read );
        ASSERT_TRUE( 4 == read.events.size() && 2 == read.syncMarkers.size() );
        ASSERT_TRUE( Near( read.extras.GetAttributeValueOrChildValueByName( "rateScale" ).AsFloat32(), 0.5f, 1e-5f ) );
        ASSERT_TRUE( GUCEF_NULL == read.extras.FindChild( "provenance" ) && GUCEF_NULL != read.extras.FindChild( "origin" ) );

        // role space clips: the events travel through the retargeting and the baking, the extras are put on the baked clip
        MakeWorkFolder( "animeventsrole" );
        CAssetScene tailed;
        BuildTailedHumanoid( tailed );
        CAssetAnimation turn;
        turn.name = "Turn";
        turn.frameRate = 30.0f;
        Float32 turnTimes[ 5 ];
        GUCEF::vector< Float32 > turnValues;
        for ( UInt32 k=0; k<5; ++k )
        {
            turnTimes[ k ] = 0.25f * k;
            PushRotation( turnValues, About( 1, 22.5f * k ) );
        }
        turn.channels.push_back( Channel( 0, ANIMATIONPATH_ROTATION, ANIMATIONINTERPOLATION_LINEAR, turnTimes, 5, &turnValues[ 0 ], (UInt32) turnValues.size() ) );
        turn.events.push_back( CAssetAnimationEvent( 0.5f, "mid" ) );
        turn.syncMarkers.push_back( CAssetSyncMarker( "Half", 0.5f ) );
        turn.extras.SetAttribute( "rateScale", 2.0f );
        tailed.m_animations.push_back( turn );
        CConversionReport roleReport;
        roleReport.SelectAsset( "tail.stub" );
        ASSERT_TRUE( CAssetAnimationExporter::Export( tailed, "work/animeventsrole", "tail.stub", "rec", roleReport ) );
        ANIMATION::CAnimationClip body;
        ANIMATION::CAnimationClip tail;
        ASSERT_TRUE( LoadClip( "work/animeventsrole/tail.clips/Turn.gucanim", body ) && LoadClip( "work/animeventsrole/tail.clips/Turn.serpent.gucanim", tail ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_ROLE == body.GetInfo().space );
        ASSERT_TRUE( 1 == body.GetEvents().GetEventCount() && 1 == tail.GetEvents().GetEventCount() && 1 == body.GetSyncMarkers().GetMarkerCount() && 1 == tail.GetSyncMarkers().GetMarkerCount() );
        ASSERT_TRUE( Near( body.GetExtras().GetAttributeValueOrChildValueByName( "rateScale" ).AsFloat32(), 2.0f, 1e-5f ) && Near( tail.GetExtras().GetAttributeValueOrChildValueByName( "rateScale" ).AsFloat32(), 2.0f, 1e-5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
