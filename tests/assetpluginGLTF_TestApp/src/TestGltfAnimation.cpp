/*
 *  assetpluginGLTF_TestApp: Test application for the glTF 2.0 asset converter plugin (assetpluginGLTF)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#include "AssetConverterLib_CPackIndexClipRecords.h"
#define ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H ? */

#include "TestGltfSupport.h"
#include "TestGltfAnimation.h"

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
typedef GUCEF::vector< Float32 > TFloats;

const Float32 Pi = 3.14159265358979f;

struct SNodeRow
{
    const char* name;
    Int32 parent;
    Float32 x;
    Float32 y;
    Float32 z;
};

/** A humanoid in centimetres below an armature node that scales to metres: a T pose facing +Z, hips at 1 m */
const SNodeRow Humanoid[] =
{
    { "Armature", -1, 0, 0, 0 },
    { "mixamorig:Hips", 0, 0, 100, 0 }, { "mixamorig:Spine", 1, 0, 10, 0 }, { "mixamorig:Spine1", 2, 0, 15, 0 }, { "mixamorig:Neck", 3, 0, 25, 0 }, { "mixamorig:Head", 4, 0, 10, 0 },
    { "mixamorig:LeftShoulder", 3, 5, 20, 0 }, { "mixamorig:LeftArm", 6, 10, 0, 0 }, { "mixamorig:LeftForeArm", 7, 28, 0, 0 }, { "mixamorig:LeftHand", 8, 26, 0, 0 },
    { "mixamorig:RightShoulder", 3, -5, 20, 0 }, { "mixamorig:RightArm", 10, -10, 0, 0 }, { "mixamorig:RightForeArm", 11, -28, 0, 0 }, { "mixamorig:RightHand", 12, -26, 0, 0 },
    { "mixamorig:LeftUpLeg", 1, 9, -5, 0 }, { "mixamorig:LeftLeg", 14, 0, -45, 0 }, { "mixamorig:LeftFoot", 15, 0, -45, 0 }, { "mixamorig:LeftToeBase", 16, 0, -5, 12 },
    { "mixamorig:RightUpLeg", 1, -9, -5, 0 }, { "mixamorig:RightLeg", 18, 0, -45, 0 }, { "mixamorig:RightFoot", 19, 0, -45, 0 }, { "mixamorig:RightToeBase", 20, 0, -5, 12 }
};
const UInt32 HumanoidNodes = sizeof( Humanoid ) / sizeof( Humanoid[ 0 ] );

const UInt32 NodeHips = 1;
const UInt32 NodeSpine = 2;
const UInt32 NodeLeftArm = 7;
const UInt32 NodeLeftUpLeg = 14;

/** A rig whose names say nothing and whose shape is no body */
const SNodeRow Generic[] = { { "Bone_000", -1, 0, 0, 0 }, { "Bone_001", 0, 0, 100, 0 } };

CORE::CString
Number( Float32 value )
{
    return CCanonicalJson::FormatFloat32( value );
}

/** Writes a glTF with a skin over every node but a root named "Armature" (which scales by 0.01) and keyed animations */
class CGltfBuilder
{
    public:

    CGltfBuilder( const SNodeRow* rows, UInt32 count )
        : m_rows( rows ), m_count( count ), m_scale( CORE::CString( rows[ 0 ].name ) == "Armature" ? 0.01f : 1.0f ), m_data(), m_views(), m_accessors(), m_animations(), m_samplers(), m_channels(), m_name()
    {
    }

    void BeginAnimation( const CORE::CString& name )
    {
        EndAnimation();
        m_name = name;
    }

    void AddChannel( UInt32 node, const char* path, const char* interpolation, const TFloats& times, const TFloats& values )
    {
        const UInt32 input = AddAccessor( times, 1, "SCALAR" );
        const UInt32 components = CORE::CString( path ) == "rotation" ? 4 : 3;
        const UInt32 output = AddAccessor( values, components, 4 == components ? "VEC4" : "VEC3" );
        const UInt32 sampler = (UInt32) m_samplers.size();
        m_samplers.push_back( "{\"input\":" + CORE::UInt32ToString( input ) + ",\"output\":" + CORE::UInt32ToString( output ) + ",\"interpolation\":\"" + interpolation + "\"}" );
        m_channels.push_back( "{\"sampler\":" + CORE::UInt32ToString( sampler ) + ",\"target\":{\"node\":" + CORE::UInt32ToString( node ) + ",\"path\":\"" + path + "\"}}" );
    }

    bool Write( const CORE::CString& relativeFolder, const CORE::CString& stem )
    {
        EndAnimation();

        // the skin: every node but the armature, with the inverse of its world bind matrix
        CORE::CString joints;
        TFloats matrices;
        const UInt32 first = 1.0f == m_scale ? 0 : 1;
        for ( UInt32 n=first; n<m_count; ++n )
        {
            joints += ( n > first ? "," : "" ) + CORE::UInt32ToString( n );
            Float32 x = 0, y = 0, z = 0;
            for ( Int32 p=(Int32) n; p>=0; p=m_rows[ p ].parent )
            {
                x += m_rows[ p ].x;
                y += m_rows[ p ].y;
                z += m_rows[ p ].z;
            }
            const Float32 inverse = 1.0f / m_scale;
            const Float32 m[ 16 ] = { inverse,0,0,0, 0,inverse,0,0, 0,0,inverse,0, -x,-y,-z,1 };
            matrices.insert( matrices.end(), m, m + 16 );
        }
        const UInt32 bind = AddAccessor( matrices, 16, "MAT4" );

        CORE::CString nodes;
        for ( UInt32 n=0; n<m_count; ++n )
        {
            CORE::CString node = CORE::CString( "{\"name\":\"" ) + m_rows[ n ].name + "\",\"translation\":[" + Number( m_rows[ n ].x ) + "," + Number( m_rows[ n ].y ) + "," + Number( m_rows[ n ].z ) + "]";
            if ( 0 == n && 1.0f != m_scale )
                node += ",\"scale\":[0.01,0.01,0.01]";
            CORE::CString children;
            for ( UInt32 c=0; c<m_count; ++c )
                if ( m_rows[ c ].parent == (Int32) n )
                    children += ( children.IsNULLOrEmpty() ? "" : "," ) + CORE::UInt32ToString( c );
            if ( !children.IsNULLOrEmpty() )
                node += ",\"children\":[" + children + "]";
            nodes += ( n > 0 ? "," : "" ) + node + "}";
        }

        const CORE::CString json = "{\"asset\":{\"version\":\"2.0\"},\"scene\":0,\"scenes\":[{\"nodes\":[0]}],\"nodes\":[" + nodes + "],"
            "\"skins\":[{\"name\":\"Body\",\"joints\":[" + joints + "],\"inverseBindMatrices\":" + CORE::UInt32ToString( bind ) + "}],"
            "\"animations\":[" + Join( m_animations ) + "],\"accessors\":[" + Join( m_accessors ) + "],\"bufferViews\":[" + Join( m_views ) + "],"
            "\"buffers\":[{\"uri\":\"" + stem + ".bin\",\"byteLength\":" + CORE::UInt32ToString( (UInt32) ( m_data.size() * sizeof( Float32 ) ) ) + "}]}";
        return WriteWorkText( relativeFolder + "/" + stem + ".gltf", json ) &&
               WriteWorkFile( relativeFolder + "/" + stem + ".bin", &m_data[ 0 ], (UInt32) ( m_data.size() * sizeof( Float32 ) ) );
    }

    private:

    static CORE::CString Join( const CORE::CString::StringVector& parts )
    {
        CORE::CString text;
        for ( size_t i=0; i<parts.size(); ++i )
            text += ( i > 0 ? "," : "" ) + parts[ i ];
        return text;
    }

    UInt32 AddAccessor( const TFloats& values, UInt32 components, const char* type )
    {
        const UInt32 index = (UInt32) m_accessors.size();
        const UInt32 offset = (UInt32) ( m_data.size() * sizeof( Float32 ) );
        m_data.insert( m_data.end(), values.begin(), values.end() );
        m_views.push_back( "{\"buffer\":0,\"byteOffset\":" + CORE::UInt32ToString( offset ) + ",\"byteLength\":" + CORE::UInt32ToString( (UInt32) ( values.size() * sizeof( Float32 ) ) ) + "}" );
        CORE::CString accessor = "{\"bufferView\":" + CORE::UInt32ToString( index ) + ",\"componentType\":5126,\"count\":" + CORE::UInt32ToString( (UInt32) ( values.size() / components ) ) + ",\"type\":\"" + type + "\"";
        if ( 1 == components )
            accessor += ",\"min\":[" + Number( values.front() ) + "],\"max\":[" + Number( values.back() ) + "]";
        m_accessors.push_back( accessor + "}" );
        return index;
    }

    void EndAnimation( void )
    {
        if ( !m_channels.empty() )
            m_animations.push_back( "{\"name\":\"" + m_name + "\",\"samplers\":[" + Join( m_samplers ) + "],\"channels\":[" + Join( m_channels ) + "]}" );
        m_samplers.clear();
        m_channels.clear();
    }

    private:

    const SNodeRow* m_rows;
    UInt32 m_count;
    Float32 m_scale;
    TFloats m_data;
    CORE::CString::StringVector m_views;
    CORE::CString::StringVector m_accessors;
    CORE::CString::StringVector m_animations;
    CORE::CString::StringVector m_samplers;
    CORE::CString::StringVector m_channels;
    CORE::CString m_name;
};

void
Push( TFloats& values, Float32 a )
{
    values.push_back( a );
}

void
Push3( TFloats& values, Float32 a, Float32 b, Float32 c )
{
    values.push_back( a );
    values.push_back( b );
    values.push_back( c );
}

void
PushRotation( TFloats& values, UInt32 axis, Float32 degrees )
{
    const Float32 half = degrees * Pi / 360.0f;
    for ( UInt32 i=0; i<3; ++i )
        values.push_back( i == axis ? sinf( half ) : 0.0f );
    values.push_back( cosf( half ) );
}

/** "Walk": the hips 1.5 m forward, a leg swing, a stepped spine and a cubic arm; "Turn": the hips a quarter turn */
bool
WriteHero( const CORE::CString& relativeFolder )
{
    CGltfBuilder gltf( Humanoid, HumanoidNodes );

    gltf.BeginAnimation( "Walk" );
    TFloats times;
    TFloats values;
    Push( times, 0.0f ); Push( times, 0.5f ); Push( times, 1.0f );
    Push3( values, 0, 100, 0 ); Push3( values, 0, 103, 75 ); Push3( values, 0, 100, 150 );
    gltf.AddChannel( NodeHips, "translation", "LINEAR", times, values );
    values.clear();
    PushRotation( values, 0, 0 ); PushRotation( values, 0, -30 ); PushRotation( values, 0, 0 );
    gltf.AddChannel( NodeLeftUpLeg, "rotation", "LINEAR", times, values );
    times.clear(); values.clear();
    Push( times, 0.0f ); Push( times, 0.5f );
    PushRotation( values, 1, 0 ); PushRotation( values, 1, 20 );
    gltf.AddChannel( NodeSpine, "rotation", "STEP", times, values );
    times.clear(); values.clear();
    Push( times, 0.0f ); Push( times, 1.0f );
    // per key: in tangent, value, out tangent
    Push3( values, 0, 0, 0 ); Push( values, 0 ); PushRotation( values, 2, 0 ); Push3( values, 0, 0, 0.5f ); Push( values, 0 );
    Push3( values, 0, 0, 0 ); Push( values, 0 ); PushRotation( values, 2, 30 ); Push3( values, 0, 0, 0 ); Push( values, 0 );
    gltf.AddChannel( NodeLeftArm, "rotation", "CUBICSPLINE", times, values );

    gltf.BeginAnimation( "Turn" );
    times.clear(); values.clear();
    for ( UInt32 k=0; k<5; ++k )
    {
        Push( times, 0.25f * k );
        PushRotation( values, 1, 22.5f * k );
    }
    gltf.AddChannel( NodeHips, "rotation", "LINEAR", times, values );
    return gltf.Write( relativeFolder, "hero" );
}

CORE::CString
WritePack( const CORE::CString& name )
{
    WriteLicence( name + "/licences", "rec" );
    WriteWorkText( name + "/pack.assetpack.json", "{ \"id\": \"" + name + "\", \"title\": \"Pack " + name + "\", \"store\": \"Test store\", \"licenceRecord\": \"rec\", "
                                                 "\"licenceFolder\": \"licences\", \"source\": \"src\", \"importer\": \"auto\" }" );
    return "work/" + name + "/pack.assetpack.json";
}

bool
Exists( const CORE::CString& vfsPath )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath );
}

bool
LoadClip( const CORE::CString& vfsPath, ANIMATION::CAnimationClip& clip )
{
    CORE::CDynamicBuffer bytes;
    CORE::CString reason;
    return ReadVfsBytes( vfsPath, bytes ) && ANIMATION::CGucAnimBinaryCodec().ReadClipFromMemory( bytes.GetConstBufferPtr(), (UInt32) bytes.GetDataSize(), clip, reason );
}

bool
LoadSkeleton( const CORE::CString& vfsPath, ANIMATION::CSkeletonDefinition& skeleton )
{
    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( vfsPath, "rb", false );
    return !resource.IsNULL() && ANIMATION::CAnimationJsonCodec().ReadSkeleton( *resource->GetAccess().GetPointerAlways(), skeleton );
}

bool
LoadMapping( const CORE::CString& vfsPath, ANIMATION::CRigMapping& mapping )
{
    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( vfsPath, "rb", false );
    return !resource.IsNULL() && ANIMATION::CAnimationJsonCodec().ReadRigMapping( *resource->GetAccess().GetPointerAlways(), mapping );
}

/** The "mapping" member of the first skeleton in the sidecar of the asset */
CORE::CString
MappingSourceOf( const CORE::CString& sidecarPath )
{
    CORE::CDataNode sidecar;
    if ( !CCanonicalJson::Load( sidecarPath, sidecar ) )
        return CORE::CString::Empty;
    const CORE::CDataNode* rig = sidecar.FindChild( "rig" );
    const CORE::CDataNode* animation = GUCEF_NULL != rig ? rig->FindChild( "animation" ) : GUCEF_NULL;
    const CORE::CDataNode* skeletons = GUCEF_NULL != animation ? animation->FindChild( "skeletons" ) : GUCEF_NULL;
    if ( GUCEF_NULL == skeletons || !skeletons->HasChildren() )
        return CORE::CString::Empty;
    return (*skeletons->ConstBegin())->GetAttributeValueOrChildValueByName( "mapping" ).AsString();
}

UInt32
CountClips( const CPackIndexDocument& document )
{
    UInt32 count = 0;
    for ( size_t i=0; i<document.resources.size(); ++i )
        if ( CPackIndexClipRecords::IsClip( document.resources[ i ] ) )
            ++count;
    return count;
}

CORE::CString
StatOf( const CPackIndexResource& resource, const char* name )
{
    CPackIndexResource::TValueMap::const_iterator i = resource.stats.find( name );
    return i == resource.stats.end() ? CORE::CString::Empty : (*i).second.AsString();
}

/** The model space positions of a baked clip at a time with its root motion applied to the roots */
class CPlayback
{
    public:

    CPlayback( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CAnimationClip& clip )
        : m_skeleton( skeleton ), m_clip( clip ), m_pose( skeleton.GetBoneCount() ), m_model( skeleton.GetBoneCount() )
    {
        ANIMATION::CClipBinding::ResolveTargets( clip, skeleton, GUCEF_NULL, m_targets );
    }

    TVector At( Float32 time, const char* bone )
    {
        m_skeleton.GetBindPose( m_pose );
        ANIMATION::CTrackSampler::SampleClip( m_clip, time, &m_targets[ 0 ], GUCEF_NULL, m_pose );
        const ANIMATION::SRootMotionSample motion = m_clip.GetRootMotion().Sample( time );
        const TQuaternion turn = TQuaternion::FromXYZW( 0.0f, sinf( 0.5f * motion.yaw ), 0.0f, cosf( 0.5f * motion.yaw ) );
        for ( UInt32 b=0; b<m_skeleton.GetBoneCount(); ++b )
        {
            if ( m_skeleton.GetBone( b ).parent >= 0 )
                continue;
            m_pose.SetRotation( b, ( turn * m_pose.GetRotation( b ) ).Normalized() );
            m_pose.SetTranslation( b, TVector( motion.x, motion.y, motion.z ) + turn.Rotate( m_pose.GetTranslation( b ) ) );
        }
        ANIMATION::CTransformHierarchySolver::LocalToModel( m_skeleton, m_pose, m_model );
        const Int32 index = m_skeleton.FindBone( bone );
        return index < 0 ? TVector( 1000.0f, 1000.0f, 1000.0f ) : m_model.GetTranslation( (UInt32) index );
    }

    private:

    const ANIMATION::CSkeletonDefinition& m_skeleton;
    const ANIMATION::CAnimationClip& m_clip;
    ANIMATION::CClipBinding::TInt32Vector m_targets;
    ANIMATION::CPose m_pose;
    ANIMATION::CModelSpacePose m_model;
};

bool
IsAt( const TVector& found, const TVector& wanted )
{
    const bool near = ( found - wanted ).GetLength() < 0.005f;
    if ( !near )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGltfAnimation: at " << found.x << " " << found.y << " " << found.z << " instead of " << wanted.x << " " << wanted.y << " " << wanted.z );
    return near;
}

/** The source of "Walk" worked out by hand */
TVector
WalkHips( Float32 t )
{
    const Float32 f = t <= 0.5f ? t * 2.0f : ( t - 0.5f ) * 2.0f;
    return t <= 0.5f ? TVector( 0.0f, 1.0f + 0.03f * f, 0.75f * f ) : TVector( 0.0f, 1.03f - 0.03f * f, 0.75f + 0.75f * f );
}

TQuaternion
Blend( const TQuaternion& a, const TQuaternion& b, Float32 f )
{
    return TQuaternion::FromXYZW( a.x + ( b.x - a.x ) * f, a.y + ( b.y - a.y ) * f, a.z + ( b.z - a.z ) * f, a.w + ( b.w - a.w ) * f ).Normalized();
}

TVector
WalkLeftFoot( Float32 t )
{
    const Float32 half = -30.0f * Pi / 360.0f;
    const TQuaternion swung = TQuaternion::FromXYZW( sinf( half ), 0.0f, 0.0f, cosf( half ) );
    const TQuaternion leg = t <= 0.5f ? Blend( TQuaternion(), swung, t * 2.0f ) : Blend( swung, TQuaternion(), ( t - 0.5f ) * 2.0f );
    return WalkHips( t ) + TVector( 0.09f, -0.05f, 0.0f ) + leg.Rotate( TVector( 0.0f, -0.9f, 0.0f ) );
}

TVector
WalkLeftHand( Float32 t )
{
    const Float32 half = 20.0f * Pi / 360.0f;
    const TQuaternion spine = t < 0.5f ? TQuaternion() : TQuaternion::FromXYZW( 0.0f, sinf( half ), 0.0f, cosf( half ) );
    // the cubic spline of glTF over one second
    const Float32 t2 = t * t;
    const Float32 t3 = t2 * t;
    const Float32 end = 30.0f * Pi / 360.0f;
    const Float32 z = ( t3 - 2.0f * t2 + t ) * 0.5f + ( -2.0f * t3 + 3.0f * t2 ) * sinf( end );
    const Float32 w = ( 2.0f * t3 - 3.0f * t2 + 1.0f ) + ( -2.0f * t3 + 3.0f * t2 ) * cosf( end );
    const TQuaternion arm = TQuaternion::FromXYZW( 0.0f, 0.0f, z, w ).Normalized();
    return WalkHips( t ) + TVector( 0.0f, 0.1f, 0.0f ) + spine.Rotate( TVector( 0.15f, 0.35f, 0.0f ) + arm.Rotate( TVector( 0.54f, 0.0f, 0.0f ) ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGltfAnimationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginGLTF.Animation" );

    GUCEF_TESTFW_TESTCASE( "Animation: a skinned animated glTF gives a skeleton, a mapping proposal and role space clips with root motion that play like the source" )
    try
    {
        MakeWorkFolder( "anim" );
        ASSERT_TRUE( WriteHero( "anim/src" ) );
        CAssetPackManifest manifest;
        ASSERT_TRUE( manifest.Load( WritePack( "anim" ) ) );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );

        const CORE::CString intermediate = "work/anim/intermediate";
        ASSERT_TRUE( Exists( intermediate + "/hero.gltf" ) && Exists( intermediate + "/hero.gucskel.json" ) && Exists( intermediate + "/hero.rigmap.proposed.json" ) );
        ASSERT_TRUE( Exists( intermediate + "/hero.clips/Walk.gucanim" ) && Exists( intermediate + "/hero.clips/Turn.gucanim" ) );
        // the converter never writes a mapping file
        ASSERT_FALSE( Exists( intermediate + "/hero.rigmap.json" ) );
        ASSERT_TRUE( "proposal" == MappingSourceOf( intermediate + "/hero.conversion.json" ) );

        ANIMATION::CSkeletonDefinition skeleton;
        ASSERT_TRUE( LoadSkeleton( intermediate + "/hero.gucskel.json", skeleton ) );
        ASSERT_TRUE( 21 == skeleton.GetBoneCount() && skeleton.FindBone( "mixamorig:Hips" ) >= 0 && "anim/hero.gucskel.json" == skeleton.GetId() );
        ANIMATION::CRigMapping mapping;
        ASSERT_TRUE( LoadMapping( intermediate + "/hero.rigmap.proposed.json", mapping ) );
        ASSERT_TRUE( mapping.IsForSkeleton( skeleton ) );
        const ANIMATION::CRigMapping::SBinding* humanoid = mapping.FindBinding( "humanoid" );
        ASSERT_TRUE( GUCEF_NULL != humanoid );
        if ( GUCEF_NULL != humanoid )
        {
            ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator hips = humanoid->roles.find( "Hips" );
            ASSERT_TRUE( hips != humanoid->roles.end() && "mixamorig:Hips" == (*hips).second );
        }

        ANIMATION::CAnimationClip walk;
        ASSERT_TRUE( LoadClip( intermediate + "/hero.clips/Walk.gucanim", walk ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_ROLE == walk.GetInfo().space && "humanoid" == walk.GetInfo().profileId );
        ASSERT_TRUE( "rec" == walk.GetInfo().licence && "anim/hero.gltf#Walk" == walk.GetInfo().source && Near( walk.GetInfo().duration, 1.0f ) );
        const ANIMATION::CRootMotionTrack& motion = walk.GetRootMotion();
        ASSERT_TRUE( 0 != ( motion.GetFlags() & ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) );
        ASSERT_TRUE( 0 == ( motion.GetFlags() & ( ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW | ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y ) ) );
        ASSERT_TRUE( Near( motion.Sample( 0.0f ).z, 0.0f, 1e-4f ) && Near( motion.Sample( 1.0f ).x, 0.0f, 1e-4f ) && motion.Sample( 1.0f ).z > 1.0f );

        // played on the rig it came from, with the root motion, the clip is the source
        const ANIMATION::CRetargeter retargeter( ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        ANIMATION::CAnimationClip baked;
        ASSERT_TRUE( retargeter.Bake( walk, skeleton, mapping, baked ) );
        // the clip stores the motion in heights of its source: on that rig it is the 1.5 m again
        ASSERT_TRUE( Near( baked.GetRootMotion().Sample( 1.0f ).z, 1.5f, 2e-3f ) );
        CPlayback playback( skeleton, baked );
        static const UInt32 frames[] = { 0, 6, 12, 18, 24, 30 };
        for ( UInt32 i=0; i<6; ++i )
        {
            const Float32 t = frames[ i ] / 30.0f;
            ASSERT_TRUE( IsAt( playback.At( t, "mixamorig:Hips" ), WalkHips( t ) ) );
            ASSERT_TRUE( IsAt( playback.At( t, "mixamorig:LeftFoot" ), WalkLeftFoot( t ) ) );
            ASSERT_TRUE( IsAt( playback.At( t, "mixamorig:LeftHand" ), WalkLeftHand( t ) ) );
        }

        ANIMATION::CAnimationClip turn;
        ASSERT_TRUE( LoadClip( intermediate + "/hero.clips/Turn.gucanim", turn ) );
        ASSERT_TRUE( 0 != ( turn.GetRootMotion().GetFlags() & ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) );
        ASSERT_TRUE( 0 == ( turn.GetRootMotion().GetFlags() & ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ ) );
        ASSERT_TRUE( Near( turn.GetRootMotion().Sample( 1.0f ).yaw, 0.5f * Pi, 1e-3f ) );
        const Int32 hipsTrack = turn.FindTrack( "Hips", ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( hipsTrack >= 0 );
        if ( hipsTrack >= 0 )
        {
            const TQuaternion rest = ANIMATION::CTrackSampler::SampleRotation( *turn.GetRotationTrack( (UInt32) hipsTrack ), 1.0f );
            ASSERT_TRUE( Near( fabsf( rest.w ), 1.0f, 1e-4f ) );
        }
        ANIMATION::CAnimationClip bakedTurn;
        ASSERT_TRUE( retargeter.Bake( turn, skeleton, mapping, bakedTurn ) );
        CPlayback turning( skeleton, bakedTurn );
        for ( UInt32 i=0; i<6; ++i )
        {
            const Float32 t = frames[ i ] / 30.0f;
            const Float32 angle = 0.5f * Pi * t;
            ASSERT_TRUE( IsAt( turning.At( t, "mixamorig:LeftHand" ), TVector( 0.69f * cosf( angle ), 1.45f, -0.69f * sinf( angle ) ) ) );
        }

        // the pack index has a resource per clip
        CPackIndexReader reader;
        CPackIndexDocument index;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, index ) );
        ASSERT_TRUE( 2 == CountClips( index ) );
        const CPackIndexResource* record = index.FindResourceByPath( "hero.clips/Walk.gucanim" );
        const CPackIndexResource* source = index.FindResourceByPath( "hero.gltf" );
        ASSERT_TRUE( GUCEF_NULL != record && GUCEF_NULL != source );
        if ( GUCEF_NULL != record && GUCEF_NULL != source )
        {
            ASSERT_TRUE( "animation-clip" == record->kind && "animations" == record->group && "humanoid" == record->subGroup && "Walk" == record->title );
            ASSERT_TRUE( "role" == StatOf( *record, "clipSpace" ) && "humanoid" == StatOf( *record, "rigProfile" ) && "xz" == StatOf( *record, "rootMotion" ) );
            ASSERT_TRUE( source->id == StatOf( *record, "sourceAssetId" ) && "hero.gltf" == CPackIndexClipRecords::GetSourcePath( *record ) );
            ASSERT_TRUE( record->path == record->outputs.intermediate.path && record->size > 0 );
        }
        const CORE::CString hash = index.documentHash;

        // again: cached, and the index stands
        ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_CACHED ) );
        ASSERT_TRUE( pipeline.GetLastIndexResult().reused && !pipeline.GetLastIndexResult().written );
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, index ) && 2 == CountClips( index ) && hash == index.documentHash );

        // the structure built again keeps the clips
        CAssetPipelineOptions again;
        again.reindex = true;
        ASSERT_TRUE( pipeline.RunPack( manifest, again, report ) );
        ASSERT_TRUE( pipeline.GetLastIndexResult().structureBuilt );
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, index ) && 2 == CountClips( index ) && index.HasLevel( CPackIndexDocument::LevelOutputs ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation: a mapping file of the skeleton is used and left alone, one of another skeleton is not; both change the cache key" )
    try
    {
        const CORE::CString intermediate = "work/anim/intermediate";
        const CORE::CString sidecar = intermediate + "/hero.conversion.json";
        CAssetPackManifest manifest;
        ASSERT_TRUE( manifest.Load( "work/anim/pack.assetpack.json" ) );
        CAssetPipeline pipeline;
        CConversionReport report;

        // the reviewed proposal becomes the mapping by its name
        const CORE::CString reviewed = ReadVfsText( intermediate + "/hero.rigmap.proposed.json" );
        ASSERT_TRUE( !reviewed.IsNULLOrEmpty() );
        ASSERT_TRUE( WriteWorkText( "anim/intermediate/hero.rigmap.json", reviewed ) );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( intermediate + "/hero.rigmap.proposed.json", false ) );
        ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_TRUE( "file" == MappingSourceOf( sidecar ) );
        ASSERT_FALSE( Exists( intermediate + "/hero.rigmap.proposed.json" ) );
        ASSERT_TRUE( reviewed == ReadVfsText( intermediate + "/hero.rigmap.json" ) );
        ANIMATION::CAnimationClip walk;
        ASSERT_TRUE( LoadClip( intermediate + "/hero.clips/Walk.gucanim", walk ) && ANIMATION::ANIMATIONCLIPSPACE_ROLE == walk.GetInfo().space );
        ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_CACHED ) );

        // a mapping of another skeleton
        ANIMATION::CRigMapping mapping;
        ASSERT_TRUE( LoadMapping( intermediate + "/hero.rigmap.json", mapping ) );
        mapping.skeletonHash += 1;
        CORE::CDataNode node( "rigmap", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( mapping.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
        const CORE::CString stale = CCanonicalJson::ToJson( node );
        ASSERT_TRUE( WriteWorkText( "anim/intermediate/hero.rigmap.json", stale ) );
        ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_TRUE( "proposal" == MappingSourceOf( sidecar ) );
        ASSERT_TRUE( stale == ReadVfsText( intermediate + "/hero.rigmap.json" ) );
        const CConversionReportEntry* entry = report.FindEntry( "hero.gltf" );
        ASSERT_TRUE( GUCEF_NULL != entry && entry->GetItemCount( REPORTITEM_WARNING ) > 0 );

        // gone again
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( intermediate + "/hero.rigmap.json", false ) );
        ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );
        ASSERT_TRUE( 1 == report.GetAssetCount( ASSETSTATUS_CONVERTED ) );
        ASSERT_FALSE( Exists( intermediate + "/hero.rigmap.json" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation: a rig without a sure mapping gives skeleton space clips with the keys of the source, and the report says a mapping is needed" )
    try
    {
        MakeWorkFolder( "animraw" );
        CGltfBuilder gltf( Generic, 2 );
        gltf.BeginAnimation( "Bend" );
        TFloats times;
        TFloats values;
        Push( times, 0.0f ); Push( times, 1.0f );
        Push3( values, 0, 0, 0 ); Push( values, 0 ); PushRotation( values, 2, 0 ); Push3( values, 0, 0, 0.5f ); Push( values, 0 );
        Push3( values, 0, 0, 0 ); Push( values, 0 ); PushRotation( values, 2, 30 ); Push3( values, 0, 0, 0 ); Push( values, 0 );
        gltf.AddChannel( 1, "rotation", "CUBICSPLINE", times, values );
        ASSERT_TRUE( gltf.Write( "animraw/src", "stick" ) );
        CAssetPackManifest manifest;
        ASSERT_TRUE( manifest.Load( WritePack( "animraw" ) ) );
        CAssetPipeline pipeline;
        CConversionReport report;
        ASSERT_TRUE( pipeline.RunPack( manifest, CAssetPipelineOptions(), report ) );
        const CORE::CString intermediate = "work/animraw/intermediate";
        ASSERT_TRUE( "needed" == MappingSourceOf( intermediate + "/stick.conversion.json" ) );
        ASSERT_FALSE( Exists( intermediate + "/stick.rigmap.json" ) );
        ANIMATION::CAnimationClip bend;
        ASSERT_TRUE( LoadClip( intermediate + "/stick.clips/Bend.gucanim", bend ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONCLIPSPACE_SKELETON == bend.GetInfo().space && bend.GetRootMotion().IsEmpty() );
        const Int32 track = bend.FindTrack( "Bone_001", ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( track >= 0 );
        if ( track >= 0 )
            ASSERT_TRUE( ANIMATION::ANIMATIONTRACKENCODING_KEYED_CUBIC == bend.GetRotationTrack( (UInt32) track )->GetEncoding() );
        const CConversionReportEntry* entry = report.FindEntry( "stick.gltf" );
        ASSERT_TRUE( GUCEF_NULL != entry && entry->GetItemCount( REPORTITEM_WARNING ) > 0 );
        CPackIndexReader reader;
        CPackIndexDocument index;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, index ) && 1 == CountClips( index ) );
        const CPackIndexResource* record = index.FindResourceByPath( "stick.clips/Bend.gucanim" );
        ASSERT_TRUE( GUCEF_NULL != record && "skeleton" == StatOf( *record, "clipSpace" ) && StatOf( *record, "rigProfile" ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
