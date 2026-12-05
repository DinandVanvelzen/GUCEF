/*
 *  AssetConverterLib: surface geodesic skin weights, a method of the skin weight solver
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

#ifndef ASSETCONVERTERLIB_CGEODESICSKINWEIGHTMETHOD_H
#define ASSETCONVERTERLIB_CGEODESICSKINWEIGHTMETHOD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#include "gucefGEOMETRY_CTMeshGeodesicDistance.h"
#define GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#endif /* GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H
#include "AssetConverterLib_CEnvelopeVisibilitySkinWeightMethod.h"
#define ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H
#endif /* ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H ? */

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
 *  Surface geodesic weights, SKINWEIGHTMETHOD_GEODESIC, type name "geodesic".
 *
 *  - The bone of a vertex (nearestBone, and so the default region) is the one of envelope + visibility: the nearest
 *    bone the vertex sees.
 *  - Distance to a target bone: the vertices whose bone it is are the seeds, each at its straight distance to the bone
 *    segment; from them the distance runs along the surface (CTMeshGeodesicDistance over the welded mesh, one query per
 *    target bone in PrepareRegion, which stops once every vertex of the region is final: those distances are the ones a
 *    query over the whole mesh gives). A bone the surface reaches only around a gap (finger to finger, arm against
 *    body) is far away, so weights do not bleed across touching parts; a bone no vertex sees is seeded at the vertex
 *    nearest to it.
 *  - Weights: 1 / distance^power for every target bone within 'candidateRatio' times the distance of the nearest
 *    target bone, as the envelope method does with straight distances.
 *  - A vertex no target reaches (a part without seeds, disconnected from the others) takes the envelope weights.
 *  - Memory: one distance per welded vertex and target bone (8 bytes each), kept between solves.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CGeodesicSkinWeightMethod : public CISkinWeightMethod
{
    public:

    static const CORE::CString TypeName;

    CGeodesicSkinWeightMethod( void );

    virtual ~CGeodesicSkinWeightMethod();

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Prepare( const SSkinWeightProblem& problem, const TMesh& weldedMesh, const TVectorVector& normals, const TBvh& bvh, CORE::CString& problemText ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ComputeBone( UInt32 weldedVertex, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PrepareRegion( const GUCEF::vector< UInt8 >& inRegion, CORE::CString& problemText ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ComputeVertex( UInt32 weldedVertex, Float64* weights, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GEOMETRY::CTMeshGeodesicDistance< Float64 > TGeodesic;

    CGeodesicSkinWeightMethod( const CGeodesicSkinWeightMethod& src );            /**< not implemented */
    CGeodesicSkinWeightMethod& operator=( const CGeodesicSkinWeightMethod& src ); /**< not implemented */

    const SSkinWeightProblem* m_problem;
    CEnvelopeVisibilitySkinWeightMethod m_envelope;
    TGeodesic m_geodesic;
    Float64 m_minDistance;
    GUCEF::vector< UInt32 > m_targets;      /**< bone indices of the targets */
    GUCEF::vector< Int32 > m_bone;          /**< welded vertex: its bone */
    GUCEF::vector< UInt8 > m_sawBone;       /**< welded vertex: it saw a bone */
    GUCEF::vector< Float64 > m_distance;    /**< welded vertex x target: geodesic distance (inside the region) */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTFactory< CISkinWeightMethod, CGeodesicSkinWeightMethod, MT::CMutex > TGeodesicSkinWeightMethodFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CGEODESICSKINWEIGHTMETHOD_H ? */
