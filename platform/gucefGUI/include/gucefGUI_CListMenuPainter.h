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

#ifndef GUCEF_GUI_CLISTMENUPAINTER_H
#define GUCEF_GUI_CLISTMENUPAINTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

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

class CListMenu;
class CGUIContext;

/**
 *  How a list menu looks, as drawing commands: the panel or the sheet with its handle, the title, the back row, and the
 *  rows with their icon, label, key text or hint, check mark, sub-menu arrow, the reason of a disabled row, the warning
 *  frame of a consequential row and the hold progress. The skins of the ListPanelSkin, ListSheetSkin and ListRowSkin
 *  properties draw the panel and the rows where the theme sets them, else plain boxes. Used by CWidgetPainter for the
 *  widgets of type ListMenu.
 */
class GUCEF_GUI_PUBLIC_CPP CListMenuPainter
{
    public:

    typedef CWidgetPainter::TCommandVector TCommandVector;

    /** Adds the commands for the menu, drawn in 'area' (the menu at the origin) */
    static void Paint( const CListMenu& menu, CGUIContext& context, const CRect& area, TCommandVector& commands );

    private:

    CListMenuPainter( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CLISTMENUPAINTER_H ? */
