/*
 *  AssetConverterLib: the plane rigs are mirrored across, and the mirror image of points and bind transforms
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

#ifndef ASSETCONVERTERLIB_CRIGMIRRORPLANE_H
#define ASSETCONVERTERLIB_CRIGMIRRORPLANE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An axis-aligned mirror plane in the space of the intermediate: the points whose coordinate of 'axis' is 'offset'
 *  ("x=0", the default, is the plane between left and right of a character that looks along Z).
 *
 *  The mirror image of a bind transform B is M B F: M the reflection in the plane, F the reflection of one axis of the
 *  bone itself (the flip axis). Two reflections leave a proper rotation, so the mirrored bone never gets a negative
 *  scale. With the flip axis equal to the axis of the plane, world-aligned bones stay world-aligned and bones whose
 *  length runs along another axis keep pointing at their children. For bones whose length runs along that very axis,
 *  another flip axis keeps them pointing at their children. A bind that already mirrors (negative determinant) gets no
 *  F: its image is then proper. The reflections only change signs (and add twice the offset), so no precision is lost.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigMirrorPlane
{
    public:

    typedef MATH::TFloat32Matrix4D TMatrix;

    UInt32 axis;        /**< 0: x, 1: y, 2: z */
    Float32 offset;

    /** The plane x = 0 */
    CRigMirrorPlane( void );

    /** Reads "x", "y", "z", optionally followed by "=<offset>"; false (and the plane unchanged) for another text */
    bool Parse( const CORE::CString& text );

    /** The axis of the text "x", "y" or "z"; false for another text */
    static bool ParseAxis( const CORE::CString& text, UInt32& axisIndex );

    /** Positive on the side of the larger coordinates */
    Float64 GetSignedDistance( const Float32* point ) const;

    /** The reflection of points in the plane */
    TMatrix GetReflection( void ) const;

    /** The inverse bind matrix of the mirror image of the bone with the inverse bind matrix: F B^-1 M (see the class comment) */
    TMatrix MirrorInverseBind( const TMatrix& inverseBind, UInt32 flipAxis ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGMIRRORPLANE_H ? */
