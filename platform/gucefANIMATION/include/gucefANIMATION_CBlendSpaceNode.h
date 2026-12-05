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

#ifndef GUCEF_ANIMATION_CBLENDSPACENODE_H
#define GUCEF_ANIMATION_CBLENDSPACENODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H
#include "gucefANIMATION_CAnimationGraphClipSource.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHCLIPSOURCE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H
#include "gucefANIMATION_CAnimationSyncGroup.h"
#define GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H
#endif /* GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H ? */

#ifndef GUCEF_ANIMATION_CBLENDSPACE1D_H
#include "gucefANIMATION_CBlendSpace1D.h"
#define GUCEF_ANIMATION_CBLENDSPACE1D_H
#endif /* GUCEF_ANIMATION_CBLENDSPACE1D_H ? */

#ifndef GUCEF_ANIMATION_CBLENDSPACE2D_H
#include "gucefANIMATION_CBlendSpace2D.h"
#define GUCEF_ANIMATION_CBLENDSPACE2D_H
#endif /* GUCEF_ANIMATION_CBLENDSPACE2D_H ? */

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
 *  Node kinds "blendSpace1D" and "blendSpace2D": clips placed on one or two
 *  parameter axes, weighed by CBlendSpace1D or CBlendSpace2D, played in step as one sync group and blended.
 *  Settings: "samples" (an array of { "clip": path, "at": x } or { "clip": path, "at": [ x, y ] }, required),
 *  "parameter" (1D) or "parameterX" and "parameterY" (2D): the numbers that place the blend, "mode" (2D:
 *  "triangulated" by default or "directional"), "syncMarkers" (default true: phases by sync markers where the clips
 *  have them), and the playback settings of a clip node ("loop", "speed", "speedParam", "eventWeight"). With "sync"
 *  the samples join that group of the instance, shared with other nodes, instead of the node's own group.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBlendSpaceNode : public CIAnimationGraphNode
{
    public:

    static const char* const KindName1D;
    static const char* const KindName2D;

    static bool ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                    const CAnimationParameterBlock& parameters      ,
                                    CORE::CString::StringVector& inputs             ,
                                    CORE::CString& problem                          );

    static void CollectClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths );

    CBlendSpaceNode( void );

    virtual ~CBlendSpaceNode() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPoseStackDepth( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The normalised time of the sample of the highest weight */
    virtual Float32 GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    virtual void ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** The weight of a sample in the last update */
    Float32 GetSampleWeight( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'sample' must be below GetSampleCount() */
    CAnimationPlayer& GetSamplePlayer( UInt32 sample ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< CAnimationGraphClipSource* > TSourceVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< CPose* > TPoseVector;

    /** Reads the samples into clip paths and coordinates (one or two per sample) */
    static bool ReadSamples( const CAnimationGraphNodeDefinition& definition ,
                             bool twoDimensions                              ,
                             CORE::CString::StringVector& clips              ,
                             TFloat32Vector& coordinates                     ,
                             CORE::CString& problem                          );

    void ComputeWeights( const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void Release( void );

    private:

    TSourceVector m_sources;
    CBlendSpace1D m_space1D;
    CBlendSpace2D m_space2D;
    bool m_twoDimensions;
    CAnimationParameterBlock::SReference m_x;
    CAnimationParameterBlock::SReference m_y;
    SPlaybackSettings m_settings;
    TFloat32Vector m_weights;
    TFloat32Vector m_activeWeights;     /**< scratch of Evaluate() */
    TPoseVector m_activePoses;          /**< scratch of Evaluate() */
    CAnimationSyncGroup m_group;
    Int32 m_syncGroup;                  /**< of the instance, -1 for the node's own group */
    UInt32 m_maximumActive;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBLENDSPACENODE_H ? */
