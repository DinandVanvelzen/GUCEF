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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#include "gucefANIMATION_CSwayGenerator.h"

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

const char* const CSwayGenerator::TypeName = "sway";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;
static const Float64 TwoPi = 6.283185307179586;

/** The largest turn of a bone when the amplitude is fitted to the bones */
static const Float32 MaxFittedBoneTurn = 15.0f * DegreesToRadians;

/** The roles that sway when no bones are given */
static const char* const DefaultRoles[] = { "Spine", "Chest", "Neck" };
static const UInt32 DefaultRoleCount = sizeof( DefaultRoles ) / sizeof( DefaultRoles[ 0 ] );

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSwayGenerator::CSwayGenerator( void )
    : CIProceduralClipGenerator()
    , m_skeleton( GUCEF_NULL )
    , m_boneNames()
    , m_weightSettings()
    , m_frequency( 0.25f )
    , m_amplitude( 3.0f * DegreesToRadians )
    , m_fitAmplitude( true )
    , m_swing( 0.08f )
    , m_boundAmplitude( 3.0f * DegreesToRadians )
    , m_axis( 0.0f, 0.0f, 1.0f )
    , m_secondaryAxis( 1.0f, 0.0f, 0.0f )
    , m_secondaryAmplitude( 0.0f )
    , m_phase( 0.0f )
    , m_phaseDelay( 0.08f )
    , m_bones()
    , m_weights()
    , m_axes()
    , m_secondaryAxes()
    , m_bindRotations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSwayGenerator::~CSwayGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSwayGenerator::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    CProceduralSetup::ReadTextList( config, "bones", m_boneNames );
    Float32 amplitude = 3.0f, secondaryAmplitude = 0.0f;
    if ( !CProceduralSetup::ReadNumberList( config, "weights", m_weightSettings ) ||
         !CProceduralSetup::ReadNumber( config, "frequency", 0.25f, m_frequency ) ||
         !CProceduralSetup::ReadNumber( config, "amplitude", 3.0f, amplitude ) ||
         !CProceduralSetup::ReadVector3( config, "axis", TVector( 0.0f, 0.0f, 1.0f ), m_axis ) ||
         !CProceduralSetup::ReadVector3( config, "secondaryAxis", TVector( 1.0f, 0.0f, 0.0f ), m_secondaryAxis ) ||
         !CProceduralSetup::ReadNumber( config, "secondaryAmplitude", 0.0f, secondaryAmplitude ) ||
         !CProceduralSetup::ReadNumber( config, "phase", 0.0f, m_phase ) ||
         !CProceduralSetup::ReadNumber( config, "phaseDelay", 0.08f, m_phaseDelay ) ||
         !CProceduralSetup::ReadNumber( config, "swing", 0.08f, m_swing ) )
        return false;
    if ( !( m_frequency > 0.0f ) || !( m_swing > 0.0f ) || m_swing > 1.0f || m_axis.GetSquaredLength() < 1.0e-12f || m_secondaryAxis.GetSquaredLength() < 1.0e-12f )
        return false;
    m_axis = m_axis.Normalized();
    m_secondaryAxis = m_secondaryAxis.Normalized();
    m_amplitude = amplitude * DegreesToRadians;
    m_fitAmplitude = !CProceduralSetup::HasSetting( config, "amplitude" );
    m_secondaryAmplitude = secondaryAmplitude * DegreesToRadians;
    m_skeleton = GUCEF_NULL;
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSwayGenerator::Bind( const CSkeletonDefinition& skeleton ,
                      const CRigProfile* /*profile*/      ,
                      const CRigMapping* mapping          ,
                      CORE::CString& problem              )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    ForgetBoundSettings();
    if ( m_boneNames.empty() )
    {
        m_bones.clear();
        for ( UInt32 r=0; r<DefaultRoleCount; ++r )
        {
            TUInt32Vector found;
            if ( CProceduralSetup::ResolveBones( DefaultRoles[ r ], skeleton, mapping, found ) )
                m_bones.insert( m_bones.end(), found.begin(), found.end() );
        }
        if ( m_bones.empty() )
        {
            problem = "bones: none given, and the rig mapping has none of the roles Spine, Chest and Neck";
            return false;
        }
    }
    else
    if ( !CProceduralSetup::ResolveBoneList( m_boneNames, skeleton, mapping, m_bones, problem ) )
        return false;
    if ( !m_weightSettings.empty() && m_weightSettings.size() != m_bones.size() )
    {
        problem = "weights: one per bone";
        return false;
    }
    m_weights = m_weightSettings;
    if ( m_weights.empty() )
        m_weights.assign( m_bones.size(), 1.0f );
    CModelSpacePose bind;
    if ( !CProceduralSetup::GetBindModelPose( skeleton, bind ) )
        return false;
    m_axes.assign( m_bones.size(), TVector() );
    m_secondaryAxes.assign( m_bones.size(), TVector() );
    m_bindRotations.assign( m_bones.size(), TQuaternion() );
    for ( size_t b=0; b<m_bones.size(); ++b )
    {
        const TQuaternion toBone = bind.GetRotation( m_bones[ b ] ).Conjugate();
        m_axes[ b ] = toBone.Rotate( m_axis ).Normalized();
        m_secondaryAxes[ b ] = toBone.Rotate( m_secondaryAxis ).Normalized();
        m_bindRotations[ b ] = skeleton.GetBone( m_bones[ b ] ).bindLocal.rotation;
    }
    m_skeleton = &skeleton;
    m_boundAmplitude = m_amplitude;
    if ( m_fitAmplitude )
    {
        // the end of the last bone: the place of its first child, or the bone itself when another bone turns it
        const UInt32 last = m_bones.back();
        Int32 end = -1;
        for ( UInt32 c=last+1; c<skeleton.GetBoneCount() && end < 0; ++c )
            if ( skeleton.GetBone( c ).parent == (Int32) last )
                end = (Int32) c;
        if ( end < 0 && m_bones.size() > 1 )
            end = (Int32) last;
        const Float32 span = end >= 0 ? ( bind.GetTranslation( (UInt32) end ) - bind.GetTranslation( m_bones.front() ) ).GetLength() : 0.0f;
        Float32 largestWeight = 0.0f;
        for ( size_t b=0; b<m_weights.size(); ++b )
            largestWeight = fabsf( m_weights[ b ] ) > largestWeight ? fabsf( m_weights[ b ] ) : largestWeight;
        if ( span > 0.0f && largestWeight > 0.0f && m_amplitude > 0.0f )
        {
            FitTravel( skeleton, (UInt32) end, m_swing * span, MaxFittedBoneTurn / ( m_amplitude * largestWeight ) );
            KeepBoundSetting( "amplitude", m_boundAmplitude / DegreesToRadians );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSwayGenerator::ScaleMotion( Float32 factor )
{GUCEF_TRACE;

    m_boundAmplitude *= factor;
}

/*-------------------------------------------------------------------------*/

Float32
CSwayGenerator::GetBoundAmplitude( void ) const
{GUCEF_TRACE;

    return m_boundAmplitude / DegreesToRadians;
}

/*-------------------------------------------------------------------------*/

bool
CSwayGenerator::SupportsEvaluateAt( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CSwayGenerator::EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || out.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    m_skeleton->GetBindPose( out );
    const Float64 base = static_cast< Float64 >( m_frequency ) * t + static_cast< Float64 >( m_phase );
    for ( size_t b=0; b<m_bones.size(); ++b )
    {
        const Float64 cycle = TwoPi * ( base - static_cast< Float64 >( m_phaseDelay ) * static_cast< Float64 >( b ) );
        TQuaternion rotation = m_bindRotations[ b ] * CProceduralSetup::AxisAngle( m_axes[ b ], m_boundAmplitude * m_weights[ b ] * static_cast< Float32 >( sin( cycle ) ) );
        if ( 0.0f != m_secondaryAmplitude )
            rotation = rotation * CProceduralSetup::AxisAngle( m_secondaryAxes[ b ], m_secondaryAmplitude * m_weights[ b ] * static_cast< Float32 >( sin( 2.0 * cycle ) ) );
        out.SetRotation( m_bones[ b ], rotation.Normalized() );
        out.SetFlags( m_bones[ b ], out.GetFlags( m_bones[ b ] ) | CPose::POSEFLAG_WRITTEN );
    }
}

/*-------------------------------------------------------------------------*/

Float64
CSwayGenerator::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 1.0 / static_cast< Float64 >( m_frequency );
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt32 >&
CSwayGenerator::GetBones( void ) const
{GUCEF_TRACE;

    return m_bones;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSwayGenerator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CSwayGenerator";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
