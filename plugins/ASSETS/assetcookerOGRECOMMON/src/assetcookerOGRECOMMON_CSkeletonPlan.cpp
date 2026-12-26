/*
 *  assetcookerOGRECOMMON: the skeleton of a skin of the intermediate as an engine with offset keys and nlerp plays it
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
#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#include "AssetConverterLib_CNodeAnimationSampler.h"
#define ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H
#endif /* ASSETCONVERTERLIB_CNODEANIMATIONSAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#include "assetcookerOGRECOMMON_CSkeletonPlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  A .skeleton file stores no interpolation modes: a loaded skeleton plays with linear keys and nlerp, where glTF turns
 *  spherically. Between two keys that turn a bone by an angle the two differ at most by 0.002 degrees at 12 degrees, 0.08
 *  at 40, 0.92 at 90 and 8.1 at 180. Keys on the spherical arc are added so that no two keys turn a bone by more than
 *  this, which keeps the difference below 0.1 degrees.
 */
static const Float32 MaxKeyTurnDegrees = 43.0f;

/** The handle of a bone is a 16 bit number */
static const size_t MaxBones = 65535;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float32
Blend( Float32 a, Float32 b, Float32 t )
{GUCEF_TRACE;

    return a + t * ( b - a );
}

/*-------------------------------------------------------------------------*/

static MATH::TFloat32Vector3D
Blend( const MATH::TFloat32Vector3D& a, const MATH::TFloat32Vector3D& b, Float32 t )
{GUCEF_TRACE;

    return MATH::TFloat32Vector3D( Blend( a.x, b.x, t ), Blend( a.y, b.y, t ), Blend( a.z, b.z, t ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  Adds the keys that go between the last key of the track and a key at 'time' with the given offset, for the turn
 *  between the two not to exceed MaxKeyTurnDegrees per step. Translation and scale stay on their straight lines.
 *  Returns the number of keys added
 */
static UInt32
AddTurnKeys( CSkeletonPlanTrack& track, Float32 time, const MATH::TFloat32Transform3D& offset )
{GUCEF_TRACE;

    if ( 0 == track.GetKeyCount() )
        return 0;
    const Float32 previousTime = track.GetKeyTime( track.GetKeyCount() - 1 );
    if ( !( time > previousTime ) )
        return 0;
    const MATH::TFloat32Transform3D previous = track.GetKey( track.GetKeyCount() - 1 );
    const UInt32 steps = (UInt32) ceilf( ASSETCONVERTER::CSceneMath::GetDegreesApart( previous.rotation, offset.rotation ) / MaxKeyTurnDegrees );
    for ( UInt32 s=1; s<steps; ++s )
    {
        const Float32 t = (Float32) s / (Float32) steps;
        track.AddKey( previousTime + ( time - previousTime ) * t,
                      MATH::TFloat32Transform3D( Blend( previous.position, offset.position, t ), ASSETCONVERTER::CSceneMath::Slerp( previous.rotation, offset.rotation, t ), Blend( previous.scale, offset.scale, t ) ) );
    }
    return steps > 1 ? steps - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** The transform that the playback of an engine makes between two keys: straight lines, the rotation with nlerp */
static MATH::TFloat32Transform3D
PlayBetween( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b, Float32 t )
{GUCEF_TRACE;

    const Float32 dot = a.rotation.x * b.rotation.x + a.rotation.y * b.rotation.y + a.rotation.z * b.rotation.z + a.rotation.w * b.rotation.w;
    const Float32 side = dot < 0.0f ? -1.0f : 1.0f;
    MATH::TFloat32Transform3D result( a );
    result.position = Blend( a.position, b.position, t );
    result.scale = Blend( a.scale, b.scale, t );
    result.rotation.x = Blend( a.rotation.x, side * b.rotation.x, t );
    result.rotation.y = Blend( a.rotation.y, side * b.rotation.y, t );
    result.rotation.z = Blend( a.rotation.z, side * b.rotation.z, t );
    result.rotation.w = Blend( a.rotation.w, side * b.rotation.w, t );
    const Float32 length = sqrtf( result.rotation.x * result.rotation.x + result.rotation.y * result.rotation.y + result.rotation.z * result.rotation.z + result.rotation.w * result.rotation.w );
    if ( length > 0.0f )
    {
        result.rotation.x /= length;
        result.rotation.y /= length;
        result.rotation.z /= length;
        result.rotation.w /= length;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** How far two transforms of a bone put a point apart that is at most 'reach' away from the bone */
static Float32
GetDistance( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b, Float32 reach )
{GUCEF_TRACE;

    const Float32 moved[ 3 ] = { a.position.x - b.position.x, a.position.y - b.position.y, a.position.z - b.position.z };
    const Float32 scaled = std::max( fabsf( a.scale.x - b.scale.x ), std::max( fabsf( a.scale.y - b.scale.y ), fabsf( a.scale.z - b.scale.z ) ) );
    // the chord of the turn: 2 sin( angle / 2 ) is the distance of the unit quaternions times 2, for small ones
    const Float32 dot = a.rotation.x * b.rotation.x + a.rotation.y * b.rotation.y + a.rotation.z * b.rotation.z + a.rotation.w * b.rotation.w;
    const Float32 side = dot < 0.0f ? -1.0f : 1.0f;
    const Float32 dx = a.rotation.x - side * b.rotation.x, dy = a.rotation.y - side * b.rotation.y, dz = a.rotation.z - side * b.rotation.z, dw = a.rotation.w - side * b.rotation.w;
    return sqrtf( moved[ 0 ] * moved[ 0 ] + moved[ 1 ] * moved[ 1 ] + moved[ 2 ] * moved[ 2 ] ) + ( 2.0f * sqrtf( dx * dx + dy * dy + dz * dz + dw * dw ) + scaled ) * reach;
}

/*-------------------------------------------------------------------------*/

/**
 *  The keys of a track that keep its playback within 'tolerance': the ends, and between two kept keys the one that is
 *  furthest from the playback without it as long as that is too far. One key when the track stands still
 */
static void
SelectKeys( const CSkeletonPlanTrack& track, Float32 reach, Float32 tolerance, GUCEF::vector< UInt32 >& kept )
{GUCEF_TRACE;

    kept.clear();
    const UInt32 count = track.GetKeyCount();
    bool isStill = true;
    for ( UInt32 k=1; k<count && isStill; ++k )
        isStill = GetDistance( track.GetKey( 0 ), track.GetKey( k ), reach ) <= tolerance;
    kept.push_back( 0 );
    if ( isStill )
        return;

    // the ranges that are left, the first one last
    GUCEF::vector< UInt32 > ends( 1, count - 1 );
    while ( !ends.empty() )
    {
        const UInt32 first = kept.back(), last = ends.back();
        const MATH::TFloat32Transform3D& a = track.GetKey( first );
        const MATH::TFloat32Transform3D& b = track.GetKey( last );
        const Float32 span = track.GetKeyTime( last ) - track.GetKeyTime( first );
        Float32 furthest = -1.0f;
        UInt32 split = 0;
        for ( UInt32 k=first+1; k<last; ++k )
        {
            const Float32 t = span > 0.0f ? ( track.GetKeyTime( k ) - track.GetKeyTime( first ) ) / span : 0.0f;
            const Float32 distance = GetDistance( PlayBetween( a, b, t ), track.GetKey( k ), reach );
            if ( distance > furthest )
            {
                furthest = distance;
                split = k;
            }
        }
        const bool isWide = ASSETCONVERTER::CSceneMath::GetDegreesApart( a.rotation, b.rotation ) > MaxKeyTurnDegrees;
        if ( furthest > tolerance || ( isWide && split > 0 ) )
        {
            ends.push_back( split );
            continue;
        }
        kept.push_back( last );
        ends.pop_back();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonPlan::CSkeletonPlan( void )
    : m_bones()
    , m_clips()
    , m_keyTolerance( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonPlan::~CSkeletonPlan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlan::Clear( void )
{GUCEF_TRACE;

    m_bones.clear();
    m_clips.clear();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlan::SetKeyTolerance( Float32 tolerance )
{GUCEF_TRACE;

    m_keyTolerance = tolerance;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonPlan::ReduceKeys( void )
{GUCEF_TRACE;

    // the way from each bone to the end of its longest chain, and the number of bones on the longest chain through it
    const size_t boneCount = m_bones.size();
    GUCEF::vector< Float32 > reach( boneCount, 0.0f );
    GUCEF::vector< UInt32 > depth( boneCount, 1 ), height( boneCount, 1 );
    Float32 size = 0.0f;
    for ( size_t b=0; b<boneCount; ++b )
    {
        Float32 way = 0.0f;
        UInt32 bones = 1;
        size_t at = b;
        while ( m_bones[ at ].GetParent() >= 0 && bones <= boneCount )
        {
            const MATH::TFloat32Vector3D& step = m_bones[ at ].GetBindingPose().position;
            way += sqrtf( step.x * step.x + step.y * step.y + step.z * step.z );
            at = (size_t) m_bones[ at ].GetParent();
            ++bones;
            reach[ at ] = std::max( reach[ at ], way );
            height[ at ] = std::max( height[ at ], bones );
        }
        depth[ b ] = bones;
        size = std::max( size, way );
    }
    if ( !( size > 0.0f ) )
        return 0;

    // the vertices go on behind the last bone of a chain
    const Float32 skin = 0.1f * size;
    UInt32 removed = 0;
    GUCEF::vector< UInt32 > kept;
    for ( size_t c=0; c<m_clips.size(); ++c )
    {
        CSkeletonPlanClip::TTrackVector& tracks = m_clips[ c ].GetTracks();
        for ( size_t t=0; t<tracks.size(); ++t )
        {
            const UInt32 count = tracks[ t ].GetKeyCount(), bone = tracks[ t ].GetBone();
            if ( count < 2 || bone >= boneCount )
                continue;
            SelectKeys( tracks[ t ], reach[ bone ] + skin, m_keyTolerance * size / (Float32) ( depth[ bone ] + height[ bone ] - 1 ), kept );
            if ( kept.size() == count )
                continue;
            removed += count - (UInt32) kept.size();
            tracks[ t ].KeepKeys( kept );
        }
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

const CSkeletonPlan::TBoneVector&
CSkeletonPlan::GetBones( void ) const
{GUCEF_TRACE;

    return m_bones;
}

/*-------------------------------------------------------------------------*/

const CSkeletonPlan::TClipVector&
CSkeletonPlan::GetClips( void ) const
{GUCEF_TRACE;

    return m_clips;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlan::GetBoneNames( const ASSETCONVERTER::CAssetScene& scene, UInt32 skinIndex, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    if ( skinIndex >= scene.m_skins.size() )
        return;
    const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ skinIndex ];
    CORE::CString::StringSet used;
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        const UInt32 node = skin.joints[ j ];
        const CORE::CString nodeName = node < scene.m_nodes.size() ? scene.m_nodes[ node ].name : CORE::CString::Empty;
        names.push_back( COutputNames::MakeUnique( COutputNames::Sanitize( nodeName, "bone" + CORE::UInt32ToString( (UInt32) j ) ), CORE::CString::Empty, used ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonPlan::Build( const ASSETCONVERTER::CAssetScene& scene, UInt32 skinIndex, const CORE::CString& reportSource, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CSceneMath TMath;
    typedef ASSETCONVERTER::CNodeAnimationSampler TSampler;

    Clear();
    if ( skinIndex >= scene.m_skins.size() )
        return false;
    const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ skinIndex ];
    const size_t jointCount = skin.joints.size();
    if ( 0 == jointCount || jointCount > MaxBones )
    {
        report.AddError( reportSource, skin.name, "the skin has " + CORE::UInt32ToString( (UInt32) jointCount ) + " joints; an Ogre skeleton takes 1 to " + CORE::UInt32ToString( (UInt32) MaxBones ) );
        return false;
    }

    // the joints by node
    GUCEF::map< UInt32, UInt32 > jointOfNode;
    for ( size_t j=0; j<jointCount; ++j )
        if ( skin.joints[ j ] < scene.m_nodes.size() && jointOfNode.find( skin.joints[ j ] ) == jointOfNode.end() )
            jointOfNode[ skin.joints[ j ] ] = (UInt32) j;

    // per joint: the parent joint, the rest transform from the frame of the parent joint (or the scene) to the frame of
    // the parent node, and the world bind transform
    GUCEF::vector< Int32 > parentJoint( jointCount, -1 );
    GUCEF::vector< MATH::TFloat32Matrix4D > parentOffset( jointCount );
    GUCEF::vector< MATH::TFloat32Matrix4D > bindWorld( jointCount );
    bool missingMatrices = false;
    for ( size_t j=0; j<jointCount; ++j )
    {
        const UInt32 node = skin.joints[ j ];
        if ( node >= scene.m_nodes.size() )
            continue;
        Int32 ancestor = scene.m_nodes[ node ].parent;
        UInt32 guard = 0;
        while ( ancestor >= 0 && (size_t) ancestor < scene.m_nodes.size() && guard++ < scene.m_nodes.size() )
        {
            GUCEF::map< UInt32, UInt32 >::const_iterator found = jointOfNode.find( (UInt32) ancestor );
            if ( found != jointOfNode.end() )
            {
                parentJoint[ j ] = (Int32) (*found).second;
                break;
            }
            parentOffset[ j ] = TMath::Multiply( TMath::ToMatrix( scene.m_nodes[ ancestor ].transform ), parentOffset[ j ] );
            ancestor = scene.m_nodes[ ancestor ].parent;
        }
        if ( j < skin.inverseBindMatrices.size() )
        {
            bindWorld[ j ] = TMath::Inverse( TMath::ToAffine( skin.inverseBindMatrices[ j ] ) );
        }
        else
        {
            bindWorld[ j ] = TMath::GetWorld( scene, (Int32) node );
            missingMatrices = true;
        }
    }
    if ( missingMatrices )
        report.AddApproximation( reportSource, skin.name, "the skin lacks inverse bind matrices: the rest pose of its joints is used as the binding pose" );

    // the bones with their binding pose, relative to the parent bone, and the joints whose rest pose is not their binding pose
    CORE::CString::StringVector boneNames;
    GetBoneNames( scene, skinIndex, boneNames );
    m_bones.resize( jointCount );
    GUCEF::vector< bool > restDiffers( jointCount, false );
    UInt32 restDiffersCount = 0;
    for ( size_t j=0; j<jointCount; ++j )
    {
        CSkeletonPlanBone& bone = m_bones[ j ];
        bone.SetName( boneNames[ j ] );
        bone.SetParent( parentJoint[ j ] );
        bone.SetBindingPose( TMath::Decompose( parentJoint[ j ] >= 0 ? TMath::Multiply( TMath::Inverse( bindWorld[ parentJoint[ j ] ] ), bindWorld[ j ] ) : bindWorld[ j ] ) );

        const UInt32 node = skin.joints[ j ];
        if ( node >= scene.m_nodes.size() )
            continue;
        const MATH::TFloat32Transform3D rest = TMath::Decompose( TMath::Multiply( parentOffset[ j ], TMath::ToMatrix( scene.m_nodes[ node ].transform ) ) );
        restDiffers[ j ] = !TMath::IsNear( rest, bone.GetBindingPose() );
        if ( restDiffers[ j ] )
            ++restDiffersCount;
    }

    // the clips
    UInt32 turnKeys = 0;
    UInt32 curveKeys = 0;
    CORE::CString::StringSet clipNames;
    for ( size_t a=0; a<scene.m_animations.size(); ++a )
    {
        const ASSETCONVERTER::CAssetAnimation& animation = scene.m_animations[ a ];
        GUCEF::vector< TSampler > samplers;
        bool animatesJoint = false;
        bool stepKeys = false;
        for ( size_t j=0; j<jointCount; ++j )
        {
            samplers.push_back( TSampler( scene, animation, skin.joints[ j ] ) );
            animatesJoint = animatesJoint || samplers.back().IsAnimated();
            stepKeys = stepKeys || samplers.back().HasStepKeys();
        }
        if ( !animatesJoint )
            continue;

        const Float32 length = animation.GetDuration() < 0.0f ? 0.0f : animation.GetDuration();
        m_clips.push_back( CSkeletonPlanClip() );
        CSkeletonPlanClip& clip = m_clips.back();
        clip.SetName( COutputNames::MakeUnique( animation.name.IsNULLOrEmpty() ? "clip" + CORE::UInt32ToString( (UInt32) a ) : animation.name, CORE::CString::Empty, clipNames ) );
        clip.SetLength( length );
        for ( size_t j=0; j<jointCount; ++j )
        {
            const bool animated = samplers[ j ].IsAnimated();
            if ( !animated && !restDiffers[ j ] )
                continue;
            TSampler::TFloatVector times;
            if ( animated )
            {
                samplers[ j ].GetKeyTimes( times );
                curveKeys += samplers[ j ].AddCurveTimes( times );
            }
            if ( times.empty() )
                times.push_back( 0.0f );
            clip.GetTracks().push_back( CSkeletonPlanTrack( (UInt32) j ) );
            CSkeletonPlanTrack& track = clip.GetTracks().back();
            for ( size_t k=0; k<times.size(); ++k )
            {
                const Float32 time = times[ k ] < 0.0f ? 0.0f : ( times[ k ] > length ? length : times[ k ] );
                const MATH::TFloat32Transform3D pose = TMath::Decompose( TMath::Multiply( parentOffset[ j ], TMath::ToMatrix( samplers[ j ].Sample( times[ k ] ) ) ) );
                const MATH::TFloat32Transform3D offset = TMath::GetOffset( m_bones[ j ].GetBindingPose(), pose );
                turnKeys += AddTurnKeys( track, time, offset );
                track.AddKey( time, offset );
            }
        }
        if ( stepKeys )
            report.AddApproximation( reportSource, animation.name, "step keys of joints are played back linearly between their values" );
    }
    if ( m_keyTolerance > 0.0f )
    {
        const UInt32 removedKeys = ReduceKeys();
        if ( removedKeys > 0 )
            report.AddInfo( reportSource, skin.name, CORE::UInt32ToString( removedKeys ) + " key(s) removed that the playback makes up for within the tolerance of the profile" );
    }
    if ( turnKeys > 0 )
        report.AddInfo( reportSource, skin.name, CORE::UInt32ToString( turnKeys ) + " key(s) added between joint keys that turn far apart: Ogre plays skeleton rotations with nlerp" );
    if ( curveKeys > 0 )
        report.AddInfo( reportSource, skin.name, CORE::UInt32ToString( curveKeys ) + " key(s) added along the cubic splines of joint keys: Ogre plays keys linearly" );
    if ( restDiffersCount > 0 )
        report.AddInfo( reportSource, skin.name, CORE::UInt32ToString( restDiffersCount ) + " joint(s) rest away from the binding pose: the clips hold them at rest" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
