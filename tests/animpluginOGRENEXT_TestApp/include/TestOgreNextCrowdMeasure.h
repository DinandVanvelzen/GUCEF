/*
 *  animpluginOGRENEXT_TestApp: tests of the GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDMEASURE_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDMEASURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Measures 500, 2000 and 4000 characters of 30 kinds that walk, as items with skeletons and as COgreNextCrowd: the times of the processor and the graphics card and the draws of a frame of
 *  2560 x 1440. A long running performance test: the numbers belong to a machine that does nothing else. The times of the graphics card need OpenGL on Linux
 */
void
PerformOgreNextCrowdMeasurements( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDMEASURE_H ? */
