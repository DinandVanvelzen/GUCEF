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

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CTranslationRetarget.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CTranslationRetarget::RetargetSourceMember = "retargetSource";
const char* const CTranslationRetarget::SourceSkeletonMember = "sourceSkeleton";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/** Lengths below this are no direction */
static const Float32 kMinLength = 1.0e-6f;

/** Reference transforms closer than this are the same */
static const Float32 kSameTolerance = 1.0e-5f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
SameRotation( const TQuaternion& a, const TQuaternion& b )
{
    return fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w ) > 1.0f - kSameTolerance;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTranslationRetarget::SBoneFix::SBoneFix( void )
    : bone( 0 )
    , mode( TRANSLATIONRETARGET_ANIMATION )
    , hasTranslation( false )
    , hasRotation( false )
    , scale( 1.0f )
    , offset( 0.0f, 0.0f, 0.0f )
    , turn()
    , rotationPre()
    , rotationPost()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTranslationRetarget::CTranslationRetarget( void )
    : m_fixes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTranslationRetarget::Clear( void )
{GUCEF_TRACE;

    m_fixes.clear();
}

/*-------------------------------------------------------------------------*/

bool
CTranslationRetarget::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_fixes.empty();
}

/*-------------------------------------------------------------------------*/

const CTranslationRetarget::TBoneFixVector&
CTranslationRetarget::GetBoneFixes( void ) const
{GUCEF_TRACE;

    return m_fixes;
}

/*-------------------------------------------------------------------------*/

bool
CTranslationRetarget::Build( const CAnimationClip& clip, const CSkeletonDefinition& source, const CSkeletonDefinition& target )
{GUCEF_TRACE;

    Clear();
    if ( source.GetContentHash() == target.GetContentHash() || ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space )
        return false;

    // the reference poses
    CPose sourceReference;
    source.GetBindPose( sourceReference );
    const CORE::CString retargetSource = CProceduralSetup::ReadText( clip.GetExtras(), RetargetSourceMember );
    if ( !retargetSource.IsNULLOrEmpty() )
    {
        const CPose* named = source.FindRetargetSource( retargetSource );
        if ( GUCEF_NULL != named && named->GetBoneCount() == source.GetBoneCount() )
            sourceReference = *named;
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "TranslationRetarget: The retarget source \"" << retargetSource << "\" of clip \"" << clip.GetInfo().name <<
                "\" is not a retarget source of skeleton \"" << source.GetId() << "\"; its bind pose is used" );
    }
    CPose targetReference;
    target.GetBindPose( targetReference );

    // which bones of the target the clip drives, and how
    GUCEF::vector< UInt8 > drives( target.GetBoneCount(), 0 );
    for ( UInt32 e=0; e<clip.GetTrackCount(); ++e )
    {
        const CAnimationClip::STrackEntry& entry = clip.GetTrackEntry( e );
        if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
            continue;
        const Int32 bone = target.FindBone( entry.target );
        if ( bone < 0 )
            continue;
        if ( ANIMATIONTRACKCHANNEL_TRANSLATION == entry.channel )
            drives[ bone ] = static_cast< UInt8 >( drives[ bone ] | 1 );
        else
        if ( ANIMATIONTRACKCHANNEL_ROTATION == entry.channel )
            drives[ bone ] = static_cast< UInt8 >( drives[ bone ] | 2 );
    }

    // when no shared bone differs in reference pose there is nothing to retarget
    bool differs = false;
    for ( UInt32 b=0; b<target.GetBoneCount() && !differs; ++b )
    {
        const Int32 s = source.FindBone( target.GetBone( b ).name );
        if ( s < 0 )
            continue;
        differs = ( sourceReference.GetTranslation( s ) - targetReference.GetTranslation( b ) ).GetLength() > kSameTolerance ||
                  !SameRotation( sourceReference.GetRotation( s ), targetReference.GetRotation( b ) );
    }
    if ( !differs )
        return false;

    for ( UInt32 b=0; b<target.GetBoneCount(); ++b )
    {
        const Int32 s = source.FindBone( target.GetBone( b ).name );
        if ( s < 0 || 0 == drives[ b ] )
            continue;
        const TTranslationRetargetMode mode = source.GetTranslationRetargetMode( static_cast< UInt32 >( s ) );
        if ( TRANSLATIONRETARGET_ANIMATION == mode )
            continue;
        const TVector sourceTranslation = sourceReference.GetTranslation( s );
        const TVector targetTranslation = targetReference.GetTranslation( b );
        const TQuaternion sourceRotation = sourceReference.GetRotation( s );
        const TQuaternion targetRotation = targetReference.GetRotation( b );
        const Float32 sourceLength = sourceTranslation.GetLength();
        const Float32 targetLength = targetTranslation.GetLength();

        SBoneFix fix;
        fix.bone = b;
        fix.mode = mode;
        fix.hasTranslation = 0 != ( drives[ b ] & 1 );
        fix.hasRotation = 0 != ( drives[ b ] & 2 );
        switch ( mode )
        {
            case TRANSLATIONRETARGET_SKELETON:
            {
                fix.offset = targetTranslation;
                break;
            }
            case TRANSLATIONRETARGET_ANIMATIONSCALED:
            {
                fix.scale = sourceLength > kMinLength ? targetLength / sourceLength : 1.0f;
                break;
            }
            case TRANSLATIONRETARGET_ANIMATIONRELATIVE:
            {
                fix.offset = targetTranslation - sourceTranslation;
                fix.rotationPre = sourceRotation.Conjugate();
                fix.rotationPost = targetRotation;
                break;
            }
            case TRANSLATIONRETARGET_ORIENTANDSCALE:
            {
                if ( sourceLength > kMinLength && targetLength > kMinLength )
                {
                    fix.scale = targetLength / sourceLength;
                    fix.turn = CProceduralSetup::FromTo( sourceTranslation * ( 1.0f / sourceLength ), targetTranslation * ( 1.0f / targetLength ) );
                }
                break;
            }
            default:
                continue;
        }
        m_fixes.push_back( fix );
    }
    return !m_fixes.empty();
}

/*-------------------------------------------------------------------------*/

void
CTranslationRetarget::Apply( CPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t i=0; i<m_fixes.size(); ++i )
    {
        const SBoneFix& fix = m_fixes[ i ];
        if ( fix.bone >= pose.GetBoneCount() )
            continue;
        if ( fix.hasTranslation )
        {
            const TVector t = pose.GetTranslation( fix.bone );
            switch ( fix.mode )
            {
                case TRANSLATIONRETARGET_SKELETON:
                    pose.SetTranslation( fix.bone, fix.offset );
                    break;
                case TRANSLATIONRETARGET_ANIMATIONSCALED:
                    pose.SetTranslation( fix.bone, t * fix.scale );
                    break;
                case TRANSLATIONRETARGET_ANIMATIONRELATIVE:
                    pose.SetTranslation( fix.bone, t + fix.offset );
                    break;
                case TRANSLATIONRETARGET_ORIENTANDSCALE:
                    pose.SetTranslation( fix.bone, fix.turn.Rotate( t ) * fix.scale );
                    break;
                default:
                    break;
            }
        }
        if ( fix.hasRotation && TRANSLATIONRETARGET_ANIMATIONRELATIVE == fix.mode )
            pose.SetRotation( fix.bone, ( ( pose.GetRotation( fix.bone ) * fix.rotationPre ) * fix.rotationPost ).Normalized() );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
