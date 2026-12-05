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

#ifndef GUCEF_ANIMATION_TESTAPP_TESTHARVESTSUPPORT_H
#define GUCEF_ANIMATION_TESTAPP_TESTHARVESTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestRigSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How CopyTestSkeleton() changes the copy */
struct STestCopyOptions
{
    const TTestRoleMap* renames;            /**< old name to new name, may be NULL */
    const GUCEF::CORE::CString::StringSet* drop;   /**< bones left out with everything below them, may be NULL */
    bool reverseOrder;                      /**< add the children of every bone in reverse order */
    bool genericNames;                      /**< name the bones "Bone_000" in the order of the source (after renames) */
    GUCEF::Float32 scale;                   /**< of the bind positions */
    STestCopyOptions( void );
};

/** A copy of a skeleton with other names, without some bones, in another order of authoring or at another scale */
bool
CopyTestSkeleton( const GUCEF::ANIMATION::CSkeletonDefinition& source, const STestCopyOptions& options, GUCEF::ANIMATION::CSkeletonDefinition& copy, const char* id );

/** A humanoid with its joints in place (AddTestBody), its bones named by their roles; 'bones' receives role to bone */
bool
BuildTestBodySkeleton( GUCEF::ANIMATION::CSkeletonDefinition& skeleton, TTestRoleMap& bones );

/** Renames the bones of a body made by BuildTestBodySkeleton() in the style of the Mixamo rigs ("mixamorig:LeftForeArm") */
void
GetMixamoStyleRenames( const GUCEF::ANIMATION::CSkeletonDefinition& skeleton, const TTestRoleMap& bones, TTestRoleMap& renames );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_TESTAPP_TESTHARVESTSUPPORT_H ? */
