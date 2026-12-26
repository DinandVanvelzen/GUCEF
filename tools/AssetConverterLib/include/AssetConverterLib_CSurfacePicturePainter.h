/*
 *  AssetConverterLib: draws a mesh with its materials by rays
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

#ifndef ASSETCONVERTERLIB_CSURFACEPICTUREPAINTER_H
#define ASSETCONVERTERLIB_CSURFACEPICTUREPAINTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CMaterialSurfaceSampler;

/**
 *  Draws the mesh of a CMaterialSurfaceSampler by rays on the processor, so without a graphics card: parallel rays, one light without
 *  shadows, light from all sides, and the metal and roughness shading of glTF. Cut-outs and blended surfaces let the ray through as the
 *  material says; the back of a surface that is not double sided is not there.
 *
 *  After SetSurfaces() several threads can draw at once.
 */
class ASSETCONVERTERLIB_PRIVATE_CPP CSurfacePicturePainter
{
    public:

    typedef MATH::TFloat32Vector3D TVector3;
    typedef GUCEF::vector< UInt8 > TTexelVector;

    /** A square picture of the plane through 'centre' that faces 'towards' */
    class ASSETCONVERTERLIB_PRIVATE_CPP CCamera
    {
        public:

        TVector3 centre;            /**< what the middle of the picture shows */
        TVector3 right;
        TVector3 up;
        TVector3 towards;           /**< from the centre to the eye */
        Float32 reach;              /**< everything is nearer to the centre than this */
        Float32 pixelSize;          /**< the side of a pixel on the plane */
        UInt32 side;                /**< pixels */

        CCamera( void );
    };

    CSurfacePicturePainter( void );

    ~CSurfacePicturePainter();

    /** What to draw; the sampler and its mesh have to stay alive and unchanged. False, with the reason, when it has nothing to draw */
    bool SetSurfaces( const CMaterialSurfaceSampler& surfaces, CORE::CString& problem );

    /** @param towardsLight of unit length */
    void SetLight( const TVector3& towardsLight, Float32 lightStrength, Float32 ambientStrength );

    /** The corners of the box around the triangles */
    const TVector3& GetLow( void ) const;
    const TVector3& GetHigh( void ) const;

    /**
     *  Draws a picture: RGBA with 8 bits per channel, the colour in sRGB and not multiplied with the opacity, the first row at the top.
     *  @param samplesPerSide the rays of a pixel along each side, spread evenly; a ray stands for its part of the pixel
     *  @param shift how far the picture moves to the right and up, in pixels
     */
    void Draw( const CCamera& camera, UInt32 samplesPerSide, Float32 shift, TTexelVector& texels ) const;

    private:

    /** Where a triangle of the hierarchy comes from */
    class ASSETCONVERTERLIB_PRIVATE_CPP COrigin
    {
        public:

        UInt32 subMesh;
        UInt32 triangle;

        COrigin( UInt32 theSubMesh, UInt32 theTriangle );
    };
    typedef GUCEF::vector< COrigin > TOriginVector;

    /** The light that a ray brings, multiplied with the opacity, and the opacity */
    void Trace( const CCamera& camera, const TVector3& start, Float32 footprint, Float32 light[ 4 ] ) const;

    CSurfacePicturePainter( const CSurfacePicturePainter& src );             /**< not implemented */
    CSurfacePicturePainter& operator=( const CSurfacePicturePainter& src );  /**< not implemented */

    const CMaterialSurfaceSampler* m_surfaces;
    GEOMETRY::TFloat32TriangleMesh m_mesh;
    GEOMETRY::TFloat32MeshBvh m_bvh;
    TOriginVector m_origins;
    TVector3 m_low;
    TVector3 m_high;
    TVector3 m_towardsLight;
    Float32 m_lightStrength;
    Float32 m_ambientStrength;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACEPICTUREPAINTER_H ? */
