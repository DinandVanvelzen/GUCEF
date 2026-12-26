/*
 *  gucefGUI: draws a board with the commands of a draw surface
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

#ifndef GUCEF_GUI_CDIAGRAMCANVASPAINTER_H
#define GUCEF_GUI_CDIAGRAMCANVASPAINTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

namespace GUCEF { namespace VECTORGFX { class CBoardController; class CBoardDrawingOptions; } }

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

class CDiagramDrawingCache;
class CDrawSurface;

/*-------------------------------------------------------------------------*/

/** Draws a board with the commands of a draw surface */
class GUCEF_GUI_PUBLIC_CPP CDiagramCanvasPainter
{
    public:

    /**
     *  The board, its grid and the visible elements: frames, connectors, nodes and shapes, then order arrows and labels. The number of
     *  elements that are plain rectangles, as this frame may make no more meshes
     */
    static UInt32 Paint( VECTORGFX::CBoardController& board, CDiagramDrawingCache& drawings, const CRect& area, const VECTORGFX::CBoardDrawingOptions& options, bool showGrid, CDrawSurface& surface );

    /** Selection, handles, badges, live states, marks and the preview of the running gesture. The time is that of CBoardElementState::activityTimeInMs */
    static void PaintOverlay( VECTORGFX::CBoardController& board, CDiagramDrawingCache& drawings, const CRect& area, const VECTORGFX::CBoardDrawingOptions& options, UInt64 timeInMs, CDrawSurface& surface );

    private:

    CDiagramCanvasPainter( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CDIAGRAMCANVASPAINTER_H ? */
