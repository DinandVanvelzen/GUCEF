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

#ifndef GUCEF_VECTORGFX_CDRAWINGPAINT_H
#define GUCEF_VECTORGFX_CDRAWINGPAINT_H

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

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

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


/** What a paint of a drawing is: not given (a style then leaves it alone), none, one colour or a gradient */
enum EDrawingPaintKind
{
    DRAWINGPAINT_UNSET = 0 ,
    DRAWINGPAINT_NONE      ,
    DRAWINGPAINT_SOLID     ,
    DRAWINGPAINT_LINEAR    ,
    DRAWINGPAINT_RADIAL    ,
    DRAWINGPAINT_NOISE
};
typedef enum EDrawingPaintKind TDrawingPaintKind;

/**
 *  The fill or the stroke of a shape in a drawing, with colours that may be parameters. The geometry of a gradient is in the unit
 *  square of the bounding box of the shape ( 0, 0 is its top left corner and 1, 1 its bottom right one ), or in the units of the
 *  drawing when SetObjectBoundingBox( false ) is called.
 *
 *  In the DataNode form of a parent a solid paint is the attribute 'name' ("#16304c", "$plate", "none") and a gradient a child
 *  node of that name: type (linear or radial), from and to ("x y"), centre, radius and focus, spread (pad, repeat, reflect),
 *  units (box or user) and a 'stops' child that has a child with offset and colour for every stop.
 *
 *  A noise paint (type "noise") has the attributes seed, scale (the size of the features of the first octave, as a part of the box with units box), octaves and persistence, and
 *  the same 'stops' child: the colour is looked up at the value of fractal value noise, 0 .. 1.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingPaint
{
    public:

    struct SStop
    {
        Float32 offset;
        CDrawingValue colour;
    };

    CDrawingPaint( void );

    ~CDrawingPaint();

    void Unset( void );

    void SetNone( void );

    void SetSolid( const CDrawingValue& colour );

    void SetLinear( Float64 x0, Float64 y0, Float64 x1, Float64 y1 );

    /** The focal point defaults to the centre */
    void SetRadial( Float64 cx, Float64 cy, Float64 radius );
    void SetRadial( Float64 cx, Float64 cy, Float64 radius, Float64 fx, Float64 fy );

    void AddStop( Float32 offset, const CDrawingValue& colour );

    /** Fractal value noise looked up in the stops; every value can be a parameter */
    void SetNoise( const CDrawingValue& seed, const CDrawingValue& scale, const CDrawingValue& octaves, const CDrawingValue& persistence );

    void SetSpread( TSpreadMode spread );

    void SetObjectBoundingBox( bool boundingBox );

    TDrawingPaintKind GetKind( void ) const;

    /** True when there is something to draw: a solid colour or a gradient */
    bool IsVisible( void ) const;

    const CDrawingValue& GetColour( void ) const;

    const GUCEF::vector< SStop >& GetStops( void ) const;

    bool operator==( const CDrawingPaint& other ) const;

    /**
     *  Makes the paint to draw with. 'bounds' is the box of the shape in its own units. False when there is nothing to draw: no
     *  paint, 'none', or a colour that is a parameter that is missing (a gradient needs two stops that can be resolved).
     */
    bool Resolve( const CDrawingParameters& parameters, Float64 boundsX, Float64 boundsY, Float64 boundsWidth, Float64 boundsHeight, CPaint& paint ) const;

    /** Adds what the paint is to the parent, under the name; nothing for an unset paint */
    bool Write( CORE::CDataNode& parent, const char* name ) const;

    /** Reads the paint of the parent under the name; leaves the paint as it is (and gives false) when the parent has none */
    bool Read( const CORE::CDataNode& parent, const char* name );

    private:

    TDrawingPaintKind m_kind;
    CDrawingValue m_colour;
    Float64 m_x0, m_y0, m_x1, m_y1;
    Float64 m_radius;
    Float64 m_focalX, m_focalY;
    TSpreadMode m_spread;
    bool m_boundingBox;
    GUCEF::vector< SStop > m_stops;
    CDrawingValue m_noiseSeed;
    CDrawingValue m_noiseScale;
    CDrawingValue m_noiseOctaves;
    CDrawingValue m_noisePersistence;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGPAINT_H ? */
