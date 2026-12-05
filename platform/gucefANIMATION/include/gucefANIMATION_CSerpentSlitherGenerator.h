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

#ifndef GUCEF_ANIMATION_CSERPENTSLITHERGENERATOR_H
#define GUCEF_ANIMATION_CSERPENTSLITHERGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#include "gucefANIMATION_CIProceduralClipGenerator.h"
#define GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#endif /* GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Generator type "serpentSlither": lateral undulation of a body chain, a tail or a
 *  whole snake. A wave of bending travels from the start of the chain to its end: joint i, at the arc fraction s of
 *  the chain, turns by A * a( s ) * ds * sin( 2 pi ( f t - s / wavelength + phase ) ) about the axis that bends it
 *  sideways, where ds is the share of the chain length at the joint, so the shape does not depend on the number of
 *  bones. The root moves forward (+Z) at f * wavelength * L * ( 1 - slip ), L the length of the chain. Settings:
 *  - "bones": the chain, by bone name or role (a chain role adds all its bones), each bone the parent of the next;
 *    without it the roles "serpent.Body" and then "quadruped.Tail" of the rig mapping;
 *  - "frequency": waves per second (default 0.8);
 *  - "wavelength": in chain lengths (default 1.2: less than one wave on the chain, so the swing grows towards its end);
 *  - "amplitude": A, the bend in degrees per chain length at the peak of the envelope; without it A is fitted to the
 *    bound chain so the end of the chain travels "tipSwing" chain lengths from its bind place at most (default 0.15),
 *    with no joint turning more than 45 degrees; SaveBoundConfig() gives the A that was fitted;
 *  - "amplitudeCurve": the envelope a( s ), samples at equal spacing from the start to the end of the chain
 *    (default [0.35, 1.0]: rising towards the tail);
 *  - "verticalLift": the share of the bend that also lifts the chain up and down, a quarter wave later (default 0);
 *  - "slip": the share of the wave speed lost to sliding (default 0.3); "rootMotion": whether there is root motion
 *    (default true);
 *  - "phase": the start in waves (default 0);
 *  - "left", "up": the left and up axes of the character in model space (default [1, 0, 0] and [0, 1, 0]);
 *  - "swayBones": bones that sway along with the wave, as an upper body above a tail (optional), "swayAmplitude":
 *    their total turn in degrees (default 0), "swayPhase": the wave they lag behind the start of the chain (default
 *    0.25).
 *  Pure in t.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSerpentSlitherGenerator : public CIProceduralClipGenerator
{
    public:

    static const char* const TypeName;

    CSerpentSlitherGenerator( void );

    virtual ~CSerpentSlitherGenerator() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton ,
                       const CRigProfile* profile          ,
                       const CRigMapping* mapping          ,
                       CORE::CString& problem              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SupportsEvaluateAt( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual Float64 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual SRootMotionSample GetRootMotion( Float64 from, Float64 to ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The length of the bound chain in model units */
    Float32 GetChainLength( void ) const;

    /** The forward speed of the root, f * wavelength * L * ( 1 - slip ) */
    Float32 GetForwardSpeed( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The bones of the bound chain */
    const GUCEF::vector< UInt32 >& GetChain( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A in degrees per chain length as bound: the setting, or the value fitted to the chain */
    Float32 GetBoundAmplitude( void ) const;

    protected:

    virtual void ScaleMotion( Float32 factor ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSerpentSlitherGenerator( const CSerpentSlitherGenerator& src );              /**< not implemented */
    CSerpentSlitherGenerator& operator=( const CSerpentSlitherGenerator& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;
    typedef GUCEF::vector< MATH::TFloat32Quaternion > TQuaternionVector;

    const CSkeletonDefinition* m_skeleton;
    CORE::CString::StringVector m_boneNames;
    CORE::CString::StringVector m_swayNames;
    Float32 m_frequency;
    Float32 m_wavelength;
    Float32 m_amplitude;
    bool m_fitAmplitude;                /**< no amplitude was given: Bind() fits it to the chain */
    Float32 m_tipSwing;
    Float32 m_boundAmplitude;           /**< radians per chain length */
    TFloat32Vector m_amplitudeCurve;
    Float32 m_verticalLift;
    Float32 m_slip;
    bool m_rootMotion;
    Float32 m_phase;
    MATH::TFloat32Vector3D m_left;
    MATH::TFloat32Vector3D m_up;
    Float32 m_swayAmplitude;
    Float32 m_swayPhase;
    TUInt32Vector m_chain;
    TFloat32Vector m_fractions;         /**< s per joint */
    TFloat32Vector m_gains;             /**< A * a( s ) * ds per joint */
    TVectorVector m_lateralAxes;        /**< per joint, in its own frame */
    TVectorVector m_verticalAxes;       /**< per joint, in its own frame */
    TQuaternionVector m_bindRotations;
    TUInt32Vector m_sway;
    TVectorVector m_swayAxes;
    TQuaternionVector m_swayBindRotations;
    Float32 m_length;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSERPENTSLITHERGENERATOR_H ? */
