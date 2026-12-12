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

#ifndef GUCEF_VECTORGFX_CPAINT_H
#define GUCEF_VECTORGFX_CPAINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CGRADIENT_H
#include "gucefVECTORGFX_CGradient.h"
#define GUCEF_VECTORGFX_CGRADIENT_H
#endif /* GUCEF_VECTORGFX_CGRADIENT_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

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

/**
 *  What a shape is filled with: a solid colour, a linear gradient or a radial gradient (with an optional focal point).
 *
 *  Geometry (the end points of a linear gradient, the centre and radius of a radial one) is given in the space of the paint,
 *  which SetPaintTransform() places in the space of the user of the shape ('user space' of the transform that draws the shape).
 *
 *  Drawing with a paint: Prepare() with the transform from user space to device space, then FillRow() for runs of pixels. The
 *  colours come out premultiplied, 8 bit, RGBA. Gradients are looked up in a table of 16 bit values and, with dithering on (the
 *  default), turned into 8 bit with an ordered 4 x 4 pattern that depends on the absolute device position only, so the
 *  banding of a slow gradient is broken up and tiles drawn separately match at their seams. Solid colours are never dithered.
 *
 *  Prepare() changes what the paint caches, so it is for one thread at a time per paint.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CPaint
{
    public:

    CPaint( void );

    explicit CPaint( const SRgba8& colour );

    CPaint( const CPaint& src );

    ~CPaint();

    CPaint& operator=( const CPaint& src );

    void SetSolid( const SRgba8& colour );

    /** A gradient along the line from ( x0, y0 ) to ( x1, y1 ) of the paint space, with the stops of GetGradient() */
    void SetLinearGradient( Float64 x0, Float64 y0, Float64 x1, Float64 y1 );

    /** A gradient from the focal point ( fx, fy ) at offset 0 to the circle around ( cx, cy ) at offset 1; the focal point is kept inside the circle */
    void SetRadialGradient( Float64 cx, Float64 cy, Float64 radius, Float64 fx, Float64 fy );

    /**
     *  Fractal value noise: the colour at a point is looked up in the gradient (GetGradient()) at the value of the noise there, 0 .. 1. 'scale' is the size in paint space of the
     *  features of the first octave, every octave after it has half the size and 'persistence' times the weight of the one before. The same seed gives the same noise, on every machine.
     */
    void SetNoise( UInt32 seed, Float64 scale, UInt32 octaves, Float64 persistence );

    /** The value of the noise of this paint (0 .. 1) at a point of the paint space */
    Float64 NoiseAt( Float64 px, Float64 py ) const;

    TPaintKind GetKind( void ) const;

    SRgba8 GetSolidColour( void ) const;

    CGradient& GetGradient( void );
    const CGradient& GetGradient( void ) const;

    void SetSpread( TSpreadMode spread );
    TSpreadMode GetSpread( void ) const;

    /** Where the paint space lies in the space of the user (the identity by default) */
    void SetPaintTransform( const CAffine2D& paintToUser );

    /** The opacity of the whole paint, 0 .. 1 */
    void SetOpacity( Float32 opacity );
    Float32 GetOpacity( void ) const;

    void SetDithering( bool dithering );
    bool IsDithering( void ) const;

    /** Makes the paint ready to give colours at device positions, for shapes drawn with the transform 'userToDevice' */
    void Prepare( const CAffine2D& userToDevice ) const;

    /**
     *  The premultiplied colour at a position of device space (not rounded to a pixel, and without dithering); after Prepare(). For the
     *  vertices of a mesh, which the GPU then interpolates.
     */
    SRgba8 ColourAt( Float64 deviceX, Float64 deviceY ) const;

    /** The premultiplied RGBA colours of 'count' pixels of a row from the device pixel ( deviceX, deviceY ); after Prepare() */
    void FillRow( UInt8* rgba, Int32 deviceX, Int32 deviceY, UInt32 count ) const;

    private:

    /** The offset along the gradient of a point of the paint space, spread as the mode says */
    Float64 OffsetAt( Float64 px, Float64 py ) const;

    private:

    TPaintKind m_kind;
    SRgba8 m_colour;
    CGradient m_gradient;
    TSpreadMode m_spread;
    CAffine2D m_paintToUser;
    Float32 m_opacity;
    bool m_dithering;
    Float64 m_x0, m_y0, m_x1, m_y1;             /**< linear: the line from ( m_x0, m_y0 ) to ( m_x1, m_y1 ); radial: the centre is ( m_x0, m_y0 ) */
    Float64 m_radius;                           /**< radial: the radius */
    Float64 m_focalX, m_focalY;
    UInt32 m_noiseSeed;                         /**< noise: the seed */
    Float64 m_noiseScale;                       /**< noise: the size of the features of the first octave */
    UInt32 m_noiseOctaves;
    Float64 m_noisePersistence;

    // what Prepare() makes
    mutable CAffine2D m_deviceToPaint;
    mutable bool m_invertible;
    mutable GUCEF::vector< UInt16 > m_table;
    mutable bool m_tableValid;
    mutable Float32 m_tableOpacity;
    mutable UInt8 m_solid[ 4 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CPAINT_H ? */
