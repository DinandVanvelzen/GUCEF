/*
 *  AssetWorkbenchStageOGRE: shadow cameras fitted to the content of a stage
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREBOUNDSSHADOWCAMERASETUP_H
#define ASSETWORKBENCHSTAGEOGRE_COGREBOUNDSSHADOWCAMERASETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreShadowCameraSetup.h>
#include <OgreVector.h>

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Places the camera of a shadow texture around a sphere that holds the content of a stage, whatever camera looks at the
 *  scene: every view, every tile of a photo and both passes of its matte get the same shadow texture, so a tiled photo has no
 *  seams where the default setups of Ogre (which fit the frustum of the view) would give each tile shadows of its own.
 *
 *    - a directional light gets an orthographic camera that looks along the light at the centre of the sphere, with a window
 *      just larger than the sphere and clip planes just outside of it;
 *    - a spot light (and a point light, which the stage does not let cast shadows) outside of the sphere gets a perspective
 *      camera at the light that looks at the centre, with the field of view that holds the sphere; a light inside of the sphere
 *      looks along its direction with the field of view of its cone (as Ogre does).
 *
 *  The culling camera of the shadow texture gets the same projection, so what casts a shadow does not depend on the view either.
 *  The sphere is set by the owner (COgreWorkbenchStage) before the scene is drawn.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreBoundsShadowCameraSetup : public Ogre::ShadowCameraSetup
{
    public:

    /** How much larger than the sphere the shadow camera sees: room for the samples of the filter at the edge */
    static const Float32 Margin;

    COgreBoundsShadowCameraSetup( void );

    virtual ~COgreBoundsShadowCameraSetup();

    /** The sphere in world space that the shadow cameras hold; a radius of 0 or less is taken as a small one */
    void SetBounds( const Ogre::Vector3& centre, Float32 radius );

    const Ogre::Vector3& GetCentre( void ) const;

    Float32 GetRadius( void ) const;

    virtual void getShadowCamera( const Ogre::SceneManager* sceneManager ,
                                  const Ogre::Camera* camera             ,
                                  const Ogre::Viewport* viewport         ,
                                  const Ogre::Light* light               ,
                                  Ogre::Camera* textureCamera            ,
                                  size_t iteration                       ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreBoundsShadowCameraSetup( const COgreBoundsShadowCameraSetup& src );
    COgreBoundsShadowCameraSetup& operator=( const COgreBoundsShadowCameraSetup& src );

    private:

    Ogre::Vector3 m_centre;
    Float32 m_radius;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGREBOUNDSSHADOWCAMERASETUP_H ? */
