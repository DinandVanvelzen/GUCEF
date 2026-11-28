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

#ifndef GUCEF_GUI_CCAROUSELPAINTER_H
#define GUCEF_GUI_CCAROUSELPAINTER_H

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

class CCarousel;
class CGUIContext;

/**
 *  How a carousel looks, as drawing commands: the background, the arrows (dimmed where they cannot go on), the dots (the one
 *  of the active slide in its own colour) and the frame of the focus. The slides are widgets below the carousel and draw
 *  themselves. Used by CWidgetPainter for the widgets of type Carousel.
 */
class GUCEF_GUI_PUBLIC_CPP CCarouselPainter
{
    public:

    typedef CWidgetPainter::TCommandVector TCommandVector;

    /** Adds the commands for the carousel, drawn in 'area' (the carousel at the origin) */
    static void Paint( const CCarousel& carousel, CGUIContext& context, const CRect& area, TCommandVector& commands );

    private:

    CCarouselPainter( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CCAROUSELPAINTER_H ? */
