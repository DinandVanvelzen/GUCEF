/*
 *  AssetConverterLib: gives a vertex what the surface of a mesh has at its place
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

#ifndef ASSETCONVERTERLIB_CVERTEXSTREAMSAMPLER_H
#define ASSETCONVERTERLIB_CVERTEXSTREAMSAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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

class CAssetMesh;
class CAssetSubMesh;
class CSurfaceTransferShape;

/**
 *  Blends the colours, masks, influences and morph targets of the corners of the closest triangle of a submesh.
 *
 *  A vertex keeps the number of influences of the submesh: those of the three corners are added up by joint, the largest ones stay, and their sum
 *  is 1. Positions, normals, tangents and texture coordinates are not touched.
 */
class ASSETCONVERTERLIB_PRIVATE_CPP CVertexStreamSampler
{
    public:

    typedef MATH::TFloat32Vector3D TVector3;

    /** The mesh has to stay alive and as it is */
    explicit CVertexStreamSampler( const CAssetMesh& mesh );

    ~CVertexStreamSampler();

    /**
     *  @param subMesh of the mesh: only its own surface counts
     *  @param target has the streams of that submesh; those of the vertex 'vertex' are written
     *  @return false, with nothing changed, when the submesh has no triangles
     */
    bool Sample( UInt32 subMesh, const TVector3& position, CAssetSubMesh& target, UInt32 vertex );

    private:

    CVertexStreamSampler( const CVertexStreamSampler& src );             /**< not implemented */
    CVertexStreamSampler& operator=( const CVertexStreamSampler& src );  /**< not implemented */

    const CAssetMesh& m_mesh;
    GUCEF::vector< CSurfaceTransferShape* > m_shapes;       /**< per submesh, made when it is asked for */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CVERTEXSTREAMSAMPLER_H ? */
