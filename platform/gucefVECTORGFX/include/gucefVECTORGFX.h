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

/*
 *      This is the main include header for the gucefVECTORGFX library.
 *      It is part of a framework called GUCEF.
 *      All classes in this library have to do with vector graphics: describing shapes and drawings and rendering them
 *      anti-aliased into pixel maps.
 */

#ifndef GUCEFVECTORGFX_H
#define GUCEFVECTORGFX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus

namespace GUCEF
{
    /**
     *  Namespace for all vector graphics functionality within GUCEF
     */
    namespace VECTORGFX
    {
    }
}

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifdef __cplusplus

#ifndef GUCEF_VECTORGFX_CMODULE_H
#include "gucefVECTORGFX_CModule.h"
#define GUCEF_VECTORGFX_CMODULE_H
#endif /* GUCEF_VECTORGFX_CMODULE_H ? */

#ifndef GUCEF_VECTORGFX_CGFXGLOBAL_H
#include "gucefVECTORGFX_CGfxGlobal.h"
#define GUCEF_VECTORGFX_CGFXGLOBAL_H
#endif /* GUCEF_VECTORGFX_CGFXGLOBAL_H ? */

#ifndef GUCEF_VECTORGFX_SAFFINE2D_H
#include "gucefVECTORGFX_SAffine2D.h"
#define GUCEF_VECTORGFX_SAFFINE2D_H
#endif /* GUCEF_VECTORGFX_SAFFINE2D_H ? */

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_VECTORGFX_PATHBUILDERS_H
#include "gucefVECTORGFX_PathBuilders.h"
#define GUCEF_VECTORGFX_PATHBUILDERS_H
#endif /* GUCEF_VECTORGFX_PATHBUILDERS_H ? */

#ifndef GUCEF_VECTORGFX_CFLATTENEDPATH_H
#include "gucefVECTORGFX_CFlattenedPath.h"
#define GUCEF_VECTORGFX_CFLATTENEDPATH_H
#endif /* GUCEF_VECTORGFX_CFLATTENEDPATH_H ? */

#ifndef GUCEF_VECTORGFX_CPATHFLATTENER_H
#include "gucefVECTORGFX_CPathFlattener.h"
#define GUCEF_VECTORGFX_CPATHFLATTENER_H
#endif /* GUCEF_VECTORGFX_CPATHFLATTENER_H ? */

#ifndef GUCEF_VECTORGFX_CCOVERAGEMASK_H
#include "gucefVECTORGFX_CCoverageMask.h"
#define GUCEF_VECTORGFX_CCOVERAGEMASK_H
#endif /* GUCEF_VECTORGFX_CCOVERAGEMASK_H ? */

#ifndef GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H
#include "gucefVECTORGFX_CCoverageRasterizer.h"
#define GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H
#endif /* GUCEF_VECTORGFX_CCOVERAGERASTERIZER_H ? */

#ifndef GUCEF_VECTORGFX_CGRADIENT_H
#include "gucefVECTORGFX_CGradient.h"
#define GUCEF_VECTORGFX_CGRADIENT_H
#endif /* GUCEF_VECTORGFX_CGRADIENT_H ? */

#ifndef GUCEF_VECTORGFX_CPAINT_H
#include "gucefVECTORGFX_CPaint.h"
#define GUCEF_VECTORGFX_CPAINT_H
#endif /* GUCEF_VECTORGFX_CPAINT_H ? */

#ifndef GUCEF_VECTORGFX_CSTROKESTYLE_H
#include "gucefVECTORGFX_CStrokeStyle.h"
#define GUCEF_VECTORGFX_CSTROKESTYLE_H
#endif /* GUCEF_VECTORGFX_CSTROKESTYLE_H ? */

#ifndef GUCEF_VECTORGFX_CPATHSTROKER_H
#include "gucefVECTORGFX_CPathStroker.h"
#define GUCEF_VECTORGFX_CPATHSTROKER_H
#endif /* GUCEF_VECTORGFX_CPATHSTROKER_H ? */

#ifndef GUCEF_VECTORGFX_CSVGPATHDATA_H
#include "gucefVECTORGFX_CSvgPathData.h"
#define GUCEF_VECTORGFX_CSVGPATHDATA_H
#endif /* GUCEF_VECTORGFX_CSVGPATHDATA_H ? */

#ifndef GUCEF_VECTORGFX_CPATHRENDERER_H
#include "gucefVECTORGFX_CPathRenderer.h"
#define GUCEF_VECTORGFX_CPATHRENDERER_H
#endif /* GUCEF_VECTORGFX_CPATHRENDERER_H ? */

#ifndef GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H
#include "gucefVECTORGFX_SGlyphFontMetrics.h"
#define GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H
#endif /* GUCEF_VECTORGFX_SGLYPHFONTMETRICS_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEEXTRACTOR_H
#include "gucefVECTORGFX_CGlyphOutlineExtractor.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEEXTRACTOR_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEEXTRACTOR_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#include "gucefVECTORGFX_STextLayoutOptions.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#include "gucefVECTORGFX_STextLayoutResult.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H ? */

#ifndef GUCEF_VECTORGFX_CTEXTLAYOUT_H
#include "gucefVECTORGFX_CTextLayout.h"
#define GUCEF_VECTORGFX_CTEXTLAYOUT_H
#endif /* GUCEF_VECTORGFX_CTEXTLAYOUT_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H
#include "gucefVECTORGFX_SDrawingTextSpec.h"
#define GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H
#endif /* GUCEF_VECTORGFX_SDRAWINGTEXTSPEC_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGCONDITION_H
#include "gucefVECTORGFX_CDrawingCondition.h"
#define GUCEF_VECTORGFX_CDRAWINGCONDITION_H
#endif /* GUCEF_VECTORGFX_CDRAWINGCONDITION_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPAINT_H
#include "gucefVECTORGFX_CDrawingPaint.h"
#define GUCEF_VECTORGFX_CDRAWINGPAINT_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPAINT_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGEFFECT_H
#include "gucefVECTORGFX_CDrawingEffect.h"
#define GUCEF_VECTORGFX_CDRAWINGEFFECT_H
#endif /* GUCEF_VECTORGFX_CDRAWINGEFFECT_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H
#include "gucefVECTORGFX_SDrawingStyleSettings.h"
#define GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H
#endif /* GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGSTYLEOVERRIDE_H
#include "gucefVECTORGFX_SDrawingStyleOverride.h"
#define GUCEF_VECTORGFX_SDRAWINGSTYLEOVERRIDE_H
#endif /* GUCEF_VECTORGFX_SDRAWINGSTYLEOVERRIDE_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#include "gucefVECTORGFX_SDrawingParameterRule.h"
#define GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#endif /* GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGSTYLE_H
#include "gucefVECTORGFX_CDrawingStyle.h"
#define GUCEF_VECTORGFX_CDRAWINGSTYLE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGSTYLE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGNODE_H
#include "gucefVECTORGFX_CDrawingNode.h"
#define GUCEF_VECTORGFX_CDRAWINGNODE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGNODE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGRENDERER_H
#include "gucefVECTORGFX_CDrawingRenderer.h"
#define GUCEF_VECTORGFX_CDRAWINGRENDERER_H
#endif /* GUCEF_VECTORGFX_CDRAWINGRENDERER_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGLOADER_H
#include "gucefVECTORGFX_CDrawingLoader.h"
#define GUCEF_VECTORGFX_CDRAWINGLOADER_H
#endif /* GUCEF_VECTORGFX_CDRAWINGLOADER_H ? */

#ifndef GUCEF_VECTORGFX_CTESSELLATEDMESH_H
#include "gucefVECTORGFX_CTessellatedMesh.h"
#define GUCEF_VECTORGFX_CTESSELLATEDMESH_H
#endif /* GUCEF_VECTORGFX_CTESSELLATEDMESH_H ? */

#ifndef GUCEF_VECTORGFX_CMESHTESSELLATOR_H
#include "gucefVECTORGFX_CMeshTessellator.h"
#define GUCEF_VECTORGFX_CMESHTESSELLATOR_H
#endif /* GUCEF_VECTORGFX_CMESHTESSELLATOR_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H
#include "gucefVECTORGFX_CDrawingMeshCache.h"
#define GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H ? */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEFVECTORGFX_H ? */
