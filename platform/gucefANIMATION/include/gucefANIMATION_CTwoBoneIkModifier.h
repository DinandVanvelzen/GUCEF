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

#ifndef GUCEF_ANIMATION_CTWOBONEIKMODIFIER_H
#define GUCEF_ANIMATION_CTWOBONEIKMODIFIER_H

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

#ifndef GUCEF_ANIMATION_CTWOBONEIKSOLVER_H
#include "gucefANIMATION_CTwoBoneIkSolver.h"
#define GUCEF_ANIMATION_CTWOBONEIKSOLVER_H
#endif /* GUCEF_ANIMATION_CTWOBONEIKSOLVER_H ? */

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
 *  Modifier type "twoBoneIk": places the end of a two bone chain (a hand, a foot) with
 *  CTwoBoneIkSolver. Settings:
 *  - "upper", "lower", "end": the bones, by bone name or role ("LeftUpperLeg", "humanoid.LeftUpperLeg"); each the
 *    parent of the next (required);
 *  - "target": a vector3 parameter with the target of the end in model space (required unless "foot");
 *  - "pole": a vector3 parameter with a point in model space the middle joint bends towards; or "poleBone": a bone
 *    whose position is that point; or "poleOffset": [x, y, z], a model space offset from the middle joint; else the
 *    current bend plane is kept;
 *  - "softness": the share of the reach that eases in (default 0);
 *  - "matchEndRotation": the end keeps the model rotation of the input pose (default true);
 *  - "foot": foot mode (default false): the target is the end of the input pose raised to the ground that the ground
 *    probe of the instance reports below it, the input pose being authored on the plane y = "groundHeight" (default 0);
 *    "probeUp" and "probeDown" (default 0.5 and 1.0) bound the ray; "alignToNormal" (default true) tilts the end onto
 *    the ground normal. Without a probe or without ground the pose is left as it is. "hips" names a bone that is
 *    lowered, by at most "maxHipDrop" (default 0.3), when the ground is out of reach.
 *  Pure: the result depends on the input pose and parameters only.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CTwoBoneIkModifier : public CIPoseModifier
{
    public:

    static const char* const TypeName;

    CTwoBoneIkModifier( void );

    virtual ~CTwoBoneIkModifier() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsStateful( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetGroundProbe( const CIAnimationGroundProbe* probe ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The result of the last Apply() */
    const CTwoBoneIkSolver::SResult& GetLastResult( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CTwoBoneIkModifier( const CTwoBoneIkModifier& src );              /**< not implemented */
    CTwoBoneIkModifier& operator=( const CTwoBoneIkModifier& src );   /**< not implemented */

    private:

    const CSkeletonDefinition* m_skeleton;
    CORE::CString m_upperName;
    CORE::CString m_lowerName;
    CORE::CString m_endName;
    CORE::CString m_targetName;
    CORE::CString m_poleName;
    CORE::CString m_poleBoneName;
    CORE::CString m_hipsName;
    MATH::TFloat32Vector3D m_poleOffset;
    bool m_hasPoleOffset;
    Float32 m_softness;
    bool m_matchEndRotation;
    bool m_foot;
    Float32 m_groundHeight;
    Float32 m_probeUp;
    Float32 m_probeDown;
    bool m_alignToNormal;
    Float32 m_maxHipDrop;
    Int32 m_upper;
    Int32 m_lower;
    Int32 m_end;
    Int32 m_poleBone;
    Int32 m_hips;
    UInt32 m_targetParameter;
    UInt32 m_poleParameter;
    MATH::TFloat32Vector3D m_target;
    MATH::TFloat32Vector3D m_pole;
    const CIAnimationGroundProbe* m_probe;
    CTwoBoneIkSolver::SResult m_result;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CTWOBONEIKMODIFIER_H ? */
