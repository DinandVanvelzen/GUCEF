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

#ifndef GUCEF_GUI_CRICHTEXTVIEWPAINTER_H
#define GUCEF_GUI_CRICHTEXTVIEWPAINTER_H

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

class CRichTextView;
class CGUIContext;

/**
 *  How a rich text view looks, as drawing commands: the background, the lines that are on screen as text commands per run
 *  (headings in the title colour, links in the link colour and underlined, a bold run without a font of its own twice a
 *  pixel apart), the selection, the frame of the link in focus, the scroll bar and the frame of the focus. Used by CWidgetPainter
 *  for the widgets of type RichTextView.
 */
class GUCEF_GUI_PUBLIC_CPP CRichTextViewPainter
{
    public:

    typedef CWidgetPainter::TCommandVector TCommandVector;

    /** Adds the commands for the view, drawn in 'area' (the view at the origin) */
    static void Paint( const CRichTextView& view, CGUIContext& context, const CRect& area, TCommandVector& commands );

    private:

    CRichTextViewPainter( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CRICHTEXTVIEWPAINTER_H ? */
