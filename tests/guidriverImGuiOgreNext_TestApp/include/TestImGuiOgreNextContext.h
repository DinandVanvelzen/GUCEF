/*
 *  guidriverImGuiOgreNext_TestApp: Test application for the GUI driver ImGuiOgreNext (guidriverImGuiOgreNext)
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

#ifndef GUIDRIVERIMGUIOGRENEXT_TESTAPP_TESTIMGUIOGRENEXTCONTEXT_H
#define GUIDRIVERIMGUIOGRENEXT_TESTAPP_TESTIMGUIOGRENEXTCONTEXT_H

/**
 *  The tests of the GUI driver ImGuiOgreNext on real windows and render systems: the driver and its refusals, the context as
 *  an overlay of its window in the order of its layer, a scene of every kind of drawing against the software reference
 *  renderer, layers over a 3D workspace with straight alpha blending, a context scaled onto its present rectangle, GUI
 *  effects, a render target of the application shown in a DrawSurface widget without a copy, an application texture shown with
 *  ImGui::Image, and the release of what a context made. Each render system has a Root of its own.
 */
void PerformImGuiOgreNextContextTests( void );

#endif /* GUIDRIVERIMGUIOGRENEXT_TESTAPP_TESTIMGUIOGRENEXTCONTEXT_H ? */
