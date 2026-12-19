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

#ifndef GUCEF_ANIMATION_CRIGPROGRAMNODE_H
#define GUCEF_ANIMATION_CRIGPROGRAMNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H
#include "gucefANIMATION_CRigProgramInstance.h"
#define GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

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
 *  Graph node of kind "rigProgram": it runs the forward event of a rig program (CRigProgramInstance) on the pose of its
 *  input, every evaluation.
 *
 *  Members of the node:
 *  - "input": the node whose pose the program works on (required);
 *  - "program": the path in the virtual file system of a ".rigprogram.json" file (required);
 *  - "alpha" (default 1) or "alphaParam": the part of the result of the program that is blended into the input pose, [0, 1];
 *  - "resetToInitial" (default false): the program starts every run from the bind pose instead of the input pose;
 *  - "variables": an object that sets variables of the program: the member name is the variable, the value either the
 *    name of a parameter of the graph (float, int, bool or vector parameters; copied in at every update) or the text of
 *    a literal of the variable (set once).
 *
 *  The ground probe of the graph instance is the ground of the units that trace, the seconds of the update are the
 *  delta time of the units. The node is history dependent when a unit of the program is. The construction event of the
 *  program runs when the node is instantiated and on Reset().
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigProgramNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName;

    CRigProgramNode( void );

    virtual ~CRigProgramNode() GUCEF_VIRTUAL_OVERRIDE;

    /** The members are present and well formed; the program file is read by Instantiate() */
    static bool ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                    const CAnimationParameterBlock& parameters      ,
                                    CORE::CString::StringVector& inputs             ,
                                    CORE::CString& problem                          );

    virtual bool ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPoseStackDepth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsHistoryDependent( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The program instance of the node, for the game to read and set variables; NULL before instantiation */
    CRigProgramInstance* GetProgramInstance( void );

    private:

    CRigProgramNode( const CRigProgramNode& src );              /**< not implemented */
    CRigProgramNode& operator=( const CRigProgramNode& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< TAnimationParameterType > TTypeVector;

    CIAnimationGraphNode* m_input;
    CRigProgramInstance m_program;
    CPose m_result;
    TUInt32Vector m_parameterIndices;       /**< the parameters that feed variables */
    TUInt32Vector m_variableIndices;        /**< the variable of each of them */
    TTypeVector m_parameterTypes;
    CAnimationParameterBlock::SReference m_alphaParameter;
    Float32 m_constantAlpha;
    Float32 m_alpha;
    Float32 m_dt;
    bool m_isReset;
    bool m_isInstantiated;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGPROGRAMNODE_H ? */
