/*
 *  guidriverRmlUIOgreNext_TestApp: Test application for the GUI driver RmlUiOgreNext (guidriverRmlUIOgreNext)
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

#ifndef GUIDRIVERRMLUIOGRENEXT_TESTAPP_TESTRMLUIOGRENEXTRENDERINTERFACE_H
#define GUIDRIVERRMLUIOGRENEXT_TESTAPP_TESTRMLUIOGRENEXTRENDERINTERFACE_H

/**
 *  The tests of the render interface of RmlUi on OgreNext (CRmlUIOgreNextRenderInterface) on real windows and render systems:
 *  compiled geometry, premultiplied blending, the scissor region and its mapping to the target, the transform, the clip mask
 *  (set, inverse, intersect), textures made from pixels, updated in a region, shown from the application and read through
 *  the GucefVFS archive and the image codecs, geometry and textures made while drawing, and a second frame that makes nothing
 *  new. The pictures are read back from the window and compared pixel by pixel. Each render system has a Root of its own.
 */
void PerformRmlUiOgreNextRenderInterfaceTests( void );

#endif /* GUIDRIVERRMLUIOGRENEXT_TESTAPP_TESTRMLUIOGRENEXTRENDERINTERFACE_H ? */
