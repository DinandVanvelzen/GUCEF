/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CPathStroker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = 3.14159265358979323846;

/** Adds a closed piece, turned so that its signed area is positive: all pieces run the same way, so overlapping ones add up under the non-zero rule */
void
AddPiece( CFlattenedPath& out, const Float64* xy, UInt32 count )
{
    if ( count < 3 )
        return;
    Float64 twice = 0.0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt32 n = i + 1 == count ? 0 : i + 1;
        twice += xy[ i * 2 ] * xy[ n * 2 + 1 ] - xy[ n * 2 ] * xy[ i * 2 + 1 ];
    }
    if ( twice == 0.0 || twice != twice )
        return;
    out.BeginContour();
    if ( twice > 0.0 )
    {
        for ( UInt32 i=0; i<count; ++i )
            out.AddPoint( xy[ i * 2 ], xy[ i * 2 + 1 ] );
    }
    else
    {
        for ( UInt32 i=count; i>0; --i )
            out.AddPoint( xy[ ( i - 1 ) * 2 ], xy[ ( i - 1 ) * 2 + 1 ] );
    }
    out.EndContour( true );
}

/** The number of corners of a polygon that stays within 'tolerance' of a circle of the radius */
UInt32
CircleSegments( Float64 radius, Float64 tolerance )
{
    if ( !( radius > tolerance ) )
        return 8;
    const Float64 step = acos( 1.0 - tolerance / radius );
    const Float64 count = step > 0.0 ? ceil( Pi / step ) : 256.0;
    return count < 8.0 ? 8 : ( count > 256.0 ? 256 : (UInt32) count );
}

void
AddCircle( CFlattenedPath& out, Float64 cx, Float64 cy, Float64 radius, Float64 tolerance )
{
    if ( !( radius > 0.0 ) )
        return;
    const UInt32 n = CircleSegments( radius, tolerance );
    GUCEF::vector< Float64 > xy( (size_t) n * 2 );
    for ( UInt32 i=0; i<n; ++i )
    {
        const Float64 a = 2.0 * Pi * (Float64) i / (Float64) n;
        xy[ i * 2 ] = cx + radius * cos( a );
        xy[ i * 2 + 1 ] = cy + radius * sin( a );
    }
    AddPiece( out, &xy[ 0 ], n );
}

/** The corner of two segments with unit directions d1 and d2 meeting at ( vx, vy ) */
void
AddJoin( CFlattenedPath& out, Float64 vx, Float64 vy, Float64 d1x, Float64 d1y, Float64 d2x, Float64 d2y, Float64 h, TJoinStyle join, Float64 miterLimit, Float64 tolerance )
{
    const Float64 cross = d1x * d2y - d1y * d2x;
    const Float64 dot = d1x * d2x + d1y * d2y;
    if ( fabs( cross ) < 1e-12 && dot > 0.0 )
        return;     // straight on
    // a round join that would stand out less than the tolerance is the bevel: no hairline gap is left between the two segments
    bool round = JOIN_ROUND == join;
    if ( round && dot > 0.0 && h * ( 1.0 - sqrt( ( 1.0 + dot ) / 2.0 ) ) < tolerance * 0.5 )
        round = false;
    if ( round )
    {
        AddCircle( out, vx, vy, h, tolerance );
        return;
    }
    // the outer side is the one where the offset edges of the two segments part
    const Float64 side = cross > 0.0 ? -1.0 : 1.0;
    const Float64 p1x = vx - d1y * h * side, p1y = vy + d1x * h * side;
    const Float64 p2x = vx - d2y * h * side, p2y = vy + d2x * h * side;
    if ( JOIN_MITER == join && dot > -0.9999 )
    {
        const Float64 ratio = 1.0 / sqrt( ( 1.0 + dot ) / 2.0 );
        if ( ratio <= miterLimit )
        {
            const Float64 k = h * side / ( 1.0 + dot );
            const Float64 tipX = vx + ( -d1y - d2y ) * k, tipY = vy + ( d1x + d2x ) * k;
            const Float64 quad[ 8 ] = { vx, vy, p1x, p1y, tipX, tipY, p2x, p2y };
            AddPiece( out, quad, 4 );
            return;
        }
    }
    const Float64 tri[ 6 ] = { vx, vy, p1x, p1y, p2x, p2y };
    AddPiece( out, tri, 3 );
}

/** The end of an open stroke at ( px, py ), where the stroke leaves in the direction ( dx, dy ) */
void
AddCapPiece( CFlattenedPath& out, Float64 px, Float64 py, Float64 dx, Float64 dy, Float64 h, TCapStyle cap, Float64 tolerance )
{
    if ( CAP_ROUND == cap )
    {
        AddCircle( out, px, py, h, tolerance );
    }
    else
    if ( CAP_SQUARE == cap )
    {
        const Float64 nx = -dy * h, ny = dx * h;
        const Float64 quad[ 8 ] = { px + nx, py + ny, px + nx + dx * h, py + ny + dy * h, px - nx + dx * h, py - ny + dy * h, px - nx, py - ny };
        AddPiece( out, quad, 4 );
    }
}

/** A stroke of no length: the shape of the cap, turned along the direction ( dx, dy ) */
void
AddDot( CFlattenedPath& out, Float64 px, Float64 py, Float64 dx, Float64 dy, Float64 h, TCapStyle cap, Float64 tolerance )
{
    if ( CAP_ROUND == cap )
    {
        AddCircle( out, px, py, h, tolerance );
    }
    else
    if ( CAP_SQUARE == cap )
    {
        const Float64 nx = -dy * h, ny = dx * h, ax = dx * h, ay = dy * h;
        const Float64 quad[ 8 ] = { px - ax + nx, py - ay + ny, px + ax + nx, py + ay + ny, px + ax - nx, py + ay - ny, px - ax - nx, py - ay - ny };
        AddPiece( out, quad, 4 );
    }
}

/*-------------------------------------------------------------------------*/

/** Strokes one polyline (x and y pairs), open or closed */
void
StrokePolyline( CFlattenedPath& out, const Float64* xy, UInt32 count, bool closed, Float64 h, TJoinStyle join, Float64 miterLimit, TCapStyle cap, Float64 tolerance )
{
    // equal neighbours carry no direction
    GUCEF::vector< Float64 > q;
    q.reserve( (size_t) count * 2 );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !q.empty() && fabs( xy[ i * 2 ] - q[ q.size() - 2 ] ) < 1e-9 && fabs( xy[ i * 2 + 1 ] - q[ q.size() - 1 ] ) < 1e-9 )
            continue;
        q.push_back( xy[ i * 2 ] );
        q.push_back( xy[ i * 2 + 1 ] );
    }
    if ( closed && q.size() >= 4 && fabs( q[ 0 ] - q[ q.size() - 2 ] ) < 1e-9 && fabs( q[ 1 ] - q[ q.size() - 1 ] ) < 1e-9 )
    {
        q.pop_back();
        q.pop_back();
    }
    const UInt32 m = (UInt32) ( q.size() / 2 );
    if ( 0 == m )
        return;
    if ( 1 == m )
    {
        // a dot
        AddDot( out, q[ 0 ], q[ 1 ], 1.0, 0.0, h, cap, tolerance );
        return;
    }
    const bool loop = closed && m >= 3;
    const UInt32 segments = loop ? m : m - 1;
    GUCEF::vector< Float64 > dir( (size_t) segments * 2 );
    for ( UInt32 s=0; s<segments; ++s )
    {
        const UInt32 a = s, b = ( s + 1 ) % m;
        const Float64 dx = q[ b * 2 ] - q[ a * 2 ], dy = q[ b * 2 + 1 ] - q[ a * 2 + 1 ];
        const Float64 length = sqrt( dx * dx + dy * dy );
        dir[ s * 2 ] = dx / length;
        dir[ s * 2 + 1 ] = dy / length;
        const Float64 nx = -dir[ s * 2 + 1 ] * h, ny = dir[ s * 2 ] * h;
        const Float64 quad[ 8 ] = { q[ a * 2 ] + nx, q[ a * 2 + 1 ] + ny, q[ b * 2 ] + nx, q[ b * 2 + 1 ] + ny, q[ b * 2 ] - nx, q[ b * 2 + 1 ] - ny, q[ a * 2 ] - nx, q[ a * 2 + 1 ] - ny };
        AddPiece( out, quad, 4 );
    }
    // corners
    const UInt32 firstCorner = loop ? 0 : 1;
    const UInt32 lastCorner = loop ? m : m - 1;       // one past
    for ( UInt32 v=firstCorner; v<lastCorner; ++v )
    {
        const UInt32 before = ( v + segments - 1 ) % segments, after = v % segments;
        AddJoin( out, q[ v * 2 ], q[ v * 2 + 1 ], dir[ before * 2 ], dir[ before * 2 + 1 ], dir[ after * 2 ], dir[ after * 2 + 1 ], h, join, miterLimit, tolerance );
    }
    // ends
    if ( !loop )
    {
        AddCapPiece( out, q[ 0 ], q[ 1 ], -dir[ 0 ], -dir[ 1 ], h, cap, tolerance );
        AddCapPiece( out, q[ ( m - 1 ) * 2 ], q[ ( m - 1 ) * 2 + 1 ], dir[ ( segments - 1 ) * 2 ], dir[ ( segments - 1 ) * 2 + 1 ], h, cap, tolerance );
    }
}

/** Cuts a polyline into the dashes of the pattern and strokes each one */
void
StrokeDashed( CFlattenedPath& out, const Float64* xy, UInt32 count, bool closed, const CStrokeStyle& style, Float64 h, Float64 tolerance )
{
    const GUCEF::vector< Float64 >& pattern = style.GetDashes();
    Float64 total = 0.0;
    for ( size_t i=0; i<pattern.size(); ++i )
        total += pattern[ i ];
    if ( !( total > 0.0 ) )
        return;
    // where in the pattern the path starts
    Float64 start = fmod( style.GetDashOffset(), total );
    if ( start < 0.0 )
        start += total;
    size_t index = 0;
    Float64 remaining = pattern[ 0 ];
    while ( start > 0.0 )
    {
        if ( start >= remaining )
        {
            start -= remaining;
            index = ( index + 1 ) % pattern.size();
            remaining = pattern[ index ];
        }
        else
        {
            remaining -= start;
            start = 0.0;
        }
    }
    GUCEF::vector< Float64 > piece;
    const UInt32 points = closed ? count + 1 : count;
    for ( UInt32 i=0; i+1<points; ++i )
    {
        const UInt32 a = i, b = ( i + 1 ) % count;
        const Float64 ax = xy[ a * 2 ], ay = xy[ a * 2 + 1 ];
        const Float64 dx = xy[ b * 2 ] - ax, dy = xy[ b * 2 + 1 ] - ay;
        const Float64 length = sqrt( dx * dx + dy * dy );
        if ( !( length > 0.0 ) )
            continue;
        const Float64 ux = dx / length, uy = dy / length;
        Float64 position = 0.0;
        while ( position < length )
        {
            const bool on = 0 == ( index & 1 );
            const Float64 take = remaining < length - position ? remaining : length - position;
            if ( on )
            {
                if ( piece.empty() )
                {
                    piece.push_back( ax + ux * position );
                    piece.push_back( ay + uy * position );
                }
                piece.push_back( ax + ux * ( position + take ) );
                piece.push_back( ay + uy * ( position + take ) );
            }
            position += take;
            remaining -= take;
            if ( remaining <= 0.0 )
            {
                if ( on && !piece.empty() )
                {
                    // a dash of length 0 is a dot that has the direction of the path for its square cap
                    if ( 4 == piece.size() && piece[ 0 ] == piece[ 2 ] && piece[ 1 ] == piece[ 3 ] )
                    {
                        AddDot( out, piece[ 0 ], piece[ 1 ], ux, uy, h, style.GetCap(), tolerance );
                    }
                    else
                    {
                        StrokePolyline( out, &piece[ 0 ], (UInt32) ( piece.size() / 2 ), false, h, style.GetJoin(), style.GetMiterLimit(), style.GetCap(), tolerance );
                    }
                    piece.clear();
                }
                index = ( index + 1 ) % pattern.size();
                remaining = pattern[ index ];
                // a pattern of zero lengths only is not used (CStrokeStyle), a zero length step moves on without taking any of the path
                if ( 0.0 == remaining && 0 != ( index & 1 ) )
                    continue;
            }
        }
    }
    if ( !piece.empty() )
        StrokePolyline( out, &piece[ 0 ], (UInt32) ( piece.size() / 2 ), false, h, style.GetJoin(), style.GetMiterLimit(), style.GetCap(), tolerance );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPathStroker::Stroke( const CFlattenedPath& path, const CStrokeStyle& style, Float64 tolerance, CFlattenedPath& result )
{GUCEF_TRACE;

    result.Clear();
    const Float64 h = style.GetWidth() / 2.0;
    if ( !( h > 0.0 ) )
        return;
    if ( !( tolerance > 0.0 ) )
        tolerance = 0.25;
    for ( UInt32 c=0; c<path.GetContourCount(); ++c )
    {
        const Float64* xy = path.GetPoints() + (size_t) path.GetContourStart( c ) * 2;
        const UInt32 count = path.GetContourPointCount( c );
        if ( style.IsDashed() )
            StrokeDashed( result, xy, count, path.IsContourClosed( c ), style, h, tolerance );
        else
            StrokePolyline( result, xy, count, path.IsContourClosed( c ), h, style.GetJoin(), style.GetMiterLimit(), style.GetCap(), tolerance );
    }
}

/*-------------------------------------------------------------------------*/

void
CPathStroker::StrokeVariableWidth( const Float64* points, const Float64* widths, UInt32 count, Float64 tolerance, CFlattenedPath& result )
{GUCEF_TRACE;

    result.Clear();
    if ( GUCEF_NULL == points || GUCEF_NULL == widths || 0 == count )
        return;
    if ( !( tolerance > 0.0 ) )
        tolerance = 0.25;
    // a segment is a trapezoid between the two half widths, every point a circle of its half width: round ends and corners
    UInt32 previous = 0;
    bool haveFirst = false;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 r = widths[ i ] > 0.0 ? widths[ i ] / 2.0 : 0.0;
        if ( !haveFirst )
        {
            AddCircle( result, points[ i * 2 ], points[ i * 2 + 1 ], r, tolerance );
            previous = i;
            haveFirst = true;
            continue;
        }
        const Float64 ax = points[ previous * 2 ], ay = points[ previous * 2 + 1 ];
        const Float64 bx = points[ i * 2 ], by = points[ i * 2 + 1 ];
        const Float64 dx = bx - ax, dy = by - ay;
        const Float64 length = sqrt( dx * dx + dy * dy );
        if ( !( length > 1e-9 ) )
            continue;
        const Float64 ra = widths[ previous ] > 0.0 ? widths[ previous ] / 2.0 : 0.0;
        const Float64 nx = -dy / length, ny = dx / length;
        const Float64 quad[ 8 ] = { ax + nx * ra, ay + ny * ra, bx + nx * r, by + ny * r, bx - nx * r, by - ny * r, ax - nx * ra, ay - ny * ra };
        AddPiece( result, quad, 4 );
        // the circle of a point that lies inside the trapezoids around it adds nothing: only the last point and those where the width or direction changes
        const bool last = i + 1 == count;
        bool needed = last;
        if ( !needed )
        {
            const Float64 cx = points[ ( i + 1 ) * 2 ] - bx, cy = points[ ( i + 1 ) * 2 + 1 ] - by;
            const Float64 nextLength = sqrt( cx * cx + cy * cy );
            if ( nextLength > 1e-9 )
            {
                const Float64 dot = ( dx * cx + dy * cy ) / ( length * nextLength );
                needed = dot < 0.9999 && r * ( 1.0 - sqrt( ( 1.0 + dot ) / 2.0 ) ) >= tolerance * 0.5;
            }
        }
        if ( needed )
            AddCircle( result, bx, by, r, tolerance );
        previous = i;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
