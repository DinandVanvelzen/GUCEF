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

#ifndef GUCEF_ANIMATION_CBLENDSPACEINPUTFILTER_H
#include "gucefANIMATION_CBlendSpaceInputFilter.h"
#define GUCEF_ANIMATION_CBLENDSPACEINPUTFILTER_H
#endif /* GUCEF_ANIMATION_CBLENDSPACEINPUTFILTER_H ? */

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
 *  have them), and the playback settings of a clip node ("loop", "speed", "speedParam", "eventWeight", "footIK"). With "sync"
 *  the samples join that group of the instance, shared with other nodes, instead of the node's own group.
 *  Further settings:
 *  - sample "speed" (a number above 0, default 1): multiplies the playback rate of that sample, after the speed
 *    settings of the node. The samples play in one sync group: the phase advances at the rate of the leader (the
 *    sample of the highest weight), the others follow the phase, so the rate of a sample other than the leader shows
 *    in the group only through the leader.
 *  - "triangles" (2D, mode "triangulated"): an array of [ i, j, k ] sample index triples that replace the
 *    triangulation computed from the positions.
 *  - "grid" (1D and 2D, exclusive with "triangles"): { "divisions": [ n ] or [ nx, ny ], "min": [ .. ], "max": [ .. ],
 *    "elements": [ [ [ sampleIndex, weight ], .. up to 3 ], .. ] } with one element per grid point; the 2D points are
 *    x-major: the point ( x, y ) is element x + y * ( nx + 1 ). A position weighs linearly (1D) or bilinearly (2D) over
 *    the points of its cell and clamps into the range of the grid.
 *  - "range" ( [ min, max ], 1D ) or "rangeX" and "rangeY" (2D): the input is clamped to the range before the weights
 *    are computed, or with "wrap" (1D) or "wrapX" and "wrapY" (2D) set to true wrapped into [ min, max ).
 *  - "smoothing": an array with one object per axis { "type": "average", "linear", "cubic", "easeInOut",
 *    "exponential" or "springDamper", "time": seconds, "dampingRatio": 1, "maxSpeed": 0 } that smooths the input of
 *    that axis over time (CBlendSpaceInputFilter); a missing entry, type "none" or time 0 leaves the axis as it is.
 *    The smoothing follows the range: the input is clamped or wrapped first, then smoothed.
 *  - "weightSpeed" (per second, default 0 = off) and "weightEaseInOut" (default true): the weights of the samples
 *    move towards the weights of the input over time. Without ease ( false ) each weight moves at most weightSpeed per
 *    second; with ease it covers the share min( 1, weightSpeed * dt ) of the remaining distance per update. Weights
 *    below 1e-5 become 0 and the others are normalised to sum 1. The first update after the node was made or restarted
 *    takes the weights of the input as they are.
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

    /** The seconds one pass through the content takes at the current speed, 0 when it is not known */
    virtual Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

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

    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** What the settings say beyond the samples: explicit triangles, a grid, the range and the wrap of the input */
    struct SSpaceSettings
    {
        TUInt32Vector triangles;        /**< 3 sample indices per triangle */
        bool hasGrid;
        UInt32 gridDivisions[ 2 ];
        Float32 gridMinimum[ 2 ];
        Float32 gridMaximum[ 2 ];
        TInt32Vector gridSamples;       /**< 3 per grid point */
        TFloat32Vector gridWeights;     /**< 3 per grid point */
        bool hasRange[ 2 ];
        Float32 rangeMinimum[ 2 ];
        Float32 rangeMaximum[ 2 ];
        bool wrap[ 2 ];
        CBlendSpaceInputFilter::EType smoothingType[ 2 ];
        Float32 smoothingTime[ 2 ];
        Float32 smoothingDamping[ 2 ];
        Float32 smoothingMaxSpeed[ 2 ];
        Float32 weightSpeed;
        bool weightEaseInOut;

        SSpaceSettings( void );
    };

    /** Reads the samples into clip paths, coordinates (one or two per sample) and playback speeds */
    static bool ReadSamples( const CAnimationGraphNodeDefinition& definition ,
                             bool twoDimensions                              ,
                             CORE::CString::StringVector& clips              ,
                             TFloat32Vector& coordinates                     ,
                             TFloat32Vector& speeds                          ,
                             CORE::CString& problem                          );

    static bool ReadSpaceSettings( const CAnimationGraphNodeDefinition& definition ,
                                   bool twoDimensions                              ,
                                   UInt32 sampleCount                              ,
                                   SSpaceSettings& settings                        ,
                                   CORE::CString& problem                          );

    /** Builds the 1D or the 2D space ('space1D' or 'space2D' is NULL for the other dimension count) */
    static bool BuildSpace( bool twoDimensions                  ,
                            TBlendSpace2DMode mode              ,
                            const TFloat32Vector& coordinates   ,
                            UInt32 count                        ,
                            const SSpaceSettings& settings      ,
                            CBlendSpace1D* space1D              ,
                            CBlendSpace2D* space2D              ,
                            CORE::CString& problem              );

    /** The input value of an axis after wrap or clamp to its range */
    Float32 ConditionInput( UInt32 axis, Float32 value ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Fills m_targets from the parameters; 'dt' 0 or an unprimed node takes the targets as the weights */
    void ComputeWeights( const CAnimationParameterBlock& parameters, Float32 dt ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void Release( void );

    private:

    TSourceVector m_sources;
    CBlendSpace1D m_space1D;
    CBlendSpace2D m_space2D;
    bool m_twoDimensions;
    CAnimationParameterBlock::SReference m_x;
    CAnimationParameterBlock::SReference m_y;
    SPlaybackSettings m_settings;
    SSpaceSettings m_space;
    TFloat32Vector m_sampleSpeeds;      /**< the "speed" of every sample */
    TFloat32Vector m_weights;           /**< what the samples play with */
    TFloat32Vector m_targets;           /**< what the input asks for */
    CBlendSpaceInputFilter m_filters[ 2 ];
    bool m_primed;                      /**< the filters and weights follow the input since the first update */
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
