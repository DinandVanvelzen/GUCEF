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

#ifndef GUCEF_GUI_CVECTORSKIN_H
#define GUCEF_GUI_CVECTORSKIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CISKIN_H
#include "gucefGUI_CISkin.h"
#define GUCEF_GUI_CISKIN_H
#endif /* GUCEF_GUI_CISKIN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A skin that is a vector drawing (registered with CGUIContext::RegisterVectorDrawing()). The widget is never turned into a picture: the
 *  skin adds one vector command, and each driver draws the mesh the context makes of the drawing at the real pixel size of the widget.
 *
 *  The drawing reads these parameters, set by the skin: state (normal, hover, pressed, disabled), focus (0 or 1), checked (0 or 1),
 *  width and height (the logical size of the area). A drawing in the units of logical pixels, with its shapes placed from width and
 *  height, keeps true geometry (corner radius, border width) at any size. Extra parameters of the skin (colours ...) come after those.
 */
class GUCEF_GUI_PUBLIC_CPP CVectorSkin : public CISkin
{
    public:

    CVectorSkin( void );

    CVectorSkin( const CString& drawing, CDrawSurface::EVectorFit fit = CDrawSurface::VECTORFIT_UNITS, const CString& parameters = CString::Empty );

    virtual ~CVectorSkin();

    void SetDrawing( const CString& drawing );

    const CString& GetDrawing( void ) const;

    void SetFit( CDrawSurface::EVectorFit fit );

    CDrawSurface::EVectorFit GetFit( void ) const;

    /** Parameters of the skin, 'name=value' pairs joined with ';' */
    void SetParameters( const CString& parameters );

    const CString& GetParameters( void ) const;

    virtual const CString& GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PaintInState( const CWidget& widget, CGUIContext& context, const CRect& area, CDrawSurface::TCommandVector& commands, UInt32 state ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CString m_drawing;
    CDrawSurface::EVectorFit m_fit;
    CString m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CVECTORSKIN_H ? */
