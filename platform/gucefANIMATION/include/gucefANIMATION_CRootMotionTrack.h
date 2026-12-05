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

#ifndef GUCEF_ANIMATION_CROOTMOTIONTRACK_H
#define GUCEF_ANIMATION_CROOTMOTIONTRACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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

/** The accumulated motion of the root of a clip at one time, relative to nothing: differences of two give a delta */
struct SRootMotionSample
{
    Float32 x;          /**< planar translation, metres */
    Float32 y;          /**< vertical translation, metres */
    Float32 z;          /**< planar translation, metres */
    Float32 yaw;        /**< rotation about +Y in radians, continuous (not wrapped) */

    SRootMotionSample( void ) : x( 0.0f ), y( 0.0f ), z( 0.0f ), yaw( 0.0f ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  The root motion of a clip: what was split off the root bone, at a fixed sample rate starting at time 0. The
 *  extraction flags say which parts were split off and so which sample arrays the track holds; the others read 0.
 *  Splitting a root bone apart is a bake step; this class stores and samples the result. A track without samples
 *  means the clip has no root motion.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRootMotionTrack
{
    public:

    enum ERootMotionFlag
    {
        ROOTMOTIONFLAG_EXTRACT_XZ = 0x01        ,     /**< the planar translation was split off */
        ROOTMOTIONFLAG_EXTRACT_Y = 0x02         ,     /**< the vertical translation was split off */
        ROOTMOTIONFLAG_EXTRACT_YAW = 0x04       ,     /**< the rotation about +Y was split off */
        ROOTMOTIONFLAG_LOCK_FIRST_FRAME = 0x08  ,     /**< the root was locked to its first frame when splitting */

        ROOTMOTIONFLAG_ALL = 0x0F
    };

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    CRootMotionTrack( void );

    /**
     *  @param rate     samples per second
     *  @param count    the number of samples
     *  @param xz       2 values (x, z) per sample; required with ROOTMOTIONFLAG_EXTRACT_XZ, ignored without
     *  @param y        1 value per sample; required with ROOTMOTIONFLAG_EXTRACT_Y, ignored without
     *  @param yaw      1 value per sample; required with ROOTMOTIONFLAG_EXTRACT_YAW, ignored without
     *  @param flags    a combination of ERootMotionFlag with at least one extraction
     *  @return false, leaving the track unchanged, for invalid input
     */
    bool Set( Float32 rate, UInt32 count, const Float32* xz, const Float32* y, const Float32* yaw, UInt32 flags );

    void Clear( void );

    bool IsEmpty( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetFlags( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetRate( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The time of the last sample */
    Float32 GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const TFloat32Vector& GetXZ( void ) const;

    const TFloat32Vector& GetY( void ) const;

    const TFloat32Vector& GetYaw( void ) const;

    /** Linear between the samples, held before the first and after the last */
    SRootMotionSample Sample( Float32 time ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    TFloat32Vector m_xz;
    TFloat32Vector m_y;
    TFloat32Vector m_yaw;
    Float32 m_rate;
    UInt32 m_count;
    UInt32 m_flags;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CROOTMOTIONTRACK_H ? */
