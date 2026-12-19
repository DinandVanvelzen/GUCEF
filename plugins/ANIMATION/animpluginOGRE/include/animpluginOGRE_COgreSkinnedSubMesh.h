/*
 *  animpluginOGRE: skins the vertices of a submesh on the CPU with the matrices of the skeleton of an entity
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKINNEDSUBMESH_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKINNEDSUBMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

#include "OgreMatrix4.h"

namespace Ogre { class Mesh; class VertexData; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The positions, normals and skin influences of one submesh of a mesh, read once from its vertex buffers (Read() allocates), and the CPU
 *  skinning of them with the bone matrices of the skeleton of an entity (the palette that Ogre::Skeleton::_getBoneMatrices() writes: derived
 *  transform of the bone times the inverse of its bind pose, indexed by bone handle), which is what GUCEF_Skinning computes on the GPU: the
 *  weighted sum of the matrices moves the position, the 3x3 part of the sum moves the normal, which is normalised.
 *
 *  Both skin layouts are read: that of GUCEF_Skinning (CSkinningLayout: blend indices as 4 unsigned shorts holding bone handles and weights
 *  as 4 floats, up to 16 influences with the groups after the first in pairs of texture coordinate sets of 4 unsigned shorts and 4 floats)
 *  and that of Ogre (blend indices as 4 bytes into the index map of the submesh). A submesh without blend elements has no skin: Skin()
 *  gives its vertices as they are. A submesh that uses the shared vertex data of the mesh is read from that data, with the index map of the
 *  mesh (sharedBlendIndexToBoneIndexMap) for the layout of Ogre. The vertex buffers are read
 *  with readData(): a buffer that cannot be read is refused by name too.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreSkinnedSubMesh
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;

    COgreSkinnedSubMesh( void );

    /** Reads submesh 'subMeshIndex' of 'mesh'; false, with the reason in 'problem', when it cannot be read */
    bool Read( const Ogre::Mesh& mesh, UInt32 subMeshIndex, CORE::CString& problem );

    bool IsRead( void ) const;

    UInt32 GetVertexCount( void ) const;

    /** Whether the vertices have blend indices and weights */
    bool IsSkinned( void ) const;

    /** The most influences of a vertex */
    UInt32 GetInfluenceCount( void ) const;

    /** The bone handle and the weight of influence 'influence' (below GetInfluenceCount()) of a vertex; an unused influence has the weight 0 */
    UInt16 GetBoneHandle( UInt32 vertex, UInt32 influence ) const;
    Float32 GetWeight( UInt32 vertex, UInt32 influence ) const;

    /** As in the mesh, 3 floats per vertex; the normals are 0 for a mesh without normals */
    const TFloat32Vector& GetPositions( void ) const;
    const TFloat32Vector& GetNormals( void ) const;

    /** Whether the mesh has normals */
    bool HasNormals( void ) const;

    /**
     *  Skins the vertices with 'matrices' (one per bone handle, 'matrixCount' of them) into 'positions' and 'normals' (3 floats per
     *  vertex, resized). An influence of a handle at or above 'matrixCount' counts for nothing; a vertex without influence stays as it is.
     */
    void Skin( const Ogre::Affine3* matrices, UInt32 matrixCount, TFloat32Vector& positions, TFloat32Vector& normals ) const;

    private:

    typedef GUCEF::vector< UInt16 > TUInt16Vector;

    bool ReadSkin( const Ogre::Mesh& mesh, UInt32 subMeshIndex, const Ogre::VertexData& data, CORE::CString& problem );

    private:

    UInt32 m_vertexCount;
    UInt32 m_influences;
    bool m_hasNormals;
    bool m_isRead;
    TFloat32Vector m_positions;
    TFloat32Vector m_normals;
    TUInt16Vector m_handles;        /**< 'm_influences' per vertex */
    TFloat32Vector m_weights;       /**< 'm_influences' per vertex */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKINNEDSUBMESH_H ? */
