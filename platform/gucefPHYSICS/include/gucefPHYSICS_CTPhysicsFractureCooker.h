/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CTPHYSICSFRACTURECOOKER_H
#define GUCEF_PHYSICS_CTPHYSICSFRACTURECOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H
#include "gucefPHYSICS_CTPhysicsGeometryCollection.h"
#define GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H
#endif /* GUCEF_PHYSICS_CTPHYSICSGEOMETRYCOLLECTION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Deterministic Voronoi and planar-slice fracture cooker producing valid
 *  cooked convex hull fragments and opaque internal/external face metadata
 *  for CTPhysicsGeometryCollection assets (design §24.3).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsFractureCooker
{
    public:

    typedef T TValue;
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTPoint3D< T > TPoint3;
    typedef MATH::CTVector3D< T > TVector3;
    typedef CTPhysicsGeometryCollection< T > TCollection;
    typedef SPhysicsFractureChunk< T > TChunk;

    static void GenerateUniformSeeds( const TVector3& halfExtents,
                                      UInt32 count,
                                      UInt32 randomSeed,
                                      GUCEF::vector< TVector3 >& outSites );

    static void GenerateRadialSeeds( const TVector3& halfExtents,
                                     const TVector3& impactPoint,
                                     UInt32 ringCount,
                                     UInt32 sectorsPerRing,
                                     UInt32 randomSeed,
                                     GUCEF::vector< TVector3 >& outSites );

    static bool FracturePlanarSlice( const TVector3& sourceHalfExtents,
                                     const TVector3& planeNormal,
                                     const T& planeOffset,
                                     const T& density,
                                     TCollection& outCollection,
                                     UInt32 internalMaterialId = 1U );

    static bool FractureVoronoi( const TVector3& sourceHalfExtents,
                                 const GUCEF::vector< TVector3 >& seedSites,
                                 const T& density,
                                 TCollection& outCollection,
                                 UInt32 internalMaterialId = 1U );

    private:

    // GUCEF_STRUCT_JUSTIFIED: convex clipping polygon face with opaque metadata
    struct SClipFace
    {
        GUCEF::vector< TVector3 > m_verts;
        SPhysicsFractureFaceMeta m_meta;
    };

    // GUCEF_STRUCT_JUSTIFIED: intermediate convex polyhedron for half-space clipping
    struct SClipPolyhedron
    {
        GUCEF::vector< SClipFace > m_faces;
    };

    static UInt32 NextLcg( UInt32& state );
    static T NextLcgUnit( UInt32& state );
    static void AddUniquePoint( GUCEF::vector< TVector3 >& pts, const TVector3& p, const T& tolSq );
    static SClipPolyhedron CreateBoxPolyhedron( const TVector3& halfExtents );
    static void ClipPolyhedronByPlane( SClipPolyhedron& poly,
                                       const TVector3& planeNormal,
                                       const T& planeOffset,
                                       UInt32 internalMaterialId );
    static bool ComputePolyhedronVolumeAndCentroid( const SClipPolyhedron& poly,
                                                    T& outVolume,
                                                    TVector3& outCentroid );
    static bool CookPolyhedronChunk( const SClipPolyhedron& poly,
                                     const T& density,
                                     TChunk& outChunk );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsFractureCooker< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsFractureCooker< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsFractureCooker< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSFRACTURECOOKER_H ? */
