/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_TESTAPP_TESTOGRENEXTREADMESH_H
#define GUCEF_ASSETCOOKER_OGRENEXT_TESTAPP_TESTOGRENEXTREADMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreSubMesh2.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A v2 mesh file of the VFS, read by OgreNext into a mesh with the buffers of the environment */
class CTestOgreNextReadMesh
{
    public:

    /** The line lock is held by the caller. Get() is null when the file is not there */
    CTestOgreNextReadMesh( const GUCEF::ASSETCOOKER::OGRENEXT::COgreNextCookEnvironment& environment, const GUCEF::CORE::CString& vfsPath );

    ~CTestOgreNextReadMesh();

    const Ogre::MeshPtr& Get( void ) const;

    /** The vertex array of a submesh at a level of detail, 0 for the mesh itself */
    const Ogre::VertexArrayObject* GetVao( GUCEF::UInt32 subMesh, GUCEF::UInt32 level = 0 ) const;

    GUCEF::UInt32 GetVertexCount( GUCEF::UInt32 subMesh ) const;

    /** The triangles of a submesh at a level of detail */
    GUCEF::vector< GUCEF::UInt32 > GetIndices( GUCEF::UInt32 subMesh, GUCEF::UInt32 level = 0 ) const;

    /**
     *  The type of a vertex element of a submesh and its bytes for all vertices, one vertex after the other; false when the
     *  submesh has no such element
     */
    bool GetElement( GUCEF::UInt32 subMesh, Ogre::VertexElementSemantic semantic, GUCEF::UInt32 index, Ogre::VertexElementType& type, GUCEF::vector< GUCEF::UInt8 >& data ) const;

    /** The values of an element of floats; empty when the submesh does not have it or it has another type */
    GUCEF::vector< GUCEF::Float32 > GetFloats( GUCEF::UInt32 subMesh, Ogre::VertexElementSemantic semantic, GUCEF::UInt32 index = 0 ) const;

    bool HasElement( GUCEF::UInt32 subMesh, Ogre::VertexElementSemantic semantic, GUCEF::UInt32 index = 0 ) const;

    private:

    CTestOgreNextReadMesh( const CTestOgreNextReadMesh& src );              /**< not implemented */
    CTestOgreNextReadMesh& operator=( const CTestOgreNextReadMesh& src );   /**< not implemented */

    private:

    Ogre::MeshPtr m_mesh;
};

/*-------------------------------------------------------------------------*/

/**
 *  A mesh file of the VFS in the format of Ogre 1.x, read into a mesh with the buffers of the environment; null when the file is not
 *  there. The caller takes it out of the mesh manager, and holds the line lock
 */
Ogre::v1::MeshPtr ReadTestV1Mesh( const GUCEF::ASSETCOOKER::OGRENEXT::COgreNextCookEnvironment& environment, const GUCEF::CORE::CString& vfsPath );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_TESTAPP_TESTOGRENEXTREADMESH_H ? */
