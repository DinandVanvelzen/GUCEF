/*
 *  pluginglueOGRE: the map of the share of the sun light that the clouds of the sky let through to the ground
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreTexture.h"
#include "OgreMaterial.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#include "pluginglueOGRE_CFullscreenTriangle.h"
#define GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class SceneManager;
class Viewport;
}

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CSkyRenderable;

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
 *  The cloud shadow map of a scene look: a Size x Size render texture of one 16 bit float channel over a square of
 *  GetExtent() metres in the horizontal plane. A texel holds the share of the sun light that the clouds of a sky
 *  (CSkyRenderable) let through towards a point below the cloud layer whose ray to the sun enters the bottom of the layer
 *  at the place of the texel; GetTexelPlace() gives that place. The value is CSkyRenderable::GetCloudTransmittance()
 *  computed on the GPU (material "GucefCloudShadow/Map", GucefCloudShadow_ps.glsl): the same 64 steps through the shape
 *  volume of the sky for the volumetric layer, 1 - density x opacity for the 2D layer.
 *
 *  Update() centres the square on the place where the ray from the camera to the sun meets the bottom of the layer, draws
 *  the map and writes the constants of CCloudShadowSubRenderState (on, bottom altitude, extent, centre, sun); without
 *  clouds or with the sun at or below the horizon it writes the constants as off (no shadow). Points whose place lies
 *  outside the square take the texel at its edge.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CCloudShadowMap
{
    public:

    static const UInt32 Size = 512;             /**< texels along each side */
    static const Float32 DefaultExtent;         /**< metres along each side: 16384 */

    CCloudShadowMap( void );

    ~CCloudShadowMap();

    /** Makes the render texture and the material in 'resourceGroup'; needs floating point render targets */
    bool Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** The length in metres of the sides of the square the map covers; values at or below 0 are ignored */
    void SetExtent( Float32 metres );

    Float32 GetExtent( void ) const;

    /**
     *  Draws the map for the clouds of 'sky' at its time and camera position (CSkyRenderable::SetTime(),
     *  SetCameraPosition()) with the sun towards 'sunDirection', and writes the shared constants. 'sky' NULL, a sky without
     *  clouds or a sun at or below the horizon switch the shadow off. False with 'problem' when the map cannot be drawn.
     */
    bool Update( const CSkyRenderable* sky, const Float32 sunDirection[ 3 ], CORE::CString& problem );

    /** Writes the shared constants as off: no cloud shadow */
    void SwitchOff( void );

    /** Whether the last Update() drew the map and switched the shadow on */
    bool IsActive( void ) const;

    /** The centre of the square in x and z (metres) of the last Update() */
    void GetCentre( Float32 centre[ 2 ] ) const;

    /** The place B of texel ( x, z ) of the last Update(): its centre in x and z at the bottom altitude of the clouds (y) */
    void GetTexelPlace( UInt32 x, UInt32 z, Float32 position[ 3 ] ) const;

    /** The render texture; row z of texel ( x, z ) is row z of the texture, read back with Ogre::HardwarePixelBuffer::blitToMemory() */
    const Ogre::TexturePtr& GetTexture( void ) const;

    void Destroy( void );

    bool IsCreated( void ) const;

    private:

    CCloudShadowMap( const CCloudShadowMap& src );              /**< not implemented */
    CCloudShadowMap& operator=( const CCloudShadowMap& src );   /**< not implemented */

    Ogre::SceneManager* m_sceneManager;
    Ogre::TexturePtr m_texture;
    Ogre::Viewport* m_viewport;
    Ogre::MaterialPtr m_material;
    CFullscreenTriangle m_triangle;
    Float32 m_extent;
    Float32 m_centre[ 2 ];
    Float32 m_bottomAltitude;
    bool m_isActive;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H ? */
