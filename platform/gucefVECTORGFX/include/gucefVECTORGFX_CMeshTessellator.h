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

#ifndef GUCEF_VECTORGFX_CMESHTESSELLATOR_H
#define GUCEF_VECTORGFX_CMESHTESSELLATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CTESSELLATEDMESH_H
#include "gucefVECTORGFX_CTessellatedMesh.h"
#define GUCEF_VECTORGFX_CTESSELLATEDMESH_H
#endif /* GUCEF_VECTORGFX_CTESSELLATEDMESH_H ? */

#ifndef GUCEF_VECTORGFX_CFLATTENEDPATH_H
#include "gucefVECTORGFX_CFlattenedPath.h"
#define GUCEF_VECTORGFX_CFLATTENEDPATH_H
#endif /* GUCEF_VECTORGFX_CFLATTENEDPATH_H ? */

#ifndef GUCEF_GEOMETRY_CTPOLYGONCLIPPER_H
#include "gucefGEOMETRY_CTPolygonClipper.h"
#define GUCEF_GEOMETRY_CTPOLYGONCLIPPER_H
#endif /* GUCEF_GEOMETRY_CTPOLYGONCLIPPER_H ? */

#ifndef GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#include "gucefGEOMETRY_PolygonTriangulation.h"
#define GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#endif /* GUCEF_GEOMETRY_POLYGONTRIANGULATION_H ? */

#ifndef GUCEF_VECTORGFX_CPAINT_H
#include "gucefVECTORGFX_CPaint.h"
#define GUCEF_VECTORGFX_CPAINT_H
#endif /* GUCEF_VECTORGFX_CPAINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/


/** What CMeshTessellator is asked for */
struct GUCEF_VECTORGFX_PUBLIC_CPP STessellationOptions
{
    Float64 fringe;             /**< the width of the anti-aliasing band around every edge, in the units of the mesh (pixels); 0 for hard edges */
    Float64 flattenTolerance;   /**< how far the polygons may lie from the curves, in the units of the mesh (pixels) */
    Float64 colourTolerance;    /**< how far the colours that are interpolated between vertices may lie from those of a gradient, in steps of 8 bits; 0 for no subdivision */
    Float64 minSplitLength;     /**< the length of an edge under which a triangle is not divided any more to follow a gradient, in the units of the mesh (pixels) */

    STessellationOptions( void ) : fringe( 1.0 ), flattenTolerance( 0.1 ), colourTolerance( 4.0 ), minSplitLength( 1.5 ) {}
};

/**
 *  Turns a drawing into triangles for a GPU, in the units of the mesh (device pixels): the fills and strokes of its shapes, with the
 *  colours of their paints at the vertices (a gradient with two stops is exact, as the GPU interpolates linearly), and anti-aliased edges.
 *
 *  - Paths are flattened to the tolerance, and the polygons of a fill rule are made simple by the polygon clipper (rings with holes), so that
 *    overlapping parts of a shape or of a stroke never draw twice; each is triangulated by the polygon triangulator.
 *  - Edges get a fringe: an outer ring of vertices a band of 'fringe' wide, transparent, joined to the shape. The shape is made smaller by half
 *    of the band so that the middle of the fade is where the edge is. A shape that is thinner than the band is not made smaller by the
 *    whole of it (it would vanish), so very thin lines come out a little bolder than their width.
 *  - Groups apply their transform, their clip (a polygon intersection) and their opacity (multiplied into the alpha of the vertices, so
 *    overlapping children of a translucent group show through each other, unlike CDrawingRenderer, which draws the group as one picture).
 *  - One tessellator keeps its work buffers; use it from one thread at a time.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CMeshTessellator
{
    public:

    CMeshTessellator( void );

    ~CMeshTessellator();

    /**
     *  Appends the triangles of the drawing to the mesh, with 'drawingToMesh' placing the units of the drawing in those of the mesh. Parameters
     *  override the defaults of the drawing as for CDrawingRenderer. False when a node cannot be drawn (a style that the drawing does not
     *  have, path data that does not parse); what came before it is in the mesh.
     */
    bool Tessellate( const CDrawing& drawing, const CDrawingParameters& parameters, const CAffine2D& drawingToMesh, const STessellationOptions& options, CTessellatedMesh& mesh );

    private:

    typedef GEOMETRY::CTPolygonClipper< Float64 > TClipper;
    typedef GEOMETRY::CTPolygonTriangulator< Float64 > TTriangulator;
    typedef TClipper::TPoint TPoint;
    typedef TClipper::TPath TPath;
    typedef TClipper::TPaths TPaths;
    typedef TClipper::TPolygon TPolygon;
    typedef TClipper::TPolygons TPolygons;

    CMeshTessellator( const CMeshTessellator& src );
    CMeshTessellator& operator=( const CMeshTessellator& src );

    bool TessellateNodes( const GUCEF::vector< CDrawingNode* >& nodes, const CAffine2D& parent, const TPaths* clip, Float64 opacity );
    bool TessellateNode( const CDrawingNode& node, const CAffine2D& parent, const TPaths* clip, Float64 opacity );
    bool TessellateShape( const CDrawingNode& node, const SDrawingStyleSettings& style, const CAffine2D& transform, const TPaths* clip, Float64 opacity );
    bool TessellateContent( const CDrawingNode& node, const CAffine2D& transform, const TPaths* clip, Float64 opacity );
    bool TessellateUse( const CDrawingNode& node, const CAffine2D& transform, const TPaths* clip, Float64 opacity );
    bool TessellateScatter( const CDrawingNode& node, const CAffine2D& transform, const TPaths* clip, Float64 opacity );

    /** What an inner effect (an inner shadow, or one side of a bevel) draws along the inside of a polygon */
    class CInnerBand
    {
        public:

        CInnerBand( void );

        /** 0: inner shadow, 1: the lit side of a bevel, 2: the side of a bevel that faces away */
        void SetKind( UInt32 kind );

        UInt32 GetKind( void ) const;

        void SetColour( const SRgba8& colour );

        const SRgba8& GetColour( void ) const;

        /** 0 .. 1 */
        void SetStrength( Float64 strength );

        Float64 GetStrength( void ) const;

        /** Shadow: where the shadow moved to, pixels */
        void SetOffsetX( Float64 offsetX );

        Float64 GetOffsetX( void ) const;

        void SetOffsetY( Float64 offsetY );

        Float64 GetOffsetY( void ) const;

        /** Shadow: the blur, pixels */
        void SetSigma( Float64 sigma );

        Float64 GetSigma( void ) const;

        /** Bevel: the direction towards the light */
        void SetLightX( Float64 lightX );

        Float64 GetLightX( void ) const;

        void SetLightY( Float64 lightY );

        Float64 GetLightY( void ) const;

        /** How far the band reaches into the shape, pixels */
        void SetWidth( Float64 width );

        Float64 GetWidth( void ) const;

        private:

        UInt32 m_kind;
        SRgba8 m_colour;
        Float64 m_strength;
        Float64 m_offsetX;
        Float64 m_offsetY;
        Float64 m_sigma;
        Float64 m_lightX;
        Float64 m_lightY;
        Float64 m_width;
    };

    /**
     *  A strip along the inside of every ring of the polygons whose vertices fall off in strength towards the inside: for an inner shadow as the blurred shadow of the edge does, for a
     *  bevel with how much the edge faces the light (or away from it). Drawn over the fill. A noise paint is not tessellated: it is replaced by the colour of its stops at the middle.
     */
    void EmitInner( const TPolygons& polygons, const CInnerBand& band, Float64 opacity );

    /** The closed contours of a flattened path as rings */
    static void MakeRings( const CFlattenedPath& path, TPaths& rings );

    /** The region of the rings under a fill rule (cut to the clip when there is one) as simple polygons */
    void MakePolygons( const TPaths& rings, GEOMETRY::TPolygonFillRule rule, const TPaths* clip, TPolygons& polygons );

    /** The triangles of the polygons, in the colours of the paint (prepared for the transform), with the fringe around them */
    void Emit( const TPolygons& polygons, const CPaint& paint, Float64 opacity );

    /**
     *  The soft shadow or glow of the polygons as geometry: rings around each edge whose vertices fall off in strength as a blurred
     *  edge does, and a surface inside; the shape itself is not drawn
     */
    void EmitEffect( const TPolygons& polygons, const SShadowEffect& effect, Float64 opacity );

    /** What an edge corner needs to be offset */
    struct SCorner
    {
        Float64 miterX, miterY;         /**< the vector that moves both edges by one unit (limited at sharp corners) */
        Float64 normalX, normalY;       /**< the outward normal of the edge before the corner */
        Float64 turn;                   /**< how far the normal turns at an outward pointing corner, when it gets a round join */
        UInt32 count;                   /**< the points the corner gives at every offset: 1, or more for a round join */
        Float64 inset;                  /**< how far the edges can be moved inward before they cross at this corner */
    };

    struct SWorkVertex
    {
        Float64 x, y;                   /**< the position */
        Float64 sampleX, sampleY;       /**< where the paint is read */
        Float32 coverage;               /**< 1 inside the shape, 0 at the outer edge of the fringe */
    };

    typedef GUCEF::map< UInt64, UInt32 > TMidpointMap;

    static void MeasureCorner( const TPoint& previous, const TPoint& current, const TPoint& next, SCorner& corner );

    /** Twice the area over the boundary length of a polygon with its holes */
    static Float64 ThicknessOf( const TPolygon& polygon );

    void AddWorkVertex( Float64 x, Float64 y, Float64 sampleX, Float64 sampleY, Float32 coverage );

    /** Divides the triangles of the work lists until the interpolated colours are those of the paint within the tolerance */
    void Subdivide( const CPaint& paint, Float64 opacity );

    UInt32 WorkMidpoint( UInt32 a, UInt32 b, const CPaint& paint, Float64 opacity );

    Float64 WorkTriangleError( UInt32 a, UInt32 b, UInt32 c, const CPaint& paint, Float64 opacity ) const;

    /** Moves the work lists to the mesh */
    void FlushWork( const CPaint& paint, Float64 opacity, bool solid );

    /** Adds a triangle of the bands of an effect unless it has no surface */
    void AddBandTriangle( UInt32 a, UInt32 b, UInt32 c );

    private:

    const CDrawing* m_drawing;
    CDrawingParameters m_parameters;
    STessellationOptions m_options;
    CTessellatedMesh* m_mesh;
    CFlattenedPath m_user;
    CFlattenedPath m_device;
    CFlattenedPath m_strokeUser;
    CFlattenedPath m_strokeDevice;
    CFlattenedPath m_clipPath;
    TClipper m_clipper;
    TTriangulator m_triangulator;
    TPaths m_rings;
    TPolygons m_polygons;
    GUCEF::vector< TPoint > m_points;
    GUCEF::vector< TPoint > m_outerPoints;
    GUCEF::vector< UInt32 > m_holeCounts;
    GUCEF::vector< UInt32 > m_triangles;
    GUCEF::vector< TPoint > m_fringePoints;
    GUCEF::vector< SWorkVertex > m_work;
    GUCEF::vector< SRgba8 > m_workColours;
    GUCEF::vector< UInt32 > m_workTriangles;
    TMidpointMap m_midpoints;
    UInt32 m_useDepth;
    bool m_noiseLogged;
    GUCEF::vector< UInt32 > m_pending;
    GUCEF::vector< UInt32 > m_subdivided;
    TPolygons m_effectPolygons;
    GUCEF::vector< Float64 > m_effectDistances;
    GUCEF::vector< Float64 > m_effectStrengths;
    GUCEF::vector< SCorner > m_corners;
    GUCEF::vector< UInt32 > m_ringStart;
    GUCEF::vector< UInt32 > m_ringLength;
    GUCEF::vector< Float64 > m_holeReach;
    GUCEF::vector< UInt32 > m_firstOfCorner;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CMESHTESSELLATOR_H ? */
