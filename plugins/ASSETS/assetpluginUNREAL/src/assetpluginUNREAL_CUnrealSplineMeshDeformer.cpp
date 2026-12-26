/*
 *  assetpluginUNREAL: Deforms mesh data along the spline of a SplineMeshComponent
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

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H
#include "assetpluginUNREAL_CUnrealSplineMeshDeformer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHDEFORMER_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_CTHERMITESPLINE_H
#include "gucefMATH_CTHermiteSpline.h"
#define GUCEF_MATH_CTHERMITESPLINE_H
#endif /* GUCEF_MATH_CTHERMITESPLINE_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_ANGLEFUNCTIONS_H
#include "gucefMATH_AngleFunctions.h"
#define GUCEF_MATH_ANGLEFUNCTIONS_H
#endif /* GUCEF_MATH_ANGLEFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat64Vector3D TVector;

static const Float64 SmallNumber = 1e-8;
static const Float64 MaxSplineExtrapolation = 4.0;

/*-------------------------------------------------------------------------*/

static TVector
ToVector( const Float64 values[ 3 ] )
{GUCEF_TRACE;

    return TVector( values[ 0 ], values[ 1 ], values[ 2 ] );
}

/*-------------------------------------------------------------------------*/

static void
FromVector( const TVector& vector, Float64 values[ 3 ] )
{GUCEF_TRACE;

    values[ 0 ] = vector.x;
    values[ 1 ] = vector.y;
    values[ 2 ] = vector.z;
}

/*-------------------------------------------------------------------------*/

/** The unit vector, or the zero vector for one that is too short to have a direction */
static TVector
SafeNormal( const TVector& vector )
{GUCEF_TRACE;

    if ( vector.GetSquaredLength() < SmallNumber )
        return TVector();
    return vector.Normalized();
}

/*-------------------------------------------------------------------------*/

static bool
IsFiniteNumber( Float64 value )
{GUCEF_TRACE;

    return value == value && value - value == 0.0;
}

/*-------------------------------------------------------------------------*/

/** The index of the forward axis and of the two cross section axes of the mesh, in the cyclic order of the engine */
static void
GetAxes( const CUnrealSplineMeshParams& params, UInt32& dirAxis, UInt32& xAxis, UInt32& yAxis )
{GUCEF_TRACE;

    dirAxis = (UInt32) params.forwardAxis;
    xAxis = ( dirAxis + 1 ) % 3;
    yAxis = ( dirAxis + 2 ) % 3;
}

/*-------------------------------------------------------------------------*/

static void
GetDefaultRange( const CUnrealSplineMeshParams& params, Float64& minT, Float64& maxT )
{GUCEF_TRACE;

    if ( CUnrealSplineMeshDeformer::HasBoundary( params ) )
    {
        minT = -MaxSplineExtrapolation;
        maxT = MaxSplineExtrapolation;
    }
    else
    {
        minT = 0.0;
        maxT = 1.0;
    }
}

/*-------------------------------------------------------------------------*/

/** The frame of the slice (position, direction, xVec, yVec, scale) at alpha: the evaluation of the engine per vertex */
static void
ComputeSlice( const CUnrealSplineMeshParams& params, Float64 alpha, Float64 minT, Float64 maxT, TVector& position, TVector& direction, TVector& xVec, TVector& yVec, Float64 scale[ 2 ] )
{GUCEF_TRACE;

    const TVector startPos = ToVector( params.startPos );
    const TVector startTangent = ToVector( params.startTangent );
    const TVector endPos = ToVector( params.endPos );
    const TVector endTangent = ToVector( params.endTangent );

    const Float64 hermiteAlpha = params.smoothInterpRollScale ? MATH::SmoothStep( 0.0, 1.0, alpha ) : alpha;

    // linear continuation along the end tangent outside the range, so that the mesh does not curve back on itself
    if ( alpha < minT )
    {
        const TVector tangent = MATH::HermiteDerivative( startPos, startTangent, endPos, endTangent, minT );
        position = MATH::HermiteEvaluate( startPos, startTangent, endPos, endTangent, minT ) + tangent * ( alpha - minT );
        direction = SafeNormal( tangent );
    }
    else
    if ( alpha > maxT )
    {
        const TVector tangent = MATH::HermiteDerivative( startPos, startTangent, endPos, endTangent, maxT );
        position = MATH::HermiteEvaluate( startPos, startTangent, endPos, endTangent, maxT ) + tangent * ( alpha - maxT );
        direction = SafeNormal( tangent );
    }
    else
    {
        position = MATH::HermiteEvaluate( startPos, startTangent, endPos, endTangent, alpha );
        direction = SafeNormal( MATH::HermiteDerivative( startPos, startTangent, endPos, endTangent, alpha ) );
    }

    const TVector baseX = SafeNormal( ToVector( params.splineUpDir ).Cross( direction ) );
    const TVector baseY = SafeNormal( direction.Cross( baseX ) );

    // the offset of the slice in its own plane
    const Float64 offsetX = MATH::Lerp( params.startOffset[ 0 ], params.endOffset[ 0 ], hermiteAlpha );
    const Float64 offsetY = MATH::Lerp( params.startOffset[ 1 ], params.endOffset[ 1 ], hermiteAlpha );
    position += baseX * offsetX;
    position += baseY * offsetY;

    const Float64 roll = MATH::Lerp( params.startRoll, params.endRoll, hermiteAlpha );
    const Float64 cosine = MATH::Cos( MATH::TFloat64Radian( roll ) );
    const Float64 sine = MATH::Sin( MATH::TFloat64Radian( roll ) );
    xVec = baseX * cosine - baseY * sine;
    yVec = baseY * cosine + baseX * sine;

    scale[ 0 ] = MATH::Lerp( params.startScale[ 0 ], params.endScale[ 0 ], hermiteAlpha );
    scale[ 1 ] = MATH::Lerp( params.startScale[ 1 ], params.endScale[ 1 ], hermiteAlpha );
}

/*-------------------------------------------------------------------------*/

static Float64
InverseOrOne( Float64 value )
{GUCEF_TRACE;

    return fabs( value ) < SmallNumber ? 1.0 : 1.0 / value;
}

/*-------------------------------------------------------------------------*/

/**
 *  A vector of the mesh (component space) carried by the linear part of the slice: its component along the forward axis goes onto
 *  the spline direction, the two cross section components onto xVec and yVec, scaled. With 'inverseTranspose' the scale divides
 *  instead of multiplies: the transformation of normals.
 */
static TVector
CarryVector( const CUnrealSplineMeshParams& params, const TVector& direction, const TVector& xVec, const TVector& yVec, const Float64 scale[ 2 ], bool inverseTranspose, const Float64 vector[ 3 ] )
{GUCEF_TRACE;

    UInt32 dirAxis = 0, xAxis = 1, yAxis = 2;
    GetAxes( params, dirAxis, xAxis, yAxis );
    const Float64 scaleX = inverseTranspose ? InverseOrOne( scale[ 0 ] ) : scale[ 0 ];
    const Float64 scaleY = inverseTranspose ? InverseOrOne( scale[ 1 ] ) : scale[ 1 ];
    return direction * vector[ dirAxis ] + xVec * ( scaleX * vector[ xAxis ] ) + yVec * ( scaleY * vector[ yAxis ] );
}

/*-------------------------------------------------------------------------*/

/** The frame of the slice at the vertex 'point' of the mesh */
static void
ComputeVertexSlice( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, Float64 minT, Float64 maxT, const Float64 point[ 3 ], TVector& position, TVector& direction, TVector& xVec, TVector& yVec, Float64 scale[ 2 ] )
{GUCEF_TRACE;

    UInt32 dirAxis = 0, xAxis = 1, yAxis = 2;
    GetAxes( params, dirAxis, xAxis, yAxis );
    const Float64 alpha = ( point[ dirAxis ] - minZ ) * scaleZ;
    ComputeSlice( params, alpha, minT, maxT, position, direction, xVec, yVec, scale );
}

/*-------------------------------------------------------------------------*/

static bool
IsStreamSize( const GUCEF::vector< Float32 >& stream, size_t expectedSize )
{GUCEF_TRACE;

    return stream.empty() || stream.size() == expectedSize;
}

/*-------------------------------------------------------------------------*/

static void
CarryStream( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, Float64 minT, Float64 maxT, const GUCEF::vector< Float32 >& positions,
             bool inverseTranspose, bool normalise, UInt32 stride, GUCEF::vector< Float32 >& stream )
{GUCEF_TRACE;

    if ( stream.empty() )
        return;
    const size_t vertexCount = positions.size() / 3;
    for ( size_t i=0; i<vertexCount; ++i )
    {
        const Float64 point[ 3 ] = { positions[ i * 3 ], positions[ i * 3 + 1 ], positions[ i * 3 + 2 ] };
        TVector position, direction, xVec, yVec;
        Float64 scale[ 2 ] = { 1.0, 1.0 };
        ComputeVertexSlice( params, minZ, scaleZ, minT, maxT, point, position, direction, xVec, yVec, scale );

        Float32* element = &stream[ i * stride ];
        const Float64 vector[ 3 ] = { element[ 0 ], element[ 1 ], element[ 2 ] };
        TVector carried = CarryVector( params, direction, xVec, yVec, scale, inverseTranspose, vector );
        if ( normalise )
        {
            const TVector unit = SafeNormal( carried );
            if ( unit.GetSquaredLength() > 0.0 )
                carried = unit;
            else
                carried = ToVector( vector );
        }
        element[ 0 ] = (Float32) carried.x;
        element[ 1 ] = (Float32) carried.y;
        element[ 2 ] = (Float32) carried.z;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::HasBoundary( const CUnrealSplineMeshParams& params )
{GUCEF_TRACE;

    return fabs( params.splineBoundaryMax - params.splineBoundaryMin ) > SmallNumber;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::ComputeMinAndScale( const CUnrealSplineMeshParams& params, const Float64 boundsOrigin[ 3 ], const Float64 boundsExtent[ 3 ], Float64& minZ, Float64& scaleZ )
{GUCEF_TRACE;

    if ( HasBoundary( params ) )
    {
        minZ = params.splineBoundaryMin;
        scaleZ = 1.0 / ( params.splineBoundaryMax - params.splineBoundaryMin );
        return true;
    }

    UInt32 dirAxis = 0, xAxis = 1, yAxis = 2;
    GetAxes( params, dirAxis, xAxis, yAxis );
    const Float64 extent = boundsExtent[ dirAxis ];
    if ( !IsFiniteNumber( extent ) || !IsFiniteNumber( boundsOrigin[ dirAxis ] ) || extent <= SmallNumber )
        return false;
    minZ = boundsOrigin[ dirAxis ] - extent;
    scaleZ = 0.5 / extent;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::ComputeSplineRange( const CUnrealSplineMeshParams& params, const Float64 boundsOrigin[ 3 ], const Float64 boundsExtent[ 3 ], Float64& minT, Float64& maxT )
{GUCEF_TRACE;

    if ( !HasBoundary( params ) )
    {
        minT = 0.0;
        maxT = 1.0;
        return true;
    }

    UInt32 dirAxis = 0, xAxis = 1, yAxis = 2;
    GetAxes( params, dirAxis, xAxis, yAxis );
    if ( !IsFiniteNumber( boundsOrigin[ dirAxis ] ) || !IsFiniteNumber( boundsExtent[ dirAxis ] ) )
        return false;
    const Float64 boundMin = boundsOrigin[ dirAxis ] - boundsExtent[ dirAxis ];
    const Float64 boundMax = boundsOrigin[ dirAxis ] + boundsExtent[ dirAxis ];
    const Float64 length = params.splineBoundaryMax - params.splineBoundaryMin;
    const Float64 boundMinT = ( boundMin - params.splineBoundaryMin ) / length;
    const Float64 boundMaxT = ( boundMax - params.splineBoundaryMin ) / length;
    minT = MATH::Clamp( boundMinT, -MaxSplineExtrapolation, MaxSplineExtrapolation );
    maxT = MATH::Clamp( boundMaxT, -MaxSplineExtrapolation, MaxSplineExtrapolation );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::EvaluateSlice( const CUnrealSplineMeshParams& params, Float64 alpha, Float64 position[ 3 ], Float64 xVec[ 3 ], Float64 yVec[ 3 ], Float64 direction[ 3 ], Float64 scale[ 2 ] )
{GUCEF_TRACE;

    Float64 minT = 0.0, maxT = 1.0;
    GetDefaultRange( params, minT, maxT );
    return EvaluateSlice( params, alpha, minT, maxT, position, xVec, yVec, direction, scale );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::EvaluateSlice( const CUnrealSplineMeshParams& params, Float64 alpha, Float64 minT, Float64 maxT, Float64 position[ 3 ], Float64 xVec[ 3 ], Float64 yVec[ 3 ], Float64 direction[ 3 ], Float64 scale[ 2 ] )
{GUCEF_TRACE;

    if ( !IsFiniteNumber( alpha ) || !IsFiniteNumber( minT ) || !IsFiniteNumber( maxT ) || minT > maxT )
        return false;

    TVector slicePosition, sliceDirection, sliceX, sliceY;
    Float64 sliceScale[ 2 ] = { 1.0, 1.0 };
    ComputeSlice( params, alpha, minT, maxT, slicePosition, sliceDirection, sliceX, sliceY, sliceScale );
    FromVector( slicePosition, position );
    FromVector( sliceX, xVec );
    FromVector( sliceY, yVec );
    FromVector( sliceDirection, direction );
    scale[ 0 ] = sliceScale[ 0 ];
    scale[ 1 ] = sliceScale[ 1 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::DeformPoint( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, const Float64 point[ 3 ], Float64 result[ 3 ] )
{GUCEF_TRACE;

    Float64 minT = 0.0, maxT = 1.0;
    GetDefaultRange( params, minT, maxT );
    return DeformPoint( params, minZ, scaleZ, minT, maxT, point, result );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::DeformPoint( const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, Float64 minT, Float64 maxT, const Float64 point[ 3 ], Float64 result[ 3 ] )
{GUCEF_TRACE;

    if ( !IsFiniteNumber( minZ ) || !IsFiniteNumber( scaleZ ) || !IsFiniteNumber( minT ) || !IsFiniteNumber( maxT ) || minT > maxT )
        return false;

    TVector position, direction, xVec, yVec;
    Float64 scale[ 2 ] = { 1.0, 1.0 };
    ComputeVertexSlice( params, minZ, scaleZ, minT, maxT, point, position, direction, xVec, yVec, scale );

    UInt32 dirAxis = 0, xAxis = 1, yAxis = 2;
    GetAxes( params, dirAxis, xAxis, yAxis );
    FromVector( position + xVec * ( scale[ 0 ] * point[ xAxis ] ) + yVec * ( scale[ 1 ] * point[ yAxis ] ), result );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::DeformSubMesh( ASSETCONVERTER::CAssetSubMesh& subMesh, const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ )
{GUCEF_TRACE;

    Float64 minT = 0.0, maxT = 1.0;
    GetDefaultRange( params, minT, maxT );
    return DeformSubMesh( subMesh, params, minZ, scaleZ, minT, maxT );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshDeformer::DeformSubMesh( ASSETCONVERTER::CAssetSubMesh& subMesh, const CUnrealSplineMeshParams& params, Float64 minZ, Float64 scaleZ, Float64 minT, Float64 maxT )
{GUCEF_TRACE;

    if ( !IsFiniteNumber( minZ ) || !IsFiniteNumber( scaleZ ) || !IsFiniteNumber( minT ) || !IsFiniteNumber( maxT ) || minT > maxT )
        return false;

    // every stream is checked before the first one changes
    if ( 0 != subMesh.m_positions.size() % 3 )
        return false;
    const size_t vertexCount = subMesh.m_positions.size() / 3;
    if ( !IsStreamSize( subMesh.m_normals, vertexCount * 3 ) || !IsStreamSize( subMesh.m_tangents, vertexCount * 4 ) )
        return false;
    for ( size_t m=0; m<subMesh.m_morphTargets.size(); ++m )
    {
        const ASSETCONVERTER::CAssetMorphTarget& target = subMesh.m_morphTargets[ m ];
        if ( !IsStreamSize( target.positionDeltas, vertexCount * 3 ) || !IsStreamSize( target.normalDeltas, vertexCount * 3 ) || !IsStreamSize( target.tangentDeltas, vertexCount * 3 ) )
            return false;
    }

    // directions and deltas use the undeformed positions to find their slice: they go first
    CarryStream( params, minZ, scaleZ, minT, maxT, subMesh.m_positions, true, true, 3, subMesh.m_normals );
    CarryStream( params, minZ, scaleZ, minT, maxT, subMesh.m_positions, false, true, 4, subMesh.m_tangents );
    for ( size_t m=0; m<subMesh.m_morphTargets.size(); ++m )
    {
        ASSETCONVERTER::CAssetMorphTarget& target = subMesh.m_morphTargets[ m ];
        CarryStream( params, minZ, scaleZ, minT, maxT, subMesh.m_positions, false, false, 3, target.positionDeltas );
        CarryStream( params, minZ, scaleZ, minT, maxT, subMesh.m_positions, true, false, 3, target.normalDeltas );
        CarryStream( params, minZ, scaleZ, minT, maxT, subMesh.m_positions, false, false, 3, target.tangentDeltas );
    }

    for ( size_t i=0; i<vertexCount; ++i )
    {
        const Float64 point[ 3 ] = { subMesh.m_positions[ i * 3 ], subMesh.m_positions[ i * 3 + 1 ], subMesh.m_positions[ i * 3 + 2 ] };
        Float64 result[ 3 ];
        DeformPoint( params, minZ, scaleZ, minT, maxT, point, result );
        subMesh.m_positions[ i * 3 ] = (Float32) result[ 0 ];
        subMesh.m_positions[ i * 3 + 1 ] = (Float32) result[ 1 ];
        subMesh.m_positions[ i * 3 + 2 ] = (Float32) result[ 2 ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
