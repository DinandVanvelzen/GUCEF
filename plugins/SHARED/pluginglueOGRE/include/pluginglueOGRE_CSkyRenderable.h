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
#include "OgreTexture.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H
#include "pluginglueOGRE_CCloudNoise.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H ? */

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
 *  The sky of a scene look: a movable object of the type "GucefSky" that is also its own renderable, one triangle that
 *  covers the screen at the far plane (CFullscreenTriangle) in the render queue RENDER_QUEUE_SKIES_EARLY with depth check
 *  and depth write off, so everything else draws over it. One shader ("GucefSky_ps.glsl") draws the kind of the sky
 *  (CSceneLookDefinition::SSky::kind):
 *  - "atmosphere": the sky view table of CAtmosphereLuts times the sun illuminance and the sky luminance factor, with the
 *    sun disc (its full angle sunDiscAngle) through the transmittance of the atmosphere;
 *  - "sphere" (the Unreal sky sphere): with coloursFromSun the atmosphere at the sun position, else the gradient, both
 *    with the stars of starsBrightness at night;
 *  - "gradient": the zenith, horizon and ground colours times the intensity, the zenith and ground colour reached at
 *    |y| = 1 / horizonFalloff;
 *  - "cubemap": the cube texture 'texture' (the six faces <name>_rt, _lf, _up, _dn, _fr, _bk for +X, -X, +Y, -Y, +Z, -Z)
 *    times textureIntensity x intensity, turned by textureRotation about the up axis;
 *  - "equirect": the equirectangular texture, the scene forward axis -Z in its middle column and +X at three quarters,
 *    up in the first row, times textureIntensity x intensity, turned by textureRotation;
 *  - "unityProcedural": O'Neil's scattering model with the parameters of the Unity procedural skybox (an approximation
 *    of that shader, whose source is not used);
 *  - "mesh" and "": nothing (a sky mesh of the scene draws the sky).
 *  Textures with 8 bit channels are taken as sRGB encoded, floating point textures as linear. The output is multiplied by
 *  'gucefExposure' of the shared parameter set "GucefSceneLook" (CExposureSubRenderState::GetSharedExposure()) when the
 *  object is queued for a camera. The clouds of SSky::clouds are drawn in the same pass (GucefCloud.glsl): the
 *  volumetric layer ray marched through the CCloudNoise volumes (seed CloudSeed) between its bottom altitude and its
 *  top, or the 2D layer on its bottom altitude; the volumes are made once per object, when the first sky with clouds is
 *  set. The wind moves the clouds by windDirection x windSpeed x the time of SetTime(); the camera position of the
 *  frame (or of SetCameraPosition()) places the camera under the clouds and keeps the clouds fixed in the world.
 *  Lengths of the cloud parameters: the shape volume repeats every CloudShapeTile metres / shapeScale, the detail volume
 *  every CloudDetailTile metres / shapeScale, a cloud of density 1 has the extinction CloudExtinction per metre times
 *  SCloudLayer::density.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkyRenderable : public Ogre::MovableObject, public Ogre::Renderable
{
    public:

    /** The movable type: "GucefSky" */
    static const Ogre::String& GetMovableTypeName( void );

    /** Whether a sky needs the tables of CAtmosphereLuts: the kind "atmosphere" and the kind "sphere" with coloursFromSun */
    static bool NeedsAtmosphere( const CSceneLookDefinition::SSky& sky );

    CSkyRenderable( const CORE::CString& name );

    virtual ~CSkyRenderable();

    /** Makes the material and the triangle in 'resourceGroup' */
    bool Create( const CORE::CString& resourceGroup, CORE::CString& problem );

    /**
     *  Sets the sky and loads its texture from the resource group; 'luts' (may be NULL for the kinds without an
     *  atmosphere, needed for NeedsAtmosphere()) must outlive the object
     */
    bool SetSky( const CSceneLookDefinition::SSky& sky, CAtmosphereLuts* luts, CORE::CString& problem );

    /** The unit vector towards the sun, up is +Y */
    void SetSunDirection( const Float32 direction[ 3 ] );

    /** The illuminance of the sun above the atmosphere per colour channel: the illuminance in lux (or the power scale of a relative scene) times the colour */
    void SetSunIlluminance( const Float32 illuminance[ 3 ] );

    static const UInt32 CloudSeed = 0x5EED;             /**< the seed of the cloud volumes */
    static const Float32 CloudShapeTile;                /**< metres: 16000 */
    static const Float32 CloudDetailTile;               /**< metres: 1500 */
    static const Float32 CloudExtinction;               /**< per metre: 0.04 */
    static const Float32 CloudMaxDistance;              /**< metres along a view ray through the volumetric layer: 60000 */

    /** The time in seconds that the wind of the clouds moves them by */
    void SetTime( Float32 seconds );

    /** The position of the camera in the world (metres, up is +Y), set by _notifyCurrentCamera() for each camera */
    void SetCameraPosition( const Float32 position[ 3 ] );

    /**
     *  The share of the sun light that reaches 'position' (world, metres) through the clouds, towards 'sunDirection':
     *  exp( -optical depth ) of the cloud density without the detail erosion along the ray through the layer, computed on
     *  the CPU from the shape volume (trilinear) like the shader; 1 without clouds or with the sun below the horizon
     */
    Float32 GetCloudTransmittance( const Float32 position[ 3 ], const Float32 sunDirection[ 3 ] ) const;

    /** The cloud density (0..1) of the shape volume without detail erosion at 'position' (world, metres), as the shader computes it */
    Float32 GetCloudDensity( const Float32 position[ 3 ] ) const;

    /** The shape volume of the clouds (CCloudNoise, tileable, CloudShapeTile metres / shapeScale per tile); NULL without clouds */
    const Ogre::TexturePtr& GetCloudShapeVolume( void ) const;

    /** Whether the sky has the cloud volumes and a cloud kind other than CLOUDS_NONE */
    bool HasClouds( void ) const;

    /** The offset in metres that the wind has moved the clouds by at the time of SetTime(): windDirection x windSpeed x time, x and z */
    void GetCloudWindOffset( Float32 offset[ 2 ] ) const;

    /** The camera position of SetCameraPosition() or of the last camera the object was queued for (world, metres) */
    void GetCameraPosition( Float32 position[ 3 ] ) const;

    /**
     *  Writes the constants of the pass for drawing with 'exposure', with or without the sun disc; called when the object
     *  is queued, and by CSkyLightCapture (without the disc: the sun light reaches the scene through its directional light)
     */
    void PrepareForDraw( Float32 exposure, bool withSunDisc = true );

    /** The sky as set with SetSky() */
    const CSceneLookDefinition::SSky& GetSky( void ) const;

    /** The pass that draws the sky; NULL before Create() */
    Ogre::Pass* GetPass( void ) const;

    /** Whether the kind of the sky draws anything */
    bool IsDrawn( void ) const;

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

    virtual void _notifyCurrentCamera( Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSkyRenderable( const CSkyRenderable& src );                /**< not implemented */
    CSkyRenderable& operator=( const CSkyRenderable& src );     /**< not implemented */

    /** Puts the textures of the kind (or the black stand-ins) into the texture units of the pass */
    void BindTextures( void );

    /** Makes the cloud volumes once */
    bool CreateCloudVolumes( CORE::CString& problem );

    /** The shape volume at texel coordinates (wrapping), trilinear, channel by channel 0..1 */
    void SampleShape( Float32 u, Float32 v, Float32 w, Float32 rgba[ 4 ] ) const;

    CORE::CString m_resourceGroup;
    CSceneLookDefinition::SSky m_sky;
    CAtmosphereLuts* m_luts;
    Float32 m_sunDirection[ 3 ];
    Float32 m_sunIlluminance[ 3 ];
    Float32 m_time;
    Float32 m_kindCode;
    bool m_isTextureEncoded;
    Ogre::MaterialPtr m_material;
    Ogre::TexturePtr m_skyTexture;
    Ogre::TexturePtr m_black2D;
    Ogre::TexturePtr m_blackCube;
    Ogre::TexturePtr m_black3D;
    Ogre::TexturePtr m_cloudShape;
    Ogre::TexturePtr m_cloudDetail;
    CCloudNoise::TByteVector m_cloudShapeTexels;
    Float32 m_cameraPosition[ 3 ];
    CFullscreenTriangle m_triangle;
    Ogre::AxisAlignedBox m_bounds;
    Ogre::LightList m_noLights;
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
