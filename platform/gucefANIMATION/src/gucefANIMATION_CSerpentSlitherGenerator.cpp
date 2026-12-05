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

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CCHAINRESAMPLER_H
#include "gucefANIMATION_CChainResampler.h"
#define GUCEF_ANIMATION_CCHAINRESAMPLER_H
#endif /* GUCEF_ANIMATION_CCHAINRESAMPLER_H ? */

#include "gucefANIMATION_CSerpentSlitherGenerator.h"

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

const char* const CSerpentSlitherGenerator::TypeName = "serpentSlither";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;
static const Float64 TwoPi = 6.283185307179586;

/** The largest turn of a joint when the amplitude is fitted to the chain */
static const Float32 MaxFittedJointTurn = 45.0f * DegreesToRadians;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The axis about which a bone of direction 'direction' bends towards 'side', perpendicular to both */
static TVector
BendAxis( const TVector& side, const TVector& direction, const TVector& fallback )
{
    return CProceduralSetup::Unit( side.Cross( direction ), fallback );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSerpentSlitherGenerator::CSerpentSlitherGenerator( void )
    : CIProceduralClipGenerator()
    , m_skeleton( GUCEF_NULL )
    , m_boneNames()
    , m_swayNames()
    , m_frequency( 0.8f )
    , m_wavelength( 1.2f )
    , m_amplitude( 90.0f * DegreesToRadians )
    , m_fitAmplitude( true )
    , m_tipSwing( 0.15f )
    , m_boundAmplitude( 90.0f * DegreesToRadians )
    , m_amplitudeCurve()
    , m_verticalLift( 0.0f )
    , m_slip( 0.3f )
    , m_rootMotion( true )
    , m_phase( 0.0f )
    , m_left( 1.0f, 0.0f, 0.0f )
    , m_up( 0.0f, 1.0f, 0.0f )
    , m_swayAmplitude( 0.0f )
    , m_swayPhase( 0.25f )
    , m_chain()
    , m_fractions()
    , m_gains()
    , m_lateralAxes()
    , m_verticalAxes()
    , m_bindRotations()
    , m_sway()
    , m_swayAxes()
    , m_swayBindRotations()
    , m_length( 0.0f )
{GUCEF_TRACE;

    m_amplitudeCurve.push_back( 0.35f );
    m_amplitudeCurve.push_back( 1.0f );
}

/*-------------------------------------------------------------------------*/

CSerpentSlitherGenerator::~CSerpentSlitherGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSerpentSlitherGenerator::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    CProceduralSetup::ReadTextList( config, "bones", m_boneNames );
    CProceduralSetup::ReadTextList( config, "swayBones", m_swayNames );
    m_rootMotion = CProceduralSetup::ReadBool( config, "rootMotion", true );
    Float32 amplitude = 90.0f, swayAmplitude = 0.0f;
    TFloat32Vector curve;
    if ( !CProceduralSetup::ReadNumber( config, "frequency", 0.8f, m_frequency ) ||
         !CProceduralSetup::ReadNumber( config, "wavelength", 1.2f, m_wavelength ) ||
         !CProceduralSetup::ReadNumber( config, "amplitude", 90.0f, amplitude ) ||
         !CProceduralSetup::ReadNumberList( config, "amplitudeCurve", curve ) ||
         !CProceduralSetup::ReadNumber( config, "verticalLift", 0.0f, m_verticalLift ) ||
         !CProceduralSetup::ReadNumber( config, "slip", 0.3f, m_slip ) ||
         !CProceduralSetup::ReadNumber( config, "phase", 0.0f, m_phase ) ||
         !CProceduralSetup::ReadVector3( config, "left", TVector( 1.0f, 0.0f, 0.0f ), m_left ) ||
         !CProceduralSetup::ReadVector3( config, "up", TVector( 0.0f, 1.0f, 0.0f ), m_up ) ||
         !CProceduralSetup::ReadNumber( config, "swayAmplitude", 0.0f, swayAmplitude ) ||
         !CProceduralSetup::ReadNumber( config, "swayPhase", 0.25f, m_swayPhase ) ||
         !CProceduralSetup::ReadNumber( config, "tipSwing", 0.15f, m_tipSwing ) )
        return false;
    if ( !( m_frequency > 0.0f ) || !( m_wavelength > 0.0f ) || m_slip < 0.0f || m_slip > 1.0f || !( m_tipSwing > 0.0f ) || m_tipSwing > 1.0f ||
         m_left.GetSquaredLength() < 1.0e-12f || m_up.GetSquaredLength() < 1.0e-12f )
        return false;
    if ( !curve.empty() )
        m_amplitudeCurve = curve;
    m_amplitude = amplitude * DegreesToRadians;
    m_fitAmplitude = !CProceduralSetup::HasSetting( config, "amplitude" );
    m_swayAmplitude = swayAmplitude * DegreesToRadians;
    m_left = m_left.Normalized();
    m_up = m_up.Normalized();
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSerpentSlitherGenerator::Bind( const CSkeletonDefinition& skeleton ,
                                const CRigProfile* /*profile*/      ,
                                const CRigMapping* mapping          ,
                                CORE::CString& problem              )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    ForgetBoundSettings();
    if ( m_boneNames.empty() )
    {
        if ( !CProceduralSetup::ResolveBones( "serpent.Body", skeleton, mapping, m_chain ) &&
             !CProceduralSetup::ResolveBones( "quadruped.Tail", skeleton, mapping, m_chain ) )
        {
            problem = "bones: none given, and the rig mapping has neither serpent.Body nor quadruped.Tail";
            return false;
        }
    }
    else
    if ( !CProceduralSetup::ResolveBoneList( m_boneNames, skeleton, mapping, m_chain, problem ) )
        return false;
    if ( m_chain.size() < 2 || !CProceduralSetup::IsParentChain( skeleton, m_chain ) )
    {
        problem = "bones: at least two, each the parent of the next";
        return false;
    }
    if ( !CProceduralSetup::ResolveBoneList( m_swayNames, skeleton, mapping, m_sway, problem ) )
        return false;

    CModelSpacePose bind;
    if ( !CProceduralSetup::GetBindModelPose( skeleton, bind ) )
        return false;
    const size_t count = m_chain.size();
    TVectorVector positions( count );
    for ( size_t i=0; i<count; ++i )
        positions[ i ] = bind.GetTranslation( m_chain[ i ] );
    m_fractions.assign( count, 0.0f );
    CChainResampler::ComputeArcFractions( &positions[ 0 ], (UInt32) count, &m_fractions[ 0 ] );
    m_length = 0.0f;
    for ( size_t i=0; i+1<count; ++i )
        m_length += ( positions[ i + 1 ] - positions[ i ] ).GetLength();

    m_gains.assign( count, 0.0f );
    m_lateralAxes.assign( count, TVector() );
    m_verticalAxes.assign( count, TVector() );
    m_bindRotations.assign( count, TQuaternion() );
    for ( size_t i=0; i<count; ++i )
    {
        const Float32 share = i + 1 < count ? m_fractions[ i + 1 ] - m_fractions[ i ] : ( count > 1 ? m_fractions[ i ] - m_fractions[ i - 1 ] : 1.0f );
        m_gains[ i ] = m_amplitude * CProceduralSetup::SampleCurve( m_amplitudeCurve, m_fractions[ i ] ) * share;
        const TVector direction = i + 1 < count ? positions[ i + 1 ] - positions[ i ] : positions[ i ] - positions[ i - 1 ];
        const TVector unit = CProceduralSetup::Unit( direction, m_up * -1.0f );
        const TQuaternion toBone = bind.GetRotation( m_chain[ i ] ).Conjugate();
        m_lateralAxes[ i ] = toBone.Rotate( BendAxis( m_left, unit, m_up ) ).Normalized();
        m_verticalAxes[ i ] = toBone.Rotate( CProceduralSetup::Unit( m_left - unit * m_left.Dot( unit ), m_left.Cross( m_up ) ) ).Normalized();
        m_bindRotations[ i ] = skeleton.GetBone( m_chain[ i ] ).bindLocal.rotation;
    }
    m_swayAxes.assign( m_sway.size(), TVector() );
    m_swayBindRotations.assign( m_sway.size(), TQuaternion() );
    for ( size_t i=0; i<m_sway.size(); ++i )
    {
        // up the body: the sway turns it sideways about the forward axis of the bone
        const UInt32 bone = m_sway[ i ];
        TVector direction = m_up;
        for ( UInt32 c=bone+1; c<skeleton.GetBoneCount(); ++c )
        {
            if ( skeleton.GetBone( c ).parent == (Int32) bone )
            {
                direction = bind.GetTranslation( c ) - bind.GetTranslation( bone );
                break;
            }
        }
        const TVector unit = CProceduralSetup::Unit( direction, m_up );
        m_swayAxes[ i ] = bind.GetRotation( bone ).Conjugate().Rotate( BendAxis( m_left, unit, m_left.Cross( m_up ) ) ).Normalized();
        m_swayBindRotations[ i ] = skeleton.GetBone( bone ).bindLocal.rotation;
    }
    m_skeleton = &skeleton;
    m_boundAmplitude = m_amplitude;
    if ( m_fitAmplitude && m_length > 0.0f )
    {
        // the end of the chain swings a share of the chain length, whatever the wavelength, envelope and bone count
        Float32 largestGain = 0.0f;
        for ( size_t i=0; i<count; ++i )
            largestGain = fabsf( m_gains[ i ] ) > largestGain ? fabsf( m_gains[ i ] ) : largestGain;
        const Float32 maxScale = largestGain > 0.0f ? MaxFittedJointTurn / largestGain : 1.0f;
        FitTravel( skeleton, m_chain.back(), m_tipSwing * m_length, maxScale );
        KeepBoundSetting( "amplitude", m_boundAmplitude / DegreesToRadians );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSerpentSlitherGenerator::ScaleMotion( Float32 factor )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_gains.size(); ++i )
        m_gains[ i ] *= factor;
    m_boundAmplitude *= factor;
}

/*-------------------------------------------------------------------------*/

Float32
CSerpentSlitherGenerator::GetBoundAmplitude( void ) const
{GUCEF_TRACE;

    return m_boundAmplitude / DegreesToRadians;
}

/*-------------------------------------------------------------------------*/

bool
CSerpentSlitherGenerator::SupportsEvaluateAt( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CSerpentSlitherGenerator::EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || out.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    m_skeleton->GetBindPose( out );
    const Float64 wave = static_cast< Float64 >( m_frequency ) * t + static_cast< Float64 >( m_phase );
    for ( size_t i=0; i<m_chain.size(); ++i )
    {
        const Float64 phase = TwoPi * ( wave - static_cast< Float64 >( m_fractions[ i ] ) / static_cast< Float64 >( m_wavelength ) );
        const Float32 lateral = m_gains[ i ] * static_cast< Float32 >( sin( phase ) );
        TQuaternion rotation = m_bindRotations[ i ] * CProceduralSetup::AxisAngle( m_lateralAxes[ i ], lateral );
        if ( 0.0f != m_verticalLift )
            rotation = rotation * CProceduralSetup::AxisAngle( m_verticalAxes[ i ], m_verticalLift * m_gains[ i ] * static_cast< Float32 >( cos( phase ) ) );
        out.SetRotation( m_chain[ i ], rotation.Normalized() );
        out.SetFlags( m_chain[ i ], CPose::POSEFLAG_WRITTEN );
    }
    if ( !m_sway.empty() )
    {
        const Float32 each = m_swayAmplitude / static_cast< Float32 >( m_sway.size() );
        const Float32 angle = each * static_cast< Float32 >( sin( TwoPi * ( wave - static_cast< Float64 >( m_swayPhase ) ) ) );
        for ( size_t i=0; i<m_sway.size(); ++i )
        {
            out.SetRotation( m_sway[ i ], ( m_swayBindRotations[ i ] * CProceduralSetup::AxisAngle( m_swayAxes[ i ], angle ) ).Normalized() );
            out.SetFlags( m_sway[ i ], CPose::POSEFLAG_WRITTEN );
        }
    }
}

/*-------------------------------------------------------------------------*/

Float64
CSerpentSlitherGenerator::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 1.0 / static_cast< Float64 >( m_frequency );
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CSerpentSlitherGenerator::GetRootMotion( Float64 from, Float64 to ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SRootMotionSample motion;
    if ( m_rootMotion )
        motion.z = static_cast< Float32 >( static_cast< Float64 >( GetForwardSpeed() ) * ( to - from ) );
    return motion;
}

/*-------------------------------------------------------------------------*/

Float32
CSerpentSlitherGenerator::GetChainLength( void ) const
{GUCEF_TRACE;

    return m_length;
}

/*-------------------------------------------------------------------------*/

Float32
CSerpentSlitherGenerator::GetForwardSpeed( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_frequency * m_wavelength * m_length * ( 1.0f - m_slip );
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt32 >&
CSerpentSlitherGenerator::GetChain( void ) const
{GUCEF_TRACE;

    return m_chain;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSerpentSlitherGenerator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CSerpentSlitherGenerator";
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
