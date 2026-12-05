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

#ifndef GUCEF_ANIMATION_CPOSESTACK_H
#define GUCEF_ANIMATION_CPOSESTACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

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
 *  Scratch poses for an evaluation, used last in first out: a node that needs a temporary pose pushes one, evaluates
 *  into it and pops it. The poses are allocated by Reset(), sized from the bone count of the skeleton and the maximum
 *  evaluation depth; Push() and Pop() are realtime-safe and never allocate. A push beyond the capacity returns NULL and
 *  counts an overflow (GetOverflowCount()), it never grows the stack.
 *
 *  CScopedPose pops the pose it pushed when it goes out of scope.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CPoseStack
{
    public:

    /** Pushes a pose on construction and pops it on destruction; GetPose() is NULL when the stack was full */
    class GUCEF_ANIMATION_PUBLIC_CPP CScopedPose
    {
        public:

        explicit CScopedPose( CPoseStack& stack ) GUCEF_ANIMATION_REALTIME_CONTEXT;

        ~CScopedPose() GUCEF_ANIMATION_REALTIME_CONTEXT;

        CPose* GetPose( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

        private:

        CScopedPose( const CScopedPose& src );              /**< not implemented */
        CScopedPose& operator=( const CScopedPose& src );   /**< not implemented */

        CPoseStack& m_stack;
        CPose* m_pose;
    };

    CPoseStack( void );

    /** As Reset( boneCount, capacity ) */
    CPoseStack( UInt32 boneCount, UInt32 capacity );

    ~CPoseStack();

    /** Allocates 'capacity' poses of 'boneCount' bones; the stack is empty afterwards. Not realtime-safe */
    void Reset( UInt32 boneCount, UInt32 capacity );

    /**
     *  The next free pose with its flags cleared (the transforms are those of its previous use), or NULL when all
     *  are in use
     */
    CPose* Push( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Releases the pose pushed last; popping an empty stack asserts in debug builds and does nothing */
    void Pop( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The number of poses in use */
    UInt32 GetDepth( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The highest depth since Reset() or ResetStatistics() */
    UInt32 GetMaximumDepth( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The number of pushes that found the stack full */
    UInt32 GetOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ResetStatistics( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CPoseStack( const CPoseStack& src );                    /**< not implemented: the poses are handed out by address */
    CPoseStack& operator=( const CPoseStack& src );         /**< not implemented */

    void Release( void );

    private:

    typedef GUCEF::vector< CPose* > TPoseVector;

    TPoseVector m_poses;
    UInt32 m_boneCount;
    UInt32 m_depth;
    UInt32 m_maximumDepth;
    UInt32 m_overflowCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CPOSESTACK_H ? */
