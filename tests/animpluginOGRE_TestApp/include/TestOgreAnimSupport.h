/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTOGREANIMSUPPORT_H
#define GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTOGREANIMSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "Ogre.h"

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
 *  The test creature: a rig of five bones cooked by the real Ogre cooker from a glTF intermediate.
 *
 *      Hip     (0, 1, 0)       root
 *      Spine   (0, 0.5, 0)     child of Hip
 *      Head    (0, 0.5, 0)     child of Spine
 *      Tail1   (0, 0, -0.3)    child of Hip
 *      Tail2   (0, 0, -0.4)    child of Tail1
 *
 *  Its mesh "TailMesh" is a quad from z = -0.3 to z = -0.7 at y = 1, every vertex fully on Tail1. The clip "Sway"
 *  (2 s) moves Hip ( 0, 1, 0 ) -> ( 0, 1.2, 0.3 ) -> ( 0, 1, 0.6 ) at 0, 1, 2 s, turns Tail1 about +X by 0, 40, 0
 *  degrees at 0, 1, 2 s and scales Head from 1 to 2 over 0 to 2 s.
 */
static const GUCEF::UInt32 TestBoneCount = 5;
extern const char* const TestBoneNames[ TestBoneCount ];
extern const GUCEF::Int32 TestBoneParents[ TestBoneCount ];
extern const GUCEF::Float32 TestBoneLocals[ TestBoneCount ][ 3 ];

/** The resource group of the cooked creature, and the paths of its files in it */
extern const char* const CreatureGroup;
extern const char* const CreatureSkeletonName;
extern const char* const CreatureMeshName;
extern const char* const CreatureClipName;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Ogre without a render system, its VFS archive and DotScene plugins and the cooker with the plugins it uses, and the work folder in the VFS */
bool SetUpCookingOgre( void );

/** Undoes SetUpCookingOgre(), the work folder stays */
void TearDownCookingOgre( void );

/** Why nothing is rendered here, empty when it is: a display server or GUCEF_TEST_RENDER_GPU=0 */
GUCEF::CORE::CString GetNoRenderReason( void );

/** Ogre with the OpenGL 3+ render system, a hidden window, the VFS archive plugin and the shader generator */
bool SetUpRenderingOgre( void );

void TearDownRenderingOgre( void );

/** Unmounts the work folder */
void TearDownWork( void );

/** Cooks the test creature with the Ogre cooker into the work folder; true when its skeleton and mesh are there */
bool CookTestCreature( void );

/** The VFS folder of the cooked creature, the root of CreatureGroup */
GUCEF::CORE::CString GetCreatureFolder( void );

/** A resource group of an Ogre archive on a VFS folder */
bool UseOgreGroup( const Ogre::String& group, const GUCEF::CORE::CString& vfsFolder, bool initialise );

void DropOgreGroup( const Ogre::String& group );

/** The local transform of a bone of the test creature in the clip "Sway" at a time, as the source defines it */
GUCEF::MATH::TFloat32Transform3D SampleSourceClip( GUCEF::UInt32 bone, GUCEF::Float32 time );

bool NearVector( const GUCEF::MATH::TFloat32Vector3D& a, const GUCEF::MATH::TFloat32Vector3D& b, GUCEF::Float32 tolerance );

/** The same rotation (either sign) within a tolerance per component */
bool NearRotation( const GUCEF::MATH::TFloat32Quaternion& a, const GUCEF::MATH::TFloat32Quaternion& b, GUCEF::Float32 tolerance );

bool NearTransform( const GUCEF::MATH::TFloat32Transform3D& a, const GUCEF::MATH::TFloat32Transform3D& b, GUCEF::Float32 tolerance );

/** Shares an object made here as immutable */
template < typename T >
GUCEF::CORE::CTSharedPtr< const T, GUCEF::MT::CMutex >
ShareConst( T* object )
{
    return GUCEF::CORE::CTSharedPtr< const T, GUCEF::MT::CMutex >( GUCEF::CORE::CTSharedPtr< T, GUCEF::MT::CMutex >( object ) );
}

/** Writes RGBA pixels as an opaque PNG in the working directory; the full path in 'path' */
bool SaveRgbaPng( const GUCEF::CORE::CString& filename, GUCEF::UInt32 width, GUCEF::UInt32 height, const GUCEF::UInt8* rgba, GUCEF::CORE::CString& path );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTOGREANIMSUPPORT_H ? */
