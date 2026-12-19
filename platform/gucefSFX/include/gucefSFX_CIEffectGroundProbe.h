/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#ifndef GUCEF_SFX_CIEFFECTGROUNDPROBE_H
#define GUCEF_SFX_CIEFFECTGROUNDPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SFX_MACROS_H
#include "gucefSFX_macros.h"
#define GUCEF_SFX_MACROS_H
#endif /* GUCEF_SFX_MACROS_H ? */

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
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The height of the ground under a point, for effect layers attached to the ground (EFFECTATTACH_GROUND) and for
 *  ground decals. Without a probe a player uses a flat ground height of its own.
 *  Called on the thread that renders, at most once per ground layer per Update(): no allocation.
 */
class GUCEF_SFX_PUBLIC_CPP CIEffectGroundProbe
{
    public:

    virtual ~CIEffectGroundProbe();

    /** False when there is no ground under the point; the player then uses its flat ground height */
    virtual bool GetGroundHeight( const MATH::TFloat32Vector3D& worldPoint, Float32& height ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_CIEFFECTGROUNDPROBE_H ? */
