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
 *  renderable, in the space of the node it is attached to (the decal node). The vertices have the position, the normal,
 *  the tangent (four values), the decal texture coordinate in set 0, the receiver texture coordinate in set 1 and, in a
 *  second vertex buffer, the diffuse colour: the diffuse colour of the material with its alpha times the alpha of the
 *  vertex (the angle fade times the opacity, CDecalClipper) times the fade of the decal. The fade (SetFade(), the screen
 *  size, distance and time fades of SetFadeParameters()) rewrites that small buffer when it changes, so decals share their
 *  material. SetGeometry() makes the passes of the decal material track the diffuse vertex colour and, for decal
 *  materials that leave them at their defaults, sets depth write off, the depth function less or equal, a depth bias
 *  (constant 1, slope 1) and alpha blending. The builder puts the object in RENDER_QUEUE_MAIN + 1 with the rank of the
 *  sort order of the decal among the decals of the scene as the render queue priority.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CDecalObject : public Ogre::MovableObject, public Ogre::Renderable
{
    public:

    /** The movable type: "GucefDecal" */
    static const Ogre::String& GetMovableTypeName( void );

    CDecalObject( const CORE::CString& name );

    virtual ~CDecalObject();

    /**
     *  Sets the geometry (three indices per triangle, positions, normals and tangents in the space of the node the object
     *  is attached to) and the material ('materialName' in 'resourceGroup'); 'sortOrder' decides what is on top of what:
     *  a higher order is drawn later.
     */
    bool SetGeometry( const CDecalClipper::TVertexVector& vertices, const CDecalClipper::TIndexVector& indices,
                      const CORE::CString& materialName, const CORE::CString& resourceGroup, Int32 sortOrder, CORE::CString& problem );

    /** The multiplier of the alpha of the decal, 0..1, on top of the fades of SetFadeParameters() */
    void SetFade( Float32 fade );

    Float32 GetFade( void ) const;

    /**
     *  The fades of the source decal: below 'screenSize' (the radius of the bounds over the distance times the tangent of
     *  half the vertical field of view; 0: none) the decal fades out linearly to 0 at half of it (Unreal FadeScreenSize);
     *  from 'startDelay' seconds after SetGeometry() over 'duration' seconds (0: none; Unreal FadeStartDelay and
     *  FadeDuration); beyond 'drawDistance' x 'fadeScale' metres to 0 at 'drawDistance' (0: none; Unity draw distance and
     *  fade scale).
     */
    void SetFadeParameters( Float32 screenSize, Float32 startDelay, Float32 duration, Float32 drawDistance, Float32 fadeScale );

    /** The fade applied in the vertex colours: SetFade() times the fades of the last camera */
    Float32 GetAppliedFade( void ) const;

    UInt32 GetTriangleCount( void ) const;

    Int32 GetSortOrder( void ) const;

    /** Removes the buffers */
    void Destroy( void );

    virtual const Ogre::String& getMovableType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::AxisAlignedBox& getBoundingBox( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::Real getBoundingRadius( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyCurrentCamera( Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE;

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

    /** Writes the colour buffer for 'fade' */
    void WriteColours( Float32 fade );

    typedef GUCEF::vector< Float32 > TFloatVector;

    CORE::CString m_materialName;
    CORE::CString m_resourceGroup;
    Ogre::MaterialPtr m_material;
    Ogre::AxisAlignedBox m_bounds;
    Ogre::VertexData* m_vertexData;
    Ogre::IndexData* m_indexData;
    TFloatVector m_vertexAlphas;
    Float32 m_materialColour[ 4 ];
    UInt32 m_triangleCount;
    Int32 m_sortOrder;
    Float32 m_fade;
    Float32 m_appliedFade;
    Float32 m_fadeScreenSize;
    Float32 m_fadeStartDelay;
    Float32 m_fadeDuration;
    Float32 m_drawDistance;
    Float32 m_drawFadeScale;
    UInt64 m_startMilliseconds;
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
