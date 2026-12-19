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

#ifndef GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTATTACHMENTDATA_H
#define GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTATTACHMENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "Ogre.h"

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
 *  The synthetic data of the cloth, hair and node property tests, made for the cooked test creature (see TestOgreAnimSupport.h): a sheet of
 *  cloth on its bone Hip and a groom on its bones Head and Tail1.
 */
static const GUCEF::UInt32 SheetSide = 3;
static const GUCEF::Float32 SheetSpacing = 0.5f;
static const GUCEF::Float32 SheetHeight = 1.2f;

/** The skeleton of the cooked creature as a definition; NULL when it cannot be imported */
GUCEF::ANIMATION::TSkeletonDefinitionPtr
ImportSkeleton( Ogre::Skeleton& skeleton );

/**
 *  A horizontal sheet of 3 by 3 vertices at 0.5 m in the plane y = 1.2 (vertex j * 3 + i at ( 0.5 i, 1.2, 0.5 j )), all skinned to the bone "Hip" of
 *  the creature, made for the mesh 'renderMesh'. Row 0 is pinned (maximum distance 0), the other vertices hang from it on tethers. One sphere
 *  collider in the frame of the bone, 0.2 m below the hip and below the middle of the sheet with a radius that reaches 0.05 m above the sheet.
 *  Every render vertex is the simulation vertex of the same index.
 */
GUCEF::ANIMATION::CClothDefinition::SContent
MakeSheet( const char* renderMesh );

/**
 *  The mesh of the sheet with the vertex layout of GUCEF_Skinning (one influence: the handle 'hipHandle' with weight 1) on the creature skeleton when
 *  'skinned', with readable buffers; 'shared' puts the vertices in the shared vertex data of the mesh
 */
Ogre::MeshPtr
MakeSheetMesh( const char* name, const GUCEF::ANIMATION::CClothDefinition::SContent& sheet, GUCEF::UInt16 hipHandle, bool skinned, bool shared );

/**
 *  The mesh of the sheet in the vertex layout of Ogre: the blend indices are 4 bytes that index the blendIndexToBoneIndexMap ( entry 0 is 'hipHandle' ),
 *  positions and normals are in one buffer and the blend data in a second, on the creature skeleton. When not 'readable' the buffer of the positions
 *  refuses readData(), as a write only buffer without shadow buffer does on a render system that cannot read it back. The triangles are divided over
 *  'subMeshCount' submeshes; 'shared' puts the vertices in the shared vertex data of the mesh, with the map of the mesh, so all submeshes use them.
 */
Ogre::MeshPtr
MakeOgreLayoutSheetMesh( const char* name, const GUCEF::ANIMATION::CClothDefinition::SContent& sheet, GUCEF::UInt16 hipHandle, bool readable, bool shared, GUCEF::UInt32 subMeshCount );

/**
 *  A groom bound to the mesh 'mesh' with the joints Head (0) and Tail1 (1). Group "front": 6 strands of 4 points, point i of strand s at ( 0.1 s, 1 + 0.1 i, 0 ),
 *  strand 2 is a guide, all on Head. Group "back": 2 strands of 3 points at z = 0.5, on Head 0.25 and Tail1 0.75. Levels: 0 keeps all, 1 keeps 0.6 of the
 *  strands and 0.5 of the points at twice the thickness, 2 is hidden.
 */
GUCEF::ANIMATION::CHairStrandsDefinition::SContent
MakeBoundGroom( const GUCEF::CORE::CString& mesh );

/** A groom that is not bound, 1 strand of 3 points, on the node 'nodeName' */
GUCEF::ANIMATION::CHairStrandsDefinition::SContent
MakeLooseGroom( const char* nodeName );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTATTACHMENTDATA_H ? */
