/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#include "assetpluginUSD_CUsdPrim.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIM_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The local transform of an xformable prim: the operations of xformOpOrder (translate, scale, rotateX/Y/Z, the six
 *  rotateABC orders in degrees, orient, transform, each possibly inverted) put together, and the reset of the
 *  transform stack. The matrices are for column vectors: the translation is in the last column, the operations
 *  listed first are the outer ones.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdXformReader
{
    public:

    /** The local matrix at a time; false when the prim has operations that cannot be read (the matrix is then what could be read) */
    static bool ReadLocalMatrix( const CUsdPrim& prim, Float64 time, MATH::TFloat64Matrix4D& local, bool& resetsStack );

    /** The times at which an operation of the prim has samples, ascending */
    static void GetSampleTimes( const CUsdPrim& prim, GUCEF::vector< Float64 >& times );

    /** True when any operation of the prim has more than a default value */
    static bool IsAnimated( const CUsdPrim& prim );

    /** The matrix of 16 numbers of a USD matrix4d (row-major, rows for row vectors) as a matrix for column vectors */
    static MATH::TFloat64Matrix4D MatrixFromNumbers( const Float64* numbers );

    static MATH::TFloat64Matrix4D MatrixFromValue( const CUsdValue& value, UInt32 element );

    /** Splits a matrix in translation, rotation and scale; false for a matrix with shear, a perspective part or a zero scale (the transform is then the best the translation and the axes give) */
    static bool ToTransform( const MATH::TFloat64Matrix4D& matrix, MATH::TFloat32Transform3D& out );

    /** The rotation of 'degrees' about axis 'axis' (0 x, 1 y, 2 z) */
    static MATH::TFloat64Matrix4D RotationDegrees( UInt32 axis, Float64 degrees );

    private:

    CUsdXformReader( void );    /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDXFORMREADER_H ? */
