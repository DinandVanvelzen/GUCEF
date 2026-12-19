/*
 *  animpluginOGRE: the movable object that draws the strand ribbons of one hair group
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRGROUPRENDERABLE_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRGROUPRENDERABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMovableObject.h"
#include "OgreRenderable.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreHardwareIndexBuffer.h"
#include "OgreVertexIndexData.h"

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRIBBONGEOMETRY_H
#include "animpluginOGRE_COgreHairRibbonGeometry.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRIBBONGEOMETRY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRIBBONGEOMETRY_H ? */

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
 *  Draws the strands of one hair group as ribbons: the triangle list of COgreHairRibbonGeometry in dynamic hardware buffers, the material of the
 *  group, in the space of the scene node it is attached to (the node of the entity the groom sits on: the strand points are in the space of the
 *  entity). Refresh() writes new strand data: the vertex buffer is written in place when the number of vertices is the same, and is made again
 *  (with the index buffer) when the numbers of points of the strands changed (another level of detail). The bounding box is that of the points
 *  enlarged by the largest half width. The movable casts shadows: the shadow caster pass of the material (CHairRibbonSubRenderState::EnsureShadowCaster())
 *  draws the same buffers; stencil shadows are not supported (the geometry has no edge list).
 *
 *  Not thread safe: use it from the thread that renders.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreHairGroupRenderable : public Ogre::MovableObject, public Ogre::Renderable
{
    public:

    /** The movable type: "GucefHairGroup" */
    static const Ogre::String& GetMovableTypeName( void );

    explicit COgreHairGroupRenderable( const CORE::CString& name );

    virtual ~COgreHairGroupRenderable();

    /** Sets the material that draws the group (the render state of it needs CHairRibbonSubRenderState) */
    void SetMaterial( const Ogre::MaterialPtr& material );

    /** The bounds that a group without strands has, so the object is still prepared for the cameras that see it (the entity box: a level of detail without strands is left again through that) */
    void SetEmptyBounds( const Ogre::AxisAlignedBox& bounds );

    /**
     *  The shadow density of the group, 0 to 1 (default 1): the strength of the shadows of its strands, cast and received (see
     *  CHairRibbonSubRenderState::GetShadowDensityCustomIndex()). A value outside the range is clamped.
     */
    void SetShadowDensity( Float32 density );
    Float32 GetShadowDensity( void ) const;

    /**
     *  Writes the strands. False, with the reason in 'problem', when the buffers cannot be made. A group without points draws nothing.
     *  Allocates when the vertex count changed
     */
    bool Refresh( const COgreHairAttacher::SGroupStrands& strands, CORE::CString& problem );

    UInt32 GetVertexCount( void ) const;
    UInt32 GetIndexCount( void ) const;

    /** The vertices and indices as last written, in the layout of COgreHairRibbonGeometry */
    const COgreHairRibbonGeometry::TFloat32Vector& GetVertices( void ) const;
    const COgreHairRibbonGeometry::TUInt32Vector& GetIndices( void ) const;

    /** How many times Refresh() wrote the vertex buffer, and how many times it made the buffers again */
    UInt32 GetWriteCount( void ) const;
    UInt32 GetRebuildCount( void ) const;

    virtual const Ogre::String& getMovableType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::AxisAlignedBox& getBoundingBox( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::Real getBoundingRadius( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void _updateRenderQueue( Ogre::RenderQueue* queue ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables = false ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::MaterialPtr& getMaterial( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void getRenderOperation( Ogre::RenderOperation& op ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::Real getSquaredViewDepth( const Ogre::Camera* cam ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreHairGroupRenderable( const COgreHairGroupRenderable& src );               /**< not implemented */
    COgreHairGroupRenderable& operator=( const COgreHairGroupRenderable& src );    /**< not implemented */

    void ReleaseBuffers( void );

    private:

    Ogre::MaterialPtr m_material;
    Ogre::VertexData m_vertexData;
    Ogre::IndexData m_indexData;
    Ogre::HardwareVertexBufferSharedPtr m_vertexBuffer;
    COgreHairRibbonGeometry::TFloat32Vector m_vertices;
    COgreHairRibbonGeometry::TUInt32Vector m_indices;
    COgreHairRibbonGeometry::TUInt32Vector m_strandPointCounts;     /**< the layout the indices were made for */
    Ogre::AxisAlignedBox m_bounds;
    Ogre::AxisAlignedBox m_emptyBounds;
    Ogre::Real m_radius;
    UInt32 m_writeCount;
    UInt32 m_rebuildCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRGROUPRENDERABLE_H ? */
