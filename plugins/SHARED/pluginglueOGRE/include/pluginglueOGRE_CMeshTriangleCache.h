/*
 *  pluginglueOGRE: the triangles of meshes on the CPU, loaded once per mesh name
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H
#define GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H
#include "pluginglueOGRE_CDecalClipper.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALCLIPPER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The triangles of meshes as CPU data, for the geometry that decals project onto. A mesh is read once per name with
 *  Ogre::MeshSerializer into a temporary mesh with CPU only buffers (the vertex and index buffer policies are set before
 *  the import), the positions, normals, tangents and first texture coordinates of every submesh are copied into the
 *  vectors below and the Ogre mesh is dropped, so no GPU buffers are made and no render system is needed. Skeletal meshes
 *  give their bind pose. Not thread safe.
 *  Submeshes that are not triangle lists are kept without triangles, so the submesh indices match those of the mesh.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMeshTriangleCache
{
    public:

    /** The triangles of one submesh */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SSubMesh
    {
        CDecalClipper::TVertexVector vertices;
        CDecalClipper::TIndexVector indices;    /**< three per triangle */
        CORE::CString materialName;
    };
    typedef GUCEF::vector< SSubMesh > TSubMeshVector;

    CMeshTriangleCache( void );

    ~CMeshTriangleCache();

    /** The submeshes of mesh 'meshName' in 'resourceGroup'; loads the mesh on the first request; the reference stays valid until Clear() */
    bool GetTriangles( const CORE::CString& meshName, const CORE::CString& resourceGroup, const TSubMeshVector*& submeshes, CORE::CString& problem );

    /** Forgets all meshes */
    void Clear( void );

    UInt32 GetCachedMeshCount( void ) const;

    private:

    CMeshTriangleCache( const CMeshTriangleCache& src );                /**< not implemented */
    CMeshTriangleCache& operator=( const CMeshTriangleCache& src );     /**< not implemented */

    typedef GUCEF::map< CORE::CString, TSubMeshVector > TMeshMap;

    TMeshMap m_meshes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CMESHTRIANGLECACHE_H ? */
