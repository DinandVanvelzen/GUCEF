/*
 *  pluginglueOGRE: one decal as geometry: the receiver triangles clipped to the box of the decal, drawn over the receiver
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#define GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H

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

#include "OgreMovableObject.h"

#include "OgreRenderable.h"

#include "OgreMaterial.h"

#include "OgreAxisAlignedBox.h"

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
 *  The geometry of one decal for one decal material: a movable object of the type "GucefDecal" that is also its own
 *  renderable. The vertices have the position, the normal, the tangent (four values), the decal texture coordinate in set
 *  0, the receiver texture coordinate in set 1 (for the decals that only change the normal) and the diffuse colour whose
 *  alpha is the angle fade times the opacity. It is drawn in RENDER_QUEUE_MAIN + 1 with the render queue priority of the
 *  sort order of the decal among the decals of the scene, depth write off and a depth bias against z fighting. A fade
 *  by screen size or distance and over time goes through the diffuse alpha of a clone of the material, made on demand.
 *
 *  STUB: filled in by the sub work package WS21f. Until then SetGeometry() fails with a problem text and the object adds
 *  nothing to the render queue.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CDecalObject : public Ogre::MovableObject, public Ogre::Renderable
{
    public:

    /** The movable type: "GucefDecal" */
    static const Ogre::String& GetMovableTypeName( void );

    CDecalObject( const CORE::CString& name );

    virtual ~CDecalObject();

    /**
     *  Sets the geometry (three indices per triangle) and the material ('materialName' in 'resourceGroup'); 'sortOrder'
     *  decides what is on top of what: a higher order is drawn later.
     */
    bool SetGeometry( const CDecalClipper::TVertexVector& vertices, const CDecalClipper::TIndexVector& indices,
                      const CORE::CString& materialName, const CORE::CString& resourceGroup, Int32 sortOrder, CORE::CString& problem );

    /** The multiplier of the alpha of the decal, 0..1, for the fades */
    void SetFade( Float32 fade );

    Float32 GetFade( void ) const;

    UInt32 GetTriangleCount( void ) const;

    Int32 GetSortOrder( void ) const;

    /** Removes the buffers and the material clone */
    void Destroy( void );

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

    CDecalObject( const CDecalObject& src );                /**< not implemented */
    CDecalObject& operator=( const CDecalObject& src );     /**< not implemented */

    CORE::CString m_materialName;
    CORE::CString m_resourceGroup;
    Ogre::MaterialPtr m_material;
    Ogre::AxisAlignedBox m_bounds;
    UInt32 m_triangleCount;
    Int32 m_sortOrder;
    Float32 m_fade;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H ? */
