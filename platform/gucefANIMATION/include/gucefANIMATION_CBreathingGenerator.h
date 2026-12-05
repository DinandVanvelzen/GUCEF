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

#ifndef GUCEF_ANIMATION_CBREATHINGGENERATOR_H
#define GUCEF_ANIMATION_CBREATHINGGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#include "gucefANIMATION_CIProceduralClipGenerator.h"
#define GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#endif /* GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H ? */

#ifndef GUCEF_ANIMATION_CBREATHINGMODIFIER_H
#include "gucefANIMATION_CBreathingModifier.h"
#define GUCEF_ANIMATION_CBREATHINGMODIFIER_H
#endif /* GUCEF_ANIMATION_CBREATHINGMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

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
 *  Generator type "breathing": the breathing modifier (CBreathingModifier) on the bind pose as a function of time, so that a
 *  breathing cycle bakes into a looping clip. One cycle lasts 60 / rate seconds. Settings: those of the modifier ("bones",
 *  "weights", "rate", "depth", "axis", "scaleDepth", "scaleAxes", "phase", "phaseDelay"), except the parameters "rateParam" and
 *  "depthParam", which are refused; "rate" has to be above 0. Without "bones" the mapped roles "Spine", "Chest" and
 *  "UpperChest" that the rig mapping has are used, at least one of them. Without "depth" the depth is fitted to the bound
 *  bones so the end of the last bone (the place of its first child) travels "rise" times the distance from the first bone
 *  to that end at most (default 0.03), with no bone turning more than 8 degrees; 2 when the last bone has no child and is
 *  the only one. SaveBoundConfig() gives the depth that was fitted. Pure in t.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBreathingGenerator : public CIProceduralClipGenerator
{
    public:

    static const char* const TypeName;

    CBreathingGenerator( void );

    virtual ~CBreathingGenerator() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton ,
                       const CRigProfile* profile          ,
                       const CRigMapping* mapping          ,
                       CORE::CString& problem              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SupportsEvaluateAt( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual Float64 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The bones the bound generator turns */
    const CORE::CString::StringVector& GetBoneNames( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The depth in degrees as bound: the setting, or the value fitted to the bones */
    Float32 GetBoundDepth( void ) const;

    protected:

    virtual void ScaleMotion( Float32 factor ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBreathingGenerator( const CBreathingGenerator& src );              /**< not implemented */
    CBreathingGenerator& operator=( const CBreathingGenerator& src );   /**< not implemented */

    private:

    const CSkeletonDefinition* m_skeleton;
    CORE::CDataNode m_settings;
    Float32 m_rate;
    bool m_fitDepth;                    /**< no depth was given: Bind() fits it to the bones */
    Float32 m_rise;
    Float32 m_boundDepth;               /**< degrees */
    CORE::CDataNode m_boundModifierConfig;
    const CRigMapping* m_bindMapping;   /**< only while Bind() runs */
    CORE::CString::StringVector m_boneNames;
    mutable CBreathingModifier m_modifier;
    CAnimationParameterBlock m_parameters;
    mutable CModelSpacePose m_model;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBREATHINGGENERATOR_H ? */
