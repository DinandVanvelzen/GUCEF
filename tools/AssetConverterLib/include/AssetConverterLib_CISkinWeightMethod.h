/*
 *  AssetConverterLib: interface of a method of the skin weight solver: raw weights of a vertex for the target bones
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

#ifndef ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H
#define ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTBASICABSTRACTFACTORY_H
#include "gucefCORE_CTBasicAbstractFactory.h"
#define GUCEF_CORE_CTBASICABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTBASICABSTRACTFACTORY_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H
#include "AssetConverterLib_SSkinWeightProblem.h"
#define ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H
#endif /* ASSETCONVERTERLIB_SSKINWEIGHTPROBLEM_H ? */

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
 *  A method of CSkinWeightSolver: it gives every vertex of the welded mesh its raw
 *  weights on the target bones and names the bone the vertex belongs to. The solver does the rest (region, blend
 *  band, smoothing, normalisation, cap), so every method gets the same treatment.
 *
 *  - Prepare is called once per solve with the welded mesh (positions in the space of the problem), its angle weighted
 *    vertex normals and a hierarchy built over it; they stay valid until the solve ends.
 *  - ComputeBone gives the 'nearestBone' of ComputeVertex (and its return value) without the weights. The solver calls
 *    it for every welded vertex when it needs the default region, which is decided by the bone of every vertex.
 *  - PrepareRegion is called once the region is known (one flag per welded vertex, non-zero inside the region and its
 *    blend band); work that only the weights need can be limited to the region there. The default does nothing.
 *  - ComputeVertex fills 'weights' (one value per bone of the problem, 0 for bones that are not targets) with raw,
 *    unnormalised weights, and 'nearestBone' with the bone the vertex belongs to among all bones of the problem. It
 *    returns false when the vertex saw no bone: 'nearestBone' and the weights then come from a fallback (the nearest
 *    bone by distance) and the solver counts the vertex as hidden. A vertex is in the default region when
 *    'nearestBone' is a target bone. The solver calls it only for the vertices of the region, after PrepareRegion;
 *    the result of a vertex must not depend on which other vertices were computed.
 *  - Methods are made by the factory of CAssetConverterGlobal by their type name (GetType).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CISkinWeightMethod
{
    public:

    typedef GEOMETRY::CTTriangleMesh< Float64 > TMesh;
    typedef GEOMETRY::CTMeshBvh< Float64 > TBvh;
    typedef MATH::CTVector3D< Float64 > TVector;
    typedef GUCEF::vector< TVector > TVectorVector;

    CISkinWeightMethod( void );

    virtual ~CISkinWeightMethod();

    /** The name the factory knows the method by, as stored in the "method" of an autoWeights operation */
    virtual CORE::CString GetType( void ) const = 0;

    /** Readies the method for a solve; false with the reason in 'problemText' when it cannot solve the problem */
    virtual bool Prepare( const SSkinWeightProblem& problem, const TMesh& weldedMesh, const TVectorVector& normals, const TBvh& bvh, CORE::CString& problemText ) = 0;

    /** The bone of a welded vertex alone, as ComputeVertex gives it (see the class comment) */
    virtual bool ComputeBone( UInt32 weldedVertex, Int32& nearestBone ) = 0;

    /** Readies the method for the vertices of the region (see the class comment); false with the reason in 'problemText' */
    virtual bool PrepareRegion( const GUCEF::vector< UInt8 >& inRegion, CORE::CString& problemText );

    /** The raw weights and the bone of a welded vertex (see the class comment) */
    virtual bool ComputeVertex( UInt32 weldedVertex, Float64* weights, Int32& nearestBone ) = 0;

    private:

    CISkinWeightMethod( const CISkinWeightMethod& src );            /**< not implemented */
    CISkinWeightMethod& operator=( const CISkinWeightMethod& src ); /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTBasicAbstractFactory< CORE::CString, CISkinWeightMethod, MT::CMutex > TSkinWeightMethodFactory;
typedef TSkinWeightMethodFactory::TProductPtr TSkinWeightMethodPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CISKINWEIGHTMETHOD_H ? */
