/*
 *  AssetConverterLib: the envelope + visibility method of the skin weight solver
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

#ifndef ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H
#define ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H
#include "AssetConverterLib_CISkinWeightMethod.h"
#define ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H
#endif /* ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H ? */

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
 *  Envelope weights with bone visibility (Pinocchio-style), SKINWEIGHTMETHOD_ENVELOPE_VISIBILITY.
 *
 *  - Distance: from the vertex to the closest point of the bone segment.
 *  - Visibility: a bone counts for a vertex only when the straight line from the vertex to that closest point stays
 *    inside the mesh: one RayTest of the hierarchy, started a small step inside the surface (against the vertex
 *    normal) so the triangles of the vertex itself are not hit. With visibility off every bone is visible.
 *  - nearestBone: the nearest visible bone among all bones (bones tested in order of distance, nearest first).
 *  - Weights: 1 / distance^power for every visible target bone within 'candidateRatio' times the distance of the
 *    nearest target bone; the distance is clamped below at 1e-6 of the size of the mesh.
 *  - A vertex that sees no bone at all, or no target bone while its nearest visible bone is a target, falls back to
 *    the nearest bone, respectively the nearest target bone, by distance alone.
 *  - ComputeBone tests visibility only up to the nearest visible bone; ComputeVertex then also tests the target bones.
 *  - ComputeBone and ComputeVertex do not allocate once Prepare has sized the work arrays.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CEnvelopeVisibilitySkinWeightMethod : public CISkinWeightMethod
{
    public:

    static const CORE::CString TypeName;

    CEnvelopeVisibilitySkinWeightMethod( void );

    virtual ~CEnvelopeVisibilitySkinWeightMethod();

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Prepare( const SSkinWeightProblem& problem, const TMesh& weldedMesh, const TVectorVector& normals, const TBvh& bvh, CORE::CString& problemText ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ComputeBone( UInt32 weldedVertex, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ComputeVertex( UInt32 weldedVertex, Float64* weights, Int32& nearestBone ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef MATH::CTPoint3D< Float64 > TPoint;

    CEnvelopeVisibilitySkinWeightMethod( const CEnvelopeVisibilitySkinWeightMethod& src );            /**< not implemented */
    CEnvelopeVisibilitySkinWeightMethod& operator=( const CEnvelopeVisibilitySkinWeightMethod& src ); /**< not implemented */

    /** Whether the line from the vertex to the point stays inside the mesh */
    bool IsVisible( const TPoint& vertex, const TVector& normal, const TPoint& point ) const;

    /** The bones in order of distance (m_order) and the nearest visible bone; false when the vertex saw none */
    bool FindNearestBone( UInt32 weldedVertex, Int32& nearestBone );

    const SSkinWeightProblem* m_problem;
    const TMesh* m_mesh;
    const TVectorVector* m_normals;
    const TBvh* m_bvh;
    Float64 m_offset;
    Float64 m_minDistance;
    GUCEF::vector< TPoint > m_closest;
    GUCEF::vector< Float64 > m_distance;
    GUCEF::vector< UInt32 > m_order;
    GUCEF::vector< Int8 > m_visible;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTFactory< CISkinWeightMethod, CEnvelopeVisibilitySkinWeightMethod, MT::CMutex > TEnvelopeVisibilitySkinWeightMethodFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CENVELOPEVISIBILITYSKINWEIGHTMETHOD_H ? */
