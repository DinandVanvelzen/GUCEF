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
 *  - Generate(): binds and bakes one cycle (GetDuration()) into a skeleton space clip that loops, with rotation and
 *    translation tracks for the bones the generator writes and the root motion, at 'frameRate' samples per second.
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
     *  Binds and bakes one cycle into 'out' (see the class description). Allocates.
     *
     *  @return false, with the reason logged, when binding fails or the generator does not evaluate
     */
    virtual bool Generate( const CSkeletonDefinition* skeleton ,
                           const CRigProfile* profile          ,
                           const CRigMapping* mapping          ,
                           CAnimationClip& out                 ,
                           Float32 frameRate = 30.0f           );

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

    protected:

    /** Keeps a copy of the settings for SaveConfig(); descendants call it from LoadConfig() */
    void KeepConfig( const CORE::CDataNode& config );

    private:

    CIProceduralClipGenerator( const CIProceduralClipGenerator& src );              /**< not implemented */
    CIProceduralClipGenerator& operator=( const CIProceduralClipGenerator& src );   /**< not implemented */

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

#endif /* GUCEF_ANIMATION_CIPROCEDURALCLIPGENERATOR_H ? */
