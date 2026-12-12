/*
 *  pluginglueOGRE: draws the sky: atmosphere, gradient, cube, equirectangular and procedural kinds, clouds, sun disc and stars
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#include "pluginglueOGRE_CSceneLookDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H ? */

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
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CAtmosphereLuts;

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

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
 *  The sky of a scene look: a movable object of the type "GucefSky" that is also its own renderable, a full screen triangle
 *  at the far plane in the render queue RENDER_QUEUE_SKIES_EARLY with depth write off. One shader draws the kind of the
 *  sky (CSceneLookDefinition::SSky::kind): the atmosphere from the sky view table with the sun disc and its limb darkening,
 *  the gradient of the zenith, horizon and ground colours, the cube texture, the equirectangular texture and the Unity
 *  procedural sky; the star field and the clouds (CCloudNoise volumes) are part of the same pass. The output is multiplied
 *  by 'gucefExposure' of the shared parameter set "GucefSceneLook". The shaders are "GucefSky*.glsl" and
 *  "GucefCloud.glsl" in the data of the module.
 *
 *  STUB: filled in by the sub work packages WS21e1 (the sky kinds) and WS21e2 (the clouds). Until then Create() and
 *  SetSky() fail with a problem text and the object adds nothing to the render queue.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkyRenderable : public Ogre::MovableObject, public Ogre::Renderable
{
    public:

    /** The movable type: "GucefSky" */
    static const Ogre::String& GetMovableTypeName( void );

    CSkyRenderable( const CORE::CString& name );

    virtual ~CSkyRenderable();

    /** Makes the material, the noise volumes and the mesh in 'resourceGroup' */
    bool Create( const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Sets the sky; 'luts' (may be NULL for the kinds without an atmosphere) must outlive the object */
    bool SetSky( const CSceneLookDefinition::SSky& sky, CAtmosphereLuts* luts, CORE::CString& problem );

    /** The unit vector towards the sun, up is +Y */
    void SetSunDirection( const Float32 direction[ 3 ] );

    /** The time in seconds that the wind of the clouds moves them by */
    void SetTime( Float32 seconds );

    /** Removes the material and textures */
    void Destroy( void );

    bool IsCreated( void ) const;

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

    CSkyRenderable( const CSkyRenderable& src );                /**< not implemented */
    CSkyRenderable& operator=( const CSkyRenderable& src );     /**< not implemented */

    CORE::CString m_resourceGroup;
    CSceneLookDefinition::SSky m_sky;
    CAtmosphereLuts* m_luts;
    Float32 m_sunDirection[ 3 ];
    Float32 m_time;
    Ogre::MaterialPtr m_material;
    Ogre::AxisAlignedBox m_bounds;
    bool m_created;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */
