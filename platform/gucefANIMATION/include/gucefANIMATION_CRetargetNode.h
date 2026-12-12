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

#ifndef GUCEF_ANIMATION_CRETARGETNODE_H
#define GUCEF_ANIMATION_CRETARGETNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CCHAINRETARGETPROCESSOR_H
#include "gucefANIMATION_CChainRetargetProcessor.h"
#define GUCEF_ANIMATION_CCHAINRETARGETPROCESSOR_H
#endif /* GUCEF_ANIMATION_CCHAINRETARGETPROCESSOR_H ? */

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
 *  Graph node of kind "retarget": it plays a graph that is made for another skeleton and retargets its pose onto the
 *  skeleton of this graph with a retargeter (CChainRetargetProcessor), live.
 *
 *  Members of the node:
 *  - "retargeter": the path in the virtual file system of a ".retargeter.json" file; its "sourceIkRig" and "targetIkRig"
 *    are paths of ".ikrig.json" files;
 *  - "sourceSkeleton": the path of the skeleton file (".gucskel.json" or ".gucskel") the source graph is made for;
 *  - "sourceGraph": the path of the graph file that is played on the source skeleton. It has its own parameters; at
 *    every update the parameters of this graph that have the name and type of a parameter of the graph of the node
 *    take its value (triggers are passed on when fresh).
 *
 *  The speed curves of speed planting are read from the float parameters of the source graph that have the name of the
 *  curve; a curve without such a parameter never plants.
 *
 *  The skeleton of the graph that holds the node must be the target skeleton of the retargeter binding: the same bones
 *  (by name) as the skeleton the target IK rig names.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRetargetNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName;

    CRetargetNode( void );

    virtual ~CRetargetNode() GUCEF_VIRTUAL_OVERRIDE;

    /** The members are present; the files are read by Instantiate() */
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

    virtual void ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The graph instance of the source skeleton, NULL when not instantiated */
    CAnimationGraphInstance* GetSourceInstance( void ) const;

    const CChainRetargetProcessor& GetProcessor( void ) const;

    private:

    CRetargetNode( const CRetargetNode& src );              /**< not implemented */
    CRetargetNode& operator=( const CRetargetNode& src );   /**< not implemented */

    void ReleaseSource( void );

    private:

    struct SParameterCopy
    {
        UInt32 parent;                  /**< index in the parameters of the graph of the node */
        UInt32 child;                   /**< index in the parameters of the source graph */
        TAnimationParameterType type;
    };

    typedef GUCEF::vector< SParameterCopy > TParameterCopyVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    CAnimationGraphInstance* m_source;
    CChainRetargetProcessor m_processor;
    CPose m_sourcePose;
    TParameterCopyVector m_copies;
    TUInt32Vector m_curveParameters;    /**< per speed curve the index of the float parameter of the source graph, InvalidIndex for none */
    TFloat32Vector m_curves;
    Float32 m_dt;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRETARGETNODE_H ? */
