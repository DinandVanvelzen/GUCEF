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

#ifndef GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#define GUCEF_SFX_CIEFFECTSOCKETSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SFX_MACROS_H
#include "gucefSFX_macros.h"
#define GUCEF_SFX_MACROS_H
#endif /* GUCEF_SFX_MACROS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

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
 *  Where the sockets of an effect target are, in world space, for an effect player. The player owns the scene nodes
 *  of its effects and places them from this every update, so effects never hang on the target's own nodes or bones:
 *  nothing dangles when the target goes, and sockets move also while the target is not drawn. Implementations are
 *  in the renderer glue (scene nodes and bones) and in the animation plugins (from an evaluated pose).
 *
 *  Orientations are quaternions in the storage order x, y, z, w of gucefMATH.
 *
 *  The source must be up to date before the player updates (apply the frame's pose first). Called on the
 *  thread that renders. GetSocketWorldTransform() is on the hot path: no allocation.
 */
class GUCEF_SFX_PUBLIC_CPP CIEffectSocketSource
{
    public:

    enum { InvalidSocket = 0xFFFFFFFF };

    virtual ~CIEffectSocketSource();

    /** The index of a named socket, InvalidSocket when there is none; the player resolves names once per play */
    virtual UInt32 FindSocket( const CORE::CString& name ) const = 0;

    virtual UInt32 GetSocketCount( void ) const = 0;

    /** False for an invalid index; the outputs are then unchanged */
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_CIEFFECTSOCKETSOURCE_H ? */
