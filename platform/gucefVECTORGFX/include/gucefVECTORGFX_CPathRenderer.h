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

#ifndef GUCEF_VECTORGFX_CPATHRENDERER_H
#define GUCEF_VECTORGFX_CPATHRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_VECTORGFX_CBEVELEFFECT_H
#include "gucefVECTORGFX_CBevelEffect.h"
#define GUCEF_VECTORGFX_CBEVELEFFECT_H
#endif /* GUCEF_VECTORGFX_CBEVELEFFECT_H ? */

#ifndef GUCEF_VECTORGFX_CPATHFLATTENER_H
#include "gucefVECTORGFX_CPathFlattener.h"
#define GUCEF_VECTORGFX_CPATHFLATTENER_H
#endif /* GUCEF_VECTORGFX_CPATHFLATTENER_H ? */

#ifndef GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H
#include "gucefVECTORGFX_CCoverageRasterizer.h"
#define GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H
#endif /* GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H ? */

#ifndef GUCEF_VECTORGFX_CPAINT_H
#include "gucefVECTORGFX_CPaint.h"
#define GUCEF_VECTORGFX_CPAINT_H
#endif /* GUCEF_VECTORGFX_CPAINT_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPBLUR_H
#include "gucefIMAGE_CPixelMapBlur.h"
#define GUCEF_IMAGE_CPIXELMAPBLUR_H
#endif /* GUCEF_IMAGE_CPIXELMAPBLUR_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H
#include "gucefIMAGE_CPixelMapCompositor.h"
#define GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H
#endif /* GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H ? */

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
 *  Draws filled shapes into a pixel map: flattens the path, rasterizes the coverage, and draws the paint through it with the
 *  pixel blocks of gucefIMAGE.
 *
 *  - The target is a PSF_RGBA or PSF_BGRA pixel map with 8 bit channels and premultiplied alpha. Its pixel ( 0, 0 ) is at the
 *    position ( originX, originY ) of device space, so a tile of a larger picture is drawn by giving its place in that picture.
 *  - 'userToDevice' places the path (and the paint) in device space.
 *  - Only what the shape covers is rasterized, cut to the target and the clip; nothing outside the target is touched.
 *  - One renderer keeps the buffers that it needs (path, accumulation, coverage and a colour layer for gradients), so drawing
 *    many shapes of a size allocates nothing after the first. One instance is for one thread.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CPathRenderer
{
    public:

    CPathRenderer( void );

    ~CPathRenderer();

    /**
     *  Fills the area of the path (contours closed implicitly) with the paint. 'opacity' ( 0 .. 1 ) scales the whole shape and
     *  'clip', when given, weights it by its coverage (the clip is in device space). Returns false for a target of another
     *  format; an empty or invisible shape is not an error.
     */
    bool FillPath( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CShapePath& path, const CAffine2D& userToDevice,
                   TFillRule rule, const CPaint& paint, Float32 opacity = 1.0f, const CCoverageMask* clip = GUCEF_NULL,
                   IMAGE::TBlendPolicy policy = IMAGE::BLENDPOLICY_SRGB_NAIVE );

    /**
     *  As FillPath() for contours that are flattened already, in the space of the target (pixel ( 0, 0 ) of the target is 0, 0).
     *  'userToDevice' is only for the paint: it is the transform that places the paint in device space.
     */
    bool FillFlattened( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CFlattenedPath& path, const CAffine2D& userToDevice,
                        TFillRule rule, const CPaint& paint, Float32 opacity = 1.0f, const CCoverageMask* clip = GUCEF_NULL,
                        IMAGE::TBlendPolicy policy = IMAGE::BLENDPOLICY_SRGB_NAIVE );

    /** The coverage of the path, flattened already and in device space, over the region given, as a mask placed there (to be used as a clip) */
    void RasterizeMask( Int32 left, Int32 top, UInt32 width, UInt32 height, const CFlattenedPath& path, TFillRule rule, CCoverageMask& mask );

    /**
     *  Draws the shadow (or, without an offset, the glow) of a shape that is flattened already, in the space of the target: the
     *  coverage of the shape is moved by the offset, blurred, and drawn in the colour of the effect. The shape itself is not drawn,
     *  draw it afterwards. The blur sees the shape beyond the edges of the target: a shadow that falls into the target from outside is drawn.
     */
    bool DrawShadow( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CFlattenedPath& path, TFillRule rule, const SShadowEffect& effect,
                     Float32 opacity = 1.0f, const CCoverageMask* clip = GUCEF_NULL, IMAGE::TBlendPolicy policy = IMAGE::BLENDPOLICY_SRGB_NAIVE );

    /**
     *  Draws the inner shadow of a shape that is flattened already, in the space of the target: the shadow that the edge of the shape casts into it. The coverage of the shape
     *  is moved by the offset and blurred, and where it does not cover the shape the colour is drawn, inside the shape only (so over a fill that was drawn before).
     *  Here the 'gain' of the effect multiplies the alpha of the colour (0 .. 1) and does not scale the coverage.
     */
    bool DrawInnerShadow( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CFlattenedPath& path, TFillRule rule, const SShadowEffect& effect,
                          Float32 opacity = 1.0f, const CCoverageMask* clip = GUCEF_NULL, IMAGE::TBlendPolicy policy = IMAGE::BLENDPOLICY_SRGB_NAIVE );

    /**
     *  Draws a bevel along the inside of a shape that is flattened already, in the space of the target: from the gradient of the blurred coverage of the shape the direction of
     *  the edge is known; the edge facing the light gets the highlight, the one facing away the shade, both fading out towards the inside of the shape. Inside the shape only.
     */
    bool DrawBevel( IMAGE::CPixelMap& target, Int32 originX, Int32 originY, const CFlattenedPath& path, TFillRule rule, const CBevelEffect& effect,
                    Float32 opacity = 1.0f, const CCoverageMask* clip = GUCEF_NULL, IMAGE::TBlendPolicy policy = IMAGE::BLENDPOLICY_SRGB_NAIVE );

    private:

    /** The region that an effect with a blur of 'margin' pixels needs around the bounds of a shape, cut to what can reach the target; false when nothing of it is on the target */
    static bool EffectRegion( const IMAGE::CPixelMap& target, const CFlattenedPath& path, Int64 margin, Int64& left, Int64& top, Int64& right, Int64& bottom );

    /** Draws the colour through the mask, which lies over the region given, onto the part of the region that is on the target */
    static bool DrawThroughMask( IMAGE::CPixelMap& target, IMAGE::CPixelMap& maskMap, Int64 left, Int64 top, Int64 right, Int64 bottom, const SRgba8& colour,
                                 Float32 opacity, IMAGE::TBlendPolicy policy );

    CPathRenderer( const CPathRenderer& src );
    CPathRenderer& operator=( const CPathRenderer& src );

    private:

    CFlattenedPath m_flat;
    CFlattenedPath m_moved;
    CCoverageRasterizer m_rasterizer;
    CCoverageMask m_mask;
    CCoverageMask m_maskB;
    GUCEF::vector< Float32 > m_scratch;
    IMAGE::TPixelMapPtr m_layer;
    IMAGE::CPixelMapBlur m_blur;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CPATHRENDERER_H ? */
