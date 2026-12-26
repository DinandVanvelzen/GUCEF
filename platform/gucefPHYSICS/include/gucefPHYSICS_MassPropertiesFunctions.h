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

#ifndef GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#define GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTPOINT3D_H
#include "gucefMATH_CTPoint3D.h"
#define GUCEF_MATH_CTPOINT3D_H
#endif /* GUCEF_MATH_CTPOINT3D_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_CTMASSPROPERTIES_H
#include "gucefPHYSICS_CTMassProperties.h"
#define GUCEF_PHYSICS_CTMASSPROPERTIES_H
#endif /* GUCEF_PHYSICS_CTMASSPROPERTIES_H ? */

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
 *  Analytic and polyhedral mass-property calculations (design §5.3).
 *  All analytic formulas, polyhedral divergence-theorem integration and Jacobi
 *  principal-frame decomposition run in Float64 using only IEEE-exact ops
 *  (+ - * / sqrt, plus frexp/ldexp inside CTSymmetricEigen3), then convert to T
 *  using ROUNDINGMODE_HALF_EVEN for fixed-point kinds.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CMassPropertiesFunctions
{
    public:

    /** Parallel-axis theorem in Float64: I_shifted = I + m * ((r.r) E - r r^T) */
    static MATH::CTMatrix3D< Float64 > ShiftInertiaFloat64( const MATH::CTMatrix3D< Float64 >& inertia,
                                                            Float64 mass,
                                                            const MATH::CTVector3D< Float64 >& offset );

    /** Rotates a 3x3 inertia tensor by rotation matrix R: R * I * R^T */
    static MATH::CTMatrix3D< Float64 > RotateInertiaFloat64( const MATH::CTMatrix3D< Float64 >& inertia,
                                                             const MATH::CTMatrix3D< Float64 >& rotation );

    /** Computes principal inertia diagonal and body-to-principal rotation quaternion in Float64 */
    static bool ComputePrincipalFrameFloat64( const MATH::CTMatrix3D< Float64 >& inertia,
                                              MATH::CTVector3D< Float64 >& outPrincipalInertia,
                                              MATH::CTQuaternion< Float64 >& outPrincipalRotation );

    /** Converts a Float64 mass-properties result into kind T using ROUNDINGMODE_HALF_EVEN for fixed point */
    static void ConvertMassProperties( const CTMassProperties< Float64 >& src, CTMassProperties< Float32 >& dst );
    static void ConvertMassProperties( const CTMassProperties< Float64 >& src, CTMassProperties< Float64 >& dst );
    static void ConvertMassProperties( const CTMassProperties< Float64 >& src, CTMassProperties< MATH::TFixed32_32 >& dst );

    /** Analytic closed forms computed in Float64 (unit-sphere fallback with warning on degenerate input) */
    static CTMassProperties< Float64 > ComputeSphereFloat64( Float64 radius, Float64 density, bool* outDegenerate = GUCEF_NULL );
    static CTMassProperties< Float64 > ComputeCapsuleFloat64( Float64 radius, Float64 halfHeight, Float64 density, bool* outDegenerate = GUCEF_NULL );
    static CTMassProperties< Float64 > ComputeBoxFloat64( const MATH::CTVector3D< Float64 >& halfExtents, Float64 density, bool* outDegenerate = GUCEF_NULL );
    static CTMassProperties< Float64 > ComputeCylinderFloat64( Float64 radius, Float64 halfHeight, Float64 density, bool* outDegenerate = GUCEF_NULL );
    static CTMassProperties< Float64 > ComputeConeFloat64( Float64 radius, Float64 height, Float64 density, bool* outDegenerate = GUCEF_NULL );

    /**
     *  Polyhedral integration over a closed polyhedron with outward CCW polygon faces
     *  (Mirtich 1996 / Eberly divergence theorem).
     */
    static CTMassProperties< Float64 > ComputePolyhedronFloat64( const MATH::CTPoint3D< Float64 >* vertices,
                                                                 UInt32 vertexCount,
                                                                 const UInt32* faceIndices,
                                                                 const UInt32* faceSizes,
                                                                 UInt32 faceCount,
                                                                 Float64 density,
                                                                 bool* outDegenerate = GUCEF_NULL );

    /** Combines child mass properties transformed into the compound local frame via parallel-axis theorem */
    static CTMassProperties< Float64 > CombineCompoundFloat64( const CTMassProperties< Float64 >* childMassProps,
                                                               const MATH::CTTransform3D< Float64 >* childTransforms,
                                                               UInt32 childCount,
                                                               bool* outDegenerate = GUCEF_NULL );

    /** Typed parallel-axis theorem helper */
    template < typename T >
    static MATH::CTMatrix3D< T > ShiftInertia( const MATH::CTMatrix3D< T >& inertia,
                                                const T& mass,
                                                const MATH::CTVector3D< T >& offset );

    /** Typed wrappers delegating to Float64 core and converting with ROUNDINGMODE_HALF_EVEN for fixed point */
    template < typename T >
    static CTMassProperties< T > ComputeSphere( const T& radius, const T& density, bool* outDegenerate = GUCEF_NULL );

    template < typename T >
    static CTMassProperties< T > ComputeCapsule( const T& radius, const T& halfHeight, const T& density, bool* outDegenerate = GUCEF_NULL );

    template < typename T >
    static CTMassProperties< T > ComputeBox( const MATH::CTVector3D< T >& halfExtents, const T& density, bool* outDegenerate = GUCEF_NULL );

    template < typename T >
    static CTMassProperties< T > ComputeCylinder( const T& radius, const T& halfHeight, const T& density, bool* outDegenerate = GUCEF_NULL );

    template < typename T >
    static CTMassProperties< T > ComputeCone( const T& radius, const T& height, const T& density, bool* outDegenerate = GUCEF_NULL );

    template < typename T >
    static CTMassProperties< T > ComputePolyhedron( const MATH::CTPoint3D< T >* vertices,
                                                    UInt32 vertexCount,
                                                    const UInt32* faceIndices,
                                                    const UInt32* faceSizes,
                                                    UInt32 faceCount,
                                                    const T& density,
                                                    bool* outDegenerate = GUCEF_NULL );

    template < typename T >
    static CTMassProperties< T > CombineCompound( const CTMassProperties< T >* childMassProps,
                                                  const MATH::CTTransform3D< T >* childTransforms,
                                                  UInt32 childCount,
                                                  bool* outDegenerate = GUCEF_NULL );

    private:

    static void MakeUnitSphereFallbackFloat64( CTMassProperties< Float64 >& out, const char* reason, bool* outDegenerate );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE MATH::CTMatrix3D< Float32 > CMassPropertiesFunctions::ShiftInertia< Float32 >( const MATH::CTMatrix3D< Float32 >&, const Float32&, const MATH::CTVector3D< Float32 >& );
GUCEF_PHYSICS_EXTERN_TEMPLATE MATH::CTMatrix3D< Float64 > CMassPropertiesFunctions::ShiftInertia< Float64 >( const MATH::CTMatrix3D< Float64 >&, const Float64&, const MATH::CTVector3D< Float64 >& );
GUCEF_PHYSICS_EXTERN_TEMPLATE MATH::CTMatrix3D< MATH::TFixed32_32 > CMassPropertiesFunctions::ShiftInertia< MATH::TFixed32_32 >( const MATH::CTMatrix3D< MATH::TFixed32_32 >&, const MATH::TFixed32_32&, const MATH::CTVector3D< MATH::TFixed32_32 >& );

GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeSphere< Float32 >( const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeSphere< Float64 >( const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeSphere< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeCapsule< Float32 >( const Float32&, const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeCapsule< Float64 >( const Float64&, const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeCapsule< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeBox< Float32 >( const MATH::CTVector3D< Float32 >&, const Float32&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeBox< Float64 >( const MATH::CTVector3D< Float64 >&, const Float64&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeBox< MATH::TFixed32_32 >( const MATH::CTVector3D< MATH::TFixed32_32 >&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeCylinder< Float32 >( const Float32&, const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeCylinder< Float64 >( const Float64&, const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeCylinder< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeCone< Float32 >( const Float32&, const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeCone< Float64 >( const Float64&, const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeCone< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputePolyhedron< Float32 >( const MATH::CTPoint3D< Float32 >*, UInt32, const UInt32*, const UInt32*, UInt32, const Float32&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputePolyhedron< Float64 >( const MATH::CTPoint3D< Float64 >*, UInt32, const UInt32*, const UInt32*, UInt32, const Float64&, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputePolyhedron< MATH::TFixed32_32 >( const MATH::CTPoint3D< MATH::TFixed32_32 >*, UInt32, const UInt32*, const UInt32*, UInt32, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::CombineCompound< Float32 >( const CTMassProperties< Float32 >*, const MATH::CTTransform3D< Float32 >*, UInt32, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::CombineCompound< Float64 >( const CTMassProperties< Float64 >*, const MATH::CTTransform3D< Float64 >*, UInt32, bool* );
GUCEF_PHYSICS_EXTERN_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::CombineCompound< MATH::TFixed32_32 >( const CTMassProperties< MATH::TFixed32_32 >*, const MATH::CTTransform3D< MATH::TFixed32_32 >*, UInt32, bool* );
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H ? */
