/*
 *  pluginglueOGRE_TestApp: the Ogre systems and a scene drawn into a texture for the rendering tests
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTRENDERSCENE_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTRENDERSCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCamera.h"
#include "OgreImage.h"
#include "OgreLight.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreTexture.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The resource group of the rendering tests */
extern const char* const RenderTestGroup;

/** The side of the square render targets of CLookTestScene, texels */
const GUCEF::UInt32 RenderTargetSize = 64;

/** The vertical field of view of the camera of CLookTestScene: 60 degrees */
const GUCEF::Float32 RenderFieldOfView = 1.04719755f;

/** The time step of a frame of CLookTestScene::Draw(), seconds */
const GUCEF::Float32 RenderFrameSeconds = 1.0f / 30.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Why nothing is rendered here, empty when it is */
GUCEF::CORE::CString GetNoRenderReason( void );

/** The Ogre systems of the support library with the OpenGL 3+ render system, a headless window and the shader generator */
bool SetUpRenderOgre( const GUCEF::CORE::CString& shaderCachePath = GUCEF::CORE::CString(), bool programCache = true );

void TearDownRenderOgre( void );

/**
 *  A lit material of the metal roughness model of the shader generator (Ogre's Cook Torrance sub render state, the BRDF of
 *  Filament). The generator takes material colours as sRGB encoded and decodes them with the power 2.2, so the colour that
 *  is set is the linear value to the power 1 / 2.2. The specular colour carries the roughness (red) and the metalness.
 */
bool MakePbrMaterial( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& group, GUCEF::Float32 linearAlbedo, GUCEF::Float32 roughness );

/** A material of the GUCEF PBR lighting, the shading model unlit, from a material graph whose output emissive is the constant colour 'emissive' */
bool MakeGraphUnlitMaterial( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& group, const GUCEF::Float32 emissive[ 3 ] );

/** An unlit material that draws the colours of the vertices */
void MakeVertexColourMaterial( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& group );

/**
 *  A lit material of the GUCEF PBR lighting from a material graph of constant outputs, in the shading model 'model' (defaultLit or
 *  clearCoat): no ambient light of its own, both faces drawn. 'clearCoat' and 'clearCoatRoughness' are outputs of the model clearCoat;
 *  a non zero 'anisotropy' adds the outputs anisotropy and 'tangent' (tangent space) to the graph
 */
bool MakeGraphPbrMaterial( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& group, const GUCEF::CORE::CString& model, const GUCEF::Float32 baseColour[ 3 ],
                           GUCEF::Float32 metallic, GUCEF::Float32 roughness, GUCEF::Float32 clearCoat, GUCEF::Float32 clearCoatRoughness,
                           GUCEF::Float32 anisotropy, const GUCEF::Float32 tangent[ 3 ] );

/*-------------------------------------------------------------------------*/

/** Ogre's DFG table of the image based lighting, read on the CPU; bilinear like the sampler of the shader */
class CDfgTable
{
    public:

    bool Load( void );

    /** dfg at the texture coordinate ( NoV, 1 - perceptual roughness ) of RTSLib_IBL.glsl */
    void Sample( GUCEF::Float64 noV, GUCEF::Float64 perceptualRoughness, GUCEF::Float64 dfg[ 2 ] ) const;

    private:

    Ogre::Image m_image;
};

/** The Fresnel of the clear coat layer at the angle of the view, strength 1 (f0 0.04): 0.04 + 0.96 ( 1 - NoV )^5 */
GUCEF::Float64 ClearCoatFresnel( GUCEF::Float64 noV );

/** The f0 of a base layer under a clear coat of strength 1 (Filament f0ClearCoatToSurface, the index of refraction 1.5 to 1.0) */
GUCEF::Float64 F0ClearCoatToSurface( GUCEF::Float64 f0 );

/*-------------------------------------------------------------------------*/

/**
 *  A scene seen from ( 0, 0, 5 ) down the negative z axis (the camera node can be moved) into a 64 x 64 texture of 8 bit
 *  colour; Draw() reads the texture and the high dynamic range scene texture of the compositor of a scene look back
 */
class CLookTestScene
{
    public:

    Ogre::SceneManager* sceneManager;
    Ogre::Camera* camera;
    Ogre::SceneNode* cameraNode;
    Ogre::Viewport* viewport;
    GUCEF::vector< GUCEF::UInt8 > pixels;
    GUCEF::vector< GUCEF::Float32 > hdr;

    explicit CLookTestScene( const char* textureName );

    ~CLookTestScene();

    /** A square of 'size' metres in the plane z = 0 facing +z, centred at ( x, y ), with a colour per vertex */
    void AddSquare( const GUCEF::CORE::CString& material, const GUCEF::CORE::CString& group, GUCEF::Float32 size, GUCEF::Float32 x, GUCEF::Float32 y, const GUCEF::Float32 colour[ 3 ] );

    /** A square of 'size' metres centred at 'centre' facing 'normal' with the texture coordinates 0..1 along 'right' and down 'up' */
    Ogre::SceneNode* AddOrientedSquare( const GUCEF::CORE::CString& material, const GUCEF::CORE::CString& group, GUCEF::Float32 size,
                                        const Ogre::Vector3& centre, const Ogre::Vector3& right, const Ogre::Vector3& up, const GUCEF::Float32 colour[ 3 ] );

    /** A light of a type with a power scale (lux or candela), shining along -z from 'position' */
    Ogre::Light* AddLight( Ogre::Light::LightTypes type, GUCEF::Float32 powerScale, const Ogre::Vector3& position );

    /** One frame: the look is updated, the target drawn and read back, the scene texture of the look too when there is one */
    void Draw( GUCEF::PLUGINGLUE::OGRE::CSceneLook* look );

    /** The 8 bit value of a channel at a pixel */
    GUCEF::Int32 Byte( GUCEF::UInt32 x, GUCEF::UInt32 y, GUCEF::UInt32 channel ) const;

    /** The scene (high dynamic range) value of a channel at a pixel */
    GUCEF::Float32 Hdr( GUCEF::UInt32 x, GUCEF::UInt32 y, GUCEF::UInt32 channel ) const;

    /** The unit world direction of the camera ray through the centre of a pixel */
    Ogre::Vector3 PixelRay( GUCEF::UInt32 x, GUCEF::UInt32 y ) const;

    private:

    CLookTestScene( const CLookTestScene& src );
    CLookTestScene& operator=( const CLookTestScene& src );

    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
    GUCEF::UInt32 m_objectCount;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTRENDERSCENE_H ? */
