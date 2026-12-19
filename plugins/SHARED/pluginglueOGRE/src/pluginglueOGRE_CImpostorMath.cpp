/*
 *  pluginglueOGRE: The frame layout and the view dependent frame blend of an impostor atlas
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
#include <algorithm>

#ifndef GUCEF_MATH_COCTAHEDRALENCODING_H
#include "gucefMATH_COctahedralEncoding.h"
#define GUCEF_MATH_COCTAHEDRALENCODING_H
#endif /* GUCEF_MATH_COCTAHEDRALENCODING_H ? */

#include "pluginglueOGRE_CImpostorMath.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CImpostorMath::TVector3 TVector3;

/** The vector divided by its length; the zero vector stays zero */
TVector3
Unit( const TVector3& v )
{GUCEF_TRACE;

    TVector3 unit;
    if ( !v.TryNormalize( unit, 0.0f ) )
        return TVector3();
    return unit;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CImpostorMath::GetMappingName( TMapping mapping )
{GUCEF_TRACE;

    return MAPPING_OCTAHEDRAL == mapping ? "octahedral" : "hemiOctahedral";
}

/*-------------------------------------------------------------------------*/

bool
CImpostorMath::ParseMapping( const CORE::CString& name, TMapping& mapping )
{GUCEF_TRACE;

    if ( "hemiOctahedral" == name )
    {
        mapping = MAPPING_HEMI_OCTAHEDRAL;
        return true;
    }
    if ( "octahedral" == name )
    {
        mapping = MAPPING_OCTAHEDRAL;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CImpostorMath::TVector3
CImpostorMath::GridToDirection( TMapping mapping, Float32 gx, Float32 gy )
{GUCEF_TRACE;

    gx = std::max( -1.0f, std::min( 1.0f, gx ) );
    gy = std::max( -1.0f, std::min( 1.0f, gy ) );
    if ( MAPPING_OCTAHEDRAL == mapping )
    {
        // the z axis of the encoding is +Y here
        MATH::CTVector3D< Float32 > o;
        MATH::COctahedralEncoding::Unproject( gx, gy, o );
        return TVector3( o.x, o.z, o.y );
    }
    const Float32 px = 0.5f * ( gx + gy );
    const Float32 pz = 0.5f * ( gx - gy );
    const Float32 py = 1.0f - fabsf( px ) - fabsf( pz );
    return Unit( TVector3( px, py, pz ) );
}

/*-------------------------------------------------------------------------*/

void
CImpostorMath::DirectionToGrid( TMapping mapping, const TVector3& direction, Float32& gx, Float32& gy )
{GUCEF_TRACE;

    if ( MAPPING_OCTAHEDRAL == mapping )
    {
        MATH::COctahedralEncoding::Project( MATH::CTVector3D< Float32 >( direction.x, direction.z, direction.y ), gx, gy );
        return;
    }
    const Float32 y = std::max( direction.y, 0.0f );
    const Float32 sum = fabsf( direction.x ) + y + fabsf( direction.z );
    if ( !( sum > 0.0f ) )
    {
        gx = 0.0f;
        gy = 0.0f;
        return;
    }
    const Float32 px = direction.x / sum;
    const Float32 pz = direction.z / sum;
    gx = px + pz;
    gy = px - pz;
}

/*-------------------------------------------------------------------------*/

CImpostorMath::TVector3
CImpostorMath::FrameDirection( TMapping mapping, UInt32 x, UInt32 y, UInt32 framesPerSide )
{GUCEF_TRACE;

    if ( framesPerSide < 2 )
        return GridToDirection( mapping, 0.0f, 0.0f );
    const Float32 last = (Float32) ( framesPerSide - 1 );
    return GridToDirection( mapping, 2.0f * (Float32) x / last - 1.0f, 2.0f * (Float32) y / last - 1.0f );
}

/*-------------------------------------------------------------------------*/

void
CImpostorMath::FrameBasis( const TVector3& direction, TVector3& right, TVector3& up )
{GUCEF_TRACE;

    const TVector3 side = TVector3( 0.0f, 1.0f, 0.0f ).Cross( direction );
    if ( side.GetLength() < 1.0e-4f )
        right = TVector3( 1.0f, 0.0f, 0.0f );
    else
        right = Unit( side );
    up = direction.Cross( right );
}

/*-------------------------------------------------------------------------*/

void
CImpostorMath::SelectFrames( TMapping mapping, UInt32 framesPerSide, const TVector3& viewDirection, UInt32 frameX[ 3 ], UInt32 frameY[ 3 ], Float32 weight[ 3 ] )
{GUCEF_TRACE;

    if ( framesPerSide < 2 )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            frameX[ i ] = 0;
            frameY[ i ] = 0;
            weight[ i ] = 0 == i ? 1.0f : 0.0f;
        }
        return;
    }
    Float32 gx = 0.0f;
    Float32 gy = 0.0f;
    DirectionToGrid( mapping, viewDirection, gx, gy );
    const Float32 last = (Float32) ( framesPerSide - 1 );
    const Float32 cx = std::max( 0.0f, std::min( last, 0.5f * ( gx + 1.0f ) * last ) );
    const Float32 cy = std::max( 0.0f, std::min( last, 0.5f * ( gy + 1.0f ) * last ) );
    const Float32 bx = std::min( floorf( cx ), last - 1.0f );
    const Float32 by = std::min( floorf( cy ), last - 1.0f );
    const Float32 fx = cx - bx;
    const Float32 fy = cy - by;
    const UInt32 x = (UInt32) bx;
    const UInt32 y = (UInt32) by;
    if ( fx + fy <= 1.0f )
    {
        frameX[ 0 ] = x;      frameY[ 0 ] = y;      weight[ 0 ] = 1.0f - fx - fy;
    }
    else
    {
        frameX[ 0 ] = x + 1;  frameY[ 0 ] = y + 1;  weight[ 0 ] = fx + fy - 1.0f;
    }
    frameX[ 1 ] = x + 1;  frameY[ 1 ] = y;      weight[ 1 ] = fx + fy <= 1.0f ? fx : 1.0f - fy;
    frameX[ 2 ] = x;      frameY[ 2 ] = y + 1;  weight[ 2 ] = fx + fy <= 1.0f ? fy : 1.0f - fx;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorMath::FrameCoordinates( const TVector3& centre, Float32 radius, const TVector3& frameDirection, const TVector3& point,
                                 const TVector3& ray, Float32& s, Float32& t )
{GUCEF_TRACE;

    const Float32 crossing = ray.Dot( frameDirection );
    if ( fabsf( crossing ) < 1.0e-6f || !( radius > 0.0f ) )
        return false;
    const Float32 along = ( centre - point ).Dot( frameDirection ) / crossing;
    const TVector3 local = point + ray * along - centre;
    TVector3 right;
    TVector3 up;
    FrameBasis( frameDirection, right, up );
    s = 0.5f + local.Dot( right ) / ( 2.0f * radius );
    t = 0.5f + local.Dot( up ) / ( 2.0f * radius );
    return s >= 0.0f && s <= 1.0f && t >= 0.0f && t <= 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CImpostorMath::AtlasCoordinates( UInt32 framesPerSide, UInt32 x, UInt32 y, Float32 s, Float32 t, Float32& u, Float32& v )
{GUCEF_TRACE;

    const Float32 n = (Float32) std::max( framesPerSide, (UInt32) 1 );
    u = ( (Float32) x + s ) / n;
    v = ( (Float32) y + 1.0f - t ) / n;
}

/*-------------------------------------------------------------------------*/

void
CImpostorMath::EvaluateRay( TMapping mapping, UInt32 framesPerSide, const TVector3& centre, Float32 radius, const TVector3& viewDirection,
                            const TVector3& point, const TVector3& ray, TAtlasSampler albedoSampler, void* albedoUser,
                            TAtlasSampler normalSampler, void* normalUser, Float32 albedo[ 4 ], TVector3& normal )
{GUCEF_TRACE;

    UInt32 frameX[ 3 ];
    UInt32 frameY[ 3 ];
    Float32 weight[ 3 ];
    SelectFrames( mapping, framesPerSide, viewDirection, frameX, frameY, weight );

    Float32 coverage = 0.0f;
    TVector3 colour;
    TVector3 normalSum;
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( !( weight[ i ] > 0.0f ) )
            continue;
        const TVector3 frameDirection = FrameDirection( mapping, frameX[ i ], frameY[ i ], framesPerSide );
        Float32 s = 0.0f;
        Float32 t = 0.0f;
        if ( !FrameCoordinates( centre, radius, frameDirection, point, ray, s, t ) )
            continue;
        Float32 u = 0.0f;
        Float32 v = 0.0f;
        AtlasCoordinates( framesPerSide, frameX[ i ], frameY[ i ], s, t, u, v );
        Float32 texel[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        albedoSampler( albedoUser, u, v, texel );
        const Float32 share = weight[ i ] * texel[ 3 ];
        coverage += share;
        colour = colour + TVector3( texel[ 0 ], texel[ 1 ], texel[ 2 ] ) * share;
        if ( GUCEF_NULL != normalSampler )
        {
            Float32 encoded[ 4 ] = { 0.5f, 0.5f, 0.5f, 0.5f };
            normalSampler( normalUser, u, v, encoded );
            normalSum = normalSum + TVector3( 2.0f * encoded[ 0 ] - 1.0f, 2.0f * encoded[ 1 ] - 1.0f, 2.0f * encoded[ 2 ] - 1.0f ) * share;
        }
    }
    albedo[ 3 ] = coverage;
    if ( coverage > 0.0f )
    {
        albedo[ 0 ] = colour.x / coverage;
        albedo[ 1 ] = colour.y / coverage;
        albedo[ 2 ] = colour.z / coverage;
    }
    else
    {
        albedo[ 0 ] = 0.0f;
        albedo[ 1 ] = 0.0f;
        albedo[ 2 ] = 0.0f;
    }
    normal = Unit( normalSum );
    if ( !( normal.Dot( normal ) > 0.0f ) )
        normal = Unit( viewDirection );
}

/*-------------------------------------------------------------------------*/

Float32
CImpostorMath::BillboardHalfSize( Float32 radius, Float32 distance )
{GUCEF_TRACE;

    if ( !( distance > 0.0f ) )
        return radius * 100.0f;
    const Float32 ratio = radius / distance;
    return radius / sqrtf( std::max( 1.0f - ratio * ratio, 1.0e-4f ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
