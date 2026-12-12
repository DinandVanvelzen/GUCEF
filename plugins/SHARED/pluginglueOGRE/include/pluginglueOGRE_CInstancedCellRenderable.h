/*
 *  pluginglueOGRE: One spatial cell of an instance batch drawn with hardware instancing: one draw call per submesh for all instances of the cell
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMovableObject.h"
#include "OgreMesh.h"
#include "OgreMaterial.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreAxisAlignedBox.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The instances of one mesh in one spatial cell, drawn with Ogre hardware instancing: for every submesh and every mesh level
 *  of detail a renderable whose render operation shares the vertex and index buffers of the mesh and has one extra vertex
 *  buffer with a 3x4 world matrix per instance (three float4 texture coordinates, per instance data). The object is attached
 *  to a scene node at the centre of the cell. The materials must have the 'instanced' transform stage of the run time shader
 *  system on the texture coordinate that GetInstanceTexCoord() gives (CInstanceBatchBuilder makes them).
 *
 *  The matrices in the buffer are world matrices, which is what the instanced transform stage expects; they are written when
 *  the object is first drawn and again when the world transform of its node has changed. Culling is per cell: the bounding
 *  box holds the instances of the cell with the size of the mesh, the cell is not drawn beyond 'visibleTo' from the camera
 *  nor when it ends before 'visibleFrom', and the level of detail is that of the mesh strategy at the centre of the cell.
 *  The mesh must stay loaded; skeletons and skeletal animation are not supported (the blend data is not drawn).
 *
 *  The object is not made by a scene manager: its owner (CInstanceBatchBuilder) detaches and deletes it.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CInstancedCellRenderable : public Ogre::MovableObject
{
    public:

    typedef GUCEF::vector< Ogre::MaterialPtr > TMaterialVector;

    static const Ogre::String& GetTypeName( void );

    /** The most texture coordinate sets a mesh may have for the three of the instance matrix to fit (of the 8 there are) */
    static const UInt32 MaxMeshTexCoordSets = 5;

    /**
     *  The texture coordinate index at which the matrix of an instance is, for a mesh: the first one that is free in every
     *  vertex data of the mesh, at least 1 (the shader stage reads 0 as 'not instanced'). False when the mesh has so many that three do not fit.
     */
    static bool GetInstanceTexCoord( const Ogre::Mesh& mesh, UInt32& texCoord );

    explicit CInstancedCellRenderable( const Ogre::String& name );

    virtual ~CInstancedCellRenderable();

    /**
     *  Sets up the drawing. 'materials' has one entry per submesh of the mesh; 'instanceRows' has 12 Float32 per instance, the
     *  3x4 matrix of the instance in the space of the node of this object (before the transform of the node);
     *  'rowsOfMesh' places the mesh in the space of the instance. The bounds are in the space of the node. Fails with a text
     *  in 'problem' for a mesh with no submeshes, no instances or without a free texture coordinate range and for a render
     *  system without hardware instancing. Can be called once.
     */
    bool Initialize( const Ogre::MeshPtr& mesh, const TMaterialVector& materials, const Float32 rowsOfMesh[ 12 ],
                     const Float32* instanceRows, UInt32 instanceCount, const Float32 boundsMin[ 3 ], const Float32 boundsMax[ 3 ],
                     Float32 visibleFrom, Float32 visibleTo, CORE::CString& problem );

    UInt32 GetInstanceCount( void ) const;

    /** The levels of detail of the mesh that can be drawn: the least over the submeshes */
    UInt32 GetLodCount( void ) const;

    /** The level of detail chosen at the last camera */
    UInt32 GetCurrentLod( void ) const;

    /** The renderables made: per submesh one for every level of detail */
    UInt32 GetRenderableCount( void ) const;

    /** Whether the cell was in its visible range at the last camera */
    bool IsInVisibleRange( void ) const;

    /** The number of times the instance buffer was written */
    UInt32 GetBufferWriteCount( void ) const;

    /** Ogre::MovableObject */
    const Ogre::String& getMovableType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    const Ogre::AxisAlignedBox& getBoundingBox( void ) const GUCEF_VIRTUAL_OVERRIDE;
    Ogre::Real getBoundingRadius( void ) const GUCEF_VIRTUAL_OVERRIDE;
    void _notifyCurrentCamera( Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE;
    bool isVisible( void ) const GUCEF_VIRTUAL_OVERRIDE;
    void _updateRenderQueue( Ogre::RenderQueue* queue ) GUCEF_VIRTUAL_OVERRIDE;
    void visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables = false ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CPart;
    typedef GUCEF::vector< CPart* > TPartVector;
    typedef GUCEF::vector< Ogre::VertexData* > TVertexDataVector;

    CInstancedCellRenderable( const CInstancedCellRenderable& src );
    CInstancedCellRenderable& operator=( const CInstancedCellRenderable& src );

    void WriteInstanceBuffer( void );

    Ogre::MeshPtr m_mesh;
    Ogre::HardwareVertexBufferSharedPtr m_instanceBuffer;
    TVertexDataVector m_vertexData;                 /**< the vertex data made here, owned */
    TPartVector m_parts;                            /**< all parts, ordered by level of detail and then submesh */
    GUCEF::vector< UInt32 > m_partsPerLod;
    GUCEF::vector< Float32 > m_localRows;           /**< the matrices in the space of the node, with the mesh placement applied */
    Float32 m_lastWorld[ 12 ];
    bool m_bufferWritten;
    UInt32 m_instanceCount;
    UInt32 m_lodCount;
    UInt32 m_lod;
    UInt32 m_bufferWriteCount;
    bool m_inRange;
    Float32 m_visibleFrom;
    Float32 m_visibleTo;
    Ogre::AxisAlignedBox m_bounds;
    Ogre::Real m_radius;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */
