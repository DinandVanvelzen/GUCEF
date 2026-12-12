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

#ifndef GUCEF_VECTORGFX_CDRAWINGRENDERER_H
#define GUCEF_VECTORGFX_CDRAWINGRENDERER_H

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

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CPATHRENDERER_H
#include "gucefVECTORGFX_CPathRenderer.h"
#define GUCEF_VECTORGFX_CPATHRENDERER_H
#endif /* GUCEF_VECTORGFX_CPATHRENDERER_H ? */

#ifndef GUCEF_VECTORGFX_CFLATTENEDPATH_H
#include "gucefVECTORGFX_CFlattenedPath.h"
#define GUCEF_VECTORGFX_CFLATTENEDPATH_H
#endif /* GUCEF_VECTORGFX_CFLATTENEDPATH_H ? */

#ifndef GUCEF_VECTORGFX_CPATHSTROKER_H
#include "gucefVECTORGFX_CPathStroker.h"
#define GUCEF_VECTORGFX_CPATHSTROKER_H
#endif /* GUCEF_VECTORGFX_CPATHSTROKER_H ? */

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


/** How a drawing is fitted to the target it is drawn in */
enum EDrawingFit
{
    DRAWINGFIT_STRETCH = 0 ,    /**< the drawing fills the target, each direction scaled on its own */
    DRAWINGFIT_CONTAIN          /**< the drawing keeps its proportions and is centred in the target */
};
typedef enum EDrawingFit TDrawingFit;

/**
 *  Draws a CDrawing into a pixel map (premultiplied RGBA or BGRA with 8 bit channels), over what is there.
 *
 *  - Parameters given to Render() override the defaults of the drawing. A node whose condition does not hold is skipped.
 *  - Shapes are flattened and stroked in the units of the drawing and then placed by the transform, so a stroke keeps its look under a
 *    scale that differs per direction, and the tolerances hold in pixels. Effects are drawn below the shape they belong to.
 *  - The opacity of a shape applies to its fill and stroke each; the children of a group with an opacity below 1 are drawn as one picture
 *    that is blended with that opacity. A group's clip is a path in the group's own units.
 *  - A 'use' node draws another drawing in a rectangle (with that drawing's own parameters and styles) and a 'scatter' node draws its children at the instances that a seed gives; the opacity
 *    of the instances multiplies into the opacity of every shape (it does not make a picture of each instance).
 *  - One renderer keeps its buffers and is for one thread at a time.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingRenderer
{
    public:

    CDrawingRenderer( void );

    ~CDrawingRenderer();

    /** The transform that places a drawing of the size in a target of the size */
    static CAffine2D FitTransform( Float64 drawingWidth, Float64 drawingHeight, Float64 targetWidth, Float64 targetHeight, TDrawingFit fit );

    /** Draws with 'drawingToTarget' placing the drawing's units in the pixels of the target. False for a target of another format or a drawing that is not valid. */
    bool Render( const CDrawing& drawing, const CDrawingParameters& parameters, IMAGE::CPixelMap& target, const CAffine2D& drawingToTarget,
                 IMAGE::TBlendPolicy policy = IMAGE::BLENDPOLICY_SRGB_NAIVE );

    /** Draws the drawing fitted into the whole target */
    bool RenderFit( const CDrawing& drawing, const CDrawingParameters& parameters, IMAGE::CPixelMap& target, TDrawingFit fit = DRAWINGFIT_CONTAIN,
                    IMAGE::TBlendPolicy policy = IMAGE::BLENDPOLICY_SRGB_NAIVE );

    private:

    CDrawingRenderer( const CDrawingRenderer& src );
    CDrawingRenderer& operator=( const CDrawingRenderer& src );

    bool RenderNodes( const GUCEF::vector< CDrawingNode* >& nodes, const CAffine2D& parent, const CCoverageMask* clip );
    bool RenderNode( const CDrawingNode& node, const CAffine2D& parent, const CCoverageMask* clip );
    bool RenderShape( const CDrawingNode& node, const SDrawingStyleSettings& style, const CAffine2D& transform, Float32 opacity, const CCoverageMask* clip );

    /** What a group, a 'use' node or a scatter node holds, drawn with the transform and the clip that hold for it */
    bool RenderContent( const CDrawingNode& node, const CAffine2D& transform, const CCoverageMask* clip );
    bool RenderUse( const CDrawingNode& node, const CAffine2D& transform, const CCoverageMask* clip );
    bool RenderScatter( const CDrawingNode& node, const CAffine2D& transform, const CCoverageMask* clip );

    private:

    CPathRenderer m_renderer;
    CFlattenedPath m_user;
    CFlattenedPath m_device;
    CFlattenedPath m_strokeUser;
    CFlattenedPath m_strokeDevice;
    CFlattenedPath m_clipPath;
    const CDrawing* m_drawing;
    CDrawingParameters m_parameters;
    IMAGE::CPixelMap* m_target;
    IMAGE::TBlendPolicy m_policy;
    Float32 m_instanceOpacity;      /**< the opacity of the instance of a scatter that is drawn: it multiplies into the opacity of every shape */
    UInt32 m_useDepth;              /**< how many 'use' nodes are open */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGRENDERER_H ? */
