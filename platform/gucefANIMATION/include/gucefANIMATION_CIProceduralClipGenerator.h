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

#ifndef GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H
#define GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H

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

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#include "gucefANIMATION_CRootMotionTrack.h"
#define GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONTRACK_H ? */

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
class CRigProfile;
class CRigMapping;
class CAnimationClip;

/*-------------------------------------------------------------------------*/

/**
 *  A producer of motion without authored keys: slithering, gaits. Made by the abstract
 *  factory of CProceduralClipGeneratorRegistry and configured with LoadConfig() (a DataNode object; the members are
 *  listed per type). Then either:
 *  - Bind() to a skeleton (allocates) and EvaluateAt( t ) per frame: a pure function of t, realtime-safe; graphs use
 *    generators this way through the node kind "procedural" (CProceduralNode); or
 *  - Generate(): binds and bakes 'cycles' cycles (GetDuration() each) into a skeleton space clip that loops, with rotation
 *    tracks for the bones the generator writes, translation and scale tracks for those it moves or scales, and the root
 *    motion, at 'frameRate' samples per second.
 *  EvaluateAt() writes the bind pose for the bones it does not drive and flags the bones it drives
 *  (CPose::POSEFLAG_WRITTEN). It is const but uses scratch memory of the generator: one thread at a time per generator.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIProceduralClipGenerator : public CORE::CIConfigurable
{
    public:

    CIProceduralClipGenerator( void );

    virtual ~CIProceduralClipGenerator();

    /**
     *  Resolves bones and roles and allocates.
     *
     *  @param profile  the rig profile of the graph or the caller, may be NULL
     *  @param mapping  the rig mapping of the skeleton, may be NULL: then bones must be named
     *  @param problem  receives why it failed
     */
    virtual bool Bind( const CSkeletonDefinition& skeleton ,
                       const CRigProfile* profile          ,
                       const CRigMapping* mapping          ,
                       CORE::CString& problem              ) = 0;

    /**
     *  Binds and bakes 'cycles' cycles into 'out' (see the class description). Allocates.
     *
     *  @return false, with the reason logged, when binding fails, the generator does not evaluate or 'cycles' is 0
     */
    virtual bool Generate( const CSkeletonDefinition* skeleton ,
                           const CRigProfile* profile          ,
                           const CRigMapping* mapping          ,
                           CAnimationClip& out                 ,
                           Float32 frameRate = 30.0f           ,
                           UInt32 cycles = 1                   );

    /** Whether EvaluateAt() is available */
    virtual bool SupportsEvaluateAt( void ) const = 0;

    /** The pose at time t, a pure function of t; 'out' must have the bone count of the bound skeleton */
    virtual void EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    /** The length of one cycle in seconds, 0 for motion that does not repeat */
    virtual Float64 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    /** The root motion from time 'from' to time 'to' in the frame of the root at 'from'; none by default */
    virtual SRootMotionSample GetRootMotion( Float64 from, Float64 to ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Writes the settings LoadConfig() took */
    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Writes the settings as the bound generator uses them: those LoadConfig() took, plus the values Bind() derived for
     *  settings that were left out, such as an amplitude fitted to the length of the bone chain
     */
    bool SaveBoundConfig( CORE::CDataNode& config ) const;

    /**
     *  The largest distance over one cycle between the model position of 'bone' and its place in the bind pose, from
     *  'samples' evaluations at equal spacing; 0 when the generator is not bound or does not evaluate. Allocates
     */
    Float32 GetLargestTravel( const CSkeletonDefinition& skeleton, UInt32 bone, UInt32 samples ) const;

    protected:

    /** Keeps a copy of the settings for SaveConfig(); descendants call it from LoadConfig() */
    void KeepConfig( const CORE::CDataNode& config );

    /** Keeps a value Bind() derived for a setting that was left out, for SaveBoundConfig() */
    void KeepBoundSetting( const char* name, Float32 value );

    /** Drops the values kept with KeepBoundSetting(); descendants call it when Bind() starts */
    void ForgetBoundSettings( void );

    /**
     *  Scales the motion of the bound generator with ScaleMotion() until the largest travel of 'bone' over a cycle
     *  (GetLargestTravel()) is 'target' model units, within 2 %, without scaling it beyond 'maxScale' times the size it
     *  had. For Bind(); allocates.
     *
     *  @return the product of the factors applied, 1 when the bone does not move
     */
    Float32 FitTravel( const CSkeletonDefinition& skeleton, UInt32 bone, Float32 target, Float32 maxScale );

    /** Multiplies the size of the motion by 'factor'; FitTravel() calls it. Does nothing by default */
    virtual void ScaleMotion( Float32 factor );

    private:

    CIProceduralClipGenerator( const CIProceduralClipGenerator& src );              /**< not implemented */
    CIProceduralClipGenerator& operator=( const CIProceduralClipGenerator& src );   /**< not implemented */

    private:

    CORE::CDataNode m_config;
    CORE::CDataNode m_boundSettings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H ? */
