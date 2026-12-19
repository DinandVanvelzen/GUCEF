/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#ifndef GUIDRIVEROGRENEXT_SOGRENEXTX11WINDOWHANDLES_H
#define GUIDRIVEROGRENEXT_SOGRENEXTX11WINDOWHANDLES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A struct because of its memory layout: the Vulkan window of OgreNext reads an X11 window that it does not make from
 *  the address of a record of a Display pointer followed by an X11 window id (the parameter "SDL2x11"). The id is an
 *  unsigned long on every platform that has X11, the type of ::Window; the X11 headers are not needed to hold it.
 *  The record has to stay alive until the window is made.
 */
struct SOgreNextX11WindowHandles
{
    void* display;              /**< the Display* of the platform window */
    unsigned long window;       /**< the X11 window id of the platform window */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVEROGRENEXT_SOGRENEXTX11WINDOWHANDLES_H ? */
