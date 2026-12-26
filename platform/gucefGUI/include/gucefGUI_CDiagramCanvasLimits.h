/*
 *  gucefGUI: the limits of a diagram canvas on a platform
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

#ifndef GUCEF_GUI_CDIAGRAMCANVASLIMITS_H
#define GUCEF_GUI_CDIAGRAMCANVASLIMITS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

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

/** Values that depend on the platform the program is built for. Behaviour and files never do. */
class GUCEF_GUI_PUBLIC_CPP CDiagramCanvasLimits
{
    public:

    /** The memory for the kept meshes of a context that shows a diagram, in bytes */
    static UInt32 GetMeshCacheSize( void );

    /** How many steps of the wheel double the zoom; a divisor of CSceneViewport::StepsPerDoubling */
    static UInt32 GetZoomStepsPerDoubling( void );

    /** Elements beyond this number are plain rectangles until one of the next frames */
    static UInt32 GetMaxNewMeshesPerFrame( void );

    /** The drawings that are kept registered with the context */
    static UInt32 GetMaxDrawings( void );

    private:

    CDiagramCanvasLimits( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CDIAGRAMCANVASLIMITS_H ? */
