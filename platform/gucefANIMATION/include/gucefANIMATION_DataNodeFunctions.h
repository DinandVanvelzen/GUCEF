/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  Small readers and writers of the DataNode forms that the rig definitions share. The forms survive the JSON data
 *  store codec: lists are array nodes with one value per child, string maps are object nodes with one attribute per key.
 */

/** Replaces the child 'name' of 'node' with an array of the numbers */
GUCEF_ANIMATION_PUBLIC_CPP bool
WriteFloat32ArrayMember( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count );

/** False unless 'arrayNode' holds exactly 'count' finite numbers; 'values' is unchanged on failure */
GUCEF_ANIMATION_PUBLIC_CPP bool
ReadFloat32Array( const CORE::CDataNode& arrayNode, Float32* values, UInt32 count );

/** Writes the array member 'name' of strings; nothing is written for an empty list */
GUCEF_ANIMATION_PUBLIC_CPP bool
WriteStringListMember( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values );

/** The strings of the member 'name'; empty when there is none */
GUCEF_ANIMATION_PUBLIC_CPP void
ReadStringListMember( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& values );

/** The string member 'name', empty when there is none */
GUCEF_ANIMATION_PUBLIC_CPP CORE::CString
ReadStringMember( const CORE::CDataNode& node, const char* name );

/** Writes the member 'name' as an object with one attribute per pair; nothing is written for an empty map */
GUCEF_ANIMATION_PUBLIC_CPP bool
WriteStringMapMember( CORE::CDataNode& node, const char* name, const CORE::CString::StringMap& values );

/** The pairs of the object member 'name'; empty when there is none */
GUCEF_ANIMATION_PUBLIC_CPP void
ReadStringMapMember( const CORE::CDataNode& node, const char* name, CORE::CString::StringMap& values );

/** Writes the member 'name' as an object with one string array per key; nothing is written for an empty map */
GUCEF_ANIMATION_PUBLIC_CPP bool
WriteStringListMapMember( CORE::CDataNode& node, const char* name, const GUCEF::map< CORE::CString, CORE::CString::StringVector >& values );

/** The lists of the object member 'name'; empty when there is none. A member that is one text gives a list of one */
GUCEF_ANIMATION_PUBLIC_CPP void
ReadStringListMapMember( const CORE::CDataNode& node, const char* name, GUCEF::map< CORE::CString, CORE::CString::StringVector >& values );

/**
 *  Reads the members position, rotation and scale of a transform that are present; a missing member is the identity's.
 *  False, leaving 'transform' unchanged, when a member that is present is invalid.
 */
GUCEF_ANIMATION_PUBLIC_CPP bool
ReadTransformTolerant( const CORE::CDataNode& node, MATH::TFloat32Transform3D& transform );

/** Whether the node is a document of the format in a version from 1 to 'highestVersion'; logs the reason if not */
GUCEF_ANIMATION_PUBLIC_CPP bool
CheckDocumentFormat( const CORE::CDataNode& node, const char* format, UInt32 highestVersion );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */
