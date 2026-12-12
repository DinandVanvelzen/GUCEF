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

#ifndef GUCEF_ANIMATION_CPROCEDURALNODE_H
#define GUCEF_ANIMATION_CPROCEDURALNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#include "gucefANIMATION_CIAnimationGraphNode.h"
#define GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H
#endif /* GUCEF_ANIMATION_CIANIMATIONGRAPHNODE_H ? */

#ifndef GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#include "gucefANIMATION_CIProceduralClipGenerator.h"
#define GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#endif /* GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H
#include "gucefANIMATION_CProceduralClipGeneratorRegistry.h"
#define GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H
#endif /* GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H ? */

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
 *  Node kind "procedural": a procedural clip generator of the generator
 *  registry (CProceduralClipGeneratorRegistry) as a clip source, evaluated at the time of the node (EvaluateAt()), so
 *  no clip needs to be baked. Settings: "generator" (the generator type, required), "settings" (an object, the
 *  settings of the generator), "speed" (a constant time factor, default 1) and "speedParam" (a parameter that
 *  multiplies it: a slither that follows the speed of the character), "rootMotion" (default true: the root motion
 *  of the generator is added in the root motion mode EXTRACT of the instance).
 *  The generator binds to the skeleton with the rig profile of the graph and the rig mapping of the instance.
 *  A generator is pure in t, so the node is not history dependent unless its speed follows a parameter.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CProceduralNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName;

    CProceduralNode( void );

    virtual ~CProceduralNode() GUCEF_VIRTUAL_OVERRIDE;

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

    /** The seconds one pass through the content takes at the current speed, 0 when it is not known */
    virtual Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsHistoryDependent( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The time of the node in seconds */
    Float64 GetTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The generator, NULL before instantiation */
    CIProceduralClipGenerator* GetGenerator( void ) const;

    private:

    CProceduralNode( const CProceduralNode& src );              /**< not implemented */
    CProceduralNode& operator=( const CProceduralNode& src );   /**< not implemented */

    private:

    CProceduralClipGeneratorRegistry::TProductPtr m_generator;
    CIProceduralClipGenerator* m_generatorObject;  /**< of m_generator, for the hot path */
    CAnimationParameterBlock::SReference m_speedParameter;
    Float32 m_speed;
    bool m_rootMotion;
    Float64 m_time;
    Float64 m_duration;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CPROCEDURALNODE_H ? */
