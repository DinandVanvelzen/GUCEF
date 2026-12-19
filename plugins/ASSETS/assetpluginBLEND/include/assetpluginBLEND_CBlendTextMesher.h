/*
 *  assetpluginBLEND: Blender text objects evaluated to meshes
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTMESHER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTMESHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#include "assetpluginBLEND_CBlendPathResolver.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Evaluates a text object (a Blender "Curve" with a string) to a mesh the way Blender lays text out: the outlines of the glyphs
 *  come from the glyph outline registry of gucefVECTORGFX (the font data is the packed file of the VFont, or the file that its
 *  name gives), the layout is the one of the Blender text object and not a general text layout.
 *
 *  Layout: a character advances by its font advance times Curve.spacing (times Curve.wordspace for a space) times (1 + kern / 40)
 *  of its CharInfo; a line break moves down by Curve.linedist ems; the alignment is Curve.spacemode (left, centre, right) per line;
 *  glyph outlines are scaled by Curve.fsize, sheared by Curve.shear and moved by Curve.xof and Curve.yof. Bold and italic characters
 *  use VFont vfontb, vfonti and vfontbi of the Curve. The vertical alignment (Curve.align_y) uses the metrics of the font.
 *
 *  Shape: the filled glyphs (outer contours with their holes, triangulated with GEOMETRY::CTPolygonTriangulator) are the front
 *  (Curve.flag front) and back (back) caps; Curve.ext1 extrudes by that depth to both sides and Curve.ext2 bevels with the half
 *  circle of 2 + bevresol segments, swept along the contours with the miter normals as Blender sweeps its bevel. The built-in font
 *  of Blender has no data in the file and cannot be reproduced: a text object that uses it gives no mesh and is reported.
 *  What is not evaluated is named in the report: text frames (Curve.tb with a width), underline, small caps, text on a curve, a
 *  bevel object or taper object on text.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendTextMesher
{
    public:

    CBlendTextMesher( ASSETCONVERTER::CConversionReport& report, CBlendPathResolver& resolver );

    /** True when the Curve holds a string (a text object's data) */
    static bool IsText( const CBlendStructView& curve );

    /** The mesh of the text; the material index of a submesh is the material slot of its characters. False when nothing was made */
    bool BuildMesh( const CBlendStructView& curve, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh );

    private:

    CBlendTextMesher( const CBlendTextMesher& src );                /**< not implemented */
    CBlendTextMesher& operator=( const CBlendTextMesher& src );     /**< not implemented */

    VECTORGFX::TGlyphOutlineFontPtr LoadFont( const CBlendStructView& vfont, const CORE::CString& name );

    private:

    typedef GUCEF::map< UInt64, VECTORGFX::TGlyphOutlineFontPtr > TFontMap;

    ASSETCONVERTER::CConversionReport& m_report;
    CBlendPathResolver& m_resolver;
    TFontMap m_fonts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTMESHER_H ? */
