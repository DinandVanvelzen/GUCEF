/*
 *  assetpluginUNREAL: The parameters of a SplineMeshComponent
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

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

static bool
IsFiniteNumber( Float64 value )
{GUCEF_TRACE;

    return value == value && value - value == 0.0;
}

/*-------------------------------------------------------------------------*/

static bool
ReadVector( const CUnrealObjectProperties& properties, const CORE::CString& path, UInt32 componentCount, Float64* values )
{GUCEF_TRACE;

    static const char* const labels[] = { "x", "y", "z" };
    if ( !properties.Has( path ) )
        return true;
    bool allFinite = true;
    for ( UInt32 c=0; c<componentCount; ++c )
    {
        values[ c ] = properties.GetComponent( path, labels[ c ], values[ c ] );
        allFinite = allFinite && IsFiniteNumber( values[ c ] );
    }
    return allFinite;
}

/*-------------------------------------------------------------------------*/

static bool
ReadAxis( const CUnrealObjectProperties& properties, const CORE::CString& path, CUnrealSplineMeshParams::EAxis& axis )
{GUCEF_TRACE;

    if ( !properties.Has( path ) )
        return true;

    // the enumerator is stored as a name, "X" or "ESplineMeshAxis::X", or as the byte of the enumerator
    CORE::CString text = properties.GetString( path );
    const Int32 scope = text.HasSubstr( "::", true );
    if ( scope >= 0 )
        text = text.SubstrToIndex( (UInt32) scope + 2, false );
    if ( text == "X" )
        axis = CUnrealSplineMeshParams::AXIS_X;
    else
    if ( text == "Y" )
        axis = CUnrealSplineMeshParams::AXIS_Y;
    else
    if ( text == "Z" )
        axis = CUnrealSplineMeshParams::AXIS_Z;
    else
    {
        const Int32 index = properties.GetInt32( path, -1 );
        if ( index < 0 || index > 2 )
            return false;
        axis = (CUnrealSplineMeshParams::EAxis) index;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
AppendRounded( CORE::CString& key, Float64 value )
{GUCEF_TRACE;

    // 1e-4 steps; no negative zero
    const Int64 rounded = (Int64) floor( value * 10000.0 + 0.5 );
    key += CORE::Int64ToString( rounded );
    key += ';';
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealSplineMeshParams::CUnrealSplineMeshParams( void )
    : startRoll( 0.0 )
    , endRoll( 0.0 )
    , forwardAxis( AXIS_X )
    , smoothInterpRollScale( false )
    , splineBoundaryMin( 0.0 )
    , splineBoundaryMax( 0.0 )
{GUCEF_TRACE;

    startPos[ 0 ] = startPos[ 1 ] = startPos[ 2 ] = 0.0;
    startTangent[ 0 ] = 100.0; startTangent[ 1 ] = 0.0; startTangent[ 2 ] = 0.0;
    startScale[ 0 ] = startScale[ 1 ] = 1.0;
    startOffset[ 0 ] = startOffset[ 1 ] = 0.0;
    endPos[ 0 ] = 100.0; endPos[ 1 ] = 0.0; endPos[ 2 ] = 0.0;
    endTangent[ 0 ] = 100.0; endTangent[ 1 ] = 0.0; endTangent[ 2 ] = 0.0;
    endScale[ 0 ] = endScale[ 1 ] = 1.0;
    endOffset[ 0 ] = endOffset[ 1 ] = 0.0;
    splineUpDir[ 0 ] = 0.0; splineUpDir[ 1 ] = 0.0; splineUpDir[ 2 ] = 1.0;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSplineMeshParams::Read( const CUnrealObjectProperties& properties, UInt32 ue4Version )
{GUCEF_TRACE;

    bool ok = true;

    // the spline parameters: a struct property of the component, the members of which hold their default when not written
    ok = ReadVector( properties, "SplineParams/StartPos", 3, startPos ) && ok;
    ok = ReadVector( properties, "SplineParams/StartTangent", 3, startTangent ) && ok;
    ok = ReadVector( properties, "SplineParams/StartScale", 2, startScale ) && ok;
    ok = ReadVector( properties, "SplineParams/StartOffset", 2, startOffset ) && ok;
    ok = ReadVector( properties, "SplineParams/EndPos", 3, endPos ) && ok;
    ok = ReadVector( properties, "SplineParams/EndTangent", 3, endTangent ) && ok;
    ok = ReadVector( properties, "SplineParams/EndScale", 2, endScale ) && ok;
    ok = ReadVector( properties, "SplineParams/EndOffset", 2, endOffset ) && ok;
    startRoll = properties.GetDouble( "SplineParams/StartRoll", startRoll );
    endRoll = properties.GetDouble( "SplineParams/EndRoll", endRoll );

    ok = ReadAxis( properties, "ForwardAxis", forwardAxis ) && ok;
    ok = ReadVector( properties, "SplineUpDir", 3, splineUpDir ) && ok;
    smoothInterpRollScale = properties.GetBool( "bSmoothInterpRollScale", smoothInterpRollScale );
    splineBoundaryMin = properties.GetDouble( "SplineBoundaryMin", splineBoundaryMin );
    splineBoundaryMax = properties.GetDouble( "SplineBoundaryMax", splineBoundaryMax );

    ok = IsFiniteNumber( startRoll ) && IsFiniteNumber( endRoll ) && IsFiniteNumber( splineBoundaryMin ) && IsFiniteNumber( splineBoundaryMax ) && ok;

    // packages from before the orientation change of the component hold the mesh axis along Z with rolls and offsets in the old frame
    if ( ue4Version < (UInt32) UE4_SPLINE_MESH_ORIENTATION )
    {
        const Float64 quarterTurn = MATH::CTMathConstants< Float64 >::HalfPi();
        forwardAxis = AXIS_Z;
        startRoll -= quarterTurn;
        endRoll -= quarterTurn;
        const Float64 startOffsetX = startOffset[ 0 ];
        startOffset[ 0 ] = -startOffset[ 1 ];
        startOffset[ 1 ] = startOffsetX;
        const Float64 endOffsetX = endOffset[ 0 ];
        endOffset[ 0 ] = -endOffset[ 1 ];
        endOffset[ 1 ] = endOffsetX;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealSplineMeshParams::GetKey( void ) const
{GUCEF_TRACE;

    CORE::CString key;
    key += CORE::Int32ToString( (Int32) forwardAxis );
    key += smoothInterpRollScale ? "s;" : "l;";
    for ( UInt32 c=0; c<3; ++c ) AppendRounded( key, startPos[ c ] );
    for ( UInt32 c=0; c<3; ++c ) AppendRounded( key, startTangent[ c ] );
    for ( UInt32 c=0; c<2; ++c ) AppendRounded( key, startScale[ c ] );
    AppendRounded( key, startRoll );
    for ( UInt32 c=0; c<2; ++c ) AppendRounded( key, startOffset[ c ] );
    for ( UInt32 c=0; c<3; ++c ) AppendRounded( key, endPos[ c ] );
    for ( UInt32 c=0; c<3; ++c ) AppendRounded( key, endTangent[ c ] );
    for ( UInt32 c=0; c<2; ++c ) AppendRounded( key, endScale[ c ] );
    AppendRounded( key, endRoll );
    for ( UInt32 c=0; c<2; ++c ) AppendRounded( key, endOffset[ c ] );
    for ( UInt32 c=0; c<3; ++c ) AppendRounded( key, splineUpDir[ c ] );
    AppendRounded( key, splineBoundaryMin );
    AppendRounded( key, splineBoundaryMax );
    return key;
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
