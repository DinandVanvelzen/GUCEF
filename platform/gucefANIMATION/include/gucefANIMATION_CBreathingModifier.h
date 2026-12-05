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

#ifndef GUCEF_ANIMATION_CBREATHINGMODIFIER_H
#define GUCEF_ANIMATION_CBREATHINGMODIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#include "gucefANIMATION_CIPoseModifier.h"
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */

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
 *  Modifier type "breathing": an additive sinusoidal rotation, and optionally scale, on
 *  chest and spine bones. With a slow rate and a sideways axis it also serves as an idle sway. Settings:
 *  - "bones": the bones, by bone name or role (a chain role adds all its bones) (required);
 *  - "weights": per bone its share of the depth (default 1 each);
 *  - "rate": cycles per minute (default 14), or "rateParam": a float parameter that replaces it;
 *  - "depth": the largest turn in degrees (default 2), times "depthParam", a float parameter, when given;
 *  - "axis": the turning axis in model space in the bind pose (default [1, 0, 0], a nod of the chest);
 *  - "scaleDepth": the largest scale offset, a share (default 0), on the axes "scaleAxes" (default [1, 0.5, 1]);
 *  - "phase": the start of the cycle as a share of it (default 0); "phaseDelay": how much later, as a share of the
 *    cycle, each bone follows the one before it (default 0.05).
 *  The cycle advances with the time of the updates: with constant parameters the pose is a function of the time
 *  alone, so the modifier is not stateful.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBreathingModifier : public CIPoseModifier
{
    public:

    static const char* const TypeName;

    CBreathingModifier( void );

    virtual ~CBreathingModifier() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsStateful( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The position in the cycle, in cycles since the start */
    Float64 GetCycles( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBreathingModifier( const CBreathingModifier& src );              /**< not implemented */
    CBreathingModifier& operator=( const CBreathingModifier& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;

    const CSkeletonDefinition* m_skeleton;
    CORE::CString::StringVector m_boneNames;
    TFloat32Vector m_weightSettings;
    CORE::CString m_rateName;
    CORE::CString m_depthName;
    Float32 m_rate;
    Float32 m_depth;
    MATH::TFloat32Vector3D m_axis;
    Float32 m_scaleDepth;
    MATH::TFloat32Vector3D m_scaleAxes;
    Float32 m_phase;
    Float32 m_phaseDelay;
    TUInt32Vector m_bones;
    TFloat32Vector m_weights;
    TVectorVector m_axes;               /**< per bone the axis in its own frame */
    UInt32 m_rateParameter;
    UInt32 m_depthParameter;
    Float32 m_depthFactor;
    Float64 m_cycles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBREATHINGMODIFIER_H ? */
