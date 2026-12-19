/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMSUPPORT_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The test rig: five bones, made in memory as an Ogre 1.x skeleton of OgreNext.
 *
 *      Hip     (0, 1, 0)       root
 *      Spine   (0, 0.5, 0)     child of Hip
 *      Head    (0, 0.5, 0)     child of Spine
 *      Tail1   (0, 0, -0.3)    child of Hip
 *      Tail2   (0, 0, -0.4)    child of Tail1
 */
static const GUCEF::UInt32 TestBoneCount = 5;
extern const char* const TestBoneNames[ TestBoneCount ];
extern const GUCEF::Int32 TestBoneParents[ TestBoneCount ];
extern const GUCEF::Float32 TestBoneLocals[ TestBoneCount ][ 3 ];

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The directory the tests make their files in, below the working directory of the test application */
GUCEF::CORE::CString
GetTestWorkDir( void );

/** Removes the work directory with everything in it */
void
RemoveTestWorkDir( void );

/** Whether the definition has the bones, parents, bind locals and inverse binds of the test rig */
bool
MatchesTestRig( const GUCEF::ANIMATION::CSkeletonDefinition& definition );

bool
NearVector( const GUCEF::MATH::TFloat32Vector3D& a, const GUCEF::MATH::TFloat32Vector3D& b, GUCEF::Float32 tolerance );

/** The same rotation (either sign) within a tolerance per component */
bool
NearRotation( const GUCEF::MATH::TFloat32Quaternion& a, const GUCEF::MATH::TFloat32Quaternion& b, GUCEF::Float32 tolerance );

bool
NearTransform( const GUCEF::MATH::TFloat32Transform3D& a, const GUCEF::MATH::TFloat32Transform3D& b, GUCEF::Float32 tolerance );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMSUPPORT_H ? */
