/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#ifndef GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTMESH_H
#define GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"
#include "OgreMesh2.h"

#include "OgreNextTest_CEnvironment.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/** The number of cells along each side of the grid of the meshes that the cases make: a mesh has (n+1)^2 vertices and 6 n^2 indices */
size_t
GetGridMeshCells( void );

/**
 *  A flat grid in the XZ plane with positions, normals and one set of UVs, as a v1 mesh made in code with one submesh.
 *  It needs the Root and the render system of the start-up cases
 */
Ogre::v1::MeshPtr
MakeGridMesh( const Ogre::String& name, const Ogre::String& group );

/** The number of submeshes, vertices and indices of the first vertex array object of the first submesh of a v2 mesh */
bool
GetMeshCounts( const Ogre::MeshPtr& mesh, GUCEF::UInt32& subMeshCount, size_t& vertexCount, size_t& indexCount );

/**
 *  T6: a v1 mesh made in code is imported into v2, exported with the v2 MeshSerializer to memory and imported into a
 *  new mesh. Submeshes, vertices, indices, the vertex declaration, the bounds, the LOD levels and the vertex data
 *  are the same on both sides. Run after the start-up cases.
 */
void
PerformMeshTests( CEnvironment& env );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTMESH_H ? */
