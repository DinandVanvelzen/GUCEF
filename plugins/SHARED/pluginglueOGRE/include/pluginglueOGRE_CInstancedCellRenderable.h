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
 *  buffer with the instances of that level: a 3x4 world matrix per instance (three float4 texture coordinates, per
 *  instance data) followed by the float4 instance attributes (SetInstanceAttribute()). The object is attached to a scene
 *  node at the centre of the cell. The materials must have the sub render state GUCEF_Transform (CTransformSubRenderState)
 *  with 'instanced' on the texture coordinate that GetInstanceTexCoord() gives (CInstanceBatchBuilder makes them).
 *
 *  The matrices in the buffers are world matrices; they are written when the object is first drawn, again when the world
 *  transform of its node has changed and when the instances of a level change. Culling is per cell on the CPU (the bounding
 *  box holds the instances of the cell with the size of the mesh, the cell is not drawn when no part of it is in the range
 *  from 'visibleFrom' to 'visibleTo') and per instance on the GPU: every renderable has the custom parameter
 *  CTransformSubRenderState::RangeParameterIndex with the range, so an instance beyond its range is not drawn.
 *
 *  Levels of detail: with a mesh of the screen ratio strategy of Ogre (ScreenRatioPixelCountLodStrategy, what the cooker
 *  writes) seen by a perspective camera, the level is chosen per instance (CInstanceCellPartition::BinByLod()). A cell whose instances all have one level draws that level
 *  with all its instances; otherwise the instances are sorted into the levels, again when the level of detail camera moved
 *  more than a sixteenth of the radius of the cell or its projection changed, and every level draws its own instances. The
 *  lists hold every instance a level may need while the camera stays within that distance; the custom parameter
 *  CTransformSubRenderState::LodParameterIndex of every renderable has the region of its level, by which the GPU draws
 *  each instance in exactly its level. With a dither band (SetLodDitherBand(), the materials need 'lod_dither') the
 *  instances in the band above a level boundary are drawn in both levels with complementary dither patterns. Other
 *  strategies and cameras get one level per cell: that of the mesh strategy at the centre of the cell.
 *
 *  A level that is a mesh of its own (a manual level: another shape with other materials, an impostor) is drawn like the
 *  others when Initialize() gets its materials; without them the last level before it goes on in its place. An object with a
 *  shadow level casts the shadow of that one level for every instance, whatever level the camera sees, so a shadow does not
 *  change with the level and an impostor casts none. SetSway() bends the instances in the wind of CWindSettings, every level
 *  alike (the materials need 'sway').
 *
 *  Skinning: the blend data of Ogre's own skeletal animation is not drawn. A mesh with the vertex layout of GUCEF_Skinning
 *  (CSkinningLayout::HasLayout()) keeps its blend data and has the slot of the first matrix of the palette block of the
 *  instance (CSkinningPaletteTexture) as the first instance attribute (GetPaletteBaseAttributeName(), x of the float4; -1:
 *  not skinned, the bind pose); SetPaletteBases() sets them. The materials need GUCEF_Skinning next to the instanced
 *  GUCEF_Transform: the skinning reads the base on the texture coordinate GetInstanceTexCoord() + 3 and the instance
 *  transform places the skinned vertex. A further instance attribute ('instance_data', the bake bias) comes after it, so
 *  'instance_data' of a skinned mesh is GetInstanceTexCoord() + 4. The palette blocks are handed out and posed by the
 *  owner of the instances (COgreSkinningPaletteUpdater does it for entities).
 *
 *  The mesh must stay loaded; skeletons are not drawn by Ogre.
 *  The object is not made by a scene manager: its owner (CInstanceBatchBuilder) detaches and deletes it.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CInstancedCellRenderable : public Ogre::MovableObject
{
    public:

    typedef GUCEF::vector< Ogre::MaterialPtr > TMaterialVector;
    typedef GUCEF::vector< TMaterialVector > TMaterialVectorVector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The palette base of an instance that is not skinned (drawn in the bind pose) */
    static const UInt32 NoPaletteBase = 0xFFFFFFFF;

    /** The name of the instance attribute that holds the palette base: "GucefSkinningPaletteBase" */
    static const CORE::CString& GetPaletteBaseAttributeName( void );

    static const Ogre::String& GetTypeName( void );

    /** The most texture coordinate sets a mesh may have for the three of the instance matrix to fit (of the 8 there are) */
    static const UInt32 MaxMeshTexCoordSets = 5;

    /** The highest texture coordinate index there is (8 sets) */
    static const UInt32 MaxTexCoord = 7;

    /** The dither band that CInstanceBatchBuilder gives a batch with a dithered level of detail crossfade: 10 percent of a level value */
    static const Float32 DefaultLodDitherBand;

    /** The dither band that CInstanceBatchBuilder gives a mesh with levels that are meshes of their own: 80 percent of a level value, a third of the distance */
    static const Float32 DefaultLevelMeshDitherBand;

    /** The shadow level of an object whose shadows have the levels of the camera */
    static const UInt32 NoShadowLevel = 0xFFFFFFFF;

    /**
     *  The texture coordinate index at which the matrix of an instance is, for a mesh: the first one that is free in every
     *  vertex data of the mesh and of its levels that are meshes of their own, at least 1 (the shader stage reads 0 as 'not instanced'). False when the mesh has so many that three do not fit.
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

    /**
     *  The same with levels that are meshes of their own: 'materialsOfLevels' has per level of the mesh the materials of the
     *  submeshes of that level mesh (an entry for a level in the mesh itself is not read). 'shadowLevel' is the level every
     *  instance casts its shadow with (NoShadowLevel: the level the camera sees).
     */
    bool Initialize( const Ogre::MeshPtr& mesh, const TMaterialVector& materials, const TMaterialVectorVector& materialsOfLevels, UInt32 shadowLevel,
                     const Float32 rowsOfMesh[ 12 ], const Float32* instanceRows, UInt32 instanceCount, const Float32 boundsMin[ 3 ],
                     const Float32 boundsMax[ 3 ], Float32 visibleFrom, Float32 visibleTo, CORE::CString& problem );

    /** The level every instance casts its shadow with; NoShadowLevel when shadows have the levels of the camera */
    UInt32 GetShadowLevel( void ) const;

    /**
     *  Bends the instances in the wind of CWindSettings: 'way' is how far the top goes in a wind of strength 1, as a part of
     *  its height; 0 (the default): not. 'impostorLevel' is the level whose mesh is a square that faces the camera
     *  (GetLodCount(): none).
     */
    void SetSway( Float32 way, UInt32 impostorLevel );
    Float32 GetSway( void ) const;

    UInt32 GetInstanceCount( void ) const;

    /** The texture coordinate of the first of the three rows of the instance matrix */
    UInt32 GetInstanceTexCoord( void ) const;

    /**
     *  Gives every instance a float4 under a name: 'values' has 4 Float32 per instance, in the order of the instances of
     *  Initialize(). A new name is placed after the attributes there are, on the next free texture coordinate, which
     *  'texCoord' gets; a name that exists keeps its texture coordinate and gets the new values. False with a text in
     *  'problem' for the wrong number of values or when there is no texture coordinate left.
     */
    bool SetInstanceAttribute( const CORE::CString& name, const TFloatVector& values, UInt32& texCoord, CORE::CString& problem );

    /** Removes an attribute; the attributes after it move one texture coordinate down. False when there is no such attribute */
    bool RemoveInstanceAttribute( const CORE::CString& name );

    /** The texture coordinate of an attribute; false when there is no such attribute */
    bool GetInstanceAttributeTexCoord( const CORE::CString& name, UInt32& texCoord ) const;

    UInt32 GetInstanceAttributeCount( void ) const;

    /** Whether the mesh has the vertex layout of GUCEF_Skinning and the instances have palette bases */
    bool IsSkinned( void ) const;

    /** Sets the palette base of every instance (one per instance, in the order of Initialize(); NoPaletteBase: not skinned). False with a text for a mesh that is not skinned or the wrong count */
    bool SetPaletteBases( const TUInt32Vector& bases, CORE::CString& problem );

    /** The levels of detail of the mesh that can be drawn: the least over the submeshes */
    UInt32 GetLodCount( void ) const;

    /** The level of detail of the cell at the last camera; with levels per instance the most detailed level with instances */
    UInt32 GetCurrentLod( void ) const;

    /** Whether the levels of detail were chosen per instance at the last camera */
    bool IsLodPerInstance( void ) const;

    /** The number of instances in the list of every level of detail at the last camera (an instance near a level boundary can be in two) */
    void GetLodInstanceCounts( TUInt32Vector& counts ) const;

    /** The number of times the instances of a level were sorted per instance */
    UInt32 GetBinCount( void ) const;

    /** The dither band of the level of detail crossfade as a fraction of a level value; 0 (the default): none */
    void SetLodDitherBand( Float32 band );
    Float32 GetLodDitherBand( void ) const;

    /** The renderables made: per submesh one for every level of detail */
    UInt32 GetRenderableCount( void ) const;

    /** A renderable: those of level 0 for every submesh first, then those of level 1, ...; NULL for an index out of range */
    Ogre::Renderable* GetRenderable( UInt32 index ) const;

    /** The submesh (of the mesh of its level) and the level of detail of a renderable */
    bool GetRenderableSource( UInt32 index, UInt32& subMesh, UInt32& lod ) const;

    /** The material of a renderable; an empty pointer for an index out of range */
    Ogre::MaterialPtr GetRenderableMaterial( UInt32 index ) const;

    /** Draws a renderable with another material; false for an index out of range or no material */
    bool SetRenderableMaterial( UInt32 index, const Ogre::MaterialPtr& material );

    /** Whether the cell was in its visible range at the last camera */
    bool IsInVisibleRange( void ) const;

    /** The number of times an instance buffer was written */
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
    typedef GUCEF::vector< Ogre::HardwareVertexBufferSharedPtr > TBufferVector;
    typedef GUCEF::vector< TUInt32Vector > TUInt32VectorVector;
    typedef GUCEF::vector< TFloatVector > TFloatVectorVector;

    CInstancedCellRenderable( const CInstancedCellRenderable& src );
    CInstancedCellRenderable& operator=( const CInstancedCellRenderable& src );

    bool UpdateWorldRows( void );
    void ChooseLods( const Ogre::Camera& camera );
    void SetLodLists( const TUInt32VectorVector& lists );
    void SetAllInLod( UInt32 lod );
    void WriteInstanceBuffers( void );
    void UpdateLayout( void );
    void UpdatePartParameters( void );
    void UpdateWind( void );
    void AddLevel( Ogre::Mesh& mesh, const TMaterialVector& materials, UInt32 faces, UInt32 slot, TPartVector& parts );
    bool IsDrawingShadows( void ) const;
    UInt32 GetInstanceFloatCount( void ) const;
    bool GetPerInstanceFactor( const Ogre::Camera& camera, Float32& factor, Float32& p00, Float32& p11 ) const;

    Ogre::MeshPtr m_mesh;
    TVertexDataVector m_vertexData;                 /**< the vertex data made here, owned: per level, per distinct vertex data of the mesh */
    TUInt32Vector m_vertexDataLod;                  /**< per vertex data: its level of detail */
    TUInt32Vector m_instanceSource;                 /**< per vertex data: the buffer binding of the instances */
    TBufferVector m_lodBuffers;                     /**< per level: the instances of the level */
    TUInt32Vector m_lodCapacity;                    /**< per level: the instances its buffer holds */
    TUInt32VectorVector m_lodInstances;             /**< per level: the instances it draws */
    GUCEF::vector< bool > m_isLodWritten;           /**< per level: whether its buffer has its instances with the current matrices */
    TPartVector m_parts;                            /**< all parts, ordered by level of detail and then submesh */
    TUInt32Vector m_partsPerLod;
    TPartVector m_shadowParts;                      /**< the parts of the shadow level, with an instance buffer of their own after those of the levels */
    UInt32 m_shadowLevel;
    Float32 m_sway;
    UInt32 m_impostorLevel;
    TFloatVector m_lodValues;                       /**< per level: the value of the mesh level of detail strategy, level 0 the largest Float32 */
    TFloatVector m_localRows;                       /**< the matrices in the space of the node, with the mesh placement applied */
    TFloatVector m_worldRows;                       /**< the matrices in the world */
    CORE::CString::StringVector m_attributeNames;
    TFloatVectorVector m_attributeValues;           /**< per attribute 4 per instance */
    Float32 m_lastWorld[ 12 ];
    bool m_isWorldKnown;
    UInt32 m_instanceTexCoord;
    bool m_isSkinned;
    UInt32 m_instanceCount;
    UInt32 m_lodCount;
    UInt32 m_lod;
    bool m_isLodPerInstance;
    Float32 m_lodDitherBand;
    Float32 m_binCamera[ 3 ];
    Float32 m_binFactor;
    bool m_isBinned;
    UInt32 m_binCount;
    UInt32 m_bufferWriteCount;
    bool m_inRange;
    Float32 m_visibleFrom;
    Float32 m_visibleTo;
    Float32 m_meshRadius;
    Float32 m_lodFactor;                            /**< 0.25 pi r r P00 P11 of the last camera with levels per instance, else 0 */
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
