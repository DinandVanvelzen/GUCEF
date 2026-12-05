/*
 *  AssetConverterLib: the animations of a scene as skeleton space clips of gucefANIMATION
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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#include "AssetConverterLib_CAssetClipBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ClipSource = "AnimationClip";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef GUCEF::vector< Float32 > TFloatVector;

/** The channels of one node in one animation, by path; the first of a path counts */
struct SNodeChannels
{
    const CAssetAnimationChannel* paths[ ANIMATIONPATH_COUNT ];

    SNodeChannels( void )
    {
        for ( UInt32 p=0; p<(UInt32) ANIMATIONPATH_COUNT; ++p )
            paths[ p ] = GUCEF_NULL;
    }

    bool HasTransform( void ) const
    {
        return GUCEF_NULL != paths[ ANIMATIONPATH_TRANSLATION ] || GUCEF_NULL != paths[ ANIMATIONPATH_ROTATION ] || GUCEF_NULL != paths[ ANIMATIONPATH_SCALE ];
    }
};
typedef GUCEF::map< UInt32, SNodeChannels > TChannelMap;

void
CollectChannels( const CAssetAnimation& animation, TChannelMap& channels )
{
    for ( size_t c=0; c<animation.channels.size(); ++c )
    {
        const CAssetAnimationChannel& channel = animation.channels[ c ];
        if ( channel.times.empty() || (UInt32) channel.path >= (UInt32) ANIMATIONPATH_COUNT )
            continue;
        SNodeChannels& node = channels[ channel.targetNode ];
        if ( GUCEF_NULL == node.paths[ channel.path ] )
            node.paths[ channel.path ] = &channel;
    }
}

/** The keys of a channel that a track takes: times not negative and strictly increasing, finite values */
struct SKeys
{
    TFloatVector times;
    TFloatVector in;            /**< cubic splines only */
    TFloatVector values;
    TFloatVector out;           /**< cubic splines only */
    bool cubic;
    bool step;

    SKeys( void ) : times(), in(), values(), out(), cubic( false ), step( false ) {}

    UInt32 GetCount( void ) const { return (UInt32) times.size(); }
};

bool
AreFinite( const Float32* values, size_t count )
{
    for ( size_t i=0; i<count; ++i )
        if ( !( values[ i ] >= -GUCEF_FLOAT32MAX && values[ i ] <= GUCEF_FLOAT32MAX ) )
            return false;
    return true;
}

bool
ReadKeys( const CAssetAnimationChannel& channel, UInt32 components, SKeys& keys )
{
    const size_t keyCount = channel.times.size();
    if ( 0 == keyCount || 0 == components )
        return false;
    const size_t stride = channel.values.size() / keyCount;
    keys.cubic = ANIMATIONINTERPOLATION_CUBICSPLINE == channel.interpolation;
    keys.step = ANIMATIONINTERPOLATION_STEP == channel.interpolation;
    if ( stride < ( keys.cubic ? 3 : 1 ) * components )
        return false;
    for ( size_t k=0; k<keyCount; ++k )
    {
        Float32 time = channel.times[ k ];
        if ( !AreFinite( &time, 1 ) )
            continue;
        if ( time < 0.0f )
            time = 0.0f;
        if ( !keys.times.empty() && !( time > keys.times.back() ) )
            continue;
        const Float32* data = &channel.values[ k * stride ];
        if ( !AreFinite( data, ( keys.cubic ? 3 : 1 ) * components ) )
            continue;
        keys.times.push_back( time );
        for ( UInt32 c=0; c<components; ++c )
        {
            if ( keys.cubic )
            {
                keys.in.push_back( data[ c ] );
                keys.values.push_back( data[ components + c ] );
                keys.out.push_back( data[ 2 * components + c ] );
            }
            else
            {
                keys.values.push_back( data[ c ] );
            }
        }
    }
    return !keys.times.empty();
}

/** The rest transform of the nodes between a joint and its parent bone, as it carries the keys of the joint */
struct SOffset
{
    MATH::TFloat32Transform3D transform;
    bool identity;

    SOffset( void ) : transform(), identity( true ) {}

    TVector Scale( const TVector& v ) const
    {
        return identity ? v : TVector( v.x * transform.scale.x, v.y * transform.scale.y, v.z * transform.scale.z );
    }
    TVector Direction( const TVector& v ) const
    {
        return identity ? v : transform.rotation.Rotate( Scale( v ) );
    }
    TVector Point( const TVector& v ) const
    {
        return identity ? v : transform.position + Direction( v );
    }
    /** Linear in the components, so it holds for the tangents of a spline too */
    TQuaternion Rotation( const TQuaternion& q ) const
    {
        return identity ? q : transform.rotation * q;
    }
};

enum EVectorUse { VECTORUSE_POINT, VECTORUSE_DIRECTION, VECTORUSE_SCALE };

void
ToVectors( const TFloatVector& source, const SOffset& offset, EVectorUse use, GUCEF::vector< TVector >& out )
{
    out.resize( source.size() / 3 );
    for ( size_t i=0; i<out.size(); ++i )
    {
        const TVector v( source[ i*3 ], source[ i*3+1 ], source[ i*3+2 ] );
        out[ i ] = VECTORUSE_POINT == use ? offset.Point( v ) : ( VECTORUSE_DIRECTION == use ? offset.Direction( v ) : offset.Scale( v ) );
    }
}

void
ToRotations( const TFloatVector& source, const SOffset& offset, GUCEF::vector< TQuaternion >& out )
{
    out.resize( source.size() / 4 );
    for ( size_t i=0; i<out.size(); ++i )
        out[ i ] = offset.Rotation( TQuaternion::FromXYZW( source[ i*4 ], source[ i*4+1 ], source[ i*4+2 ], source[ i*4+3 ] ) );
}

bool
MakeVectorTrack( const SKeys& keys, const SOffset& offset, bool isScale, ANIMATION::CVectorTrack& track )
{
    GUCEF::vector< TVector > values;
    ToVectors( keys.values, offset, isScale ? VECTORUSE_SCALE : VECTORUSE_POINT, values );
    const UInt32 count = keys.GetCount();
    if ( 1 == count )
        return track.SetConstant( values[ 0 ] );
    if ( keys.cubic )
    {
        GUCEF::vector< TVector > in;
        GUCEF::vector< TVector > out;
        ToVectors( keys.in, offset, isScale ? VECTORUSE_SCALE : VECTORUSE_DIRECTION, in );
        ToVectors( keys.out, offset, isScale ? VECTORUSE_SCALE : VECTORUSE_DIRECTION, out );
        return track.SetKeyedCubic( &keys.times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count );
    }
    if ( keys.step )
        return track.SetKeyedStep( &keys.times[ 0 ], &values[ 0 ], count );
    return track.SetKeyedLinear( &keys.times[ 0 ], &values[ 0 ], count );
}

bool
MakeRotationTrack( const SKeys& keys, const SOffset& offset, ANIMATION::CRotationTrack& track )
{
    GUCEF::vector< TQuaternion > values;
    ToRotations( keys.values, offset, values );
    const UInt32 count = keys.GetCount();
    if ( 1 == count )
        return track.SetConstant( values[ 0 ] );
    if ( keys.cubic )
    {
        GUCEF::vector< TQuaternion > in;
        GUCEF::vector< TQuaternion > out;
        ToRotations( keys.in, offset, in );
        ToRotations( keys.out, offset, out );
        return track.SetKeyedCubic( &keys.times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count );
    }
    if ( keys.step )
        return track.SetKeyedStep( &keys.times[ 0 ], &values[ 0 ], count );
    return track.SetKeyedLinear( &keys.times[ 0 ], &values[ 0 ], count );
}

/** The nodes with a mesh that one of the skins deforms */
void
CollectSkinnedNodes( const CAssetScene& scene, const CAssetClipBuilder::TUInt32Vector& skins, CAssetClipBuilder::TUInt32Vector& nodes )
{
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        if ( scene.nodes[ n ].skin < 0 || scene.nodes[ n ].mesh < 0 || (size_t) scene.nodes[ n ].mesh >= scene.meshes.size() )
            continue;
        for ( size_t s=0; s<skins.size(); ++s )
        {
            if ( skins[ s ] == (UInt32) scene.nodes[ n ].skin )
            {
                nodes.push_back( (UInt32) n );
                break;
            }
        }
    }
}

CORE::CString
GetMorphName( const CAssetMesh& mesh, UInt32 target )
{
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( target < mesh.subMeshes[ s ].morphTargets.size() && !mesh.subMeshes[ s ].morphTargets[ target ].name.IsNULLOrEmpty() )
            return mesh.subMeshes[ s ].morphTargets[ target ].name;
    return "morph" + CORE::UInt32ToString( target );
}

void
AddMorphTracks( const CAssetScene& scene, const TChannelMap& channels, const CAssetClipBuilder::TUInt32Vector& skins, ANIMATION::CAnimationClip& clip )
{
    CAssetClipBuilder::TUInt32Vector nodes;
    CollectSkinnedNodes( scene, skins, nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        TChannelMap::const_iterator found = channels.find( nodes[ n ] );
        if ( found == channels.end() || GUCEF_NULL == (*found).second.paths[ ANIMATIONPATH_WEIGHTS ] )
            continue;
        const CAssetAnimationChannel& channel = *(*found).second.paths[ ANIMATIONPATH_WEIGHTS ];
        const UInt32 targets = channel.GetComponentCount();
        SKeys keys;
        if ( !ReadKeys( channel, targets, keys ) )
            continue;
        const CAssetNode& node = scene.nodes[ nodes[ n ] ];
        const UInt32 count = keys.GetCount();
        for ( UInt32 t=0; t<targets; ++t )
        {
            TFloatVector values( count );
            TFloatVector in( keys.cubic ? count : 0 );
            TFloatVector out( keys.cubic ? count : 0 );
            for ( UInt32 k=0; k<count; ++k )
            {
                values[ k ] = keys.values[ k * targets + t ];
                if ( keys.cubic )
                {
                    in[ k ] = keys.in[ k * targets + t ];
                    out[ k ] = keys.out[ k * targets + t ];
                }
            }
            ANIMATION::CScalarTrack track;
            bool made = false;
            if ( 1 == count )
                made = track.SetConstant( values[ 0 ] );
            else
            if ( keys.cubic )
                made = track.SetKeyedCubic( &keys.times[ 0 ], &in[ 0 ], &values[ 0 ], &out[ 0 ], count );
            else
            if ( keys.step )
                made = track.SetKeyedStep( &keys.times[ 0 ], &values[ 0 ], count );
            else
                made = track.SetKeyedLinear( &keys.times[ 0 ], &values[ 0 ], count );
            if ( made )
                clip.AddScalarTrack( node.name + "/" + GetMorphName( scene.meshes[ node.mesh ], t ), track );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CAssetClipBuilder::GetClipName( const CAssetAnimation& animation, UInt32 index )
{GUCEF_TRACE;

    if ( !animation.name.IsNULLOrEmpty() )
        return animation.name;
    if ( !animation.sourceTake.IsNULLOrEmpty() )
        return animation.sourceTake;
    return "clip" + CORE::UInt32ToString( index );
}

/*-------------------------------------------------------------------------*/

bool
CAssetClipBuilder::AnimatesSkeleton( const CAssetScene& scene          ,
                                     const CAssetAnimation& animation  ,
                                     const TJointVector& joints        ,
                                     const TUInt32Vector& skins        )
{GUCEF_TRACE;

    TChannelMap channels;
    CollectChannels( animation, channels );
    for ( size_t j=0; j<joints.size(); ++j )
    {
        TChannelMap::const_iterator found = channels.find( joints[ j ].node );
        if ( found != channels.end() && (*found).second.HasTransform() )
            return true;
    }
    TUInt32Vector skinned;
    CollectSkinnedNodes( scene, skins, skinned );
    for ( size_t n=0; n<skinned.size(); ++n )
    {
        TChannelMap::const_iterator found = channels.find( skinned[ n ] );
        if ( found != channels.end() && GUCEF_NULL != (*found).second.paths[ ANIMATIONPATH_WEIGHTS ] )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetClipBuilder::Build( const CAssetScene& scene                         ,
                          const CAssetAnimation& animation                 ,
                          const ANIMATION::CSkeletonDefinition& skeleton   ,
                          const TJointVector& joints                       ,
                          const TUInt32Vector& skins                       ,
                          ANIMATION::CAnimationClip& clip                  ,
                          CConversionReport* report                        )
{GUCEF_TRACE;

    if ( joints.size() != skeleton.GetBoneCount() || !AnimatesSkeleton( scene, animation, joints, skins ) )
        return false;

    TChannelMap channels;
    CollectChannels( animation, channels );

    ANIMATION::CAnimationClip made;
    ANIMATION::CAnimationClipInfo& info = made.GetInfo();
    info.name = GetClipName( animation, 0 );
    Float32 duration = animation.GetDuration();
    info.duration = duration > 0.0f ? duration : 0.0f;
    info.frameRate = animation.frameRate > 0.0f ? animation.frameRate : 0.0f;
    info.loop = animation.loop;
    info.space = ANIMATION::ANIMATIONCLIPSPACE_SKELETON;
    info.skeletonId = skeleton.GetId();
    info.skeletonHash = skeleton.GetContentHash();

    GUCEF::set< UInt32 > animatedBetween;
    UInt32 refused = 0;
    UInt32 approximated = 0;
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        const CAssetSkeletonBuilder::SJoint& joint = joints[ b ];
        if ( joint.node >= scene.nodes.size() )
            continue;
        const CORE::CString& name = skeleton.GetBone( b ).name;
        const MATH::TFloat32Transform3D& bind = skeleton.GetBone( b ).bindLocal;

        SOffset offset;
        offset.identity = joint.parentOffset.Equals( MATH::TFloat32Matrix4D::Identity(), 1.0e-6f, 1.0e-6f );
        bool exact = true;
        if ( !offset.identity )
        {
            exact = CAssetSkeletonBuilder::ToTransform( joint.parentOffset, offset.transform );
            const TVector& s = offset.transform.scale;
            exact = exact && s.x > 0.0f && fabsf( s.x - s.y ) <= 1.0e-4f * s.x && fabsf( s.x - s.z ) <= 1.0e-4f * s.x;
        }
        for ( size_t n=0; n<joint.offsetNodes.size(); ++n )
        {
            TChannelMap::const_iterator found = channels.find( joint.offsetNodes[ n ] );
            if ( found != channels.end() && (*found).second.HasTransform() )
                animatedBetween.insert( joint.offsetNodes[ n ] );
        }

        SNodeChannels own;
        TChannelMap::const_iterator found = channels.find( joint.node );
        if ( found != channels.end() )
            own = (*found).second;
        if ( !exact && own.HasTransform() )
            ++approximated;
        const MATH::TFloat32Transform3D& rest = scene.nodes[ joint.node ].transform;

        // translation
        SKeys keys;
        if ( GUCEF_NULL != own.paths[ ANIMATIONPATH_TRANSLATION ] && ReadKeys( *own.paths[ ANIMATIONPATH_TRANSLATION ], 3, keys ) )
        {
            ANIMATION::CVectorTrack track;
            if ( !MakeVectorTrack( keys, offset, false, track ) || !made.AddTranslationTrack( name, track ) )
                ++refused;
        }
        else
        {
            const TVector value = offset.Point( rest.position );
            ANIMATION::CVectorTrack track;
            if ( ( value - bind.position ).GetLength() > 1.0e-5f && ( !track.SetConstant( value ) || !made.AddTranslationTrack( name, track ) ) )
                ++refused;
        }

        // rotation
        keys = SKeys();
        if ( GUCEF_NULL != own.paths[ ANIMATIONPATH_ROTATION ] && ReadKeys( *own.paths[ ANIMATIONPATH_ROTATION ], 4, keys ) )
        {
            ANIMATION::CRotationTrack track;
            if ( !MakeRotationTrack( keys, offset, track ) || !made.AddRotationTrack( name, track ) )
                ++refused;
        }
        else
        {
            const TQuaternion value = offset.Rotation( rest.rotation ).Normalized();
            ANIMATION::CRotationTrack track;
            if ( 1.0f - fabsf( value.Dot( bind.rotation ) ) > 1.0e-6f && ( !track.SetConstant( value ) || !made.AddRotationTrack( name, track ) ) )
                ++refused;
        }

        // scale
        keys = SKeys();
        if ( GUCEF_NULL != own.paths[ ANIMATIONPATH_SCALE ] && ReadKeys( *own.paths[ ANIMATIONPATH_SCALE ], 3, keys ) )
        {
            ANIMATION::CVectorTrack track;
            if ( !MakeVectorTrack( keys, offset, true, track ) || !made.AddScaleTrack( name, track ) )
                ++refused;
        }
        else
        {
            const TVector value = offset.Scale( rest.scale );
            ANIMATION::CVectorTrack track;
            if ( ( value - bind.scale ).GetLength() > 1.0e-4f && ( !track.SetConstant( value ) || !made.AddScaleTrack( name, track ) ) )
                ++refused;
        }
    }
    AddMorphTracks( scene, channels, skins, made );

    CORE::CString problem;
    if ( 0 == made.GetTrackCount() || !made.Validate( &problem ) )
    {
        if ( GUCEF_NULL != report )
            report->AddSkipped( ClipSource, info.name, "no clip can be made of the animation" + ( problem.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + problem ) );
        return false;
    }
    if ( GUCEF_NULL != report )
    {
        if ( refused > 0 )
            report->AddSkipped( ClipSource, info.name, CORE::UInt32ToString( refused ) + " track(s) whose values are no rotations or numbers are left out" );
        if ( approximated > 0 )
            report->AddApproximation( ClipSource, info.name, CORE::UInt32ToString( approximated ) + " animated joint(s) hang below nodes with uneven, mirrored or sheared scale: their keys are carried through it component by component" );
        if ( !animatedBetween.empty() )
        {
            CORE::CString names;
            for ( GUCEF::set< UInt32 >::const_iterator n = animatedBetween.begin(); n != animatedBetween.end(); ++n )
                names += ( names.IsNULLOrEmpty() ? "" : ", " ) + scene.nodes[ *n ].name;
            report->AddApproximation( ClipSource, info.name, "the animation of nodes that are no joints is not carried over, they hold their rest transform: " + names );
        }
    }
    clip = made;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
