/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_ANIMATION_TESTAPP_TESTPOSEMATH_H
#define GUCEF_ANIMATION_TESTAPP_TESTPOSEMATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the math blocks of poses: swing-twist decomposition and joint limits
 */
void
PerformPoseMathTests( void );

/*-------------------------------------------------------------------------*/

/**
 *  Tests poses, the pose stack, blending, masks, the hierarchy solver and the skinning palette, the allocation-free
 *  hot path and reports their timings
 */
void
PerformPoseTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_TESTAPP_TESTPOSEMATH_H ? */
