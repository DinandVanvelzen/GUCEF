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

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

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

class CSkeletonDefinition;
class CRigMapping;
class CIAnimationGroundProbe;

/*-------------------------------------------------------------------------*/

/**
 *  A post-process of a pose: inverse kinematics, look-at, springs, breathing. Made by the
 *  abstract factory of CPoseModifierRegistry, then, in this order:
 *  - LoadConfig() with the settings of the modifier (a DataNode object; the members are listed per type);
 *  - BindParameters() with the parameters of the graph, resolving the parameter names of the settings;
 *  - Bind() with the skeleton and its rig mapping (may be NULL), resolving bone names and roles. Allocates everything.
 *  Per update Update( dt, parameters ) and then Apply( local, model, weight ), both realtime-safe.
 *  Apply() gets the local pose and the model space pose computed from it; it changes the local pose, blended with the
 *  weight in [0, 1], and may change the model pose as it goes. Afterwards only the local pose counts: the model pose
 *  may be partly stale.
 *  A stateful modifier (IsStateful()) gives results that depend on the history of updates, not on the time alone: graph
 *  instances step through time for EvaluateAt() when one of their modifiers is stateful.
 *  One owner thread at a time, as the graph instance that holds it.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIPoseModifier : public CORE::CIConfigurable
{
    public:

    CIPoseModifier( void );

    virtual ~CIPoseModifier();

    /** Resolves the parameter names of the settings; the problem receives why it failed. By default nothing to resolve */
    virtual bool BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem );

    /** Resolves bones and allocates; the problem receives why it failed */
    virtual bool Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem ) = 0;

    /** Back to the start: no history, time 0 */
    virtual void Reset( void ) = 0;

    virtual void Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    virtual void Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    /** Whether the result depends on the history of updates */
    virtual bool IsStateful( void ) const = 0;

    /** The ground for the modifiers that place feet; NULL for none. Nothing by default */
    virtual void SetGroundProbe( const CIAnimationGroundProbe* probe ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Writes the settings LoadConfig() took */
    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** Keeps a copy of the settings for SaveConfig(); descendants call it from LoadConfig() */
    void KeepConfig( const CORE::CDataNode& config );

    private:

    CIPoseModifier( const CIPoseModifier& src );                /**< not implemented */
    CIPoseModifier& operator=( const CIPoseModifier& src );     /**< not implemented */

    private:

    CORE::CDataNode m_config;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */
