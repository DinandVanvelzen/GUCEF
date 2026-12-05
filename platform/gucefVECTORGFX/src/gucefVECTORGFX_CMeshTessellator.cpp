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

#include "gucefVECTORGFX_CMeshTessellator.h"
#include "gucefVECTORGFX_CPathFlattener.h"
#include "gucefVECTORGFX_CPathStroker.h"
#include "gucefVECTORGFX_CSvgPathData.h"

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

Float64
ScaleOf( const CAffine2D& t )
{
    return sqrt( fabs( t.a * t.d - t.b * t.c ) );
}

/** A colour that is multiplied by its alpha, as a colour that is not, with the alpha scaled by the opacity */
SRgba8
Straight( const SRgba8& premultiplied, Float64 opacity )
{
    const UInt32 a = premultiplied.a;
    if ( 0 == a )
        return SRgba8( 0, 0, 0, 0 );
    UInt32 c[ 3 ] = { premultiplied.r, premultiplied.g, premultiplied.b };
    for ( UInt32 i=0; i<3; ++i )
    {
        c[ i ] = ( c[ i ] * 255 + a / 2 ) / a;
        if ( c[ i ] > 255 )
            c[ i ] = 255;
    }
    const Float64 alpha = (Float64) a * ( opacity < 0.0 ? 0.0 : ( opacity > 1.0 ? 1.0 : opacity ) );
    return SRgba8( (UInt8) c[ 0 ], (UInt8) c[ 1 ], (UInt8) c[ 2 ], (UInt8) ( alpha + 0.5 ) );
}


/** The colour of the paint at a position as a vertex gets it: not multiplied by its alpha, the alpha scaled by the opacity and the coverage */
SRgba8
PaintColour( const CPaint& paint, Float64 x, Float64 y, Float64 opacity, Float32 coverage )
{
    SRgba8 colour = Straight( paint.ColourAt( x, y ), opacity );
    colour.a = (UInt8) ( (Float32) colour.a * coverage + 0.5f );
    return colour;
}

/** The error function, to about 1.5e-7 (Abramowitz and Stegun 7.1.26) */
Float64
ErrorFunction( Float64 x )
{
    const Float64 sign = x < 0.0 ? -1.0 : 1.0;
    x = fabs( x );
    const Float64 t = 1.0 / ( 1.0 + 0.3275911 * x );
    const Float64 y = 1.0 - ( ( ( ( ( 1.061405429 * t - 1.453152027 ) * t ) + 1.421413741 ) * t - 0.284496736 ) * t + 0.254829592 ) * t * exp( -x * x );
    return sign * y;
}

/** How much of a half plane a Gaussian blur covers at 'x' standard deviations outside its edge, times the gain and stopping at full */
Float64
GaussianCoverage( Float64 x, Float64 gain )
{
    const Float64 coverage = 0.5 * ( 1.0 - ErrorFunction( x * 0.70710678118654752 ) ) * gain;
    return coverage > 1.0 ? 1.0 : ( coverage < 0.0 ? 0.0 : coverage );
}
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshTessellator::CMeshTessellator( void )
    : m_drawing( GUCEF_NULL ) ,
      m_parameters()          ,
      m_options()             ,
      m_mesh( GUCEF_NULL )    ,
      m_user()                ,
      m_device()              ,
      m_strokeUser()          ,
      m_strokeDevice()        ,
      m_clipPath()            ,
      m_clipper()             ,
      m_triangulator()        ,
      m_rings()               ,
      m_polygons()            ,
      m_points()              ,
      m_outerPoints()         ,
      m_holeCounts()          ,
      m_triangles()           ,
      m_fringePoints()        ,
      m_work()                ,
      m_workColours()         ,
      m_workTriangles()       ,
      m_midpoints()           ,
      m_pending()             ,
      m_subdivided()          ,
      m_effectPolygons()      ,
      m_effectDistances()     ,
      m_effectStrengths()     ,
      m_corners()             ,
      m_ringStart()           ,
      m_ringLength()          ,
      m_holeReach()           ,
      m_firstOfCorner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMeshTessellator::~CMeshTessellator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMeshTessellator::Tessellate( const CDrawing& drawing, const CDrawingParameters& parameters, const CAffine2D& drawingToMesh, const STessellationOptions& options, CTessellatedMesh& mesh )
{GUCEF_TRACE;

    m_drawing = &drawing;
    drawing.ResolveParameters( parameters, m_parameters );
    m_options = options;
    if ( !( m_options.flattenTolerance > 0.0 ) )
        m_options.flattenTolerance = 0.1;
    if ( m_options.fringe < 0.0 )
        m_options.fringe = 0.0;
    m_mesh = &mesh;
    bool ok = true;
    for ( UInt32 i=0; i<drawing.GetNodeCount(); ++i )
        ok = TessellateNode( drawing.GetNode( i ), drawingToMesh, GUCEF_NULL, 1.0 ) && ok;
    m_drawing = GUCEF_NULL;
    m_mesh = GUCEF_NULL;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CMeshTessellator::TessellateNodes( const GUCEF::vector< CDrawingNode* >& nodes, const CAffine2D& parent, const TPaths* clip, Float64 opacity )
{GUCEF_TRACE;

    bool ok = true;
    for ( size_t i=0; i<nodes.size(); ++i )
        ok = TessellateNode( *nodes[ i ], parent, clip, opacity ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CMeshTessellator::TessellateNode( const CDrawingNode& node, const CAffine2D& parent, const TPaths* clip, Float64 opacity )
{GUCEF_TRACE;

    if ( !node.when.Evaluate( m_parameters ) )
        return true;
    const CAffine2D transform = node.hasTransform ? parent.Multiply( node.transform ) : parent;
    SDrawingStyleSettings settings;
    if ( !m_drawing->ResolveNodeStyle( m_parameters, node, settings ) )
        return false;
    Float64 own = settings.opacity.ResolveNumber( m_parameters, 1.0 );
    own = own < 0.0 ? 0.0 : ( own > 1.0 ? 1.0 : own );
    const Float64 total = opacity * own;

    if ( DRAWINGNODE_SHAPE == node.kind )
        return TessellateShape( node, settings, transform, clip, total );
    if ( !( total > 0.0 ) )
        return true;

    // a group: its clip (in its own units) cut to the clip around it
    TPaths ownClip;
    const TPaths* active = clip;
    if ( node.clipData.Length() > 0 )
    {
        CShapePath clipShape;
        if ( !node.BuildClipPath( m_parameters, clipShape ) )
            return false;
        if ( !( ScaleOf( transform ) > 1e-9 ) )
            return true;
        CPathFlattener::Flatten( clipShape, transform, m_options.flattenTolerance, m_clipPath );
        TPaths rings;
        MakeRings( m_clipPath, rings );
        TPolygons cut;
        MakePolygons( rings, GEOMETRY::POLYGONFILL_NON_ZERO, clip, cut );
        for ( size_t p=0; p<cut.size(); ++p )
        {
            ownClip.push_back( TPath( cut[ p ].outer.points.begin(), cut[ p ].outer.points.end() ) );
            for ( size_t h=0; h<cut[ p ].holes.size(); ++h )
                ownClip.push_back( TPath( cut[ p ].holes[ h ].points.begin(), cut[ p ].holes[ h ].points.end() ) );
        }
        active = &ownClip;
        if ( ownClip.empty() )
            return true;        // nothing of the group is inside its clip
    }
    return TessellateNodes( node.children, transform, active, total );
}

/*-------------------------------------------------------------------------*/

bool
CMeshTessellator::TessellateShape( const CDrawingNode& node, const SDrawingStyleSettings& style, const CAffine2D& transform, const TPaths* clip, Float64 opacity )
{GUCEF_TRACE;

    if ( !( opacity > 0.0 ) )
        return true;
    const Float64 scale = ScaleOf( transform );
    if ( !( scale > 1e-9 ) )
        return true;
    CShapePath path;
    if ( !node.BuildPath( m_parameters, path ) )
        return false;
    Float64 minX, minY, maxX, maxY;
    if ( path.IsEmpty() || !path.GetBounds( minX, minY, maxX, maxY ) )
        return true;

    // in the units of the drawing, then to the mesh
    CPathFlattener::Flatten( path, CAffine2D(), m_options.flattenTolerance / scale, m_user );
    const GEOMETRY::TPolygonFillRule rule = FILLRULE_EVEN_ODD == style.fillRule ? GEOMETRY::POLYGONFILL_EVEN_ODD : GEOMETRY::POLYGONFILL_NON_ZERO;

    CPaint fillPaint, strokePaint;
    const Float64 width = style.strokeWidth.ResolveNumber( m_parameters, 1.0 );
    const bool filled = style.fill.IsVisible() && style.fill.Resolve( m_parameters, minX, minY, maxX - minX, maxY - minY, fillPaint );
    const bool stroked = style.stroke.IsVisible() && width > 0.0 && style.stroke.Resolve( m_parameters, minX, minY, maxX - minX, maxY - minY, strokePaint );
    if ( filled )
        m_device.AssignTransformed( m_user, transform );
    if ( stroked || ( style.hasEffects && !filled ) )
    {
        CStrokeStyle strokeStyle;
        strokeStyle.SetWidth( width );
        if ( style.join >= 0 )
            strokeStyle.SetJoin( (TJoinStyle) style.join );
        if ( style.cap >= 0 )
            strokeStyle.SetCap( (TCapStyle) style.cap );
        strokeStyle.SetMiterLimit( style.miterLimit.ResolveNumber( m_parameters, 4.0 ) );
        if ( style.hasDashes && !style.dashes.empty() )
        {
            GUCEF::vector< Float64 > lengths;
            for ( size_t i=0; i<style.dashes.size(); ++i )
                lengths.push_back( style.dashes[ i ].ResolveNumber( m_parameters, 0.0 ) );
            strokeStyle.SetDashes( &lengths[ 0 ], (UInt32) lengths.size(), style.dashOffset.ResolveNumber( m_parameters, 0.0 ) );
        }
        CPathStroker::Stroke( m_user, strokeStyle, CPathFlattener::StrokeTolerance() / scale, m_strokeUser );
        m_strokeDevice.AssignTransformed( m_strokeUser, transform );
    }

    // the effects go below the shape: they follow its fill, or its stroke when it has no fill (and are not cut to the clip)
    if ( style.hasEffects && ( filled || stroked ) )
    {
        if ( filled )
        {
            MakeRings( m_device, m_rings );
            MakePolygons( m_rings, rule, GUCEF_NULL, m_polygons );
        }
        else
        {
            MakeRings( m_strokeDevice, m_rings );
            MakePolygons( m_rings, GEOMETRY::POLYGONFILL_NON_ZERO, GUCEF_NULL, m_polygons );
        }
        for ( size_t i=0; i<style.effects.size(); ++i )
        {
            SShadowEffect effect;
            if ( style.effects[ i ].Resolve( m_parameters, scale, effect ) )
                EmitEffect( m_polygons, effect, opacity );
        }
    }

    if ( filled )
    {
        MakeRings( m_device, m_rings );
        MakePolygons( m_rings, rule, clip, m_polygons );
        fillPaint.Prepare( transform );
        Emit( m_polygons, fillPaint, opacity );
    }
    if ( stroked )
    {
        MakeRings( m_strokeDevice, m_rings );
        // the pieces of a stroke overlap: their union is the stroke
        MakePolygons( m_rings, GEOMETRY::POLYGONFILL_NON_ZERO, clip, m_polygons );
        strokePaint.Prepare( transform );
        Emit( m_polygons, strokePaint, opacity );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::MakeRings( const CFlattenedPath& path, TPaths& rings )
{GUCEF_TRACE;

    rings.clear();
    const Float64* xy = path.GetPoints();
    for ( UInt32 c=0; c<path.GetContourCount(); ++c )
    {
        const UInt32 start = path.GetContourStart( c ), count = path.GetContourPointCount( c );
        TPath ring;
        ring.reserve( count );
        for ( UInt32 i=0; i<count; ++i )
        {
            const TPoint point( xy[ ( start + i ) * 2 ], xy[ ( start + i ) * 2 + 1 ] );
            if ( !ring.empty() && ring.back().x == point.x && ring.back().y == point.y )
                continue;
            ring.push_back( point );
        }
        if ( ring.size() > 1 && ring.front().x == ring.back().x && ring.front().y == ring.back().y )
            ring.pop_back();
        if ( ring.size() >= 3 )
            rings.push_back( ring );
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::MakePolygons( const TPaths& rings, GEOMETRY::TPolygonFillRule rule, const TPaths* clip, TPolygons& polygons )
{GUCEF_TRACE;

    polygons.clear();
    if ( rings.empty() )
        return;
    m_clipper.Clear();
    for ( size_t i=0; i<rings.size(); ++i )
        m_clipper.AddSubject( rings[ i ] );
    if ( GUCEF_NULL != clip )
    {
        for ( size_t i=0; i<clip->size(); ++i )
            m_clipper.AddClip( (*clip)[ i ] );
        m_clipper.Execute( GEOMETRY::POLYGONBOOLEAN_INTERSECTION, rule, GEOMETRY::POLYGONFILL_NON_ZERO, polygons );
    }
    else
    {
        m_clipper.Execute( GEOMETRY::POLYGONBOOLEAN_UNION, rule, GEOMETRY::POLYGONFILL_NON_ZERO, polygons );
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::MeasureCorner( const TPoint& previous, const TPoint& current, const TPoint& next, SCorner& corner )
{GUCEF_TRACE;

    corner.miterX = 0.0; corner.miterY = 0.0; corner.normalX = 0.0; corner.normalY = 0.0; corner.turn = 0.0; corner.count = 1; corner.inset = 1e30;
    const Float64 d1x = current.x - previous.x, d1y = current.y - previous.y;
    const Float64 d2x = next.x - current.x, d2y = next.y - current.y;
    const Float64 l1 = sqrt( d1x * d1x + d1y * d1y ), l2 = sqrt( d2x * d2x + d2y * d2y );
    if ( !( l1 > 0.0 ) || !( l2 > 0.0 ) )
        return;

    // the normals of the two edges, pointing away from the region (the right of the direction of the ring)
    const Float64 n1x = d1y / l1, n1y = -d1x / l1, n2x = d2y / l2, n2y = -d2x / l2;
    const Float64 k = 1.0 + n1x * n2x + n1y * n2y;
    // the miter: the offset vector that moves both edges by one unit, kept from growing at sharp corners
    const Float64 sx = n1x + n2x, sy = n1y + n2y;
    if ( k > 0.25 )
    {
        corner.miterX = sx / k;
        corner.miterY = sy / k;
    }
    else
    {
        const Float64 length = sqrt( sx * sx + sy * sy );
        corner.miterX = length > 0.0 ? sx / length * 2.0 : n1x;
        corner.miterY = length > 0.0 ? sy / length * 2.0 : n1y;
    }

    // a corner that points outward opens a gap when the edges are moved outward: it gets a round join of a few points
    corner.normalX = n1x; corner.normalY = n1y;
    const Float64 cross = n1x * n2y - n1y * n2x;
    if ( cross > 0.0 )
    {
        const Float64 turn = atan2( cross, n1x * n2x + n1y * n2y );
        // moving the edges inward by more than this makes them cross: each of the two edges may give up half of its length
        const Float64 shorter = l1 < l2 ? l1 : l2;
        const Float64 tangent = tan( turn * 0.5 );
        if ( tangent > 1e-9 )
            corner.inset = 0.5 * shorter / tangent;
        if ( turn > 0.25 )
        {
            corner.turn = turn;
            UInt32 steps = (UInt32) ceil( turn / 0.4 );
            if ( steps > 12 )
                steps = 12;
            corner.count = steps + 1;
        }
    }
}

/*-------------------------------------------------------------------------*/

Float64
CMeshTessellator::ThicknessOf( const TPolygon& polygon )
{GUCEF_TRACE;

    Float64 area = polygon.outer.GetArea(), perimeter = polygon.outer.GetPerimeter();
    for ( size_t h=0; h<polygon.holes.size(); ++h )
    {
        area -= polygon.holes[ h ].GetArea();
        perimeter += polygon.holes[ h ].GetPerimeter();
    }
    return perimeter > 0.0 ? 2.0 * area / perimeter : 0.0;
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::AddWorkVertex( Float64 x, Float64 y, Float64 sampleX, Float64 sampleY, Float32 coverage )
{GUCEF_TRACE;

    SWorkVertex vertex;
    vertex.x = x; vertex.y = y; vertex.sampleX = sampleX; vertex.sampleY = sampleY; vertex.coverage = coverage;
    m_work.push_back( vertex );
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshTessellator::WorkMidpoint( UInt32 a, UInt32 b, const CPaint& paint, Float64 opacity )
{GUCEF_TRACE;

    const UInt32 lo = a < b ? a : b, hi = a < b ? b : a;
    const UInt64 key = ( (UInt64) lo << 32 ) | (UInt64) hi;
    TMidpointMap::iterator found = m_midpoints.find( key );
    if ( found != m_midpoints.end() )
        return (*found).second;

    SWorkVertex mid;
    const SWorkVertex& va = m_work[ a ];
    const SWorkVertex& vb = m_work[ b ];
    mid.x = ( va.x + vb.x ) * 0.5; mid.y = ( va.y + vb.y ) * 0.5;
    mid.sampleX = ( va.sampleX + vb.sampleX ) * 0.5; mid.sampleY = ( va.sampleY + vb.sampleY ) * 0.5;
    mid.coverage = ( va.coverage + vb.coverage ) * 0.5f;
    const UInt32 index = (UInt32) m_work.size();
    m_work.push_back( mid );
    m_workColours.push_back( PaintColour( paint, mid.sampleX, mid.sampleY, opacity, mid.coverage ) );
    m_midpoints[ key ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

Float64
CMeshTessellator::WorkTriangleError( UInt32 a, UInt32 b, UInt32 c, const CPaint& paint, Float64 opacity ) const
{GUCEF_TRACE;

    // the middles of the edges and of the triangle, and three more places that do not lie in the middle of anything: a gradient that repeats
    // with the length of an edge would otherwise look straight at the places that are looked at
    static const Float64 weights[ 7 ][ 3 ] = { { 0.5, 0.5, 0.0 }, { 0.0, 0.5, 0.5 }, { 0.5, 0.0, 0.5 }, { 1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0 }, { 0.71, 0.2, 0.09 }, { 0.12, 0.69, 0.19 }, { 0.17, 0.11, 0.72 } };
    const UInt32 index[ 3 ] = { a, b, c };
    Float64 worst = 0.0;
    for ( UInt32 s=0; s<7; ++s )
    {
        Float64 sx = 0.0, sy = 0.0, coverage = 0.0, channel[ 4 ] = { 0.0, 0.0, 0.0, 0.0 };
        for ( UInt32 v=0; v<3; ++v )
        {
            const SWorkVertex& vertex = m_work[ index[ v ] ];
            const SRgba8& colour = m_workColours[ index[ v ] ];
            const Float64 w = weights[ s ][ v ];
            sx += vertex.sampleX * w; sy += vertex.sampleY * w; coverage += vertex.coverage * w;
            channel[ 0 ] += colour.r * w; channel[ 1 ] += colour.g * w; channel[ 2 ] += colour.b * w; channel[ 3 ] += colour.a * w;
        }
        const SRgba8 exact = PaintColour( paint, sx, sy, opacity, (Float32) coverage );
        const Float64 alpha = exact.a > channel[ 3 ] ? exact.a : channel[ 3 ];
        // a difference of colour counts as much as the colour is seen
        Float64 colourDifference = 0.0;
        const Float64 e[ 3 ] = { (Float64) exact.r, (Float64) exact.g, (Float64) exact.b };
        for ( UInt32 k=0; k<3; ++k )
        {
            const Float64 d = fabs( e[ k ] - channel[ k ] );
            if ( d > colourDifference )
                colourDifference = d;
        }
        colourDifference *= alpha / 255.0;
        const Float64 alphaDifference = fabs( (Float64) exact.a - channel[ 3 ] );
        const Float64 error = colourDifference > alphaDifference ? colourDifference : alphaDifference;
        if ( error > worst )
            worst = error;
    }
    return worst;
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::Subdivide( const CPaint& paint, Float64 opacity )
{GUCEF_TRACE;

    // the colours the GPU would give by interpolating are compared with the colours of the paint: where they differ, the triangle is cut in two
    // along its longest edge, which brings a vertex to the middle of it; a stop of a gradient or a ring of a radial one then ends up on an edge
    m_workColours.clear();
    for ( size_t i=0; i<m_work.size(); ++i )
        m_workColours.push_back( PaintColour( paint, m_work[ i ].sampleX, m_work[ i ].sampleY, opacity, m_work[ i ].coverage ) );
    m_midpoints.clear();
    m_pending.clear();
    m_subdivided.clear();
    for ( size_t t=m_workTriangles.size(); t>=3; t-=3 )
    {
        m_pending.push_back( m_workTriangles[ t - 3 ] );
        m_pending.push_back( m_workTriangles[ t - 2 ] );
        m_pending.push_back( m_workTriangles[ t - 1 ] );
        m_pending.push_back( 0 );
    }

    const Float64 minimumSquared = m_options.minSplitLength * m_options.minSplitLength;
    const UInt32 maxDepth = 14;
    while ( !m_pending.empty() )
    {
        const size_t top = m_pending.size();
        UInt32 v[ 3 ] = { m_pending[ top - 4 ], m_pending[ top - 3 ], m_pending[ top - 2 ] };
        const UInt32 depth = m_pending[ top - 1 ];
        m_pending.resize( top - 4 );

        // the squared length of each edge: v0-v1, v1-v2, v2-v0
        Float64 length[ 3 ];
        for ( UInt32 e=0; e<3; ++e )
        {
            const SWorkVertex& from = m_work[ v[ e ] ];
            const SWorkVertex& to = m_work[ v[ ( e + 1 ) % 3 ] ];
            length[ e ] = ( to.x - from.x ) * ( to.x - from.x ) + ( to.y - from.y ) * ( to.y - from.y );
        }
        UInt32 longest = 0;
        if ( length[ 1 ] > length[ longest ] ) longest = 1;
        if ( length[ 2 ] > length[ longest ] ) longest = 2;
        if ( depth >= maxDepth || length[ longest ] < minimumSquared || WorkTriangleError( v[ 0 ], v[ 1 ], v[ 2 ], paint, opacity ) <= m_options.colourTolerance )
        {
            m_subdivided.push_back( v[ 0 ] ); m_subdivided.push_back( v[ 1 ] ); m_subdivided.push_back( v[ 2 ] );
            continue;
        }

        // a cyclic turn of the corners keeps the winding: p-q is the longest edge, r lies across from it
        const UInt32 p = v[ longest ], q = v[ ( longest + 1 ) % 3 ], r = v[ ( longest + 2 ) % 3 ];
        const UInt32 m = WorkMidpoint( p, q, paint, opacity );
        m_pending.push_back( m ); m_pending.push_back( q ); m_pending.push_back( r ); m_pending.push_back( depth + 1 );
        m_pending.push_back( p ); m_pending.push_back( m ); m_pending.push_back( r ); m_pending.push_back( depth + 1 );
    }
    m_workTriangles.swap( m_subdivided );
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::FlushWork( const CPaint& paint, Float64 opacity, bool solid )
{GUCEF_TRACE;

    const UInt32 base = m_mesh->GetVertexCount();
    m_mesh->Reserve( (UInt32) m_work.size(), (UInt32) m_workTriangles.size() );
    if ( solid )
    {
        const SRgba8 colour = PaintColour( paint, m_work[ 0 ].sampleX, m_work[ 0 ].sampleY, opacity, 1.0f );
        for ( size_t i=0; i<m_work.size(); ++i )
        {
            SRgba8 vertexColour = colour;
            vertexColour.a = (UInt8) ( (Float32) colour.a * m_work[ i ].coverage + 0.5f );
            m_mesh->AddVertex( (Float32) m_work[ i ].x, (Float32) m_work[ i ].y, vertexColour );
        }
    }
    else
    {
        for ( size_t i=0; i<m_work.size(); ++i )
            m_mesh->AddVertex( (Float32) m_work[ i ].x, (Float32) m_work[ i ].y, m_workColours[ i ] );
    }
    for ( size_t t=0; t+2<m_workTriangles.size(); t+=3 )
        m_mesh->AddTriangle( base + m_workTriangles[ t ], base + m_workTriangles[ t + 1 ], base + m_workTriangles[ t + 2 ] );
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::Emit( const TPolygons& polygons, const CPaint& paint, Float64 opacity )
{GUCEF_TRACE;

    const bool solid = PAINT_SOLID == paint.GetKind();
    for ( size_t p=0; p<polygons.size(); ++p )
    {
        const TPolygon& polygon = polygons[ p ];
        const UInt32 ringCount = 1 + (UInt32) polygon.holes.size();
        const GEOMETRY::CTPolygon2D< Float64 >* rings[ 1 + 64 ];
        if ( ringCount > 65 )
            continue;                       // a shape with more than 64 holes is not a skin
        rings[ 0 ] = &polygon.outer;
        for ( size_t h=0; h<polygon.holes.size(); ++h )
            rings[ 1 + h ] = &polygon.holes[ h ];
        if ( polygon.outer.points.size() < 3 )
            continue;

        // how thick the region is: twice the area over the boundary length; a thinner one is not made smaller by the whole of the half band
        const Float64 thickness = ThicknessOf( polygon );
        Float64 shrink = m_options.fringe * 0.5;
        if ( thickness < m_options.fringe * 2.0 )
            shrink = thickness * 0.25;
        if ( shrink < 0.0 )
            shrink = 0.0;

        // the points of the rings, shifted inward by 'shrink' (the shape) and outward by the rest of the band (the fringe)
        m_points.clear();
        m_holeCounts.clear();
        m_fringePoints.clear();
        for ( UInt32 r=0; r<ringCount; ++r )
        {
            const GEOMETRY::CTPolygon2D< Float64 >& ring = *rings[ r ];
            const UInt32 n = (UInt32) ring.points.size();
            if ( r > 0 )
                m_holeCounts.push_back( n );
            for ( UInt32 i=0; i<n; ++i )
            {
                SCorner corner;
                MeasureCorner( ring.points[ ( i + n - 1 ) % n ], ring.points[ i ], ring.points[ ( i + 1 ) % n ], corner );
                const TPoint& current = ring.points[ i ];
                m_points.push_back( TPoint( current.x - corner.miterX * shrink, current.y - corner.miterY * shrink ) );
                m_fringePoints.push_back( TPoint( current.x + corner.miterX * ( m_options.fringe - shrink ), current.y + corner.miterY * ( m_options.fringe - shrink ) ) );
            }
        }

        const UInt32 outerCount = (UInt32) polygon.outer.points.size();
        m_triangles.clear();
        m_triangulator.Triangulate( &m_points[ 0 ], outerCount, m_holeCounts.empty() ? GUCEF_NULL : &m_holeCounts[ 0 ], (UInt32) m_holeCounts.size(), m_triangles );
        if ( m_triangles.empty() )
            continue;

        // work vertices: the ring points as they come (full colour), then the fringe points (no colour); the paint is read at each vertex
        const UInt32 pointCount = (UInt32) m_points.size();
        m_work.clear();
        m_workTriangles.clear();
        for ( UInt32 i=0; i<pointCount; ++i )
            AddWorkVertex( m_points[ i ].x, m_points[ i ].y, m_points[ i ].x, m_points[ i ].y, 1.0f );
        for ( size_t t=0; t+2<m_triangles.size(); t+=3 )
        {
            m_workTriangles.push_back( m_triangles[ t ] ); m_workTriangles.push_back( m_triangles[ t + 1 ] ); m_workTriangles.push_back( m_triangles[ t + 2 ] );
        }
        if ( m_options.fringe > 0.0 )
        {
            for ( UInt32 i=0; i<pointCount; ++i )
                AddWorkVertex( m_fringePoints[ i ].x, m_fringePoints[ i ].y, m_fringePoints[ i ].x, m_fringePoints[ i ].y, 0.0f );
            // the band between each ring and its fringe, wound as the triangles of the fill
            UInt32 first = 0;
            for ( UInt32 r=0; r<ringCount; ++r )
            {
                const UInt32 n = (UInt32) rings[ r ]->points.size();
                for ( UInt32 i=0; i<n; ++i )
                {
                    const UInt32 a = first + i, b = first + ( i + 1 ) % n;
                    m_workTriangles.push_back( a ); m_workTriangles.push_back( pointCount + b ); m_workTriangles.push_back( b );
                    m_workTriangles.push_back( a ); m_workTriangles.push_back( pointCount + a ); m_workTriangles.push_back( pointCount + b );
                }
                first += n;
            }
        }
        if ( !solid && m_options.colourTolerance > 0.0 )
            Subdivide( paint, opacity );
        else if ( !solid )
        {
            m_workColours.clear();
            for ( size_t i=0; i<m_work.size(); ++i )
                m_workColours.push_back( PaintColour( paint, m_work[ i ].sampleX, m_work[ i ].sampleY, opacity, m_work[ i ].coverage ) );
        }
        FlushWork( paint, opacity, solid );
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::EmitEffect( const TPolygons& polygons, const SShadowEffect& effect, Float64 opacity )
{GUCEF_TRACE;

    if ( 0 == effect.colour.a || !( opacity > 0.0 ) || !( effect.gain > 0.0f ) )
        return;
    const Float64 sigma = effect.blurSigma;
    const Float64 gain = effect.gain;
    const Float64 strength = (Float64) effect.colour.a * ( opacity > 1.0 ? 1.0 : opacity );

    // the shape where the shadow lies
    m_effectPolygons.clear();
    for ( size_t p=0; p<polygons.size(); ++p )
    {
        TPolygon moved = polygons[ p ];
        for ( size_t i=0; i<moved.outer.points.size(); ++i )
        {
            moved.outer.points[ i ].x += effect.offsetX; moved.outer.points[ i ].y += effect.offsetY;
        }
        for ( size_t h=0; h<moved.holes.size(); ++h )
            for ( size_t i=0; i<moved.holes[ h ].points.size(); ++i )
            {
                moved.holes[ h ].points[ i ].x += effect.offsetX; moved.holes[ h ].points[ i ].y += effect.offsetY;
            }
        m_effectPolygons.push_back( moved );
    }

    if ( !( sigma > 0.0 ) )
    {
        // a hard shadow: the shape itself, in the colour (what the gain does to full coverage stops at full)
        CPaint hard( SRgba8( effect.colour.r, effect.colour.g, effect.colour.b, (UInt8) ( (Float64) effect.colour.a * ( gain > 1.0 ? 1.0 : gain ) + 0.5 ) ) );
        hard.Prepare( CAffine2D() );
        Emit( m_effectPolygons, hard, opacity );
        return;
    }

    for ( size_t p=0; p<m_effectPolygons.size(); ++p )
    {
        const TPolygon& polygon = m_effectPolygons[ p ];
        const UInt32 ringCount = 1 + (UInt32) polygon.holes.size();
        const GEOMETRY::CTPolygon2D< Float64 >* rings[ 1 + 64 ];
        if ( ringCount > 65 || polygon.outer.points.size() < 3 )
            continue;
        rings[ 0 ] = &polygon.outer;
        for ( size_t h=0; h<polygon.holes.size(); ++h )
            rings[ 1 + h ] = &polygon.holes[ h ];

        // the corners of every ring: where the offset edges meet, and how many points a convex corner gets when the offset is outward (a round join)
        m_corners.clear();
        m_ringStart.clear();
        m_ringLength.clear();
        UInt32 expanded = 0;
        for ( UInt32 r=0; r<ringCount; ++r )
        {
            const GEOMETRY::CTPolygon2D< Float64 >& ring = *rings[ r ];
            const UInt32 n = (UInt32) ring.points.size();
            m_ringStart.push_back( expanded );
            for ( UInt32 i=0; i<n; ++i )
            {
                SCorner corner;
                MeasureCorner( ring.points[ ( i + n - 1 ) % n ], ring.points[ i ], ring.points[ ( i + 1 ) % n ], corner );
                m_corners.push_back( corner );
                expanded += corner.count;
            }
            m_ringLength.push_back( expanded - m_ringStart.back() );
        }
        // the distances of the rings from the edge (outward is positive) and the strength at each: the coverage of a blurred half plane
        const Float64 thickness = ThicknessOf( polygon );
        Float64 inside = 1.5 * sigma;
        if ( inside > thickness * 0.4 )
            inside = thickness * 0.4;
        for ( size_t c=0; c<m_corners.size(); ++c )
            if ( inside > m_corners[ c ].inset * 0.9 )
                inside = m_corners[ c ].inset * 0.9;
        const Float64 step = sigma * 0.5 > 0.75 ? sigma * 0.5 : 0.75;
        m_effectDistances.clear();
        m_effectStrengths.clear();
        if ( inside > 0.0 )
        {
            m_effectDistances.push_back( -inside );
            m_effectStrengths.push_back( strength * GaussianCoverage( -inside / sigma, gain ) );
        }
        for ( UInt32 k=0; k<32; ++k )
        {
            const Float64 d = step * (Float64) k;
            const Float64 a = strength * GaussianCoverage( d / sigma, gain );
            m_effectDistances.push_back( d );
            if ( a < 0.5 || 31 == k )
            {
                m_effectStrengths.push_back( 0.0 );
                break;
            }
            m_effectStrengths.push_back( a );
        }
        const UInt32 levels = (UInt32) m_effectDistances.size();
        if ( levels < 2 )
            continue;

        // how far a ring can go outward before it turns inside out: a fraction of how thick the hole is
        m_holeReach.clear();
        for ( UInt32 r=0; r<ringCount; ++r )
        {
            Float64 reach = 1e30;
            if ( r > 0 )
            {
                const Float64 area = fabs( rings[ r ]->GetArea() ), perimeter = rings[ r ]->GetPerimeter();
                reach = perimeter > 0.0 ? 0.45 * 2.0 * area / perimeter : 0.0;
            }
            m_holeReach.push_back( reach );
        }

        // the vertices of every level, ring after ring
        const UInt32 base = m_mesh->GetVertexCount();
        m_mesh->Reserve( expanded * levels, ( expanded * 2 ) * ( levels - 1 ) + 3 * (UInt32) ( rings[ 0 ]->points.size() ) );
        for ( UInt32 level=0; level<levels; ++level )
        {
            const SRgba8 colour( effect.colour.r, effect.colour.g, effect.colour.b, (UInt8) ( m_effectStrengths[ level ] + 0.5 ) );
            UInt32 corner = 0;
            for ( UInt32 r=0; r<ringCount; ++r )
            {
                const GEOMETRY::CTPolygon2D< Float64 >& ring = *rings[ r ];
                const UInt32 n = (UInt32) ring.points.size();
                Float64 d = m_effectDistances[ level ];
                if ( d > m_holeReach[ r ] )
                    d = m_holeReach[ r ];
                for ( UInt32 i=0; i<n; ++i, ++corner )
                {
                    const SCorner& c = m_corners[ corner ];
                    const TPoint& at = ring.points[ i ];
                    if ( c.count > 1 && d > 0.0 )
                    {
                        // a round join: the normal of the first edge turned to the normal of the second
                        for ( UInt32 k=0; k<c.count; ++k )
                        {
                            const Float64 angle = c.turn * (Float64) k / (Float64) ( c.count - 1 );
                            const Float64 cs = cos( angle ), sn = sin( angle );
                            m_mesh->AddVertex( (Float32) ( at.x + d * ( c.normalX * cs - c.normalY * sn ) ), (Float32) ( at.y + d * ( c.normalX * sn + c.normalY * cs ) ), colour );
                        }
                    }
                    else
                    {
                        for ( UInt32 k=0; k<c.count; ++k )
                            m_mesh->AddVertex( (Float32) ( at.x + d * c.miterX ), (Float32) ( at.y + d * c.miterY ), colour );
                    }
                }
            }
        }

        // the innermost level as a surface (one point of every corner), then the bands between the levels
        m_points.clear();
        m_holeCounts.clear();
        m_firstOfCorner.clear();
        {
            UInt32 corner = 0, at = 0;
            for ( UInt32 r=0; r<ringCount; ++r )
            {
                const UInt32 n = (UInt32) rings[ r ]->points.size();
                if ( r > 0 )
                    m_holeCounts.push_back( n );
                for ( UInt32 i=0; i<n; ++i, ++corner )
                {
                    m_firstOfCorner.push_back( at );
                    const STessellatedVertex& v = m_mesh->GetVertices()[ base + at ];
                    m_points.push_back( TPoint( v.x, v.y ) );
                    at += m_corners[ corner ].count;
                }
            }
        }
        m_triangles.clear();
        m_triangulator.Triangulate( &m_points[ 0 ], (UInt32) rings[ 0 ]->points.size(), m_holeCounts.empty() ? GUCEF_NULL : &m_holeCounts[ 0 ], (UInt32) m_holeCounts.size(), m_triangles );
        for ( size_t t=0; t+2<m_triangles.size(); t+=3 )
            m_mesh->AddTriangle( base + m_firstOfCorner[ m_triangles[ t ] ], base + m_firstOfCorner[ m_triangles[ t + 1 ] ], base + m_firstOfCorner[ m_triangles[ t + 2 ] ] );

        for ( UInt32 level=0; level+1<levels; ++level )
        {
            const UInt32 inner = base + level * expanded, outer = base + ( level + 1 ) * expanded;
            for ( UInt32 r=0; r<ringCount; ++r )
            {
                const UInt32 start = m_ringStart[ r ], length = m_ringLength[ r ];
                for ( UInt32 i=0; i<length; ++i )
                {
                    const UInt32 a = start + i, b = start + ( i + 1 ) % length;
                    AddBandTriangle( inner + a, outer + b, inner + b );
                    AddBandTriangle( inner + a, outer + a, outer + b );
                }
            }
        }

        // a hole that is smaller than the glow reaches is closed where its rings stop: a surface of the strength there, so the glow does not end in a step
        UInt32 cornerStart = (UInt32) rings[ 0 ]->points.size();
        for ( UInt32 r=1; r<ringCount; ++r )
        {
            const UInt32 n = (UInt32) rings[ r ]->points.size();
            UInt32 level = 0;
            while ( level < levels && m_effectDistances[ level ] < m_holeReach[ r ] )
                ++level;
            if ( level < levels && n >= 3 )
            {
                m_points.clear();
                for ( UInt32 i=0; i<n; ++i )
                {
                    const STessellatedVertex& v = m_mesh->GetVertices()[ base + level * expanded + m_firstOfCorner[ cornerStart + i ] ];
                    m_points.push_back( TPoint( v.x, v.y ) );
                }
                m_triangles.clear();
                m_triangulator.Triangulate( &m_points[ 0 ], n, GUCEF_NULL, 0, m_triangles );
                for ( size_t t=0; t+2<m_triangles.size(); t+=3 )
                {
                    UInt32 corner[ 3 ] = { m_triangles[ t ], m_triangles[ t + 1 ], m_triangles[ t + 2 ] };
                    const TPoint& pa = m_points[ corner[ 0 ] ]; const TPoint& pb = m_points[ corner[ 1 ] ]; const TPoint& pc = m_points[ corner[ 2 ] ];
                    if ( ( pb.x - pa.x ) * ( pc.y - pa.y ) - ( pc.x - pa.x ) * ( pb.y - pa.y ) < 0.0 )
                    {
                        const UInt32 swap = corner[ 1 ]; corner[ 1 ] = corner[ 2 ]; corner[ 2 ] = swap;
                    }
                    const UInt32 at = base + level * expanded;
                    m_mesh->AddTriangle( at + m_firstOfCorner[ cornerStart + corner[ 0 ] ], at + m_firstOfCorner[ cornerStart + corner[ 1 ] ], at + m_firstOfCorner[ cornerStart + corner[ 2 ] ] );
                }
            }
            cornerStart += n;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshTessellator::AddBandTriangle( UInt32 a, UInt32 b, UInt32 c )
{GUCEF_TRACE;

    // the points that a round join repeats make triangles without a surface
    const STessellatedVertex& va = m_mesh->GetVertices()[ a ];
    const STessellatedVertex& vb = m_mesh->GetVertices()[ b ];
    const STessellatedVertex& vc = m_mesh->GetVertices()[ c ];
    if ( ( va.x == vb.x && va.y == vb.y ) || ( vb.x == vc.x && vb.y == vc.y ) || ( vc.x == va.x && vc.y == va.y ) )
        return;
    m_mesh->AddTriangle( a, b, c );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
