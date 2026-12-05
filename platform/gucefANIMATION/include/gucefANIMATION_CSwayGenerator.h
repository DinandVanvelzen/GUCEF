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

#ifndef GUCEF_ANIMATION_CSWAYGENERATOR_H
#define GUCEF_ANIMATION_CSWAYGENERATOR_H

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
 *  Generator type "sway": an idle sway of a body, a slow sinusoidal turn of a few bones about an axis, optionally with a
 *  second axis at twice the frequency so the top of the body draws a figure eight. Bone i turns by
 *  A * w_i * sin( 2 pi ( f t + phase - i * phaseDelay ) ) about 'axis' and by A2 * w_i * sin( 4 pi ( f t + phase - i * phaseDelay ) )
 *  about 'secondaryAxis', the axes in model space in the bind pose. One cycle lasts 1 / f seconds. Settings:
 *  - "bones": the bones, by bone name or role (a chain role adds all its bones); without it the mapped roles "Spine", "Chest"
 *    and "Neck" that the rig mapping has, at least one of them;
 *  - "weights": per bone its share of the amplitude (default 1 each);
 *  - "frequency": cycles per second (default 0.25), above 0;
 *  - "amplitude": A, the largest turn of a bone in degrees; without it A is fitted to the bound bones so the end of the
 *    last bone (the place of its first child) travels "swing" times the distance from the first bone to that end at most
 *    (default 0.08), with no bone turning more than 15 degrees; 3 when the last bone has no child and is the only one.
 *    SaveBoundConfig() gives the A that was fitted;
 *  - "axis": default [0, 0, 1], side to side about the forward axis;
 *  - "secondaryAxis": default [1, 0, 0]; "secondaryAmplitude": A2 in degrees (default 0);
 *  - "phase": the start as a share of the cycle (default 0); "phaseDelay": how much later, as a share of the cycle, each bone
 *    follows the one before it (default 0.08).
 *  Pure in t.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSwayGenerator : public CIProceduralClipGenerator
{
    public:

    static const char* const TypeName;

    CSwayGenerator( void );

    virtual ~CSwayGenerator() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton ,
                       const CRigProfile* profile          ,
                       const CRigMapping* mapping          ,
                       CORE::CString& problem              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SupportsEvaluateAt( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual Float64 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The bones of the bound generator */
    const GUCEF::vector< UInt32 >& GetBones( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A in degrees as bound: the setting, or the value fitted to the bones */
    Float32 GetBoundAmplitude( void ) const;

    protected:

    virtual void ScaleMotion( Float32 factor ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSwayGenerator( const CSwayGenerator& src );              /**< not implemented */
    CSwayGenerator& operator=( const CSwayGenerator& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;
    typedef GUCEF::vector< MATH::TFloat32Quaternion > TQuaternionVector;

    const CSkeletonDefinition* m_skeleton;
    CORE::CString::StringVector m_boneNames;
    TFloat32Vector m_weightSettings;
    Float32 m_frequency;
    Float32 m_amplitude;
    bool m_fitAmplitude;                /**< no amplitude was given: Bind() fits it to the bones */
    Float32 m_swing;
    Float32 m_boundAmplitude;           /**< radians */
    MATH::TFloat32Vector3D m_axis;
    MATH::TFloat32Vector3D m_secondaryAxis;
    Float32 m_secondaryAmplitude;
    Float32 m_phase;
    Float32 m_phaseDelay;
    TUInt32Vector m_bones;
    TFloat32Vector m_weights;
    TVectorVector m_axes;               /**< per bone 'axis' in its own frame */
    TVectorVector m_secondaryAxes;      /**< per bone 'secondaryAxis' in its own frame */
    TQuaternionVector m_bindRotations;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSWAYGENERATOR_H ? */
