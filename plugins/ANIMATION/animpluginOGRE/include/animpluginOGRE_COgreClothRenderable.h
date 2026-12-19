/*
 *  animpluginOGRE: the renderable of a cloth: a clone of the cloth submeshes of an entity whose positions and normals are written every update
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H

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

#include "OgreMesh.h"
#include "OgreSkeleton.h"

namespace Ogre { class Entity; class VertexElement; class VertexData; }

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
 *  The geometry a cloth deformer draws: Create() makes a mesh with a clone of the submeshes of the entity that the cloth covers (the vertex
 *  layout, including the blend elements, the indices, the material of the SubEntity), an Entity of that mesh on the scene node of the source
 *  entity, and hides the original SubEntities. Write() puts positions and normals in the vertex buffers, in the space of the entity.
 *
 *  The written vertices are final: nothing may skin them again. A submesh in the layout of GUCEF_Skinning keeps its blend elements and the
 *  clone has no palette base, so GUCEF_Skinning draws its vertices as they are. A submesh in the layout of Ogre (4 byte blend indices through
 *  the blendIndexToBoneIndexMap of the submesh) is skinned by Ogre, on the GPU or on the CPU, with the bone matrices of the entity it is drawn
 *  by: the clone of such a submesh gets a skeleton of one bone at the origin, which stays at its bind pose so its matrix is the identity, every
 *  vertex has that bone as its only influence with weight 1, and the map of the clone submesh is that bone. Every skinning material of Ogre
 *  (programs with skeletal animation, the hardware skinning of the shader generator, the software skinning of the entity) then gives the
 *  vertices as written.
 *
 *  The vertex buffers are dynamic and have a shadow buffer, so what was written can be read back. Not thread safe: use it from the thread that
 *  renders. The source entity must outlive the renderable; Destroy() (also done by the destructor) shows the original SubEntities again.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreClothRenderable
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    COgreClothRenderable( void );

    ~COgreClothRenderable();

    /**
     *  Clones the submeshes 'subMeshes' of the mesh of 'source' (their vertices follow each other in this order); false, with the reason in
     *  'problem', for a source without scene node, a submesh that does not exist or is not a triangle list, or a
     *  vertex buffer that cannot be read (the buffer of the source is read with readData(): a buffer that is write only and has no shadow
     *  buffer is refused by the driver of the render system, and is named in 'problem' with its mesh, submesh and source; nothing is made then).
     *  Allocates
     */
    bool Create( Ogre::Entity& source, const TUInt32Vector& subMeshes, CORE::CString& problem );

    /**
     *  The submeshes of 'subMeshes' that carry a vertex data unit of the cloth, in order: a submesh with vertex data of its own is one, the
     *  submeshes that use the shared vertex data of the mesh are one unit together, carried by the first of them. The render vertices of a
     *  cloth are the vertices of these units, one after the other
     */
    static void GetVertexDataOwners( const Ogre::Mesh& mesh, const TUInt32Vector& subMeshes, TUInt32Vector& owners );

    /** Removes the entity and the mesh and shows the original SubEntities */
    void Destroy( void );

    bool IsCreated( void ) const;

    /** The entity of the clone; NULL when not created */
    Ogre::Entity* GetEntity( void ) const;

    /** The vertices of all cloned submeshes */
    UInt32 GetVertexCount( void ) const;

    const TUInt32Vector& GetSubMeshes( void ) const;

    /** Whether the original SubEntities are hidden */
    bool IsSourceHidden( void ) const;

    /** Whether the clone is skinned by Ogre with a skeleton of one bone at the identity: it has a submesh in the layout of Ogre */
    bool HasIdentitySkeleton( void ) const;

    /** Hides or shows the original SubEntities of the cloned submeshes; Create() hides them */
    void SetSourceHidden( bool isHidden );

    /** Writes the vertices of all submeshes in order (3 floats each); the normals may be empty: the written normals stay. False for another count */
    bool Write( const TFloat32Vector& positions, const TFloat32Vector& normals );

    /** Reads the positions and normals back from the vertex buffers */
    bool Read( TFloat32Vector& positions, TFloat32Vector& normals ) const;

    private:

    COgreClothRenderable( const COgreClothRenderable& src );              /**< not implemented */
    COgreClothRenderable& operator=( const COgreClothRenderable& src );   /**< not implemented */

    /** The bytes of the vertex buffers of one cloned submesh as last written */
    class SSubMeshBytes
    {
        public:

        GUCEF::vector< GUCEF::vector< UInt8 > > sources;
        Ogre::VertexData* target;
        UInt32 firstVertex;
        UInt32 vertexCount;
        UInt16 positionSource;
        UInt16 positionOffset;
        UInt16 normalSource;
        UInt16 normalOffset;
        bool hasNormal;
        UInt16 strideOfPosition;
        UInt16 strideOfNormal;
    };

    typedef GUCEF::vector< SSubMeshBytes > TSubMeshBytesVector;

    private:

    Ogre::Entity* m_source;
    Ogre::Entity* m_entity;
    Ogre::MeshPtr m_mesh;
    Ogre::SkeletonPtr m_identitySkeleton;
    TUInt32Vector m_subMeshes;
    TSubMeshBytesVector m_bytes;
    UInt32 m_vertexCount;
    bool m_isHidden;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H ? */
