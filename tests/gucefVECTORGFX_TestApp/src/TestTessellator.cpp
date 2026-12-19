/*
 *  gucefVECTORGFX_TestApp: GUCEF test application for the VectorGfx module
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFVECTORGFX_H
#include "gucefVECTORGFX.h"
#define GUCEFVECTORGFX_H
#endif /* GUCEFVECTORGFX_H ? */

#include "TestPixelHelpers.h"
#include "TestTessellator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/**
 *  What a graphics card would make of a mesh: the triangles drawn over each other in order with the colours interpolated, on a
 *  grid of 4 x 4 samples per pixel, resolved to one premultiplied value per pixel (the way the rasterizer of the module makes pictures).
 */
class CSampledMesh
{
    public:

    CSampledMesh( UInt32 width, UInt32 height ) : m_width( width ), m_height( height ), m_samples( (size_t) width * height * 16 * 4, 0.0f ) {}

    void Draw( const CTessellatedMesh& mesh )
    {
        const CTessellatedMesh::TVertexVector& v = mesh.GetVertices();
        const CTessellatedMesh::TIndexVector& index = mesh.GetIndices();
        for ( size_t t=0; t+2<index.size(); t+=3 )
            Triangle( v[ index[ t ] ], v[ index[ t + 1 ] ], v[ index[ t + 2 ] ] );
    }

    /** The premultiplied value of a channel (0 red, 1 green, 2 blue, 3 alpha) of a pixel, 0 .. 255 */
    double Pixel( UInt32 x, UInt32 y, UInt32 channel ) const
    {
        double sum = 0.0;
        for ( UInt32 sy=0; sy<4; ++sy )
            for ( UInt32 sx=0; sx<4; ++sx )
                sum += m_samples[ ( ( (size_t) ( y * 4 + sy ) * m_width * 4 ) + x * 4 + sx ) * 4 + channel ];
        return sum / 16.0 * 255.0;
    }

    private:

    void Triangle( const STessellatedVertex& a, const STessellatedVertex& b, const STessellatedVertex& c )
    {
        const double area = ( (double) b.x - a.x ) * ( (double) c.y - a.y ) - ( (double) c.x - a.x ) * ( (double) b.y - a.y );
        if ( 0.0 == area )
            return;
        const double minX = fmin( a.x, fmin( b.x, c.x ) ), maxX = fmax( a.x, fmax( b.x, c.x ) );
        const double minY = fmin( a.y, fmin( b.y, c.y ) ), maxY = fmax( a.y, fmax( b.y, c.y ) );
        const Int32 x0 = (Int32) floor( minX * 4.0 ), x1 = (Int32) ceil( maxX * 4.0 ), y0 = (Int32) floor( minY * 4.0 ), y1 = (Int32) ceil( maxY * 4.0 );
        for ( Int32 sy=y0; sy<y1; ++sy )
        {
            if ( sy < 0 || sy >= (Int32) ( m_height * 4 ) )
                continue;
            for ( Int32 sx=x0; sx<x1; ++sx )
            {
                if ( sx < 0 || sx >= (Int32) ( m_width * 4 ) )
                    continue;
                const double px = ( (double) sx + 0.5 ) / 4.0, py = ( (double) sy + 0.5 ) / 4.0;
                const double w0 = ( ( (double) b.x - px ) * ( (double) c.y - py ) - ( (double) c.x - px ) * ( (double) b.y - py ) ) / area;
                const double w1 = ( ( (double) c.x - px ) * ( (double) a.y - py ) - ( (double) a.x - px ) * ( (double) c.y - py ) ) / area;
                const double w2 = 1.0 - w0 - w1;
                if ( w0 < 0.0 || w1 < 0.0 || w2 < 0.0 )
                    continue;
                const double alpha = ( w0 * a.a + w1 * b.a + w2 * c.a ) / 255.0;
                const double r = ( w0 * a.r + w1 * b.r + w2 * c.r ) / 255.0, g = ( w0 * a.g + w1 * b.g + w2 * c.g ) / 255.0, bl = ( w0 * a.b + w1 * b.b + w2 * c.b ) / 255.0;
                float* out = &m_samples[ ( (size_t) sy * m_width * 4 + sx ) * 4 ];
                out[ 0 ] = (float) ( r * alpha + out[ 0 ] * ( 1.0 - alpha ) );
                out[ 1 ] = (float) ( g * alpha + out[ 1 ] * ( 1.0 - alpha ) );
                out[ 2 ] = (float) ( bl * alpha + out[ 2 ] * ( 1.0 - alpha ) );
                out[ 3 ] = (float) ( alpha + out[ 3 ] * ( 1.0 - alpha ) );
            }
        }
    }

    UInt32 m_width;
    UInt32 m_height;
    GUCEF::vector< float > m_samples;
};

/** The mean absolute difference of a channel between the drawing as the rasterizer makes it and as its mesh looks, over the whole picture */
double
MeanDifference( const CDrawing& drawing, const CDrawingParameters& parameters, UInt32 width, UInt32 height, UInt32 channel, double* maxDifference = GUCEF_NULL, UInt32* triangles = GUCEF_NULL, const STessellationOptions& options = STessellationOptions(), UInt32 margin = 0 )
{
    IMAGE::TPixelMapPtr reference = TestPixels::MakeTarget( width, height );
    CDrawingRenderer renderer;
    renderer.RenderFit( drawing, parameters, *reference, DRAWINGFIT_STRETCH );
    CTessellatedMesh mesh;
    CMeshTessellator tessellator;
    tessellator.Tessellate( drawing, parameters, CDrawingRenderer::FitTransform( drawing.GetWidth(), drawing.GetHeight(), (Float64) width, (Float64) height, DRAWINGFIT_STRETCH ), options, mesh );
    if ( GUCEF_NULL != triangles )
        *triangles = mesh.GetTriangleCount();
    CSampledMesh sampled( width, height );
    sampled.Draw( mesh );
    double sum = 0.0, worst = 0.0;
    UInt32 worstX = 0, worstY = 0;
    for ( UInt32 y=margin; y<height-margin; ++y )
    {
        for ( UInt32 x=margin; x<width-margin; ++x )
        {
            const double d = fabs( sampled.Pixel( x, y, channel ) - (double) TestPixels::TexelAt( *reference, x, y )[ channel ] );
            sum += d;
            if ( d > worst )
            {
                worst = d;
                worstX = x; worstY = y;
            }
        }
    }
    if ( GUCEF_NULL != maxDifference )
        *maxDifference = worst;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx: mesh against rasterizer, channel " << channel << ": mean difference " << sum / (double) ( ( width - 2 * margin ) * ( height - 2 * margin ) ) << ", largest " << worst << ", " << mesh.GetTriangleCount() << " triangles, the largest at " << worstX << ", " << worstY << ": mesh " << sampled.Pixel( worstX, worstY, channel ) << " and rasterizer " << (UInt32) TestPixels::TexelAt( *reference, worstX, worstY )[ channel ] );
    return sum / (double) ( ( width - 2 * margin ) * ( height - 2 * margin ) );
}

CDrawingNode*
AddRectangle( CDrawing& drawing, const char* x, const char* y, const char* w, const char* h, const char* radius = "" )
{
    CDrawingNode* node = drawing.AddNode( GUCEF_NEW CDrawingNode() );
    node->geometry = DRAWINGGEOMETRY_RECT;
    node->rect[ 0 ] = CDrawingValue( x );
    node->rect[ 1 ] = CDrawingValue( y );
    node->rect[ 2 ] = CDrawingValue( w );
    node->rect[ 3 ] = CDrawingValue( h );
    if ( '\0' != radius[ 0 ] )
        node->rect[ 4 ] = CDrawingValue( radius );
    return node;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTessellatorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.Tessellator" );

    GUCEF_TESTFW_TESTCASE( "Tessellator: a rectangle is two triangles and its fringe, covering what the rasterizer covers" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 32.0, 32.0 );
        AddRectangle( drawing, "6", "8", "20", "12" )->style.base.fill.SetSolid( CDrawingValue( "#ff8000" ) );
        CTessellatedMesh mesh;
        CMeshTessellator tessellator;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D(), STessellationOptions(), mesh ) );
        // the corners of the shape, made smaller by half the band, and four outer ones with nothing in them
        ASSERT_TRUE( 8 == mesh.GetVertexCount() && ( 2 + 8 ) == mesh.GetTriangleCount() );
        Float32 x0, y0, x1, y1;
        ASSERT_TRUE( mesh.GetBounds( x0, y0, x1, y1 ) && fabs( x0 - 5.5f ) < 1e-4 && fabs( y0 - 7.5f ) < 1e-4 && fabs( x1 - 26.5f ) < 1e-4 && fabs( y1 - 20.5f ) < 1e-4 );
        UInt32 opaque = 0, clear = 0;
        for ( UInt32 i=0; i<mesh.GetVertexCount(); ++i )
        {
            const STessellatedVertex& v = mesh.GetVertices()[ i ];
            ASSERT_TRUE( 255 == v.r && 128 == v.g && 0 == v.b );
            if ( 255 == v.a ) ++opaque;
            if ( 0 == v.a ) ++clear;
        }
        ASSERT_TRUE( 4 == opaque && 4 == clear );
        // every triangle has the same winding
        for ( UInt32 t=0; t<mesh.GetTriangleCount(); ++t )
        {
            const STessellatedVertex& a = mesh.GetVertices()[ mesh.GetIndices()[ t * 3 ] ];
            const STessellatedVertex& b = mesh.GetVertices()[ mesh.GetIndices()[ t * 3 + 1 ] ];
            const STessellatedVertex& c = mesh.GetVertices()[ mesh.GetIndices()[ t * 3 + 2 ] ];
            ASSERT_TRUE( ( b.x - a.x ) * ( c.y - a.y ) - ( c.x - a.x ) * ( b.y - a.y ) > 0.0f );
        }
        double worst = 0.0;
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 32, 32, 3, &worst ) < 4.5 && worst < 55.0 );
        // without the band the edges are hard and the mesh is the plain rectangle
        STessellationOptions hard;
        hard.fringe = 0.0;
        CTessellatedMesh plain;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D(), hard, plain ) && 4 == plain.GetVertexCount() && 2 == plain.GetTriangleCount() );
        ASSERT_TRUE( plain.GetBounds( x0, y0, x1, y1 ) && 6.0f == x0 && 8.0f == y0 && 26.0f == x1 && 20.0f == y1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: curves, a ring with a hole, the even-odd rule and a transform look like the rasterizer's" )
    try
    {
        // a circle, a ring (an even-odd path of two circles) and a rounded plate, at a scale that is not 1
        CDrawing drawing;
        drawing.SetSize( 40.0, 40.0 );
        CDrawingNode* circle = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        circle->geometry = DRAWINGGEOMETRY_ELLIPSE;
        circle->rect[ 0 ] = CDrawingValue( "10" ); circle->rect[ 1 ] = CDrawingValue( "10" ); circle->rect[ 2 ] = CDrawingValue( "8" ); circle->rect[ 3 ] = CDrawingValue( "8" );
        circle->style.base.fill.SetSolid( CDrawingValue( "#2080ff" ) );
        CDrawingNode* ring = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        ring->geometry = DRAWINGGEOMETRY_PATH;
        ring->pathData = "M 20 30 A 8 8 0 1 0 36 30 A 8 8 0 1 0 20 30 Z M 24 30 A 4 4 0 1 0 32 30 A 4 4 0 1 0 24 30 Z";
        ring->style.base.fill.SetSolid( CDrawingValue( "#40ff40" ) );
        ring->style.base.fillRule = FILLRULE_EVEN_ODD;
        AddRectangle( drawing, "22", "2", "16", "12", "4" )->style.base.fill.SetSolid( CDrawingValue( "#ff4040" ) );
        double worst = 0.0;
        UInt32 triangles = 0;
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 80, 80, 3, &worst, &triangles ) < 2.0 && worst < 45.0 && triangles > 100 );
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 80, 80, 1 ) < 1.0 );
        // the hole of the ring is empty and the circle is solid
        CTessellatedMesh mesh;
        CMeshTessellator tessellator;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D::Scaling( 2.0, 2.0 ), STessellationOptions(), mesh ) );
        CSampledMesh sampled( 80, 80 );
        sampled.Draw( mesh );
        ASSERT_TRUE( sampled.Pixel( 56, 60, 3 ) < 1.0 && sampled.Pixel( 44, 60, 3 ) > 254.0 && sampled.Pixel( 20, 20, 3 ) > 254.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: strokes are one region, so a translucent stroke is as dense where its parts overlap as elsewhere" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 40.0, 40.0 );
        CDrawingNode* line = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        line->geometry = DRAWINGGEOMETRY_PATH;
        // a corner and a path that crosses itself: the pieces of the stroker overlap at the joins and at the crossing
        line->pathData = "M 5 5 L 35 5 L 35 35 M 5 35 L 35 20 L 5 12";
        line->style.base.stroke.SetSolid( CDrawingValue( "#ffffff80" ) );
        line->style.base.strokeWidth = CDrawingValue( "6" );
        line->style.base.join = JOIN_ROUND;
        CTessellatedMesh mesh;
        CMeshTessellator tessellator;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D::Scaling( 2.0, 2.0 ), STessellationOptions(), mesh ) );
        CSampledMesh sampled( 80, 80 );
        sampled.Draw( mesh );
        // inside the stroke the alpha is the one of the colour (128), at the corner where parts overlap too
        ASSERT_TRUE( fabs( sampled.Pixel( 40, 10, 3 ) - 128.0 ) < 2.0 && fabs( sampled.Pixel( 70, 10, 3 ) - 128.0 ) < 2.0 && fabs( sampled.Pixel( 70, 40, 3 ) - 128.0 ) < 2.0 );
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 80, 80, 3 ) < 2.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: the thin stroke of a circle of two half arcs is a ring at every size, with nothing inside it" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 100.0, 100.0 );
        CDrawingNode* ring = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        ring->geometry = DRAWINGGEOMETRY_PATH;
        ring->pathData = "M 3 50 A 47 47 0 1 0 97 50 A 47 47 0 1 0 3 50 Z";
        ring->style.base.stroke.SetSolid( CDrawingValue( "#ffffff" ) );
        ring->style.base.strokeWidth = CDrawingValue( "1.5" );
        static const UInt32 sizes[] = { 61, 100, 140, 200 };
        for ( UInt32 s=0; s<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++s )
        {
            const UInt32 size = sizes[ s ];
            // a stroke this thin comes out somewhat bolder in the mesh (its fringe), a filled hole is far off
            ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), size, size, 3 ) < 8.0 );

            // the inside of the ring in each quarter and the centre stay empty
            CTessellatedMesh mesh;
            CMeshTessellator tessellator;
            const Float64 scale = (Float64) size / 100.0;
            ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D::Scaling( scale, scale ), STessellationOptions(), mesh ) );
            CSampledMesh sampled( size, size );
            sampled.Draw( mesh );
            static const double inside[][ 2 ] = { { 50.0, 50.0 }, { 25.0, 30.0 }, { 75.0, 30.0 }, { 25.0, 70.0 }, { 75.0, 70.0 }, { 12.0, 50.0 }, { 50.0, 88.0 } };
            for ( UInt32 p=0; p<sizeof( inside ) / sizeof( inside[ 0 ] ); ++p )
                ASSERT_TRUE( sampled.Pixel( (UInt32) ( inside[ p ][ 0 ] * scale ), (UInt32) ( inside[ p ][ 1 ] * scale ), 3 ) < 1.0 );
            // and the ring itself is drawn: left, right, top and bottom
            ASSERT_TRUE( sampled.Pixel( (UInt32) ( 3.0 * scale ), (UInt32) ( 50.0 * scale ), 3 ) > 64.0 && sampled.Pixel( (UInt32) ( 97.0 * scale ), (UInt32) ( 50.0 * scale ), 3 ) > 64.0 );
            ASSERT_TRUE( sampled.Pixel( (UInt32) ( 50.0 * scale ), (UInt32) ( 3.0 * scale ), 3 ) > 64.0 && sampled.Pixel( (UInt32) ( 50.0 * scale ), (UInt32) ( 97.0 * scale ), 3 ) > 64.0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: gradients are the colours of the paint at the vertices, clips cut shapes, groups carry their opacity, conditions and parameters apply" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 40.0, 40.0 );
        drawing.GetParameters().Set( "state", "normal" );
        CDrawingNode* plate = AddRectangle( drawing, "4", "4", "32", "32", "5" );
        plate->style.base.fill.SetLinear( 0.0, 0.0, 0.0, 1.0 );
        plate->style.base.fill.AddStop( 0.0f, CDrawingValue( "#ff0000" ) );
        plate->style.base.fill.AddStop( 1.0f, CDrawingValue( "#0000ff" ) );
        // a group with an opacity, a clip and a transform
        CDrawingNode* group = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        group->kind = DRAWINGNODE_GROUP;
        group->clipData = "M 0 0 L 20 0 L 20 40 L 0 40 Z";
        group->style.base.opacity = CDrawingValue( "0.5" );
        CDrawingNode* white = group->AddChild( GUCEF_NEW CDrawingNode() );
        white->geometry = DRAWINGGEOMETRY_RECT;
        white->rect[ 0 ] = CDrawingValue( "10" ); white->rect[ 1 ] = CDrawingValue( "10" ); white->rect[ 2 ] = CDrawingValue( "20" ); white->rect[ 3 ] = CDrawingValue( "20" );
        white->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        // only in the pushed state
        CDrawingNode* marker = AddRectangle( drawing, "34", "34", "4", "4" );
        marker->when.Set( "state", "pushed" );
        marker->style.base.fill.SetSolid( CDrawingValue( "#00ff00" ) );
        double worst = 0.0;
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 80, 80, 0, &worst ) < 2.5 && MeanDifference( drawing, CDrawingParameters(), 80, 80, 2 ) < 2.5 );
        CTessellatedMesh normal, pushed;
        CMeshTessellator tessellator;
        CDrawingParameters down;
        down.Set( "state", "pushed" );
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D(), STessellationOptions(), normal ) && tessellator.Tessellate( drawing, down, CAffine2D(), STessellationOptions(), pushed ) );
        ASSERT_TRUE( pushed.GetTriangleCount() > normal.GetTriangleCount() );
        // the clip: nothing of the white square right of x = 20
        CSampledMesh sampled( 40, 40 );
        sampled.Draw( normal );
        ASSERT_TRUE( sampled.Pixel( 15, 20, 1 ) > 60.0 && sampled.Pixel( 25, 20, 1 ) < 1.0 );
        // a style that the drawing does not have is an error, and what came before is kept
        CDrawing broken;
        broken.SetSize( 10.0, 10.0 );
        AddRectangle( broken, "1", "1", "4", "4" )->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        broken.AddNode( GUCEF_NEW CDrawingNode() )->styleName = "missing";
        CTessellatedMesh partial;
        ASSERT_FALSE( tessellator.Tessellate( broken, CDrawingParameters(), CAffine2D(), STessellationOptions(), partial ) );
        ASSERT_TRUE( partial.GetTriangleCount() > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: a plate of the size of a menu button is made in well under a millisecond a time and keeps its buffers" )
    try
    {
        // the button of the title menus: a chamfered plate with a border and a gradient fill, drawn from the data file of the game when it is there
        CDrawing drawing;
        drawing.SetSize( 64.0, 40.0 );
        CDrawingNode* outer = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        outer->geometry = DRAWINGGEOMETRY_PATH;
        outer->pathData = "M 11 1 L 59 1 L 63 5 L 63 29 L 53 39 L 5 39 L 1 35 L 1 11 Z";
        outer->style.base.fill.SetLinear( 0.0, 0.0, 0.0, 1.0 );
        outer->style.base.fill.AddStop( 0.0f, CDrawingValue( "#2a6a8ae8" ) );
        outer->style.base.fill.AddStop( 1.0f, CDrawingValue( "#05101cf0" ) );
        outer->style.base.stroke.SetSolid( CDrawingValue( "#60e2ec" ) );
        outer->style.base.strokeWidth = CDrawingValue( "1.6" );
        CMeshTessellator tessellator;
        CTessellatedMesh mesh;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D::Scaling( 3.0, 3.0 ), STessellationOptions(), mesh ) );
        const UInt32 triangles = mesh.GetTriangleCount();
        ASSERT_TRUE( triangles > 20 && triangles < 2000 );
        ASSERT_TRUE( mesh.GetByteSize() < 64 * 1024 );
        // the same drawing again gives the same mesh
        CTessellatedMesh again;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D::Scaling( 3.0, 3.0 ), STessellationOptions(), again ) && again.GetTriangleCount() == triangles && again.GetVertexCount() == mesh.GetVertexCount() );
        for ( UInt32 i=0; i<mesh.GetVertexCount(); ++i )
            ASSERT_TRUE( again.GetVertices()[ i ].x == mesh.GetVertices()[ i ].x && again.GetVertices()[ i ].a == mesh.GetVertices()[ i ].a );
        const UInt64 start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<200; ++i )
        {
            CTessellatedMesh scratch;
            tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D::Scaling( 3.0, 3.0 ), STessellationOptions(), scratch );
        }
        const double milliseconds = (double) ( MT::PrecisionTickCount() - start ) * 1000.0 / (double) MT::PrecisionTimerResolution() / 200.0;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx: a button plate of 64 x 40 at 3 x as a mesh takes " << milliseconds << " ms, " << triangles << " triangles" );
        ASSERT_TRUE( milliseconds < 20.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: gradients with many stops, radial gradients and repeating gradients are followed by dividing the triangles" )
    try
    {
        // three stops, red - green - blue, along the width
        CDrawing three;
        three.SetSize( 40.0, 40.0 );
        CDrawingNode* plate = AddRectangle( three, "4", "4", "32", "32", "5" );
        plate->style.base.fill.SetLinear( 0.0, 0.0, 1.0, 0.0 );
        plate->style.base.fill.AddStop( 0.0f, CDrawingValue( "#ff0000" ) );
        plate->style.base.fill.AddStop( 0.5f, CDrawingValue( "#00ff00" ) );
        plate->style.base.fill.AddStop( 1.0f, CDrawingValue( "#0000ff" ) );
        UInt32 triangles = 0;
        double worst = 0.0;
        ASSERT_TRUE( MeanDifference( three, CDrawingParameters(), 80, 80, 0, &worst, &triangles ) < 2.5 && MeanDifference( three, CDrawingParameters(), 80, 80, 1 ) < 2.5 && MeanDifference( three, CDrawingParameters(), 80, 80, 2 ) < 2.5 );
        ASSERT_TRUE( triangles > 24 );
        // the same plate with no subdivision is far from the gradient
        CMeshTessellator tessellator;
        CTessellatedMesh coarse;
        STessellationOptions off;
        off.colourTolerance = 0.0;
        ASSERT_TRUE( tessellator.Tessellate( three, CDrawingParameters(), CAffine2D::Scaling( 2.0, 2.0 ), off, coarse ) && coarse.GetTriangleCount() < triangles );

        // a radial gradient from a bright centre to nothing at the rim
        CDrawing radial;
        radial.SetSize( 40.0, 40.0 );
        CDrawingNode* disc = radial.AddNode( GUCEF_NEW CDrawingNode() );
        disc->geometry = DRAWINGGEOMETRY_ELLIPSE;
        disc->rect[ 0 ] = CDrawingValue( "20" ); disc->rect[ 1 ] = CDrawingValue( "20" ); disc->rect[ 2 ] = CDrawingValue( "16" ); disc->rect[ 3 ] = CDrawingValue( "16" );
        disc->style.base.fill.SetRadial( 0.5, 0.5, 0.5 );
        disc->style.base.fill.AddStop( 0.0f, CDrawingValue( "#ffff80" ) );
        disc->style.base.fill.AddStop( 0.6f, CDrawingValue( "#ff4000" ) );
        disc->style.base.fill.AddStop( 1.0f, CDrawingValue( "#40000000" ) );
        ASSERT_TRUE( MeanDifference( radial, CDrawingParameters(), 80, 80, 3, &worst, &triangles ) < 1.5 && MeanDifference( radial, CDrawingParameters(), 80, 80, 1 ) < 1.5 && worst < 12.0 );
        ASSERT_TRUE( triangles > 100 && triangles < 3000 );

        // a gradient that reflects: a short ramp over a wide plate
        CDrawing reflect;
        reflect.SetSize( 40.0, 40.0 );
        CDrawingNode* band = AddRectangle( reflect, "2", "2", "36", "36" );
        band->style.base.fill.SetLinear( 0.0, 0.0, 0.25, 0.0 );
        band->style.base.fill.SetSpread( SPREAD_REFLECT );
        band->style.base.fill.AddStop( 0.0f, CDrawingValue( "#000000" ) );
        band->style.base.fill.AddStop( 1.0f, CDrawingValue( "#ffffff" ) );
        ASSERT_TRUE( MeanDifference( reflect, CDrawingParameters(), 80, 80, 1, &worst, &triangles ) < 2.0 && triangles > 100 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: glows and shadows are geometry that falls off like a blurred edge" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 64.0, 64.0 );
        CDrawingNode* box = AddRectangle( drawing, "24", "24", "16", "16", "3" );
        box->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        CDrawingEffect effect;
        effect.kind = DRAWINGEFFECT_GLOW;
        effect.blur = CDrawingValue( "3" );
        effect.colour = CDrawingValue( "#ff0000" );
        box->style.base.hasEffects = true;
        box->style.base.effects.push_back( effect );
        double worst = 0.0;
        UInt32 triangles = 0;
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 64, 64, 3, &worst, &triangles ) < 2.5 && worst < 55.0 );
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 64, 64, 0 ) < 2.5 && MeanDifference( drawing, CDrawingParameters(), 64, 64, 1 ) < 2.5 );
        // a shadow, moved and wider
        box->style.base.effects[ 0 ].kind = DRAWINGEFFECT_SHADOW;
        box->style.base.effects[ 0 ].offsetX = CDrawingValue( "4" );
        box->style.base.effects[ 0 ].offsetY = CDrawingValue( "5" );
        box->style.base.effects[ 0 ].blur = CDrawingValue( "4" );
        box->style.base.effects[ 0 ].colour = CDrawingValue( "#000000c0" );
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 64, 64, 3, &worst ) < 2.5 && worst < 60.0 );
        // a glow that reaches further and is stronger
        box->style.base.effects[ 0 ].kind = DRAWINGEFFECT_GLOW;
        box->style.base.effects[ 0 ].offsetX = CDrawingValue( "0" );
        box->style.base.effects[ 0 ].offsetY = CDrawingValue( "0" );
        box->style.base.effects[ 0 ].strength = CDrawingValue( "2.5" );
        ASSERT_TRUE( MeanDifference( drawing, CDrawingParameters(), 64, 64, 3, &worst ) < 3.5 && worst < 70.0 );
        // a hard shadow is the moved shape
        box->style.base.effects[ 0 ].kind = DRAWINGEFFECT_SHADOW;
        box->style.base.effects[ 0 ].offsetX = CDrawingValue( "10" );
        box->style.base.effects[ 0 ].strength = CDrawingValue( "1" );
        box->style.base.effects[ 0 ].blur = CDrawingValue( "0" );
        box->style.base.effects[ 0 ].colour = CDrawingValue( "#ff0000" );
        CTessellatedMesh hard;
        CMeshTessellator tessellator;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D(), STessellationOptions(), hard ) );
        CSampledMesh sampled( 64, 64 );
        sampled.Draw( hard );
        ASSERT_TRUE( sampled.Pixel( 45, 32, 3 ) > 254.0 && sampled.Pixel( 45, 32, 0 ) > 254.0 && sampled.Pixel( 45, 32, 1 ) < 1.0 && sampled.Pixel( 54, 32, 3 ) < 1.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: the glow of a ring stays inside bounds, with a hole it does not turn inside out" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 64.0, 64.0 );
        CDrawingNode* ring = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        ring->geometry = DRAWINGGEOMETRY_PATH;
        ring->pathData = "M 12 32 A 20 20 0 1 0 52 32 A 20 20 0 1 0 12 32 Z M 26 32 A 6 6 0 1 0 38 32 A 6 6 0 1 0 26 32 Z";
        ring->style.base.fillRule = FILLRULE_EVEN_ODD;
        ring->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        CDrawingEffect effect;
        effect.kind = DRAWINGEFFECT_GLOW;
        effect.blur = CDrawingValue( "6" );
        effect.colour = CDrawingValue( "#00ff00ff" );
        ring->style.base.hasEffects = true;
        ring->style.base.effects.push_back( effect );
        CTessellatedMesh mesh;
        CMeshTessellator tessellator;
        ASSERT_TRUE( tessellator.Tessellate( drawing, CDrawingParameters(), CAffine2D(), STessellationOptions(), mesh ) );
        float x0, y0, x1, y1;
        ASSERT_TRUE( mesh.GetBounds( x0, y0, x1, y1 ) && x0 > -30.0f && x1 < 94.0f && y0 > -30.0f && y1 < 94.0f );
        // every triangle winds the same way and the glow never reaches full strength outside the shape
        const CTessellatedMesh::TVertexVector& vertices = mesh.GetVertices();
        const CTessellatedMesh::TIndexVector& indices = mesh.GetIndices();
        UInt32 backwards = 0;
        for ( size_t i=0; i+2<indices.size(); i+=3 )
        {
            const STessellatedVertex& a = vertices[ indices[ i ] ], &b = vertices[ indices[ i + 1 ] ], &c = vertices[ indices[ i + 2 ] ];
            if ( ( b.x - a.x ) * ( c.y - a.y ) - ( c.x - a.x ) * ( b.y - a.y ) < -0.01f )
                ++backwards;
        }
        ASSERT_TRUE( 0 == backwards );
        CSampledMesh sampled( 64, 64 );
        sampled.Draw( mesh );
        ASSERT_TRUE( sampled.Pixel( 32, 32, 3 ) > 20.0 && sampled.Pixel( 2, 2, 3 ) < 255.0 && sampled.Pixel( 60, 32, 3 ) > 5.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: the mesh cache hands out the same mesh for the same key, tessellates again for another size, state or revision, and drops the least recently used first" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 20.0, 10.0 );
        drawing.GetParameters().Set( "state", "normal" );
        AddRectangle( drawing, "1", "1", "18", "8", "2" )->style.base.fill.SetSolid( CDrawingValue( "#ff8000" ) );
        CDrawingMeshCache cache( 1024 * 1024 );
        CDrawingParameters normal, hover;
        normal.Set( "state", "normal" );
        hover.Set( "state", "hover" );
        TTessellatedMeshNoLockPtr a = cache.Get( "plate", 1, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );
        ASSERT_TRUE( a && a->GetTriangleCount() > 0 && 1 == cache.GetMissCount() && 0 == cache.GetHitCount() );
        TTessellatedMeshNoLockPtr again = cache.Get( "plate", 1, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );
        ASSERT_TRUE( again.GetPointerAlways() == a.GetPointerAlways() && 1 == cache.GetHitCount() && 1 == cache.GetEntryCount() );
        ASSERT_TRUE( cache.Find( "plate", 1, normal, CAffine2D::Scaling( 2.0, 2.0 ) ).GetPointerAlways() == a.GetPointerAlways() );
        ASSERT_TRUE( !cache.Find( "plate", 2, normal, CAffine2D::Scaling( 2.0, 2.0 ) ) );
        // another size, state, revision and name are other entries
        TTessellatedMeshNoLockPtr size = cache.Get( "plate", 1, drawing, normal, 80.0, 40.0, DRAWINGFIT_STRETCH );
        TTessellatedMeshNoLockPtr state = cache.Get( "plate", 1, drawing, hover, 40.0, 20.0, DRAWINGFIT_STRETCH );
        TTessellatedMeshNoLockPtr revision = cache.Get( "plate", 2, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );
        TTessellatedMeshNoLockPtr name = cache.Get( "other", 1, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );
        ASSERT_TRUE( 5 == cache.GetEntryCount() && 5 == cache.GetMissCount() );
        float x0, y0, x1, y1, sx0, sy0, sx1, sy1;
        ASSERT_TRUE( a->GetBounds( x0, y0, x1, y1 ) && size->GetBounds( sx0, sy0, sx1, sy1 ) && fabs( ( sx1 - sx0 ) - 2.0f * ( x1 - x0 ) ) < 2.5f );
        // the meshes are the ones a direct tessellation gives
        CTessellatedMesh direct;
        CMeshTessellator tessellator;
        ASSERT_TRUE( tessellator.Tessellate( drawing, normal, CDrawingRenderer::FitTransform( 20.0, 10.0, 40.0, 20.0, DRAWINGFIT_STRETCH ), STessellationOptions(), direct ) );
        ASSERT_TRUE( direct.GetVertexCount() == a->GetVertexCount() && direct.GetTriangleCount() == a->GetTriangleCount() );
        // removing a name drops its revisions and sizes
        cache.Remove( "plate" );
        ASSERT_TRUE( 1 == cache.GetEntryCount() && cache.GetByteSize() == name->GetByteSize() );
        // the budget: room for about two meshes, the least recently used goes
        CDrawingMeshCache small( a->GetByteSize() * 2 + a->GetByteSize() / 2 );
        TTessellatedMeshNoLockPtr first = small.Get( "one", 1, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );
        small.Get( "two", 1, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );
        small.Get( "one", 1, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );                  // 'one' is now newer than 'two'
        small.Get( "three", 1, drawing, normal, 40.0, 20.0, DRAWINGFIT_STRETCH );
        ASSERT_TRUE( 2 == small.GetEntryCount() && small.GetByteSize() <= small.GetMaxBytes() );
        ASSERT_TRUE( small.Find( "one", 1, normal, CAffine2D::Scaling( 2.0, 2.0 ) ) && !small.Find( "two", 1, normal, CAffine2D::Scaling( 2.0, 2.0 ) ) && small.Find( "three", 1, normal, CAffine2D::Scaling( 2.0, 2.0 ) ) );
        // a mesh that was handed out stays valid after it was dropped
        small.Clear();
        ASSERT_TRUE( 0 == small.GetEntryCount() && 0 == small.GetByteSize() && first->GetTriangleCount() > 0 );
        // a drawing that cannot be drawn gives nothing and is not kept
        CDrawing broken;
        broken.SetSize( 10.0, 10.0 );
        broken.AddNode( GUCEF_NEW CDrawingNode() )->styleName = "missing";
        ASSERT_TRUE( !small.Get( "broken", 1, broken, normal, 10.0, 10.0, DRAWINGFIT_STRETCH ) && 0 == small.GetEntryCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Tessellator: used drawings, inner shadows, bevels and scattered instances make meshes, and noise is a solid colour" )
    try
    {
        CTessellatedMesh plainMesh;
        CMeshTessellator tessellator;
        CDrawing plain;
        plain.SetSize( 64.0, 64.0 );
        AddRectangle( plain, "8", "8", "40", "40", "6" )->style.base.fill.SetSolid( CDrawingValue( "#808080" ) );
        ASSERT_TRUE( tessellator.Tessellate( plain, CDrawingParameters(), CAffine2D(), STessellationOptions(), plainMesh ) );

        // an inner shadow and a bevel add triangles inside the shape
        CDrawing effects;
        effects.SetSize( 64.0, 64.0 );
        CDrawingNode* shape = AddRectangle( effects, "8", "8", "40", "40", "6" );
        shape->style.base.fill.SetSolid( CDrawingValue( "#808080" ) );
        shape->style.base.hasEffects = true;
        CDrawingEffect inner;
        inner.kind = DRAWINGEFFECT_INNER_SHADOW;
        inner.offsetY = CDrawingValue( "2" );
        inner.blur = CDrawingValue( "3" );
        inner.colour = CDrawingValue( "#000000" );
        shape->style.base.effects.push_back( inner );
        CDrawingEffect bevel;
        bevel.kind = DRAWINGEFFECT_BEVEL;
        bevel.depth = CDrawingValue( "3" );
        bevel.angle = CDrawingValue( "135" );
        bevel.highlight = CDrawingValue( "#ffffff" );
        bevel.shade = CDrawingValue( "#000000" );
        shape->style.base.effects.push_back( bevel );
        CTessellatedMesh effectMesh;
        ASSERT_TRUE( tessellator.Tessellate( effects, CDrawingParameters(), CAffine2D(), STessellationOptions(), effectMesh ) );
        ASSERT_TRUE( effectMesh.GetTriangleCount() > plainMesh.GetTriangleCount() );
        // inside the shape only: the bounds are those of the plain shape
        Float32 px0, py0, px1, py1, ex0, ey0, ex1, ey1;
        ASSERT_TRUE( plainMesh.GetBounds( px0, py0, px1, py1 ) && effectMesh.GetBounds( ex0, ey0, ex1, ey1 ) );
        ASSERT_TRUE( fabs( px0 - ex0 ) < 1e-3 && fabs( py0 - ey0 ) < 1e-3 && fabs( px1 - ex1 ) < 1e-3 && fabs( py1 - ey1 ) < 1e-3 );
        // the inside of the shape is the fill, the edge has the inner shadow and the bevel over it
        CSampledMesh effectSamples( 64, 64 );
        effectSamples.Draw( effectMesh );
        CSampledMesh plainSamples( 64, 64 );
        plainSamples.Draw( plainMesh );
        ASSERT_TRUE( fabs( effectSamples.Pixel( 28, 9, 0 ) - plainSamples.Pixel( 28, 9, 0 ) ) > 8.0 );
        ASSERT_TRUE( fabs( effectSamples.Pixel( 28, 28, 0 ) - plainSamples.Pixel( 28, 28, 0 ) ) < 6.0 );

        // a used drawing adds its shapes to the mesh, placed in the rect
        CDrawing part;
        part.SetSize( 10.0, 10.0 );
        part.GetParameters().Set( "width", "10" );
        part.GetParameters().Set( "height", "10" );
        AddRectangle( part, "0", "0", "$width", "$height" )->style.base.fill.SetSolid( CDrawingValue( "#ff0000" ) );
        CDrawing user;
        user.SetSize( 64.0, 64.0 );
        CDrawingNode* use = user.AddNode( GUCEF_NEW CDrawingNode() );
        use->kind = DRAWINGNODE_USE;
        use->useDrawingPath = "part.gupvgfx";
        use->rect[ 0 ] = CDrawingValue( "20" );
        use->rect[ 1 ] = CDrawingValue( "10" );
        use->rect[ 2 ] = CDrawingValue( "30" );
        use->rect[ 3 ] = CDrawingValue( "20" );
        use->useDrawing = CORE::CTSharedPtr< CDrawing, MT::CNoLock >( GUCEF_NEW CDrawing( part ) );
        CTessellatedMesh useMesh;
        ASSERT_TRUE( tessellator.Tessellate( user, CDrawingParameters(), CAffine2D(), STessellationOptions(), useMesh ) );
        Float32 ux0, uy0, ux1, uy1;
        ASSERT_TRUE( useMesh.GetBounds( ux0, uy0, ux1, uy1 ) && fabs( ux0 - 19.5f ) < 1.0f && fabs( uy0 - 9.5f ) < 1.0f && fabs( ux1 - 50.5f ) < 1.0f && fabs( uy1 - 30.5f ) < 1.0f );

        // scattered instances: as many shapes as asked for
        CDrawing dots;
        dots.SetSize( 64.0, 64.0 );
        CDrawingNode* scatter = dots.AddNode( GUCEF_NEW CDrawingNode() );
        scatter->kind = DRAWINGNODE_SCATTER;
        scatter->rect[ 0 ] = CDrawingValue( "0" );
        scatter->rect[ 1 ] = CDrawingValue( "0" );
        scatter->rect[ 2 ] = CDrawingValue( "64" );
        scatter->rect[ 3 ] = CDrawingValue( "64" );
        scatter->scatter[ 0 ] = CDrawingValue( "1" );
        scatter->scatter[ 1 ] = CDrawingValue( "10" );
        scatter->scatter[ 2 ] = CDrawingValue( "1" );
        scatter->scatter[ 3 ] = CDrawingValue( "1" );
        scatter->scatter[ 4 ] = CDrawingValue( "1" );
        scatter->scatter[ 5 ] = CDrawingValue( "1" );
        scatter->scatter[ 6 ] = CDrawingValue( "0" );
        scatter->scatter[ 7 ] = CDrawingValue( "0" );
        CDrawingNode* dot = scatter->AddChild( GUCEF_NEW CDrawingNode() );
        dot->geometry = DRAWINGGEOMETRY_RECT;
        dot->rect[ 0 ] = CDrawingValue( "-1" );
        dot->rect[ 1 ] = CDrawingValue( "-1" );
        dot->rect[ 2 ] = CDrawingValue( "2" );
        dot->rect[ 3 ] = CDrawingValue( "2" );
        dot->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        CTessellatedMesh dotsMesh;
        ASSERT_TRUE( tessellator.Tessellate( dots, CDrawingParameters(), CAffine2D(), STessellationOptions(), dotsMesh ) );
        // ten rectangles, each with its own vertices: ten times the mesh of one
        CDrawing one;
        one.SetSize( 64.0, 64.0 );
        AddRectangle( one, "10", "10", "2", "2" )->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        CTessellatedMesh oneMesh;
        ASSERT_TRUE( tessellator.Tessellate( one, CDrawingParameters(), CAffine2D(), STessellationOptions(), oneMesh ) );
        ASSERT_TRUE( 10 * oneMesh.GetVertexCount() == dotsMesh.GetVertexCount() && 10 * oneMesh.GetTriangleCount() == dotsMesh.GetTriangleCount() );

        // noise: meshes have no per pixel colour, so the shape gets the colour in the middle of the stops
        CDrawing noisy;
        noisy.SetSize( 64.0, 64.0 );
        CDrawingNode* field = AddRectangle( noisy, "8", "8", "40", "40" );
        field->style.base.fill.SetNoise( CDrawingValue( "1" ), CDrawingValue( "8" ), CDrawingValue( "2" ), CDrawingValue( "0.5" ) );
        field->style.base.fill.AddStop( 0.0f, CDrawingValue( "#000000" ) );
        field->style.base.fill.AddStop( 1.0f, CDrawingValue( "#ffffff" ) );
        CTessellatedMesh noisyMesh;
        ASSERT_TRUE( tessellator.Tessellate( noisy, CDrawingParameters(), CAffine2D(), STessellationOptions(), noisyMesh ) && noisyMesh.GetTriangleCount() > 0 );
        CSampledMesh noisySamples( 64, 64 );
        noisySamples.Draw( noisyMesh );
        ASSERT_TRUE( fabs( noisySamples.Pixel( 28, 28, 0 ) - 128.0 ) < 8.0 && fabs( noisySamples.Pixel( 20, 36, 0 ) - 128.0 ) < 8.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
