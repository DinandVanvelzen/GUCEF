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

#ifndef GUCEF_GUI_CIMAGESKIN_H
#define GUCEF_GUI_CIMAGESKIN_H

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
 *  A skin that is made of pictures (registered images or parts of an atlas): one picture per state of the widget, drawn in nine parts
 *  when the skin has insets, so one picture fits any size. States without a picture of their own use the normal one; the focus picture
 *  is drawn instead of the state picture while the widget has the focus and the skin has one.
 */
class GUCEF_GUI_PUBLIC_CPP CImageSkin : public CISkin
{
    public:

    CImageSkin( void );

    virtual ~CImageSkin();

    void SetNormalImage( const CString& image );
    void SetHoverImage( const CString& image );
    void SetPressedImage( const CString& image );
    void SetDisabledImage( const CString& image );
    void SetFocusImage( const CString& image );

    /** The picture of a checked widget (a check box, a toggle) in its normal state */
    void SetCheckedImage( const CString& image );

    /** The width of the left part, the height of the top part, the width of the right part and the height of the bottom part of the pictures, in logical pixels of the picture */
    void SetInsets( const CRect& insets );

    const CRect& GetInsets( void ) const;

    /** The picture that the skin draws for a state (STATE_* flags); empty when the skin has none */
    const CString& GetImageFor( UInt32 state ) const;

    virtual const CString& GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool PaintInState( const CWidget& widget, CGUIContext& context, const CRect& area, CDrawSurface::TCommandVector& commands, UInt32 state ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CString m_normal;
    CString m_hover;
    CString m_pressed;
    CString m_disabled;
    CString m_focus;
    CString m_checked;
    CRect m_insets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CIMAGESKIN_H ? */
