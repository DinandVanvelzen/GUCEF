/*
 *  pluginglueOGRENEXT_TestApp: tests of the look of a scene: exposure, tone mapping, bloom and volumes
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTSCENELOOK_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTSCENELOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The look of a scene (COgreNextSceneLook) on OpenGL and Vulkan: the picture against the grading of the CPU, the metered exposure against
 *  MATERIAL::CExposureMath, what makes the workspace again, the volumes and what is drawn behind the tone mapping.
 */
void PerformOgreNextSceneLookTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTSCENELOOK_H ? */
