/*
 *  AssetWorkbenchStageOGRENEXT: the lights of the stage of the cook target ogrenext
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGELIGHTRIG_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGELIGHTRIG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#include "AssetWorkbenchLib_CStageLightRig.h"
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class Light;
    class SceneManager;
    class SceneNode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The lights of a CStageLightRig in a scene manager of OgreNext: one light per light of the rig, the ambient colour, and two
 *  nodes that the lights hang in. The camera node of the lights that the rig puts in camera space sits at the point the view
 *  looks at and turns with the view; the world node of the others sits at the centre of the content.
 *
 *  OgreNext collects the lights of a frame once, before any pass of its compositor draws, and reads the direction and the position
 *  of a light from the derived transform of its node when a pass draws. A stage with several views has one rig of lights and turns
 *  it to the camera of the view that a pass draws: TurnCameraRig() sets the orientation of the camera node and derives the
 *  transforms of the lights in it at once, so that the pass that is about to draw reads the lights as they stand for its view.
 *  The lights are directional, point or spot lights as the rig says; a point or spot light that is outside the frustum of every
 *  camera when the frame starts is not collected for the frame, so these lights keep their range unlimited unless the rig sets one.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageLightRig
{
    public:

    /** The factor of the power of a light that the physically based HLMS needs for a light of colour 1 to give a surface of albedo 1 the value 1 */
    static const Float32 PhysicallyBasedPowerScale;

    COgreNextStageLightRig( void );

    ~COgreNextStageLightRig();

    /** Makes the camera node and the world node of the lights in the scene manager; false when already made */
    bool Initialize( Ogre::SceneManager& sceneManager );

    /** Takes the lights and the nodes out of the scene manager, which has to be there still */
    void Release( void );

    /** Shows a rig: more than CStageLightRig::MaxLights lights are cut, lights are made and removed to match, the ambient colour is set */
    void SetRig( const ASSETWORKBENCH::CStageLightRig& rig );

    const ASSETWORKBENCH::CStageLightRig& GetRig( void ) const;

    /** How many lights the scene manager holds for the rig */
    UInt32 GetLightCount( void ) const;

    /** The light of the index, NULL for an index that is not there */
    Ogre::Light* GetLight( UInt32 index ) const;

    /** The factor of the power that every light has */
    Float32 GetPowerScale( void ) const;

    /**
     *  Whether the lights that the rig lets cast shadows (COgreNextStageShadows::IsShadowCaster()) cast them; false for every light
     *  casts none, as when the backend has the shadows switched off
     */
    void SetShadowsAllowed( bool allowed );

    /** The distance from the camera that the shadow camera of every light reaches, see COgreNextStageShadows::FarDistanceFor() */
    void SetShadowFarDistance( Float32 distance );

    /**
     *  Sets where the lights of the rig sit: the camera space ones around the point the view looks at, the world space ones around
     *  the centre of the content; point and spot lights place themselves and their range in units of the radius of the content
     */
    void SetFocus( const Float32 target[ 3 ], const Float32 centre[ 3 ], Float32 radius );

    /**
     *  Turns the lights of the camera space to the view whose camera has the orientation (x, y, z, w) and derives their transforms
     *  now. False when there is no light in camera space to turn
     */
    bool TurnCameraRig( Float32 x, Float32 y, Float32 z, Float32 w );

    /** Whether the rig has a point or spot light that is on and turns with the camera: the scene manager culls those by where they are */
    bool HasLocalCameraLight( void ) const;

    private:

    COgreNextStageLightRig( const COgreNextStageLightRig& src );
    COgreNextStageLightRig& operator=( const COgreNextStageLightRig& src );

    /** Sets the node, the type, the colours, the range and the cone of the light of the index from the rig */
    void PlaceLight( UInt32 index );

    private:

    typedef GUCEF::vector< Ogre::Light* > TLightVector;
    typedef GUCEF::vector< Ogre::SceneNode* > TNodeVector;

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_cameraNode;
    Ogre::SceneNode* m_worldNode;
    ASSETWORKBENCH::CStageLightRig m_rig;
    TLightVector m_lights;
    TNodeVector m_lightNodes;
    Float32 m_radius;
    Float32 m_powerScale;
    bool m_shadowsAllowed;
    Float32 m_shadowFarDistance;    /**< 0: not set yet */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGELIGHTRIG_H ? */
