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

#ifndef GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H
#define GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

#ifndef GUCEF_ANIMATION_ETYPES_H
#include "gucefANIMATION_ETypes.h"
#define GUCEF_ANIMATION_ETYPES_H
#endif /* GUCEF_ANIMATION_ETYPES_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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
 *  The ground below a character, for foot placement. The game implements it: a gucefGEOMETRY
 *  ray against the level geometry, or a physics query. Everything is in the model space of the character (+Y up): the
 *  game transforms the ray into world space and the result back. Hand it to a graph instance
 *  (CAnimationGraphInstance::SetGroundProbe()); modifiers in foot mode call it during the evaluate pass, which may run
 *  on a worker thread of a parallel executor, so concurrent calls on a const probe must be safe. Realtime-safe: no
 *  allocation, no blocking.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIAnimationGroundProbe
{
    public:

    CIAnimationGroundProbe( void );

    virtual ~CIAnimationGroundProbe();

    /**
     *  Casts a ray straight down (-Y) from 'origin' over at most 'maxDistance'.
     *
     *  @param point    receives where the ray hits the ground
     *  @param normal   receives the unit normal of the ground there
     *  @return false when there is no ground within the distance
     */
    virtual bool ProbeGround( const MATH::TFloat32Vector3D& origin ,
                              Float32 maxDistance                  ,
                              MATH::TFloat32Vector3D& point        ,
                              MATH::TFloat32Vector3D& normal       ) const GUCEF_ANIMATION_REALTIME_CONTEXT = 0;

    private:

    CIAnimationGroundProbe( const CIAnimationGroundProbe& src );                /**< not implemented */
    CIAnimationGroundProbe& operator=( const CIAnimationGroundProbe& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIANIMATIONGROUNDPROBE_H ? */
