/*
 *  AssetWorkbenchLib: the surface of a model as the bone tools see it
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

#ifndef ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H
#define ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H
#include "gucefGEOMETRY_CTTubeCentreLineFitter.h"
#define GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H
#endif /* GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The surface of the model of a rig edit session for the bone tools: the triangles of every
 *  mesh of the scene, in the space of the rig edit document (the submesh positions as they are, which is the space the joints and
 *  the skin weight solver work in), welded by position, with a BVH and the edge graph for geodesic distances
 *  (GEOMETRY::CTTubeCentreLineFitter, which does that work).
 *
 *  - Pick(): the first point of the surface on a ray, and the normal there (turned towards the ray).
 *  - PlaceJoint(): the joint under a surface point: the middle of the inward chord, or the centroid of the cross-section when the
 *    chord leaves the tube.
 *  - FitChain(): the centre-line fit of a chain from a joint to a clicked tip.
 *
 *  Build() copies what it needs: the probe does not refer to the scene afterwards, so it is built on a thread of a pool and used on
 *  the thread of the interface. The geometry of a model does not change by rig edits: a probe stays valid for the whole session.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigSurfaceProbe
{
    public:

    typedef GEOMETRY::CTTubeCentreLineFitter< Float64 > TFitter;
    typedef TFitter::TPoint TPoint;
    typedef TFitter::TVector TVector;
    typedef GEOMETRY::CTRay3D< Float64 > TRay;

    /** The welding tolerance of the edge graph, in metres */
    static const Float64 WeldTolerance;

    CRigSurfaceProbe( void );

    /** Takes the triangles of every mesh a node of the scene shows and prepares the queries; on any thread. False with the reason for a scene without triangles */
    bool Build( const ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem );

    void Clear( void );

    bool IsBuilt( void ) const;

    /** The vertices and triangles before welding, and the vertices of the welded edge graph */
    UInt32 GetSourceVertexCount( void ) const;
    UInt32 GetTriangleCount( void ) const;
    UInt32 GetWeldedVertexCount( void ) const;

    /** The length of the diagonal of the bounds of the surface; 0 when it is not built */
    Float64 GetSize( void ) const;

    /** The first point of the surface on the ray, with the normal there facing the origin of the ray; false when the ray misses */
    bool Pick( const TRay& ray, TPoint& point, TVector& normal ) const;

    /**
     *  The joint for a surface point with its normal: the middle of the inward chord, or, when that chord is longer
     *  than three times the local radius (it left the tube), the centroid of the cross-section through the point, perpendicular to
     *  the line from 'parentJoint'. 'radius' is the local radius found. False when neither gives a point
     */
    bool PlaceJoint( const TPoint& surfacePoint, const TVector& normal, const TPoint& parentJoint, TPoint& joint, Float64& radius );

    /** The centre-line fit of a chain; the status is also in result.status */
    TFitter::EFitStatus FitChain( const TFitter::SParameters& parameters, TFitter::SResult& result );

    /**
     *  The point of the surface nearest to 'near' with the normal there, facing out of the model (the side from which a ray crosses
     *  the surface an even number of times); what a click there would give. False when it is not built
     */
    bool GetNearestSurfacePoint( const TPoint& near, TPoint& point, TVector& normal ) const;

    /** Whether a point lies inside the closed surface (false for an open surface or a point outside) */
    bool IsInside( const TPoint& point ) const;

    const TFitter& GetFitter( void ) const;

    private:

    CRigSurfaceProbe( const CRigSurfaceProbe& src );
    CRigSurfaceProbe& operator=( const CRigSurfaceProbe& src );

    private:

    TFitter m_fitter;
    bool m_built;
    UInt32 m_sourceVertexCount;
    UInt32 m_triangleCount;
    Float64 m_size;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H ? */
