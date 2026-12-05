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

#ifndef GUCEF_GUI_CISKIN_H
#define GUCEF_GUI_CISKIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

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

class CGUIContext;

/**
 *  A named look of a widget or of a part of it (its box, the thumb of a slider, a tab ...) that the painters draw in place of their
 *  plain look. A skin paints into the commands of the widget, in the coordinates of the widget, and reads the state of the widget
 *  (hovered, pressed, focused, disabled, checked) itself.
 *
 *  There are two kinds that are configured differently and can be mixed in one widget tree and one frame:
 *  - vector (CVectorSkin): a drawing that stays vector at every layer, made into a mesh at the real pixel size by the driver
 *  - image (CImageSkin): pictures per state, drawn in nine parts
 *
 *  Skins are registered with the context (CGUIContext::RegisterSkin()) or defined by 'Skin' nodes of the theme, and the Skin
 *  properties of the widgets (Skin, TitleBarSkin, TrackSkin ...) name them, so a theme style chooses the kind per type, state, class and part.
 */
class GUCEF_GUI_PUBLIC_CPP CISkin
{
    public:

    CISkin( void );

    virtual ~CISkin();

    /** "vector" or "image" */
    virtual const CString& GetKind( void ) const = 0;

    /**
     *  Adds the commands of the skin for 'widget' in 'area' (in coordinates of the widget), in the state of the widget. False when the skin
     *  cannot draw (a picture or a drawing that is not registered): nothing was added and the painter draws its plain look
     */
    bool Paint( const CWidget& widget, CGUIContext& context, const CRect& area, CDrawSurface::TCommandVector& commands ) const;

    /**
     *  As Paint() for a state that is not that of the widget: the part of a widget that has a state of its own (the row of a list that is
     *  selected or under the pointer, the active tab). 'state' holds CWidget::STATE_* flags
     */
    virtual bool PaintInState( const CWidget& widget, CGUIContext& context, const CRect& area, CDrawSurface::TCommandVector& commands, UInt32 state ) const = 0;

    /** The name of the state given by STATE_* flags: normal, hover, pressed or disabled */
    static const char* GetStateName( UInt32 state );
};

typedef CORE::CTSharedPtr< CISkin, MT::CNoLock >  TSkinNoLockPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CISKIN_H ? */
