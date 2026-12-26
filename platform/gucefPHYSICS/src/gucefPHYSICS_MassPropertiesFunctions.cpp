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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CTSYMMETRICEIGEN3_H
#include "gucefMATH_CTSymmetricEigen3.h"
#define GUCEF_MATH_CTSYMMETRICEIGEN3_H
#endif /* GUCEF_MATH_CTSYMMETRICEIGEN3_H ? */

#include "gucefPHYSICS_MassPropertiesFunctions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CMassPropertiesFunctions::MakeUnitSphereFallbackFloat64( CTMassProperties< Float64 >& out, const char* reason, bool* outDegenerate )
{GUCEF_TRACE;

    out.SetUnitSphereFallback();
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = true;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CMassPropertiesFunctions: Degenerate mass properties (" << ( GUCEF_NULL != reason ? reason : "unknown" ) << "); using unit-sphere fallback" );
}

/*-------------------------------------------------------------------------*/

MATH::CTMatrix3D< Float64 >
CMassPropertiesFunctions::ShiftInertiaFloat64( const MATH::CTMatrix3D< Float64 >& inertia,
                                               Float64 mass,
                                               const MATH::CTVector3D< Float64 >& offset )
{GUCEF_TRACE;

    const Float64 xx = offset.x * offset.x;
    const Float64 yy = offset.y * offset.y;
    const Float64 zz = offset.z * offset.z;
    const Float64 xy = offset.x * offset.y;
    const Float64 yz = offset.y * offset.z;
    const Float64 zx = offset.z * offset.x;

    MATH::CTMatrix3D< Float64 > shifted( inertia );
    shifted( 0, 0 ) = shifted( 0, 0 ) + mass * ( yy + zz );
    shifted( 1, 1 ) = shifted( 1, 1 ) + mass * ( xx + zz );
    shifted( 2, 2 ) = shifted( 2, 2 ) + mass * ( xx + yy );

    const Float64 ixy = shifted( 0, 1 ) - mass * xy;
    const Float64 iyz = shifted( 1, 2 ) - mass * yz;
    const Float64 izx = shifted( 0, 2 ) - mass * zx;
    shifted( 0, 1 ) = ixy;
    shifted( 1, 0 ) = ixy;
    shifted( 1, 2 ) = iyz;
    shifted( 2, 1 ) = iyz;
    shifted( 0, 2 ) = izx;
    shifted( 2, 0 ) = izx;
    return shifted;
}

/*-------------------------------------------------------------------------*/

MATH::CTMatrix3D< Float64 >
CMassPropertiesFunctions::RotateInertiaFloat64( const MATH::CTMatrix3D< Float64 >& inertia,
                                                const MATH::CTMatrix3D< Float64 >& rotation )
{GUCEF_TRACE;

    return rotation * inertia * rotation.Transposed();
}

/*-------------------------------------------------------------------------*/

bool
CMassPropertiesFunctions::ComputePrincipalFrameFloat64( const MATH::CTMatrix3D< Float64 >& inertia,
                                                       MATH::CTVector3D< Float64 >& outPrincipalInertia,
                                                       MATH::CTQuaternion< Float64 >& outPrincipalRotation )
{GUCEF_TRACE;

    Float64 a[ 3 ][ 3 ];
    for ( UInt32 r = 0; r < 3; ++r )
    {
        for ( UInt32 c = 0; c < 3; ++c )
            a[ r ][ c ] = 0.5 * ( inertia( r, c ) + inertia( c, r ) );
    }

    Float64 eigenvalues[ 3 ];
    Float64 eigenvectors[ 3 ][ 3 ];
    UInt32 sweeps = 0;
    const MATH::TMathStatus status = MATH::CTSymmetricEigen3< Float64 >::DecomposeFloat64( a, eigenvalues, eigenvectors, sweeps );
    if ( MATH::MATHSTATUS_OK != status )
    {
        outPrincipalInertia = MATH::CTVector3D< Float64 >( 0.4, 0.4, 0.4 );
        outPrincipalRotation = MATH::CTQuaternion< Float64 >::Identity();
        return false;
    }

    for ( UInt32 i = 0; i < 3; ++i )
    {
        if ( eigenvalues[ i ] < 0.0 )
            eigenvalues[ i ] = 0.0;
    }

    Float64 rowMajor[ 9 ];
    for ( UInt32 r = 0; r < 3; ++r )
    {
        for ( UInt32 c = 0; c < 3; ++c )
            rowMajor[ r * 3 + c ] = eigenvectors[ r ][ c ];
    }

    const MATH::CTMatrix3D< Float64 > rotMatrix = MATH::CTMatrix3D< Float64 >::FromRowMajor( rowMajor );
    outPrincipalInertia = MATH::CTVector3D< Float64 >( eigenvalues[ 0 ], eigenvalues[ 1 ], eigenvalues[ 2 ] );
    outPrincipalRotation = rotMatrix.ToQuaternion().Normalized();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMassPropertiesFunctions::ConvertMassProperties( const CTMassProperties< Float64 >& src, CTMassProperties< Float32 >& dst )
{GUCEF_TRACE;

    dst.m_mass = static_cast< Float32 >( src.m_mass );
    dst.m_centreOfMass = MATH::CTVector3D< Float32 >( static_cast< Float32 >( src.m_centreOfMass.x ),
                                                      static_cast< Float32 >( src.m_centreOfMass.y ),
                                                      static_cast< Float32 >( src.m_centreOfMass.z ) );
    for ( UInt32 r = 0; r < 3; ++r )
    {
        for ( UInt32 c = 0; c < 3; ++c )
            dst.m_inertia( r, c ) = static_cast< Float32 >( src.m_inertia( r, c ) );
    }
    dst.m_principalInertia = MATH::CTVector3D< Float32 >( static_cast< Float32 >( src.m_principalInertia.x ),
                                                          static_cast< Float32 >( src.m_principalInertia.y ),
                                                          static_cast< Float32 >( src.m_principalInertia.z ) );
    dst.m_principalRotation = MATH::CTQuaternion< Float32 >::FromXYZW( static_cast< Float32 >( src.m_principalRotation.x ),
                                                                       static_cast< Float32 >( src.m_principalRotation.y ),
                                                                       static_cast< Float32 >( src.m_principalRotation.z ),
                                                                       static_cast< Float32 >( src.m_principalRotation.w ) );
}

/*-------------------------------------------------------------------------*/

void
CMassPropertiesFunctions::ConvertMassProperties( const CTMassProperties< Float64 >& src, CTMassProperties< Float64 >& dst )
{GUCEF_TRACE;

    dst = src;
}

/*-------------------------------------------------------------------------*/

void
CMassPropertiesFunctions::ConvertMassProperties( const CTMassProperties< Float64 >& src, CTMassProperties< MATH::TFixed32_32 >& dst )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< MATH::TFixed32_32 > TFixedTraits;

    dst.m_mass = TFixedTraits::FromFloat64( src.m_mass );
    dst.m_centreOfMass = MATH::CTVector3D< MATH::TFixed32_32 >( TFixedTraits::FromFloat64( src.m_centreOfMass.x ),
                                                                TFixedTraits::FromFloat64( src.m_centreOfMass.y ),
                                                                TFixedTraits::FromFloat64( src.m_centreOfMass.z ) );
    for ( UInt32 r = 0; r < 3; ++r )
    {
        for ( UInt32 c = 0; c < 3; ++c )
            dst.m_inertia( r, c ) = TFixedTraits::FromFloat64( src.m_inertia( r, c ) );
    }
    dst.m_principalInertia = MATH::CTVector3D< MATH::TFixed32_32 >( TFixedTraits::FromFloat64( src.m_principalInertia.x ),
                                                                    TFixedTraits::FromFloat64( src.m_principalInertia.y ),
                                                                    TFixedTraits::FromFloat64( src.m_principalInertia.z ) );
    dst.m_principalRotation = MATH::CTQuaternion< MATH::TFixed32_32 >::FromXYZW( TFixedTraits::FromFloat64( src.m_principalRotation.x ),
                                                                                 TFixedTraits::FromFloat64( src.m_principalRotation.y ),
                                                                                 TFixedTraits::FromFloat64( src.m_principalRotation.z ),
                                                                                 TFixedTraits::FromFloat64( src.m_principalRotation.w ) );
}

/*-------------------------------------------------------------------------*/

CTMassProperties< Float64 >
CMassPropertiesFunctions::ComputeSphereFloat64( Float64 radius, Float64 density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef MATH::CTNumericTraits< Float64 > TTraits;
    CTMassProperties< Float64 > props;
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = false;

    if ( !TTraits::IsFinite( radius ) || !TTraits::IsFinite( density ) || !( radius > 0.0 ) || !( density > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "sphere invalid radius or density", outDegenerate );
        return props;
    }

    const Float64 pi = TTraits::Pi();
    const Float64 r2 = radius * radius;
    const Float64 volume = ( 4.0 / 3.0 ) * pi * r2 * radius;
    const Float64 mass = density * volume;
    if ( !TTraits::IsFinite( mass ) || !( mass > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "sphere zero mass", outDegenerate );
        return props;
    }

    const Float64 iDiag = 0.4 * mass * r2;
    props.m_mass = mass;
    props.m_centreOfMass = MATH::CTVector3D< Float64 >();
    props.m_inertia = MATH::CTMatrix3D< Float64 >::Scale( MATH::CTVector3D< Float64 >( iDiag, iDiag, iDiag ) );
    props.m_principalInertia = MATH::CTVector3D< Float64 >( iDiag, iDiag, iDiag );
    props.m_principalRotation = MATH::CTQuaternion< Float64 >::Identity();
    return props;
}

/*-------------------------------------------------------------------------*/

CTMassProperties< Float64 >
CMassPropertiesFunctions::ComputeCapsuleFloat64( Float64 radius, Float64 halfHeight, Float64 density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef MATH::CTNumericTraits< Float64 > TTraits;
    CTMassProperties< Float64 > props;
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = false;

    if ( !TTraits::IsFinite( radius ) || !TTraits::IsFinite( halfHeight ) || !TTraits::IsFinite( density ) ||
         !( radius > 0.0 ) || halfHeight < 0.0 || !( density > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "capsule invalid dimensions or density", outDegenerate );
        return props;
    }

    const Float64 pi = TTraits::Pi();
    const Float64 r2 = radius * radius;
    const Float64 length = 2.0 * halfHeight;
    const Float64 cylMass = density * pi * r2 * length;
    const Float64 hemiSumMass = density * ( 4.0 / 3.0 ) * pi * r2 * radius;
    const Float64 totalMass = cylMass + hemiSumMass;
    if ( !TTraits::IsFinite( totalMass ) || !( totalMass > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "capsule zero mass", outDegenerate );
        return props;
    }

    const Float64 iY = 0.5 * cylMass * r2 + 0.4 * hemiSumMass * r2;
    const Float64 iCylXZ = cylMass * ( ( length * length ) / 12.0 + 0.25 * r2 );
    const Float64 iHemiXZ = hemiSumMass * ( 0.4 * r2 + halfHeight * halfHeight + 0.75 * halfHeight * radius );
    const Float64 iXZ = iCylXZ + iHemiXZ;

    props.m_mass = totalMass;
    props.m_centreOfMass = MATH::CTVector3D< Float64 >();
    props.m_inertia = MATH::CTMatrix3D< Float64 >::Scale( MATH::CTVector3D< Float64 >( iXZ, iY, iXZ ) );
    ComputePrincipalFrameFloat64( props.m_inertia, props.m_principalInertia, props.m_principalRotation );
    return props;
}

/*-------------------------------------------------------------------------*/

CTMassProperties< Float64 >
CMassPropertiesFunctions::ComputeBoxFloat64( const MATH::CTVector3D< Float64 >& halfExtents, Float64 density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef MATH::CTNumericTraits< Float64 > TTraits;
    CTMassProperties< Float64 > props;
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = false;

    if ( !halfExtents.IsFinite() || !TTraits::IsFinite( density ) ||
         !( halfExtents.x > 0.0 ) || !( halfExtents.y > 0.0 ) || !( halfExtents.z > 0.0 ) || !( density > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "box invalid half extents or density", outDegenerate );
        return props;
    }

    const Float64 volume = 8.0 * halfExtents.x * halfExtents.y * halfExtents.z;
    const Float64 mass = density * volume;
    if ( !TTraits::IsFinite( mass ) || !( mass > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "box zero mass", outDegenerate );
        return props;
    }

    const Float64 hx2 = halfExtents.x * halfExtents.x;
    const Float64 hy2 = halfExtents.y * halfExtents.y;
    const Float64 hz2 = halfExtents.z * halfExtents.z;
    const Float64 factor = mass / 3.0;
    const Float64 iX = factor * ( hy2 + hz2 );
    const Float64 iY = factor * ( hx2 + hz2 );
    const Float64 iZ = factor * ( hx2 + hy2 );

    props.m_mass = mass;
    props.m_centreOfMass = MATH::CTVector3D< Float64 >();
    props.m_inertia = MATH::CTMatrix3D< Float64 >::Scale( MATH::CTVector3D< Float64 >( iX, iY, iZ ) );
    ComputePrincipalFrameFloat64( props.m_inertia, props.m_principalInertia, props.m_principalRotation );
    return props;
}

/*-------------------------------------------------------------------------*/

CTMassProperties< Float64 >
CMassPropertiesFunctions::ComputeCylinderFloat64( Float64 radius, Float64 halfHeight, Float64 density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef MATH::CTNumericTraits< Float64 > TTraits;
    CTMassProperties< Float64 > props;
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = false;

    if ( !TTraits::IsFinite( radius ) || !TTraits::IsFinite( halfHeight ) || !TTraits::IsFinite( density ) ||
         !( radius > 0.0 ) || !( halfHeight > 0.0 ) || !( density > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "cylinder invalid dimensions or density", outDegenerate );
        return props;
    }

    const Float64 pi = TTraits::Pi();
    const Float64 r2 = radius * radius;
    const Float64 height = 2.0 * halfHeight;
    const Float64 volume = pi * r2 * height;
    const Float64 mass = density * volume;
    if ( !TTraits::IsFinite( mass ) || !( mass > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "cylinder zero mass", outDegenerate );
        return props;
    }

    const Float64 iY = 0.5 * mass * r2;
    const Float64 iXZ = mass * ( ( 3.0 * r2 + height * height ) / 12.0 );

    props.m_mass = mass;
    props.m_centreOfMass = MATH::CTVector3D< Float64 >();
    props.m_inertia = MATH::CTMatrix3D< Float64 >::Scale( MATH::CTVector3D< Float64 >( iXZ, iY, iXZ ) );
    ComputePrincipalFrameFloat64( props.m_inertia, props.m_principalInertia, props.m_principalRotation );
    return props;
}

/*-------------------------------------------------------------------------*/

CTMassProperties< Float64 >
CMassPropertiesFunctions::ComputeConeFloat64( Float64 radius, Float64 height, Float64 density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef MATH::CTNumericTraits< Float64 > TTraits;
    CTMassProperties< Float64 > props;
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = false;

    if ( !TTraits::IsFinite( radius ) || !TTraits::IsFinite( height ) || !TTraits::IsFinite( density ) ||
         !( radius > 0.0 ) || !( height > 0.0 ) || !( density > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "cone invalid dimensions or density", outDegenerate );
        return props;
    }

    const Float64 pi = TTraits::Pi();
    const Float64 r2 = radius * radius;
    const Float64 h2 = height * height;
    const Float64 volume = ( pi * r2 * height ) / 3.0;
    const Float64 mass = density * volume;
    if ( !TTraits::IsFinite( mass ) || !( mass > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "cone zero mass", outDegenerate );
        return props;
    }

    /* Local convention: base at y = -height / 2, apex at y = +height / 2 -> COM at h/4 from base = -height / 4 */
    const Float64 iY = 0.3 * mass * r2;
    const Float64 iXZ = ( 3.0 / 80.0 ) * mass * ( 4.0 * r2 + h2 );

    props.m_mass = mass;
    props.m_centreOfMass = MATH::CTVector3D< Float64 >( 0.0, -0.25 * height, 0.0 );
    props.m_inertia = MATH::CTMatrix3D< Float64 >::Scale( MATH::CTVector3D< Float64 >( iXZ, iY, iXZ ) );
    ComputePrincipalFrameFloat64( props.m_inertia, props.m_principalInertia, props.m_principalRotation );
    return props;
}

/*-------------------------------------------------------------------------*/

CTMassProperties< Float64 >
CMassPropertiesFunctions::ComputePolyhedronFloat64( const MATH::CTPoint3D< Float64 >* vertices,
                                                    UInt32 vertexCount,
                                                    const UInt32* faceIndices,
                                                    const UInt32* faceSizes,
                                                    UInt32 faceCount,
                                                    Float64 density,
                                                    bool* outDegenerate )
{GUCEF_TRACE;

    typedef MATH::CTNumericTraits< Float64 > TTraits;
    CTMassProperties< Float64 > props;
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = false;

    if ( GUCEF_NULL == vertices || GUCEF_NULL == faceIndices || GUCEF_NULL == faceSizes ||
         vertexCount < 4 || faceCount < 4 || !TTraits::IsFinite( density ) || !( density > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "polyhedron insufficient geometry or invalid density", outDegenerate );
        return props;
    }

    /* Shift vertices relative to the arithmetic mean for better numerical conditioning */
    Float64 refX = 0.0;
    Float64 refY = 0.0;
    Float64 refZ = 0.0;
    const Float64 invV = 1.0 / static_cast< Float64 >( vertexCount );
    for ( UInt32 i = 0; i < vertexCount; ++i )
    {
        if ( !vertices[ i ].IsFinite() )
        {
            MakeUnitSphereFallbackFloat64( props, "polyhedron non-finite vertex", outDegenerate );
            return props;
        }
        refX += vertices[ i ].x * invV;
        refY += vertices[ i ].y * invV;
        refZ += vertices[ i ].z * invV;
    }

    /* Mirtich 1996 / Eberly divergence theorem canonical integrals */
    Float64 int1 = 0.0;
    Float64 intX = 0.0;
    Float64 intY = 0.0;
    Float64 intZ = 0.0;
    Float64 intX2 = 0.0;
    Float64 intY2 = 0.0;
    Float64 intZ2 = 0.0;
    Float64 intXY = 0.0;
    Float64 intYZ = 0.0;
    Float64 intZX = 0.0;

    UInt32 cursor = 0;
    for ( UInt32 f = 0; f < faceCount; ++f )
    {
        const UInt32 fSize = faceSizes[ f ];
        if ( fSize < 3 )
        {
            cursor += fSize;
            continue;
        }
        const UInt32 i0 = faceIndices[ cursor ];
        if ( i0 >= vertexCount )
        {
            MakeUnitSphereFallbackFloat64( props, "polyhedron face index out of range", outDegenerate );
            return props;
        }

        const Float64 x0 = vertices[ i0 ].x - refX;
        const Float64 y0 = vertices[ i0 ].y - refY;
        const Float64 z0 = vertices[ i0 ].z - refZ;

        for ( UInt32 k = 1; k + 1 < fSize; ++k )
        {
            const UInt32 i1 = faceIndices[ cursor + k ];
            const UInt32 i2 = faceIndices[ cursor + k + 1 ];
            if ( i1 >= vertexCount || i2 >= vertexCount )
            {
                MakeUnitSphereFallbackFloat64( props, "polyhedron face index out of range", outDegenerate );
                return props;
            }

            const Float64 x1 = vertices[ i1 ].x - refX;
            const Float64 y1 = vertices[ i1 ].y - refY;
            const Float64 z1 = vertices[ i1 ].z - refZ;

            const Float64 x2 = vertices[ i2 ].x - refX;
            const Float64 y2 = vertices[ i2 ].y - refY;
            const Float64 z2 = vertices[ i2 ].z - refZ;

            const Float64 e1x = x1 - x0;
            const Float64 e1y = y1 - y0;
            const Float64 e1z = z1 - z0;
            const Float64 e2x = x2 - x0;
            const Float64 e2y = y2 - y0;
            const Float64 e2z = z2 - z0;

            const Float64 d0 = e1y * e2z - e1z * e2y;
            const Float64 d1 = e1z * e2x - e1x * e2z;
            const Float64 d2 = e1x * e2y - e1y * e2x;

            /* Subexpressions for x */
            const Float64 t0x = x0 + x1;
            const Float64 f1x = t0x + x2;
            const Float64 t1x = x0 * x0;
            const Float64 t2x = t1x + x1 * t0x;
            const Float64 f2x = t2x + x2 * f1x;
            const Float64 f3x = x0 * t1x + x1 * t2x + x2 * f2x;
            const Float64 g0x = f2x + x0 * ( f1x + x0 );
            const Float64 g1x = f2x + x1 * ( f1x + x1 );
            const Float64 g2x = f2x + x2 * ( f1x + x2 );

            /* Subexpressions for y */
            const Float64 t0y = y0 + y1;
            const Float64 f1y = t0y + y2;
            const Float64 t1y = y0 * y0;
            const Float64 t2y = t1y + y1 * t0y;
            const Float64 f2y = t2y + y2 * f1y;
            const Float64 f3y = y0 * t1y + y1 * t2y + y2 * f2y;
            const Float64 g0y = f2y + y0 * ( f1y + y0 );
            const Float64 g1y = f2y + y1 * ( f1y + y1 );
            const Float64 g2y = f2y + y2 * ( f1y + y2 );

            /* Subexpressions for z */
            const Float64 t0z = z0 + z1;
            const Float64 f1z = t0z + z2;
            const Float64 t1z = z0 * z0;
            const Float64 t2z = t1z + z1 * t0z;
            const Float64 f2z = t2z + z2 * f1z;
            const Float64 f3z = z0 * t1z + z1 * t2z + z2 * f2z;
            const Float64 g0z = f2z + z0 * ( f1z + z0 );
            const Float64 g1z = f2z + z1 * ( f1z + z1 );
            const Float64 g2z = f2z + z2 * ( f1z + z2 );

            int1 += d0 * f1x;
            intX += d0 * f2x;
            intY += d1 * f2y;
            intZ += d2 * f2z;
            intX2 += d0 * f3x;
            intY2 += d1 * f3y;
            intZ2 += d2 * f3z;
            intXY += d0 * ( y0 * g0x + y1 * g1x + y2 * g2x );
            intYZ += d1 * ( z0 * g0y + z1 * g1y + z2 * g2y );
            intZX += d2 * ( x0 * g0z + x1 * g1z + x2 * g2z );
        }
        cursor += fSize;
    }

    Float64 volume = int1 / 6.0;
    if ( !TTraits::IsFinite( volume ) || TTraits::Abs( volume ) <= 1e-18 )
    {
        MakeUnitSphereFallbackFloat64( props, "polyhedron zero volume", outDegenerate );
        return props;
    }

    if ( volume < 0.0 )
    {
        volume = -volume;
        intX = -intX;
        intY = -intY;
        intZ = -intZ;
        intX2 = -intX2;
        intY2 = -intY2;
        intZ2 = -intZ2;
        intXY = -intXY;
        intYZ = -intYZ;
        intZX = -intZX;
    }

    const Float64 mass = density * volume;
    const Float64 comX = ( intX / 24.0 ) / volume;
    const Float64 comY = ( intY / 24.0 ) / volume;
    const Float64 comZ = ( intZ / 24.0 ) / volume;

    const Float64 xx = ( intX2 / 60.0 ) * density;
    const Float64 yy = ( intY2 / 60.0 ) * density;
    const Float64 zz = ( intZ2 / 60.0 ) * density;
    const Float64 xy = ( intXY / 120.0 ) * density;
    const Float64 yz = ( intYZ / 120.0 ) * density;
    const Float64 zx = ( intZX / 120.0 ) * density;

    /* Inertia about reference mean, then shifted to centre of mass */
    MATH::CTMatrix3D< Float64 > inertia;
    inertia( 0, 0 ) = ( yy + zz ) - mass * ( comY * comY + comZ * comZ );
    inertia( 1, 1 ) = ( xx + zz ) - mass * ( comX * comX + comZ * comZ );
    inertia( 2, 2 ) = ( xx + yy ) - mass * ( comX * comX + comY * comY );

    const Float64 ixy = -xy + mass * comX * comY;
    const Float64 iyz = -yz + mass * comY * comZ;
    const Float64 izx = -zx + mass * comZ * comX;
    inertia( 0, 1 ) = ixy;
    inertia( 1, 0 ) = ixy;
    inertia( 1, 2 ) = iyz;
    inertia( 2, 1 ) = iyz;
    inertia( 0, 2 ) = izx;
    inertia( 2, 0 ) = izx;

    props.m_mass = mass;
    props.m_centreOfMass = MATH::CTVector3D< Float64 >( comX + refX, comY + refY, comZ + refZ );
    props.m_inertia = inertia;
    ComputePrincipalFrameFloat64( props.m_inertia, props.m_principalInertia, props.m_principalRotation );

    if ( !props.IsValid() )
    {
        MakeUnitSphereFallbackFloat64( props, "polyhedron invalid inertia", outDegenerate );
    }
    return props;
}

/*-------------------------------------------------------------------------*/

CTMassProperties< Float64 >
CMassPropertiesFunctions::CombineCompoundFloat64( const CTMassProperties< Float64 >* childMassProps,
                                                  const MATH::CTTransform3D< Float64 >* childTransforms,
                                                  UInt32 childCount,
                                                  bool* outDegenerate )
{GUCEF_TRACE;

    typedef MATH::CTNumericTraits< Float64 > TTraits;
    CTMassProperties< Float64 > props;
    if ( GUCEF_NULL != outDegenerate )
        *outDegenerate = false;

    if ( GUCEF_NULL == childMassProps || GUCEF_NULL == childTransforms || 0 == childCount )
    {
        MakeUnitSphereFallbackFloat64( props, "compound empty children", outDegenerate );
        return props;
    }

    Float64 totalMass = 0.0;
    MATH::CTVector3D< Float64 > weightedCom;

    for ( UInt32 i = 0; i < childCount; ++i )
    {
        const Float64 s = TTraits::Abs( childTransforms[ i ].scale.x );
        const Float64 s3 = s * s * s;
        const Float64 m = childMassProps[ i ].m_mass * s3;
        if ( !TTraits::IsFinite( m ) || !( m > 0.0 ) )
            continue;
        const MATH::CTVector3D< Float64 > childCom = childTransforms[ i ].TransformPoint( MATH::CTPoint3D< Float64 >( childMassProps[ i ].m_centreOfMass ) ).ToPositionVector();
        totalMass += m;
        weightedCom = weightedCom + childCom * m;
    }

    if ( !TTraits::IsFinite( totalMass ) || !( totalMass > 0.0 ) )
    {
        MakeUnitSphereFallbackFloat64( props, "compound zero total mass", outDegenerate );
        return props;
    }

    const MATH::CTVector3D< Float64 > com = weightedCom / totalMass;
    MATH::CTMatrix3D< Float64 > totalInertia = MATH::CTMatrix3D< Float64 >::Zero();

    for ( UInt32 i = 0; i < childCount; ++i )
    {
        const Float64 s = TTraits::Abs( childTransforms[ i ].scale.x );
        const Float64 s2 = s * s;
        const Float64 s3 = s2 * s;
        const Float64 s5 = s3 * s2;
        const Float64 m = childMassProps[ i ].m_mass * s3;
        if ( !TTraits::IsFinite( m ) || !( m > 0.0 ) )
            continue;
        const MATH::CTMatrix3D< Float64 > rot = childTransforms[ i ].rotation.ToRotationMatrix3D();
        const MATH::CTMatrix3D< Float64 > childInertia = RotateInertiaFloat64( childMassProps[ i ].m_inertia * s5, rot );
        const MATH::CTVector3D< Float64 > childCom = childTransforms[ i ].TransformPoint( MATH::CTPoint3D< Float64 >( childMassProps[ i ].m_centreOfMass ) ).ToPositionVector();
        totalInertia = totalInertia + ShiftInertiaFloat64( childInertia, m, childCom - com );
    }

    props.m_mass = totalMass;
    props.m_centreOfMass = com;
    props.m_inertia = totalInertia;
    ComputePrincipalFrameFloat64( props.m_inertia, props.m_principalInertia, props.m_principalRotation );
    return props;
}

/*-------------------------------------------------------------------------*/

template < typename T >
MATH::CTMatrix3D< T >
CMassPropertiesFunctions::ShiftInertia( const MATH::CTMatrix3D< T >& inertia,
                                        const T& mass,
                                        const MATH::CTVector3D< T >& offset )
{GUCEF_TRACE;

    const T xx = offset.x * offset.x;
    const T yy = offset.y * offset.y;
    const T zz = offset.z * offset.z;
    const T xy = offset.x * offset.y;
    const T yz = offset.y * offset.z;
    const T zx = offset.z * offset.x;

    MATH::CTMatrix3D< T > shifted( inertia );
    shifted( 0, 0 ) = shifted( 0, 0 ) + mass * ( yy + zz );
    shifted( 1, 1 ) = shifted( 1, 1 ) + mass * ( xx + zz );
    shifted( 2, 2 ) = shifted( 2, 2 ) + mass * ( xx + yy );

    const T ixy = shifted( 0, 1 ) - mass * xy;
    const T iyz = shifted( 1, 2 ) - mass * yz;
    const T izx = shifted( 0, 2 ) - mass * zx;
    shifted( 0, 1 ) = ixy;
    shifted( 1, 0 ) = ixy;
    shifted( 1, 2 ) = iyz;
    shifted( 2, 1 ) = iyz;
    shifted( 0, 2 ) = izx;
    shifted( 2, 0 ) = izx;
    return shifted;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CMassPropertiesFunctions::ComputeSphere( const T& radius, const T& density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< T > TTraits;
    CTMassProperties< T > result;
    ConvertMassProperties( ComputeSphereFloat64( TTraits::ToFloat64( radius ), TTraits::ToFloat64( density ), outDegenerate ), result );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CMassPropertiesFunctions::ComputeCapsule( const T& radius, const T& halfHeight, const T& density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< T > TTraits;
    CTMassProperties< T > result;
    ConvertMassProperties( ComputeCapsuleFloat64( TTraits::ToFloat64( radius ), TTraits::ToFloat64( halfHeight ), TTraits::ToFloat64( density ), outDegenerate ), result );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CMassPropertiesFunctions::ComputeBox( const MATH::CTVector3D< T >& halfExtents, const T& density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< T > TTraits;
    const MATH::CTVector3D< Float64 > he64( TTraits::ToFloat64( halfExtents.x ),
                                            TTraits::ToFloat64( halfExtents.y ),
                                            TTraits::ToFloat64( halfExtents.z ) );
    CTMassProperties< T > result;
    ConvertMassProperties( ComputeBoxFloat64( he64, TTraits::ToFloat64( density ), outDegenerate ), result );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CMassPropertiesFunctions::ComputeCylinder( const T& radius, const T& halfHeight, const T& density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< T > TTraits;
    CTMassProperties< T > result;
    ConvertMassProperties( ComputeCylinderFloat64( TTraits::ToFloat64( radius ), TTraits::ToFloat64( halfHeight ), TTraits::ToFloat64( density ), outDegenerate ), result );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CMassPropertiesFunctions::ComputeCone( const T& radius, const T& height, const T& density, bool* outDegenerate )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< T > TTraits;
    CTMassProperties< T > result;
    ConvertMassProperties( ComputeConeFloat64( TTraits::ToFloat64( radius ), TTraits::ToFloat64( height ), TTraits::ToFloat64( density ), outDegenerate ), result );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CMassPropertiesFunctions::ComputePolyhedron( const MATH::CTPoint3D< T >* vertices,
                                             UInt32 vertexCount,
                                             const UInt32* faceIndices,
                                             const UInt32* faceSizes,
                                             UInt32 faceCount,
                                             const T& density,
                                             bool* outDegenerate )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< T > TTraits;
    GUCEF::vector< MATH::CTPoint3D< Float64 > > verts64;
    if ( GUCEF_NULL != vertices && vertexCount > 0 )
    {
        verts64.reserve( vertexCount );
        for ( UInt32 i = 0; i < vertexCount; ++i )
        {
            verts64.push_back( MATH::CTPoint3D< Float64 >( TTraits::ToFloat64( vertices[ i ].x ),
                                                           TTraits::ToFloat64( vertices[ i ].y ),
                                                           TTraits::ToFloat64( vertices[ i ].z ) ) );
        }
    }

    CTMassProperties< T > result;
    ConvertMassProperties( ComputePolyhedronFloat64( verts64.empty() ? GUCEF_NULL : &verts64[ 0 ],
                                                     vertexCount,
                                                     faceIndices,
                                                     faceSizes,
                                                     faceCount,
                                                     TTraits::ToFloat64( density ),
                                                     outDegenerate ),
                           result );
    return result;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTMassProperties< T >
CMassPropertiesFunctions::CombineCompound( const CTMassProperties< T >* childMassProps,
                                           const MATH::CTTransform3D< T >* childTransforms,
                                           UInt32 childCount,
                                           bool* outDegenerate )
{GUCEF_TRACE;

    typedef CTPhysicsKindTraits< T > TTraits;
    GUCEF::vector< CTMassProperties< Float64 > > props64;
    GUCEF::vector< MATH::CTTransform3D< Float64 > > xforms64;
    if ( GUCEF_NULL != childMassProps && GUCEF_NULL != childTransforms && childCount > 0 )
    {
        props64.reserve( childCount );
        xforms64.reserve( childCount );
        for ( UInt32 i = 0; i < childCount; ++i )
        {
            CTMassProperties< Float64 > p;
            p.m_mass = TTraits::ToFloat64( childMassProps[ i ].m_mass );
            p.m_centreOfMass = MATH::CTVector3D< Float64 >( TTraits::ToFloat64( childMassProps[ i ].m_centreOfMass.x ),
                                                            TTraits::ToFloat64( childMassProps[ i ].m_centreOfMass.y ),
                                                            TTraits::ToFloat64( childMassProps[ i ].m_centreOfMass.z ) );
            for ( UInt32 r = 0; r < 3; ++r )
            {
                for ( UInt32 c = 0; c < 3; ++c )
                    p.m_inertia( r, c ) = TTraits::ToFloat64( childMassProps[ i ].m_inertia( r, c ) );
            }
            p.m_principalInertia = MATH::CTVector3D< Float64 >( TTraits::ToFloat64( childMassProps[ i ].m_principalInertia.x ),
                                                                TTraits::ToFloat64( childMassProps[ i ].m_principalInertia.y ),
                                                                TTraits::ToFloat64( childMassProps[ i ].m_principalInertia.z ) );
            p.m_principalRotation = MATH::CTQuaternion< Float64 >::FromXYZW( TTraits::ToFloat64( childMassProps[ i ].m_principalRotation.x ),
                                                                             TTraits::ToFloat64( childMassProps[ i ].m_principalRotation.y ),
                                                                             TTraits::ToFloat64( childMassProps[ i ].m_principalRotation.z ),
                                                                             TTraits::ToFloat64( childMassProps[ i ].m_principalRotation.w ) );
            props64.push_back( p );

            const MATH::CTTransform3D< T >& srcT = childTransforms[ i ];
            MATH::CTTransform3D< Float64 > xf;
            xf.position = MATH::CTVector3D< Float64 >( TTraits::ToFloat64( srcT.position.x ),
                                                       TTraits::ToFloat64( srcT.position.y ),
                                                       TTraits::ToFloat64( srcT.position.z ) );
            xf.rotation = MATH::CTQuaternion< Float64 >::FromXYZW( TTraits::ToFloat64( srcT.rotation.x ),
                                                                   TTraits::ToFloat64( srcT.rotation.y ),
                                                                   TTraits::ToFloat64( srcT.rotation.z ),
                                                                   TTraits::ToFloat64( srcT.rotation.w ) );
            xf.scale = MATH::CTVector3D< Float64 >( TTraits::ToFloat64( srcT.scale.x ),
                                                    TTraits::ToFloat64( srcT.scale.y ),
                                                    TTraits::ToFloat64( srcT.scale.z ) );
            xforms64.push_back( xf );
        }
    }

    CTMassProperties< T > result;
    ConvertMassProperties( CombineCompoundFloat64( props64.empty() ? GUCEF_NULL : &props64[ 0 ],
                                                   xforms64.empty() ? GUCEF_NULL : &xforms64[ 0 ],
                                                   childCount,
                                                   outDegenerate ),
                           result );
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE MATH::CTMatrix3D< Float32 > CMassPropertiesFunctions::ShiftInertia< Float32 >( const MATH::CTMatrix3D< Float32 >&, const Float32&, const MATH::CTVector3D< Float32 >& );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE MATH::CTMatrix3D< Float64 > CMassPropertiesFunctions::ShiftInertia< Float64 >( const MATH::CTMatrix3D< Float64 >&, const Float64&, const MATH::CTVector3D< Float64 >& );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE MATH::CTMatrix3D< MATH::TFixed32_32 > CMassPropertiesFunctions::ShiftInertia< MATH::TFixed32_32 >( const MATH::CTMatrix3D< MATH::TFixed32_32 >&, const MATH::TFixed32_32&, const MATH::CTVector3D< MATH::TFixed32_32 >& );

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeSphere< Float32 >( const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeSphere< Float64 >( const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeSphere< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeCapsule< Float32 >( const Float32&, const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeCapsule< Float64 >( const Float64&, const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeCapsule< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeBox< Float32 >( const MATH::CTVector3D< Float32 >&, const Float32&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeBox< Float64 >( const MATH::CTVector3D< Float64 >&, const Float64&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeBox< MATH::TFixed32_32 >( const MATH::CTVector3D< MATH::TFixed32_32 >&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeCylinder< Float32 >( const Float32&, const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeCylinder< Float64 >( const Float64&, const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeCylinder< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputeCone< Float32 >( const Float32&, const Float32&, const Float32&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputeCone< Float64 >( const Float64&, const Float64&, const Float64&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputeCone< MATH::TFixed32_32 >( const MATH::TFixed32_32&, const MATH::TFixed32_32&, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::ComputePolyhedron< Float32 >( const MATH::CTPoint3D< Float32 >*, UInt32, const UInt32*, const UInt32*, UInt32, const Float32&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::ComputePolyhedron< Float64 >( const MATH::CTPoint3D< Float64 >*, UInt32, const UInt32*, const UInt32*, UInt32, const Float64&, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::ComputePolyhedron< MATH::TFixed32_32 >( const MATH::CTPoint3D< MATH::TFixed32_32 >*, UInt32, const UInt32*, const UInt32*, UInt32, const MATH::TFixed32_32&, bool* );

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float32 > CMassPropertiesFunctions::CombineCompound< Float32 >( const CTMassProperties< Float32 >*, const MATH::CTTransform3D< Float32 >*, UInt32, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< Float64 > CMassPropertiesFunctions::CombineCompound< Float64 >( const CTMassProperties< Float64 >*, const MATH::CTTransform3D< Float64 >*, UInt32, bool* );
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE CTMassProperties< MATH::TFixed32_32 > CMassPropertiesFunctions::CombineCompound< MATH::TFixed32_32 >( const CTMassProperties< MATH::TFixed32_32 >*, const MATH::CTTransform3D< MATH::TFixed32_32 >*, UInt32, bool* );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
