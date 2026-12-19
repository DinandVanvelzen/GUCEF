/*
 *  guidriverOgreNext_TestApp: Test application for the window backend OgreNext (guidriverOgreNext)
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

#ifndef GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTGUIEFFECTS_H
#define GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTGUIEFFECTS_H

/**
 *  The tests of the GPU effects of the backend OgreNext (COgreNextGuiEffects) on real windows and render systems: the
 *  program source per shading language, a gradient with a uniform and an opacity, a 2D texture, a cube texture, levels
 *  that are made and levels that are given, a matrix and an array uniform, effects and textures that cannot be made,
 *  more quads than the quad buffer holds, and the programs and pipeline state objects that go when the context lets go
 *  of an effect. The pictures are read back from the window and compared pixel by pixel.
 *
 *  The cases run inside the window systems of the window context tests, with the Root of one render system.
 *
 *  @param rendererName     "OpenGL" or "Vulkan"
 *  @param label            the label of the window system, for the names of the test cases
 *  @param ready            whether the window systems are set up; the cases are skipped otherwise
 *  @param reason           why the window systems are not set up
 *  @param offscreen        windows without a platform window
 */
void PerformOgreNextGuiEffectsCases( const char* rendererName, const char* label, bool ready, const char* reason, bool offscreen );

/** The cases that need no window: the shading languages that have effects and the source made for them */
void PerformOgreNextGuiEffectsSourceTests( void );

#endif /* GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTGUIEFFECTS_H ? */
