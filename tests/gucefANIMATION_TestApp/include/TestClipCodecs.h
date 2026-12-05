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

#ifndef GUCEF_ANIMATION_TESTAPP_TESTCLIPCODECS_H
#define GUCEF_ANIMATION_TESTAPP_TESTCLIPCODECS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A clip that uses every part of the format: both uniform and keyed tracks of every channel, cubic and authored
 *  curves, chain samples, root motion, events with payloads, markers, chains, tags, provenance, extras and a chunk
 *  that the module does not know
 */
bool
BuildFullClip( GUCEF::ANIMATION::CAnimationClip& clip );

/**
 *  Compares two clips. Rotations may differ by 'angleTolerance' radians and vectors by 'vectorTolerance' per
 *  component, everything else must be equal. 'difference' names what differs.
 */
bool
SameClips( const GUCEF::ANIMATION::CAnimationClip& a          ,
           const GUCEF::ANIMATION::CAnimationClip& b          ,
           GUCEF::Float32 angleTolerance                      ,
           GUCEF::Float32 vectorTolerance                     ,
           GUCEF::CORE::CString& difference                   );

/** Tests the JSON and binary clip codecs and the codec registry */
void
PerformClipCodecTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_TESTAPP_TESTCLIPCODECS_H ? */
