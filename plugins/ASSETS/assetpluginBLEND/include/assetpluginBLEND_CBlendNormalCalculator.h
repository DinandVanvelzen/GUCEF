/*
 *  assetpluginBLEND: Split normals of a Blender mesh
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H
#include "assetpluginBLEND_CBlendLoopNormalSpace.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Computes the normal of every corner (face corner, "loop") of a mesh the way Blender shades it: a corner of a flat
 *  face gets the face normal; the corners of smooth faces that meet at a vertex across edges that are not sharp form a
 *  fan and share the normal that is the sum of the face normals weighted by the corner angles. An edge is sharp when
 *  it is marked sharp, when a face at it is flat, when it has not exactly two faces, or when the angle between its two
 *  faces is over the smoothing angle. Custom split normals (two 16-bit numbers per corner, see CBlendLoopNormalSpace)
 *  replace the computed normal of their corner.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendNormalCalculator
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< UInt8 > TUInt8Vector;
    typedef GUCEF::vector< Int16 > TInt16Vector;

    CBlendNormalCalculator( void );

    /**
     *  'positions' are three floats per vertex, 'faceOffsets' the first corner of every face plus the corner count at the end,
     *  'cornerVerts' the vertex of every corner, 'faceIsSmooth' one flag per face. 'sharpEdges' holds pairs of vertex
     *  indices of the edges marked sharp; 'smoothAngle' (radians, pi or more for none) limits the angle between faces
     *  that are smoothed together. 'customNormals' is empty or holds two numbers per corner. The result has three floats per corner.
     */
    void Calculate( const TFloatVector& positions, const TUInt32Vector& faceOffsets, const TUInt32Vector& cornerVerts, const TUInt8Vector& faceIsSmooth, const TUInt32Vector& sharpEdges, Float32 smoothAngle, const TInt16Vector& customNormals, TFloatVector& cornerNormals ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDNORMALCALCULATOR_H ? */
