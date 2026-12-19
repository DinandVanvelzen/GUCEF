/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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


#ifndef GUCEF_GUI_CSCALEDCANVAS_H
#define GUCEF_GUI_CSCALEDCANVAS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CPANEL_H
#include "gucefGUI_CPanel.h"
#define GUCEF_GUI_CPANEL_H
#endif /* GUCEF_GUI_CPANEL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A panel that multiplies the pixel lengths of everything below it (positions, sizes, padding, spacing, slot padding, the size of
 *  fonts that have a FontSize) by a factor that follows its own size, so a layout made for one resolution fits any other. The
 *  parts of a position or size that are relative to the parent are not scaled, only the pixels.
 *
 *  Properties:
 *  - ReferenceSize "w,h": the size the layout was made for (default 1920,1080).
 *  - ScaleMode: Constant (the factor is ScaleFactor), ScreenMatch (the factor is 2^( lerp( log2( width / w ), log2( height / h ), Match ) ):
 *    Match 0 follows the width, 1 the height), ScreenExpand (the smaller of the two ratios: everything fits), ScreenShrink (the larger
 *    of the two ratios: the screen is filled), DpiCurve (the factor is read from DpiCurve at the shortest side of the canvas).
 *  - Match: the weight of the height in ScreenMatch, 0 to 1.
 *  - ScaleFactor: the factor of Constant.
 *  - DpiCurve: lines "side:factor" with the side in pixels, sorted by the side; the factor is interpolated linearly between the
 *    lines and held at the first and last line.
 *
 *  The factor is made from the rectangle the canvas has after the layout placed it; the context calls UpdateScale() before it places
 *  the children, and CGUIContext::GetLayoutScale() gives the product of the factors of the canvases and scale boxes above a widget.
 */
class GUCEF_GUI_PUBLIC_CPP CScaledCanvas : public CPanel
{
    public:

    CScaledCanvas( void );

    CScaledCanvas( const CString& widgetTypeName );

    virtual ~CScaledCanvas();

    /** Makes the factor of the canvas from its rectangle and its properties */
    void UpdateScale( void );

    /** The factor as of the last UpdateScale() */
    Float32 GetScale( void ) const;

    /**
     *  The factor for a canvas of 'width' x 'height' pixels. 'mode' is one of the ScaleMode words, 'referenceSize' is "w,h", 'curve'
     *  the lines of DpiCurve. A reference size that has a side of 0 or less, or a canvas of no area, give 1.
     */
    static Float32 ComputeScale( const CString& mode, Int32 width, Int32 height, const CString& referenceSize, Float32 match, Float32 scaleFactor, const CString::StringVector& curve );

    virtual bool GetContentScale( Float32& scaleX, Float32& scaleY ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "ScaledCanvas"; }

    static CWidget* Create( void );

    private:

    CScaledCanvas( const CScaledCanvas& src );
    CScaledCanvas& operator=( const CScaledCanvas& src );

    private:

    Float32 m_scale;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSCALEDCANVAS_H ? */
