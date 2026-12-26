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

#include "gucefPHYSICS_CPhysics2DExtensions.h"

#include <cmath>
#include <cfloat>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float64 kPi2D = 3.14159265358979323846;
static const Float64 kEps2D = 1.0e-12;

static Float64 AbsF64( Float64 v )
{
    return ( v < 0.0 ) ? -v : v;
}

static Float64 MinF64( Float64 a, Float64 b )
{
    return ( a < b ) ? a : b;
}

static Float64 MaxF64( Float64 a, Float64 b )
{
    return ( a > b ) ? a : b;
}

static Float64 ClampF64( Float64 v, Float64 lo, Float64 hi )
{
    if ( v < lo ) return lo;
    if ( v > hi ) return hi;
    return v;
}

static Float64 Dot2D( const SPhysicsVec2& a, const SPhysicsVec2& b )
{
    return a.x * b.x + a.y * b.y;
}

static Float64 LengthSq2D( const SPhysicsVec2& v )
{
    return v.x * v.x + v.y * v.y;
}

static Float64 Length2D( const SPhysicsVec2& v )
{
    return std::sqrt( LengthSq2D( v ) );
}

static SPhysicsVec2 Normalize2D( const SPhysicsVec2& v, const SPhysicsVec2& fallback )
{
    const Float64 lenSq = LengthSq2D( v );
    if ( lenSq <= 1.0e-24 )
    {
        return fallback;
    }
    const Float64 invLen = 1.0 / std::sqrt( lenSq );
    return SPhysicsVec2( v.x * invLen, v.y * invLen );
}

static bool IsFiniteF64( Float64 v )
{
    return ( v == v ) && ( v <= DBL_MAX ) && ( v >= -DBL_MAX );
}

static SPhysicsAABB2D NormalizeAABB2D( const SPhysicsAABB2D& box )
{
    return SPhysicsAABB2D(
        MinF64( box.minX, box.maxX ),
        MinF64( box.minY, box.maxY ),
        MaxF64( box.minX, box.maxX ),
        MaxF64( box.minY, box.maxY ) );
}

static SPhysicsVec2 ClosestPointOnAABB2D( const SPhysicsVec2& p, const SPhysicsAABB2D& box )
{
    return SPhysicsVec2(
        ClampF64( p.x, box.minX, box.maxX ),
        ClampF64( p.y, box.minY, box.maxY ) );
}

static SPhysicsVec2 ClosestPointOnSegment2D( const SPhysicsVec2& p, const SPhysicsSegment2D& seg )
{
    const Float64 dx = seg.bx - seg.ax;
    const Float64 dy = seg.by - seg.ay;
    const Float64 lenSq = dx * dx + dy * dy;
    if ( lenSq <= 1.0e-24 )
    {
        return SPhysicsVec2( seg.ax, seg.ay );
    }
    const Float64 t = ClampF64( ( ( p.x - seg.ax ) * dx + ( p.y - seg.ay ) * dy ) / lenSq, 0.0, 1.0 );
    return SPhysicsVec2( seg.ax + dx * t, seg.ay + dy * t );
}

static SSweepHit2D SweepPointVsAABB2D( const SPhysicsVec2& origin, const SPhysicsVec2& delta, const SPhysicsAABB2D& box )
{
    SSweepHit2D result;
    const SPhysicsAABB2D b = NormalizeAABB2D( box );

    const bool inside =
        ( origin.x >= b.minX ) && ( origin.x <= b.maxX ) &&
        ( origin.y >= b.minY ) && ( origin.y <= b.maxY );

    if ( inside )
    {
        result.hit = true;
        result.toi = 0.0;
        const Float64 dLeft = origin.x - b.minX;
        const Float64 dRight = b.maxX - origin.x;
        const Float64 dBottom = origin.y - b.minY;
        const Float64 dTop = b.maxY - origin.y;

        Float64 minDist = dLeft;
        result.normal = SPhysicsVec2( -1.0, 0.0 );
        result.point = SPhysicsVec2( b.minX, origin.y );

        if ( dRight < minDist )
        {
            minDist = dRight;
            result.normal = SPhysicsVec2( 1.0, 0.0 );
            result.point = SPhysicsVec2( b.maxX, origin.y );
        }
        if ( dBottom < minDist )
        {
            minDist = dBottom;
            result.normal = SPhysicsVec2( 0.0, -1.0 );
            result.point = SPhysicsVec2( origin.x, b.minY );
        }
        if ( dTop < minDist )
        {
            result.normal = SPhysicsVec2( 0.0, 1.0 );
            result.point = SPhysicsVec2( origin.x, b.maxY );
        }
        return result;
    }

    Float64 txEntry = -DBL_MAX;
    Float64 txExit = DBL_MAX;
    Float64 tyEntry = -DBL_MAX;
    Float64 tyExit = DBL_MAX;

    if ( AbsF64( delta.x ) <= 1.0e-18 )
    {
        if ( origin.x < b.minX || origin.x > b.maxX )
        {
            return result;
        }
    }
    else
    {
        const Float64 invDx = 1.0 / delta.x;
        Float64 t1 = ( b.minX - origin.x ) * invDx;
        Float64 t2 = ( b.maxX - origin.x ) * invDx;
        if ( t1 > t2 )
        {
            const Float64 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        txEntry = t1;
        txExit = t2;
    }

    if ( AbsF64( delta.y ) <= 1.0e-18 )
    {
        if ( origin.y < b.minY || origin.y > b.maxY )
        {
            return result;
        }
    }
    else
    {
        const Float64 invDy = 1.0 / delta.y;
        Float64 t1 = ( b.minY - origin.y ) * invDy;
        Float64 t2 = ( b.maxY - origin.y ) * invDy;
        if ( t1 > t2 )
        {
            const Float64 tmp = t1;
            t1 = t2;
            t2 = tmp;
        }
        tyEntry = t1;
        tyExit = t2;
    }

    const Float64 tEntry = MaxF64( txEntry, tyEntry );
    const Float64 tExit = MinF64( txExit, tyExit );

    if ( tEntry > tExit || tExit < 0.0 || tEntry > 1.0 || tEntry < 0.0 )
    {
        return result;
    }

    result.hit = true;
    result.toi = tEntry;
    result.point = SPhysicsVec2( origin.x + delta.x * tEntry, origin.y + delta.y * tEntry );

    if ( txEntry > tyEntry )
    {
        result.normal = ( delta.x > 0.0 ) ? SPhysicsVec2( -1.0, 0.0 ) : SPhysicsVec2( 1.0, 0.0 );
    }
    else if ( tyEntry > txEntry )
    {
        result.normal = ( delta.y > 0.0 ) ? SPhysicsVec2( 0.0, -1.0 ) : SPhysicsVec2( 0.0, 1.0 );
    }
    else
    {
        if ( AbsF64( delta.x ) >= AbsF64( delta.y ) )
        {
            result.normal = ( delta.x > 0.0 ) ? SPhysicsVec2( -1.0, 0.0 ) : SPhysicsVec2( 1.0, 0.0 );
        }
        else
        {
            result.normal = ( delta.y > 0.0 ) ? SPhysicsVec2( 0.0, -1.0 ) : SPhysicsVec2( 0.0, 1.0 );
        }
    }

    return result;
}

static void ConsiderBetterHit( SSweepHit2D& best, const SSweepHit2D& candidate )
{
    if ( !candidate.hit )
    {
        return;
    }
    if ( !best.hit || candidate.toi < best.toi )
    {
        best = candidate;
    }
}

static SSweepHit2D SweepCircleVsSegment2D(
    const SPhysicsVec2& center,
    Float64 radius,
    const SPhysicsVec2& delta,
    const SPhysicsSegment2D& seg )
{
    SSweepHit2D best;
    const Float64 r = MaxF64( 0.0, radius );
    const SPhysicsVec2 segA( seg.ax, seg.ay );
    const SPhysicsVec2 segB( seg.bx, seg.by );
    const SPhysicsVec2 ab( seg.bx - seg.ax, seg.by - seg.ay );
    const Float64 abLen = Length2D( ab );

    /* Initial overlap check against closest point on segment */
    const SPhysicsVec2 cp = ClosestPointOnSegment2D( center, seg );
    const SPhysicsVec2 diff( center.x - cp.x, center.y - cp.y );
    const Float64 distSq = LengthSq2D( diff );
    if ( distSq <= r * r )
    {
        best.hit = true;
        best.toi = 0.0;
        best.point = cp;
        if ( distSq > 1.0e-24 )
        {
            const Float64 invLen = 1.0 / std::sqrt( distSq );
            best.normal = SPhysicsVec2( diff.x * invLen, diff.y * invLen );
        }
        else if ( abLen > kEps2D )
        {
            best.normal = SPhysicsVec2( -ab.y / abLen, ab.x / abLen );
        }
        else
        {
            best.normal = SPhysicsVec2( 0.0, 1.0 );
        }
        return best;
    }

    /* Sweep against both endpoint circles */
    ConsiderBetterHit( best, CPhysicsSweep2D::SweepCircleVsCircle( center, r, delta, segA, 0.0 ) );
    ConsiderBetterHit( best, CPhysicsSweep2D::SweepCircleVsCircle( center, r, delta, segB, 0.0 ) );

    /* Sweep against the two parallel capsule side planes */
    if ( abLen > kEps2D )
    {
        const SPhysicsVec2 tangent( ab.x / abLen, ab.y / abLen );
        const SPhysicsVec2 sideNormal( -tangent.y, tangent.x );
        const Float64 velN = Dot2D( delta, sideNormal );

        if ( AbsF64( velN ) > 1.0e-18 )
        {
            const Float64 relN = ( center.x - seg.ax ) * sideNormal.x + ( center.y - seg.ay ) * sideNormal.y;
            for ( Int32 s = -1; s <= 1; s += 2 )
            {
                const Float64 targetDist = static_cast< Float64 >( s ) * r;
                const Float64 t = ( targetDist - relN ) / velN;
                if ( t < 0.0 || t > 1.0 )
                {
                    continue;
                }
                const SPhysicsVec2 hitCenter( center.x + delta.x * t, center.y + delta.y * t );
                const Float64 proj = ( hitCenter.x - seg.ax ) * tangent.x + ( hitCenter.y - seg.ay ) * tangent.y;
                if ( proj >= 0.0 && proj <= abLen )
                {
                    SSweepHit2D hit;
                    hit.hit = true;
                    hit.toi = t;
                    hit.normal = SPhysicsVec2(
                        sideNormal.x * static_cast< Float64 >( s ),
                        sideNormal.y * static_cast< Float64 >( s ) );
                    hit.point = SPhysicsVec2( seg.ax + tangent.x * proj, seg.ay + tangent.y * proj );
                    ConsiderBetterHit( best, hit );
                }
            }
        }
    }

    return best;
}

static bool TestSATAxisBoxVsSegment(
    const SPhysicsVec2& axis,
    const SPhysicsVec2& boxCenter,
    Float64 halfW,
    Float64 halfH,
    const SPhysicsSegment2D& seg,
    const SPhysicsVec2& delta,
    bool& overlapAll,
    Float64& minOverlap,
    SPhysicsVec2& mtvNormal,
    Float64& tEnter,
    Float64& tExit,
    SPhysicsVec2& hitNormal )
{
    const Float64 c = Dot2D( boxCenter, axis );
    const Float64 r = halfW * AbsF64( axis.x ) + halfH * AbsF64( axis.y );
    const Float64 aMin = c - r;
    const Float64 aMax = c + r;

    const Float64 s0 = seg.ax * axis.x + seg.ay * axis.y;
    const Float64 s1 = seg.bx * axis.x + seg.by * axis.y;
    const Float64 bMin = MinF64( s0, s1 );
    const Float64 bMax = MaxF64( s0, s1 );

    const Float64 o1 = bMax - aMin;
    const Float64 o2 = aMax - bMin;
    if ( o1 > 0.0 && o2 > 0.0 )
    {
        if ( o1 < o2 )
        {
            if ( o1 < minOverlap )
            {
                minOverlap = o1;
                mtvNormal = axis;
            }
        }
        else
        {
            if ( o2 < minOverlap )
            {
                minOverlap = o2;
                mtvNormal = SPhysicsVec2( -axis.x, -axis.y );
            }
        }
    }
    else
    {
        overlapAll = false;
    }

    const Float64 v = Dot2D( delta, axis );
    if ( AbsF64( v ) <= 1.0e-18 )
    {
        if ( aMax < bMin || aMin > bMax )
        {
            return false;
        }
    }
    else
    {
        Float64 t0 = 0.0;
        Float64 t1 = 0.0;
        SPhysicsVec2 nAxis;
        if ( v > 0.0 )
        {
            t0 = ( bMin - aMax ) / v;
            t1 = ( bMax - aMin ) / v;
            nAxis = SPhysicsVec2( -axis.x, -axis.y );
        }
        else
        {
            t0 = ( bMax - aMin ) / v;
            t1 = ( bMin - aMax ) / v;
            nAxis = axis;
        }

        if ( t0 > tEnter )
        {
            tEnter = t0;
            hitNormal = nAxis;
        }
        if ( t1 < tExit )
        {
            tExit = t1;
        }
        if ( tEnter > tExit || tExit < 0.0 || tEnter > 1.0 )
        {
            return false;
        }
    }

    return true;
}

static SSweepHit2D SweepBoxVsSegment2D(
    const SPhysicsAABB2D& box,
    const SPhysicsVec2& delta,
    const SPhysicsSegment2D& seg )
{
    SSweepHit2D result;
    const SPhysicsAABB2D b = NormalizeAABB2D( box );
    const SPhysicsVec2 center( 0.5 * ( b.minX + b.maxX ), 0.5 * ( b.minY + b.maxY ) );
    const Float64 halfW = 0.5 * ( b.maxX - b.minX );
    const Float64 halfH = 0.5 * ( b.maxY - b.minY );

    bool overlapAll = true;
    Float64 minOverlap = DBL_MAX;
    SPhysicsVec2 mtvNormal( 0.0, 1.0 );
    Float64 tEnter = -DBL_MAX;
    Float64 tExit = DBL_MAX;
    SPhysicsVec2 hitNormal( 0.0, 1.0 );

    if ( !TestSATAxisBoxVsSegment( SPhysicsVec2( 1.0, 0.0 ), center, halfW, halfH, seg, delta, overlapAll, minOverlap, mtvNormal, tEnter, tExit, hitNormal ) )
    {
        return result;
    }
    if ( !TestSATAxisBoxVsSegment( SPhysicsVec2( 0.0, 1.0 ), center, halfW, halfH, seg, delta, overlapAll, minOverlap, mtvNormal, tEnter, tExit, hitNormal ) )
    {
        return result;
    }

    const SPhysicsVec2 segDir( seg.bx - seg.ax, seg.by - seg.ay );
    const Float64 segLen = Length2D( segDir );
    if ( segLen > kEps2D )
    {
        const SPhysicsVec2 segNormal( -segDir.y / segLen, segDir.x / segLen );
        if ( !TestSATAxisBoxVsSegment( segNormal, center, halfW, halfH, seg, delta, overlapAll, minOverlap, mtvNormal, tEnter, tExit, hitNormal ) )
        {
            return result;
        }
    }

    if ( overlapAll && minOverlap > 1.0e-9 )
    {
        /* If barely touching and moving strictly away, ignore */
        if ( minOverlap <= 1.0e-7 && Dot2D( delta, mtvNormal ) > 0.0 )
        {
            return result;
        }
        result.hit = true;
        result.toi = 0.0;
        result.normal = mtvNormal;
        result.point = ClosestPointOnSegment2D( center, seg );
        return result;
    }

    if ( tEnter >= 0.0 && tEnter <= 1.0 && tEnter <= tExit )
    {
        if ( tEnter <= 1.0e-12 && Dot2D( delta, hitNormal ) >= 0.0 )
        {
            return result;
        }
        result.hit = true;
        result.toi = tEnter;
        result.normal = Normalize2D( hitNormal, SPhysicsVec2( 0.0, 1.0 ) );
        const SPhysicsVec2 hitCenter( center.x + delta.x * tEnter, center.y + delta.y * tEnter );
        result.point = ClosestPointOnSegment2D( hitCenter, seg );
        return result;
    }

    return result;
}

static SSweepHit2D SweepCharacterVsAABB2D(
    const SPhysicsVec2& pos,
    const SCharacterController2DConfig& config,
    const SPhysicsVec2& delta,
    const SPhysicsAABB2D& box )
{
    if ( !config.useCapsule )
    {
        const SPhysicsAABB2D charBox(
            pos.x - config.halfWidth,
            pos.y - config.halfHeight,
            pos.x + config.halfWidth,
            pos.y + config.halfHeight );
        return CPhysicsSweep2D::SweepAABBVsAABB( charBox, delta, box );
    }

    SSweepHit2D best;
    const Float64 r = MaxF64( 0.0, config.halfWidth );
    const Float64 segHalf = MaxF64( 0.0, config.halfHeight - r );

    const SPhysicsVec2 topCenter( pos.x, pos.y + segHalf );
    const SPhysicsVec2 botCenter( pos.x, pos.y - segHalf );

    ConsiderBetterHit( best, CPhysicsSweep2D::SweepCircleVsAABB( topCenter, r, delta, box ) );
    ConsiderBetterHit( best, CPhysicsSweep2D::SweepCircleVsAABB( botCenter, r, delta, box ) );

    if ( segHalf > 1.0e-9 )
    {
        const SPhysicsAABB2D shaftBox(
            pos.x - r,
            pos.y - segHalf,
            pos.x + r,
            pos.y + segHalf );
        ConsiderBetterHit( best, CPhysicsSweep2D::SweepAABBVsAABB( shaftBox, delta, box ) );
    }

    return best;
}

static SSweepHit2D SweepCharacterVsSegment2D(
    const SPhysicsVec2& pos,
    const SCharacterController2DConfig& config,
    const SPhysicsVec2& delta,
    const SPhysicsSegment2D& seg )
{
    if ( !config.useCapsule )
    {
        const SPhysicsAABB2D charBox(
            pos.x - config.halfWidth,
            pos.y - config.halfHeight,
            pos.x + config.halfWidth,
            pos.y + config.halfHeight );
        return SweepBoxVsSegment2D( charBox, delta, seg );
    }

    SSweepHit2D best;
    const Float64 r = MaxF64( 0.0, config.halfWidth );
    const Float64 segHalf = MaxF64( 0.0, config.halfHeight - r );

    const SPhysicsVec2 topCenter( pos.x, pos.y + segHalf );
    const SPhysicsVec2 botCenter( pos.x, pos.y - segHalf );

    ConsiderBetterHit( best, SweepCircleVsSegment2D( topCenter, r, delta, seg ) );
    ConsiderBetterHit( best, SweepCircleVsSegment2D( botCenter, r, delta, seg ) );

    if ( segHalf > 1.0e-9 )
    {
        const SPhysicsAABB2D shaftBox(
            pos.x - r,
            pos.y - segHalf,
            pos.x + r,
            pos.y + segHalf );
        ConsiderBetterHit( best, SweepBoxVsSegment2D( shaftBox, delta, seg ) );
    }

    return best;
}

// GUCEF_STRUCT_JUSTIFIED: Internal sweep query hit paired with optional moving platform identifier
struct SCharacterSweepQueryHit
{
    SSweepHit2D sweep;
    UInt32 platformId;

    SCharacterSweepQueryHit( void )
        : sweep()
        , platformId( 0U )
    {}
};

static SCharacterSweepQueryHit SweepCharacterWorld(
    const SPhysicsVec2& pos,
    const SCharacterController2DConfig& config,
    const SPhysicsVec2& delta,
    const GUCEF::vector< SPhysicsAABB2D >& staticBoxes,
    const GUCEF::vector< SPhysicsSegment2D >& staticSegments,
    const GUCEF::vector< SMovingPlatform2D >& movingPlatforms,
    bool includePlatforms )
{
    SCharacterSweepQueryHit best;
    const size_t numBoxes = staticBoxes.size();
    for ( size_t i = 0; i < numBoxes; ++i )
    {
        const SSweepHit2D hit = SweepCharacterVsAABB2D( pos, config, delta, staticBoxes[ i ] );
        if ( hit.hit && ( !best.sweep.hit || hit.toi < best.sweep.toi ) )
        {
            best.sweep = hit;
            best.platformId = 0U;
        }
    }

    const size_t numSegs = staticSegments.size();
    for ( size_t i = 0; i < numSegs; ++i )
    {
        const SSweepHit2D hit = SweepCharacterVsSegment2D( pos, config, delta, staticSegments[ i ] );
        if ( hit.hit && ( !best.sweep.hit || hit.toi < best.sweep.toi ) )
        {
            best.sweep = hit;
            best.platformId = 0U;
        }
    }

    if ( includePlatforms )
    {
        const size_t numPlats = movingPlatforms.size();
        for ( size_t i = 0; i < numPlats; ++i )
        {
            const SSweepHit2D hit = SweepCharacterVsAABB2D( pos, config, delta, movingPlatforms[ i ].bounds );
            if ( hit.hit && ( !best.sweep.hit || hit.toi < best.sweep.toi ) )
            {
                best.sweep = hit;
                best.platformId = movingPlatforms[ i ].platformId;
            }
        }
    }

    return best;
}

static Float64 ComputeSlopeAngleDeg( const SPhysicsVec2& normal )
{
    const Float64 ny = ClampF64( normal.y, -1.0, 1.0 );
    return std::acos( ny ) * ( 180.0 / kPi2D );
}

static bool IsTileOccupied(
    UInt32 x,
    UInt32 y,
    UInt32 width,
    UInt32 height,
    const GUCEF::vector< UInt8 >& occupancy )
{
    if ( x >= width || y >= height )
    {
        return false;
    }
    const size_t idx = static_cast< size_t >( y ) * static_cast< size_t >( width ) + static_cast< size_t >( x );
    if ( idx >= occupancy.size() )
    {
        return false;
    }
    return occupancy[ idx ] != 0U;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CPhysicsSweep2D                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

SSweepHit2D
CPhysicsSweep2D::SweepCircleVsCircle(
    const SPhysicsVec2& centerA,
    Float64 radiusA,
    const SPhysicsVec2& deltaA,
    const SPhysicsVec2& centerB,
    Float64 radiusB )
{
    SSweepHit2D result;
    const Float64 rA = MaxF64( 0.0, radiusA );
    const Float64 rB = MaxF64( 0.0, radiusB );
    const Float64 sumR = rA + rB;

    const SPhysicsVec2 m( centerA.x - centerB.x, centerA.y - centerB.y );
    const Float64 distSq = LengthSq2D( m );
    const Float64 c = distSq - sumR * sumR;

    if ( c <= 0.0 )
    {
        result.hit = true;
        result.toi = 0.0;
        if ( distSq > 1.0e-24 )
        {
            const Float64 invDist = 1.0 / std::sqrt( distSq );
            result.normal = SPhysicsVec2( m.x * invDist, m.y * invDist );
        }
        else
        {
            result.normal = SPhysicsVec2( 1.0, 0.0 );
        }
        result.point = SPhysicsVec2(
            centerB.x + result.normal.x * rB,
            centerB.y + result.normal.y * rB );
        return result;
    }

    const Float64 a = LengthSq2D( deltaA );
    if ( a <= 1.0e-24 )
    {
        return result;
    }

    const Float64 b = Dot2D( m, deltaA );
    if ( b >= 0.0 )
    {
        return result;
    }

    const Float64 discr = b * b - a * c;
    if ( discr < 0.0 )
    {
        return result;
    }

    Float64 t = ( -b - std::sqrt( discr ) ) / a;
    if ( t < 0.0 )
    {
        t = 0.0;
    }
    if ( t > 1.0 )
    {
        return result;
    }

    result.hit = true;
    result.toi = t;
    const SPhysicsVec2 hitCenterA( centerA.x + deltaA.x * t, centerA.y + deltaA.y * t );
    const SPhysicsVec2 diff( hitCenterA.x - centerB.x, hitCenterA.y - centerB.y );
    result.normal = Normalize2D( diff, SPhysicsVec2( 1.0, 0.0 ) );
    result.point = SPhysicsVec2(
        centerB.x + result.normal.x * rB,
        centerB.y + result.normal.y * rB );
    return result;
}

/*-------------------------------------------------------------------------*/

SSweepHit2D
CPhysicsSweep2D::SweepCircleVsAABB(
    const SPhysicsVec2& center,
    Float64 radius,
    const SPhysicsVec2& delta,
    const SPhysicsAABB2D& box )
{
    SSweepHit2D best;
    const SPhysicsAABB2D b = NormalizeAABB2D( box );
    const Float64 r = MaxF64( 0.0, radius );

    const SPhysicsVec2 cp = ClosestPointOnAABB2D( center, b );
    const SPhysicsVec2 diff( center.x - cp.x, center.y - cp.y );
    const Float64 distSq = LengthSq2D( diff );

    /* Initial overlap */
    if ( distSq <= r * r )
    {
        best.hit = true;
        best.toi = 0.0;
        if ( distSq > 1.0e-24 )
        {
            const Float64 invDist = 1.0 / std::sqrt( distSq );
            best.normal = SPhysicsVec2( diff.x * invDist, diff.y * invDist );
            best.point = cp;
        }
        else
        {
            /* Center is strictly inside the box: push out through closest face */
            const Float64 dLeft = center.x - b.minX;
            const Float64 dRight = b.maxX - center.x;
            const Float64 dBottom = center.y - b.minY;
            const Float64 dTop = b.maxY - center.y;

            Float64 minDist = dLeft;
            best.normal = SPhysicsVec2( -1.0, 0.0 );
            best.point = SPhysicsVec2( b.minX, center.y );

            if ( dRight < minDist )
            {
                minDist = dRight;
                best.normal = SPhysicsVec2( 1.0, 0.0 );
                best.point = SPhysicsVec2( b.maxX, center.y );
            }
            if ( dBottom < minDist )
            {
                minDist = dBottom;
                best.normal = SPhysicsVec2( 0.0, -1.0 );
                best.point = SPhysicsVec2( center.x, b.minY );
            }
            if ( dTop < minDist )
            {
                best.normal = SPhysicsVec2( 0.0, 1.0 );
                best.point = SPhysicsVec2( center.x, b.maxY );
            }
        }
        return best;
    }

    /* Exact rounded-rectangle Minkowski sum: 2 crossed boxes + 4 corner circles */
    const SPhysicsAABB2D expandedX( b.minX - r, b.minY, b.maxX + r, b.maxY );
    const SPhysicsAABB2D expandedY( b.minX, b.minY - r, b.maxX, b.maxY + r );

    const SSweepHit2D hitX = SweepPointVsAABB2D( center, delta, expandedX );
    if ( hitX.hit )
    {
        SSweepHit2D candidate = hitX;
        const SPhysicsVec2 hitCenter( center.x + delta.x * hitX.toi, center.y + delta.y * hitX.toi );
        candidate.point = ClosestPointOnAABB2D( hitCenter, b );
        ConsiderBetterHit( best, candidate );
    }

    const SSweepHit2D hitY = SweepPointVsAABB2D( center, delta, expandedY );
    if ( hitY.hit )
    {
        SSweepHit2D candidate = hitY;
        const SPhysicsVec2 hitCenter( center.x + delta.x * hitY.toi, center.y + delta.y * hitY.toi );
        candidate.point = ClosestPointOnAABB2D( hitCenter, b );
        ConsiderBetterHit( best, candidate );
    }

    const SPhysicsVec2 corners[ 4 ] = {
        SPhysicsVec2( b.minX, b.minY ),
        SPhysicsVec2( b.maxX, b.minY ),
        SPhysicsVec2( b.maxX, b.maxY ),
        SPhysicsVec2( b.minX, b.maxY )
    };

    for ( UInt32 i = 0U; i < 4U; ++i )
    {
        SSweepHit2D cornerHit = SweepCircleVsCircle( center, r, delta, corners[ i ], 0.0 );
        if ( cornerHit.hit )
        {
            cornerHit.point = corners[ i ];
            ConsiderBetterHit( best, cornerHit );
        }
    }

    return best;
}

/*-------------------------------------------------------------------------*/

SSweepHit2D
CPhysicsSweep2D::SweepAABBVsAABB(
    const SPhysicsAABB2D& aIn,
    const SPhysicsVec2& deltaA,
    const SPhysicsAABB2D& bIn )
{
    SSweepHit2D result;
    const SPhysicsAABB2D a = NormalizeAABB2D( aIn );
    const SPhysicsAABB2D b = NormalizeAABB2D( bIn );

    const Float64 overlapX = MinF64( a.maxX, b.maxX ) - MaxF64( a.minX, b.minX );
    const Float64 overlapY = MinF64( a.maxY, b.maxY ) - MaxF64( a.minY, b.minY );

    /* Strict initial overlap */
    if ( overlapX > 0.0 && overlapY > 0.0 )
    {
        const Float64 acx = 0.5 * ( a.minX + a.maxX );
        const Float64 acy = 0.5 * ( a.minY + a.maxY );
        const Float64 bcx = 0.5 * ( b.minX + b.maxX );
        const Float64 bcy = 0.5 * ( b.minY + b.maxY );

        result.hit = true;
        result.toi = 0.0;

        if ( overlapX <= overlapY )
        {
            if ( acx < bcx )
            {
                result.normal = SPhysicsVec2( -1.0, 0.0 );
                result.point.x = b.minX;
            }
            else
            {
                result.normal = SPhysicsVec2( 1.0, 0.0 );
                result.point.x = b.maxX;
            }
            result.point.y = 0.5 * ( MaxF64( a.minY, b.minY ) + MinF64( a.maxY, b.maxY ) );
        }
        else
        {
            if ( acy < bcy )
            {
                result.normal = SPhysicsVec2( 0.0, -1.0 );
                result.point.y = b.minY;
            }
            else
            {
                result.normal = SPhysicsVec2( 0.0, 1.0 );
                result.point.y = b.maxY;
            }
            result.point.x = 0.5 * ( MaxF64( a.minX, b.minX ) + MinF64( a.maxX, b.maxX ) );
        }
        return result;
    }

    /* Minkowski difference: sweep center of A against B inflated by half-extents of A */
    const Float64 halfWA = 0.5 * ( a.maxX - a.minX );
    const Float64 halfHA = 0.5 * ( a.maxY - a.minY );
    const SPhysicsVec2 centerA( 0.5 * ( a.minX + a.maxX ), 0.5 * ( a.minY + a.maxY ) );
    const SPhysicsAABB2D expanded(
        b.minX - halfWA,
        b.minY - halfHA,
        b.maxX + halfWA,
        b.maxY + halfHA );

    const SSweepHit2D pointHit = SweepPointVsAABB2D( centerA, deltaA, expanded );
    if ( !pointHit.hit )
    {
        return result;
    }

    /* Ignore grazing/touching separation at t == 0 */
    if ( pointHit.toi <= 1.0e-12 && Dot2D( deltaA, pointHit.normal ) >= 0.0 )
    {
        return result;
    }

    result.hit = true;
    result.toi = pointHit.toi;
    result.normal = pointHit.normal;

    const SPhysicsAABB2D am(
        a.minX + deltaA.x * pointHit.toi,
        a.minY + deltaA.y * pointHit.toi,
        a.maxX + deltaA.x * pointHit.toi,
        a.maxY + deltaA.y * pointHit.toi );

    result.point.x = 0.5 * ( MaxF64( am.minX, b.minX ) + MinF64( am.maxX, b.maxX ) );
    result.point.y = 0.5 * ( MaxF64( am.minY, b.minY ) + MinF64( am.maxY, b.maxY ) );
    if ( result.normal.x < -0.5 )
    {
        result.point.x = b.minX;
    }
    else if ( result.normal.x > 0.5 )
    {
        result.point.x = b.maxX;
    }
    if ( result.normal.y < -0.5 )
    {
        result.point.y = b.minY;
    }
    else if ( result.normal.y > 0.5 )
    {
        result.point.y = b.maxY;
    }

    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CCharacterController2D                             //
//                                                                         //
//-------------------------------------------------------------------------*/

CCharacterController2D::CCharacterController2D( void )
    : m_config()
    , m_state()
    , m_staticBoxes()
    , m_staticSegments()
    , m_movingPlatforms()
{
}

/*-------------------------------------------------------------------------*/

CCharacterController2D::~CCharacterController2D( void )
{
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::Reset( void )
{
    m_state = SCharacterController2DState();
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::SetConfig( const SCharacterController2DConfig& config )
{
    m_config = config;
    if ( m_config.halfWidth < 0.0 )
    {
        m_config.halfWidth = 0.0;
    }
    if ( m_config.halfHeight < 0.0 )
    {
        m_config.halfHeight = 0.0;
    }
    if ( m_config.maxSlopeAngleDeg < 0.0 )
    {
        m_config.maxSlopeAngleDeg = 0.0;
    }
    if ( m_config.maxSlopeAngleDeg > 89.0 )
    {
        m_config.maxSlopeAngleDeg = 89.0;
    }
    if ( m_config.stepUpHeight < 0.0 )
    {
        m_config.stepUpHeight = 0.0;
    }
    if ( m_config.snapDownDistance < 0.0 )
    {
        m_config.snapDownDistance = 0.0;
    }
    if ( m_config.skinWidth < 0.0 )
    {
        m_config.skinWidth = 0.0;
    }
    if ( m_config.maxMoveIterations == 0U )
    {
        m_config.maxMoveIterations = 1U;
    }
}

/*-------------------------------------------------------------------------*/

const SCharacterController2DConfig&
CCharacterController2D::GetConfig( void ) const
{
    return m_config;
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::SetPosition( const SPhysicsVec2& pos )
{
    m_state.position = pos;
}

/*-------------------------------------------------------------------------*/

const SCharacterController2DState&
CCharacterController2D::GetState( void ) const
{
    return m_state;
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::ClearObstacles( void )
{
    m_staticBoxes.clear();
    m_staticSegments.clear();
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::AddStaticAABB( const SPhysicsAABB2D& box )
{
    m_staticBoxes.push_back( NormalizeAABB2D( box ) );
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::AddStaticSegment( const SPhysicsSegment2D& seg )
{
    m_staticSegments.push_back( seg );
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::ClearMovingPlatforms( void )
{
    m_movingPlatforms.clear();
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::AddMovingPlatform( const SMovingPlatform2D& platform )
{
    SMovingPlatform2D normalized = platform;
    normalized.bounds = NormalizeAABB2D( platform.bounds );
    m_movingPlatforms.push_back( normalized );
}

/*-------------------------------------------------------------------------*/

void
CCharacterController2D::MoveAndSlide( const SPhysicsVec2& desiredVelocity, Float64 dt )
{
    if ( dt <= 0.0 || !IsFiniteF64( dt ) || !IsFiniteF64( desiredVelocity.x ) || !IsFiniteF64( desiredVelocity.y ) )
    {
        return;
    }

    const bool wasOnGround = m_state.onGround;
    const UInt32 prevGroundPlatformId = m_state.groundPlatformId;
    const SPhysicsVec2 startPos = m_state.position;
    const Float64 minGroundNormalY = std::cos( m_config.maxSlopeAngleDeg * ( kPi2D / 180.0 ) );
    const Float64 skin = m_config.skinWidth;

    m_state.onGround = false;
    m_state.onWall = false;
    m_state.onCeiling = false;
    m_state.groundNormal = SPhysicsVec2( 0.0, 1.0 );
    m_state.wallNormal = SPhysicsVec2( 0.0, 0.0 );
    m_state.groundPlatformId = 0U;
    m_state.slopeAngleDeg = 0.0;

    /* 1. Carry along moving platform if we stood on one last frame */
    if ( wasOnGround && prevGroundPlatformId != 0U )
    {
        const size_t numPlats = m_movingPlatforms.size();
        for ( size_t i = 0; i < numPlats; ++i )
        {
            if ( m_movingPlatforms[ i ].platformId == prevGroundPlatformId )
            {
                const SPhysicsVec2 carryDelta = m_movingPlatforms[ i ].deltaMove;
                const Float64 carryLen = Length2D( carryDelta );
                if ( carryLen > 1.0e-12 )
                {
                    const SCharacterSweepQueryHit carryHit = SweepCharacterWorld(
                        m_state.position,
                        m_config,
                        carryDelta,
                        m_staticBoxes,
                        m_staticSegments,
                        m_movingPlatforms,
                        false );

                    if ( !carryHit.sweep.hit )
                    {
                        m_state.position.x += carryDelta.x;
                        m_state.position.y += carryDelta.y;
                    }
                    else
                    {
                        const Float64 backoff = MinF64( carryHit.sweep.toi, skin / MaxF64( carryLen, 1.0e-9 ) );
                        const Float64 safeT = MaxF64( 0.0, carryHit.sweep.toi - backoff );
                        m_state.position.x += carryDelta.x * safeT;
                        m_state.position.y += carryDelta.y * safeT;
                    }
                }
                break;
            }
        }
    }

    /* 2. Iterative sweep-and-slide movement */
    SPhysicsVec2 remaining( desiredVelocity.x * dt, desiredVelocity.y * dt );
    const UInt32 maxIters = ( m_config.maxMoveIterations > 0U ) ? m_config.maxMoveIterations : 1U;

    for ( UInt32 iter = 0U; iter < maxIters; ++iter )
    {
        const Float64 moveLen = Length2D( remaining );
        if ( moveLen <= 1.0e-10 )
        {
            break;
        }

        const SCharacterSweepQueryHit queryHit = SweepCharacterWorld(
            m_state.position,
            m_config,
            remaining,
            m_staticBoxes,
            m_staticSegments,
            m_movingPlatforms,
            true );

        if ( !queryHit.sweep.hit )
        {
            m_state.position.x += remaining.x;
            m_state.position.y += remaining.y;
            break;
        }

        const SPhysicsVec2 normal = Normalize2D( queryHit.sweep.normal, SPhysicsVec2( 0.0, 1.0 ) );
        const bool isWalkable = ( normal.y > 0.0 ) && ( normal.y >= minGroundNormalY - 1.0e-6 );
        const bool isCeiling = ( normal.y <= -0.5 );
        const bool isWall = !isWalkable && !isCeiling;

        /* Attempt step-up when hitting a vertical/steep ledge while grounded and moving horizontally */
        if ( isWall &&
             ( wasOnGround || m_state.onGround ) &&
             m_config.stepUpHeight > 0.0 &&
             AbsF64( remaining.x ) > 1.0e-7 &&
             remaining.y >= -1.0e-4 )
        {
            const SPhysicsVec2 upDelta( 0.0, m_config.stepUpHeight );
            const SCharacterSweepQueryHit upHit = SweepCharacterWorld(
                m_state.position,
                m_config,
                upDelta,
                m_staticBoxes,
                m_staticSegments,
                m_movingPlatforms,
                true );

            Float64 upMoved = m_config.stepUpHeight;
            if ( upHit.sweep.hit )
            {
                const Float64 upBackoff = MinF64( upHit.sweep.toi, skin / MaxF64( m_config.stepUpHeight, 1.0e-9 ) );
                upMoved = m_config.stepUpHeight * MaxF64( 0.0, upHit.sweep.toi - upBackoff );
            }

            if ( upMoved > 1.0e-6 )
            {
                const SPhysicsVec2 raisedPos( m_state.position.x, m_state.position.y + upMoved );
                const SPhysicsVec2 fwdDelta( remaining.x, 0.0 );
                const SCharacterSweepQueryHit fwdHit = SweepCharacterWorld(
                    raisedPos,
                    m_config,
                    fwdDelta,
                    m_staticBoxes,
                    m_staticSegments,
                    m_movingPlatforms,
                    true );

                Float64 fwdT = 1.0;
                if ( fwdHit.sweep.hit )
                {
                    const Float64 fwdLen = AbsF64( fwdDelta.x );
                    const Float64 fwdBackoff = MinF64( fwdHit.sweep.toi, skin / MaxF64( fwdLen, 1.0e-9 ) );
                    fwdT = MaxF64( 0.0, fwdHit.sweep.toi - fwdBackoff );
                }

                const Float64 blockedHoriz = AbsF64( remaining.x * queryHit.sweep.toi );
                const Float64 steppedHoriz = AbsF64( fwdDelta.x * fwdT );

                if ( steppedHoriz > blockedHoriz + 1.0e-5 )
                {
                    const SPhysicsVec2 topPos( raisedPos.x + fwdDelta.x * fwdT, raisedPos.y );
                    const Float64 downDist = upMoved + skin + 1.0e-3;
                    const SPhysicsVec2 downDelta( 0.0, -downDist );
                    const SCharacterSweepQueryHit downHit = SweepCharacterWorld(
                        topPos,
                        m_config,
                        downDelta,
                        m_staticBoxes,
                        m_staticSegments,
                        m_movingPlatforms,
                        true );

                    if ( downHit.sweep.hit )
                    {
                        const SPhysicsVec2 landNormal = Normalize2D( downHit.sweep.normal, SPhysicsVec2( 0.0, 1.0 ) );
                        const bool landWalkable = ( landNormal.y > 0.0 ) && ( landNormal.y >= minGroundNormalY - 1.0e-6 );
                        if ( landWalkable )
                        {
                            const Float64 downBackoff = MinF64( downHit.sweep.toi, skin / MaxF64( downDist, 1.0e-9 ) );
                            const Float64 safeDownT = MaxF64( 0.0, downHit.sweep.toi - downBackoff );
                            m_state.position.x = topPos.x;
                            m_state.position.y = topPos.y + downDelta.y * safeDownT;
                            m_state.onGround = true;
                            m_state.groundNormal = landNormal;
                            m_state.groundPlatformId = downHit.platformId;
                            m_state.slopeAngleDeg = ComputeSlopeAngleDeg( landNormal );
                            remaining.x *= ( 1.0 - fwdT );
                            remaining.y = 0.0;
                            continue;
                        }
                    }
                }
            }
        }

        /* Advance up to hit minus skin backoff */
        const Float64 backoff = ( queryHit.sweep.toi > 0.0 )
            ? MinF64( queryHit.sweep.toi, skin / MaxF64( moveLen, 1.0e-9 ) )
            : 0.0;
        const Float64 safeT = MaxF64( 0.0, queryHit.sweep.toi - backoff );
        m_state.position.x += remaining.x * safeT;
        m_state.position.y += remaining.y * safeT;

        /* Record contact classification */
        if ( isWalkable )
        {
            m_state.onGround = true;
            m_state.groundNormal = normal;
            m_state.groundPlatformId = queryHit.platformId;
            m_state.slopeAngleDeg = ComputeSlopeAngleDeg( normal );
        }
        else if ( isCeiling )
        {
            m_state.onCeiling = true;
        }
        else
        {
            m_state.onWall = true;
            m_state.wallNormal = normal;
        }

        /* Project remaining displacement onto the contact tangent plane */
        const Float64 remFrac = MaxF64( 0.0, 1.0 - queryHit.sweep.toi );
        remaining.x *= remFrac;
        remaining.y *= remFrac;

        const Float64 dotRem = Dot2D( remaining, normal );
        if ( dotRem < 0.0 )
        {
            remaining.x -= normal.x * dotRem;
            remaining.y -= normal.y * dotRem;
        }

        /* Respect wall-slide normal threshold when pressing directly into a wall */
        if ( isWall && AbsF64( normal.x ) >= m_config.wallSlideMinNormalDot )
        {
            const Float64 remainingLen = Length2D( remaining );
            if ( remainingLen > 1.0e-12 )
            {
                const SPhysicsVec2 remDir( remaining.x / remainingLen, remaining.y / remainingLen );
                if ( AbsF64( Dot2D( remDir, normal ) ) > 1.0e-6 )
                {
                    const Float64 proj = Dot2D( remaining, normal );
                    remaining.x -= normal.x * proj;
                    remaining.y -= normal.y * proj;
                }
            }
        }
    }

    /* 3. Slope snap-down when leaving ground slightly without jumping */
    if ( !m_state.onGround && wasOnGround && m_config.snapDownDistance > 0.0 && desiredVelocity.y <= 1.0e-6 )
    {
        const Float64 probeDist = m_config.snapDownDistance + skin;
        const SPhysicsVec2 probeDelta( 0.0, -probeDist );
        const SCharacterSweepQueryHit snapHit = SweepCharacterWorld(
            m_state.position,
            m_config,
            probeDelta,
            m_staticBoxes,
            m_staticSegments,
            m_movingPlatforms,
            true );

        if ( snapHit.sweep.hit )
        {
            const SPhysicsVec2 snapNormal = Normalize2D( snapHit.sweep.normal, SPhysicsVec2( 0.0, 1.0 ) );
            if ( snapNormal.y > 0.0 && snapNormal.y >= minGroundNormalY - 1.0e-6 )
            {
                const Float64 backoff = MinF64( snapHit.sweep.toi, skin / MaxF64( probeDist, 1.0e-9 ) );
                const Float64 safeT = MaxF64( 0.0, snapHit.sweep.toi - backoff );
                m_state.position.y += probeDelta.y * safeT;
                m_state.onGround = true;
                m_state.groundNormal = snapNormal;
                m_state.groundPlatformId = snapHit.platformId;
                m_state.slopeAngleDeg = ComputeSlopeAngleDeg( snapNormal );
            }
        }
    }

    /* 4. Short ground contact probe so standing still keeps grounded state accurate */
    if ( !m_state.onGround && desiredVelocity.y <= 1.0e-6 )
    {
        const Float64 probeDist = MaxF64( skin * 2.0, 1.0e-3 );
        const SPhysicsVec2 probeDelta( 0.0, -probeDist );
        const SCharacterSweepQueryHit groundProbe = SweepCharacterWorld(
            m_state.position,
            m_config,
            probeDelta,
            m_staticBoxes,
            m_staticSegments,
            m_movingPlatforms,
            true );

        if ( groundProbe.sweep.hit )
        {
            const SPhysicsVec2 probeNormal = Normalize2D( groundProbe.sweep.normal, SPhysicsVec2( 0.0, 1.0 ) );
            if ( probeNormal.y > 0.0 && probeNormal.y >= minGroundNormalY - 1.0e-6 )
            {
                m_state.onGround = true;
                m_state.groundNormal = probeNormal;
                m_state.groundPlatformId = groundProbe.platformId;
                m_state.slopeAngleDeg = ComputeSlopeAngleDeg( probeNormal );
            }
        }
    }

    m_state.velocity.x = ( m_state.position.x - startPos.x ) / dt;
    m_state.velocity.y = ( m_state.position.y - startPos.y ) / dt;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CPhysicsCompositeCollider2D                        //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPhysicsCompositeCollider2D::BuildFromTileGrid(
    UInt32 width,
    UInt32 height,
    Float64 cellSize,
    const GUCEF::vector< UInt8 >& occupancy,
    SCompositeCollider2DResult& outResult,
    Float64 originX,
    Float64 originY )
{
    outResult.boxes.clear();
    outResult.boundarySegments.clear();
    outResult.occupiedCellCount = 0U;

    if ( width == 0U || height == 0U || cellSize <= 0.0 || !IsFiniteF64( cellSize ) )
    {
        return;
    }

    const size_t totalCells = static_cast< size_t >( width ) * static_cast< size_t >( height );
    for ( UInt32 y = 0U; y < height; ++y )
    {
        for ( UInt32 x = 0U; x < width; ++x )
        {
            if ( IsTileOccupied( x, y, width, height, occupancy ) )
            {
                ++outResult.occupiedCellCount;
            }
        }
    }

    if ( outResult.occupiedCellCount == 0U )
    {
        return;
    }

    /* 1. Greedy maximal rectangle merging */
    GUCEF::vector< UInt8 > visited( totalCells, 0U );

    for ( UInt32 y = 0U; y < height; ++y )
    {
        for ( UInt32 x = 0U; x < width; ++x )
        {
            const size_t startIdx = static_cast< size_t >( y ) * static_cast< size_t >( width ) + static_cast< size_t >( x );
            if ( !IsTileOccupied( x, y, width, height, occupancy ) || visited[ startIdx ] != 0U )
            {
                continue;
            }

            /* Expand maximally along +X */
            UInt32 rectW = 1U;
            while ( ( x + rectW ) < width )
            {
                const size_t idx = static_cast< size_t >( y ) * static_cast< size_t >( width ) + static_cast< size_t >( x + rectW );
                if ( !IsTileOccupied( x + rectW, y, width, height, occupancy ) || visited[ idx ] != 0U )
                {
                    break;
                }
                ++rectW;
            }

            /* Expand maximally along +Y while entire span stays occupied and unvisited */
            UInt32 rectH = 1U;
            bool canExpandY = true;
            while ( canExpandY && ( y + rectH ) < height )
            {
                for ( UInt32 dx = 0U; dx < rectW; ++dx )
                {
                    const size_t idx = static_cast< size_t >( y + rectH ) * static_cast< size_t >( width ) + static_cast< size_t >( x + dx );
                    if ( !IsTileOccupied( x + dx, y + rectH, width, height, occupancy ) || visited[ idx ] != 0U )
                    {
                        canExpandY = false;
                        break;
                    }
                }
                if ( canExpandY )
                {
                    ++rectH;
                }
            }

            for ( UInt32 dy = 0U; dy < rectH; ++dy )
            {
                for ( UInt32 dx = 0U; dx < rectW; ++dx )
                {
                    const size_t idx = static_cast< size_t >( y + dy ) * static_cast< size_t >( width ) + static_cast< size_t >( x + dx );
                    visited[ idx ] = 1U;
                }
            }

            outResult.boxes.push_back( SPhysicsAABB2D(
                originX + static_cast< Float64 >( x ) * cellSize,
                originY + static_cast< Float64 >( y ) * cellSize,
                originX + static_cast< Float64 >( x + rectW ) * cellSize,
                originY + static_cast< Float64 >( y + rectH ) * cellSize ) );
        }
    }

    /* 2. Outer boundary segment extraction with collinear edge merging (CCW winding) */

    /* Bottom (-Y) and Top (+Y) horizontal runs per row */
    for ( UInt32 y = 0U; y < height; ++y )
    {
        UInt32 x = 0U;
        while ( x < width )
        {
            const bool hasBottom = IsTileOccupied( x, y, width, height, occupancy ) &&
                ( y == 0U || !IsTileOccupied( x, y - 1U, width, height, occupancy ) );
            if ( !hasBottom )
            {
                ++x;
                continue;
            }
            const UInt32 xStart = x;
            ++x;
            while ( x < width &&
                    IsTileOccupied( x, y, width, height, occupancy ) &&
                    ( y == 0U || !IsTileOccupied( x, y - 1U, width, height, occupancy ) ) )
            {
                ++x;
            }
            const Float64 py = originY + static_cast< Float64 >( y ) * cellSize;
            outResult.boundarySegments.push_back( SPhysicsSegment2D(
                originX + static_cast< Float64 >( xStart ) * cellSize,
                py,
                originX + static_cast< Float64 >( x ) * cellSize,
                py ) );
        }

        x = 0U;
        while ( x < width )
        {
            const bool hasTop = IsTileOccupied( x, y, width, height, occupancy ) &&
                ( ( y + 1U ) >= height || !IsTileOccupied( x, y + 1U, width, height, occupancy ) );
            if ( !hasTop )
            {
                ++x;
                continue;
            }
            const UInt32 xStart = x;
            ++x;
            while ( x < width &&
                    IsTileOccupied( x, y, width, height, occupancy ) &&
                    ( ( y + 1U ) >= height || !IsTileOccupied( x, y + 1U, width, height, occupancy ) ) )
            {
                ++x;
            }
            const Float64 py = originY + static_cast< Float64 >( y + 1U ) * cellSize;
            outResult.boundarySegments.push_back( SPhysicsSegment2D(
                originX + static_cast< Float64 >( x ) * cellSize,
                py,
                originX + static_cast< Float64 >( xStart ) * cellSize,
                py ) );
        }
    }

    /* Left (-X) and Right (+X) vertical runs per column */
    for ( UInt32 x = 0U; x < width; ++x )
    {
        UInt32 y = 0U;
        while ( y < height )
        {
            const bool hasLeft = IsTileOccupied( x, y, width, height, occupancy ) &&
                ( x == 0U || !IsTileOccupied( x - 1U, y, width, height, occupancy ) );
            if ( !hasLeft )
            {
                ++y;
                continue;
            }
            const UInt32 yStart = y;
            ++y;
            while ( y < height &&
                    IsTileOccupied( x, y, width, height, occupancy ) &&
                    ( x == 0U || !IsTileOccupied( x - 1U, y, width, height, occupancy ) ) )
            {
                ++y;
            }
            const Float64 px = originX + static_cast< Float64 >( x ) * cellSize;
            outResult.boundarySegments.push_back( SPhysicsSegment2D(
                px,
                originY + static_cast< Float64 >( y ) * cellSize,
                px,
                originY + static_cast< Float64 >( yStart ) * cellSize ) );
        }

        y = 0U;
        while ( y < height )
        {
            const bool hasRight = IsTileOccupied( x, y, width, height, occupancy ) &&
                ( ( x + 1U ) >= width || !IsTileOccupied( x + 1U, y, width, height, occupancy ) );
            if ( !hasRight )
            {
                ++y;
                continue;
            }
            const UInt32 yStart = y;
            ++y;
            while ( y < height &&
                    IsTileOccupied( x, y, width, height, occupancy ) &&
                    ( ( x + 1U ) >= width || !IsTileOccupied( x + 1U, y, width, height, occupancy ) ) )
            {
                ++y;
            }
            const Float64 px = originX + static_cast< Float64 >( x + 1U ) * cellSize;
            outResult.boundarySegments.push_back( SPhysicsSegment2D(
                px,
                originY + static_cast< Float64 >( yStart ) * cellSize,
                px,
                originY + static_cast< Float64 >( y ) * cellSize ) );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PHYSICS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
