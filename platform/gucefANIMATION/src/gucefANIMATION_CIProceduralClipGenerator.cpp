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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#include "gucefANIMATION_CIProceduralClipGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIProceduralClipGenerator::CIProceduralClipGenerator( void )
    : CORE::CIConfigurable()
    , m_config()
    , m_boundSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIProceduralClipGenerator::~CIProceduralClipGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIProceduralClipGenerator::Generate( const CSkeletonDefinition* skeleton ,
                                     const CRigProfile* profile          ,
                                     const CRigMapping* mapping          ,
                                     CAnimationClip& out                 ,
                                     Float32 frameRate                   ,
                                     UInt32 cycles                       )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( GUCEF_NULL == skeleton || !SupportsEvaluateAt() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ProceduralClipGenerator: Generate needs a skeleton and a generator that evaluates" );
        return false;
    }
    if ( !Bind( *skeleton, profile, mapping, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ProceduralClipGenerator: Cannot bind to \"" << skeleton->GetId() << "\": " << problem );
        return false;
    }
    const Float64 duration = GetDuration() * static_cast< Float64 >( cycles );
    if ( !( duration > 0.0 ) || !( frameRate > 0.0f ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ProceduralClipGenerator: Only a repeating motion of at least one cycle can be baked" );
        return false;
    }

    // the samples of the cycles, the last equal to the first
    const UInt32 boneCount = skeleton->GetBoneCount();
    const UInt32 frames = static_cast< UInt32 >( ceil( duration * frameRate ) ) + 1;
    const Float32 rate = static_cast< Float32 >( static_cast< Float64 >( frames - 1 ) / duration );
    GUCEF::vector< CPose > poses( frames, CPose( boneCount ) );
    for ( UInt32 f=0; f<frames; ++f )
        EvaluateAt( duration * static_cast< Float64 >( f ) / static_cast< Float64 >( frames - 1 ), poses[ f ] );

    out.Clear();
    CAnimationClipInfo& info = out.GetInfo();
    info.name = GetClassTypeName();
    info.duration = static_cast< Float32 >( duration );
    info.frameRate = rate;
    info.loop = true;
    info.space = ANIMATIONCLIPSPACE_SKELETON;

    GUCEF::vector< MATH::TFloat32Quaternion > rotations( frames );
    GUCEF::vector< MATH::TFloat32Vector3D > translations( frames );
    GUCEF::vector< MATH::TFloat32Vector3D > scales( frames );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( 0 == ( poses[ 0 ].GetFlags( b ) & CPose::POSEFLAG_WRITTEN ) )
            continue;
        const CSkeletonDefinition::SBone& bone = skeleton->GetBone( b );
        bool moves = false;
        bool scaled = false;
        for ( UInt32 f=0; f<frames; ++f )
        {
            rotations[ f ] = poses[ f ].GetRotation( b );
            translations[ f ] = poses[ f ].GetTranslation( b );
            scales[ f ] = poses[ f ].GetScale( b );
            if ( f > 0 && rotations[ f ].Dot( rotations[ f - 1 ] ) < 0.0f )
                rotations[ f ] = -rotations[ f ];
            moves = moves || ( translations[ f ] - bone.bindLocal.position ).GetLength() > 1.0e-6f;
            scaled = scaled || ( scales[ f ] - bone.bindLocal.scale ).GetLength() > 1.0e-6f;
        }
        CRotationTrack rotationTrack;
        if ( !rotationTrack.SetUniform( rate, &rotations[ 0 ], frames ) || !out.AddRotationTrack( bone.name, rotationTrack ) )
            return false;
        if ( moves )
        {
            CVectorTrack translationTrack;
            if ( !translationTrack.SetUniform( rate, &translations[ 0 ], frames ) || !out.AddTranslationTrack( bone.name, translationTrack ) )
                return false;
        }
        if ( scaled )
        {
            CVectorTrack scaleTrack;
            if ( !scaleTrack.SetUniform( rate, &scales[ 0 ], frames ) || !out.AddScaleTrack( bone.name, scaleTrack ) )
                return false;
        }
    }

    // the root motion, when the generator has some
    const SRootMotionSample cycle = GetRootMotion( 0.0, duration );
    if ( 0.0f != cycle.x || 0.0f != cycle.y || 0.0f != cycle.z || 0.0f != cycle.yaw )
    {
        GUCEF::vector< Float32 > xz( frames * 2 );
        GUCEF::vector< Float32 > y( frames );
        GUCEF::vector< Float32 > yaw( frames );
        for ( UInt32 f=0; f<frames; ++f )
        {
            const SRootMotionSample sample = GetRootMotion( 0.0, duration * static_cast< Float64 >( f ) / static_cast< Float64 >( frames - 1 ) );
            xz[ f * 2 ] = sample.x;
            xz[ f * 2 + 1 ] = sample.z;
            y[ f ] = sample.y;
            yaw[ f ] = sample.yaw;
        }
        if ( !out.GetRootMotion().Set( rate, frames, &xz[ 0 ], &y[ 0 ], &yaw[ 0 ], CRootMotionTrack::ROOTMOTIONFLAG_ALL & ~CRootMotionTrack::ROOTMOTIONFLAG_LOCK_FIRST_FRAME ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CIProceduralClipGenerator::GetRootMotion( Float64 /*from*/, Float64 /*to*/ ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return SRootMotionSample();
}

/*-------------------------------------------------------------------------*/

bool
CIProceduralClipGenerator::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.Copy( m_config );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIProceduralClipGenerator::KeepConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_config.Copy( config );
}

/*-------------------------------------------------------------------------*/

bool
CIProceduralClipGenerator::SaveBoundConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.Copy( m_config );
    for ( CORE::CDataNode::TAttributeMap::const_iterator i = m_boundSettings.AttributeBegin(); i != m_boundSettings.AttributeEnd(); ++i )
    {
        config.DelChild( (*i).first );
        config.SetAttribute( (*i).first, (*i).second );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIProceduralClipGenerator::KeepBoundSetting( const char* name, Float32 value )
{GUCEF_TRACE;

    m_boundSettings.SetAttribute( name, CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

void
CIProceduralClipGenerator::ForgetBoundSettings( void )
{GUCEF_TRACE;

    m_boundSettings.ClearAttributes();
}

/*-------------------------------------------------------------------------*/

Float32
CIProceduralClipGenerator::GetLargestTravel( const CSkeletonDefinition& skeleton, UInt32 bone, UInt32 samples ) const
{GUCEF_TRACE;

    const Float64 duration = GetDuration();
    const UInt32 boneCount = skeleton.GetBoneCount();
    if ( bone >= boneCount || 0 == samples || !( duration > 0.0 ) || !SupportsEvaluateAt() )
        return 0.0f;
    CPose bindLocal;
    skeleton.GetBindPose( bindLocal );
    CModelSpacePose bind( boneCount );
    CModelSpacePose model( boneCount );
    if ( !CTransformHierarchySolver::LocalToModel( skeleton, bindLocal, bind ) )
        return 0.0f;
    CPose pose( boneCount );
    Float32 largest = 0.0f;
    for ( UInt32 s=0; s<samples; ++s )
    {
        EvaluateAt( duration * static_cast< Float64 >( s ) / static_cast< Float64 >( samples ), pose );
        if ( !CTransformHierarchySolver::LocalToModel( skeleton, pose, model ) )
            return 0.0f;
        const Float32 travel = ( model.GetTranslation( bone ) - bind.GetTranslation( bone ) ).GetLength();
        largest = travel > largest ? travel : largest;
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

Float32
CIProceduralClipGenerator::FitTravel( const CSkeletonDefinition& skeleton, UInt32 bone, Float32 target, Float32 maxScale )
{GUCEF_TRACE;

    Float32 total = 1.0f;
    if ( !( target > 0.0f ) || !( maxScale > 0.0f ) )
        return total;
    for ( UInt32 round=0; round<8; ++round )
    {
        const Float32 travel = GetLargestTravel( skeleton, bone, 64 );
        if ( !( travel > 1.0e-7f ) )
            break;
        Float32 factor = target / travel;
        if ( total * factor > maxScale )
            factor = maxScale / total;
        if ( fabsf( factor - 1.0f ) < 0.02f )
            break;
        ScaleMotion( factor );
        total *= factor;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

void
CIProceduralClipGenerator::ScaleMotion( Float32 /*factor*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
