/*
 *  pluginglueOGRENEXT: the light of a sky on the materials of a pass, from a picture of the sky in a cube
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#include "pluginglueOGRENEXT_COgreNextQuadTargets.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

class COgreNextSky;

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The light of a sky (COgreNextSky) on all materials of the PBS of GUCEF. The sky without its sun disc is drawn into a cube of CubeSize
 *  texels; the levels of a second cube are its prefilter for rising roughness (GGX), which the reflections read, and its spherical harmonics up
 *  to band 2, which the CPU makes from the cube, give the diffuse light. The formulas are those of CSkyLightCapture of pluginglueOGRE. Both
 *  cubes have the direction ( x, y, z ) of the world at the texel ( x, y, z ), and the colour that the sky has for its lower hemisphere.
 *
 *  Update() makes the picture again when the sun moved by more than the angle of the sky (skyLightRecaptureAngle), after its interval
 *  (skyLightRecaptureInterval), and after Invalidate(). The first picture is there when Update() returns; the harmonics of the later ones
 *  come some frames after, without waiting for the GPU.
 *
 *  Objects with a lightmap get the reflections and not the diffuse light, which their lightmap has. A material with an environment map of
 *  its own keeps that for its reflections.
 *
 *  Register it with COgreNextHlmsPbs::GetListener(). It is on in passes that are drawn while SetActive() is true and there is a picture. The
 *  ambient light of the scene manager is added to it: set that to black
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSkyLight : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 600;
    static const UInt32 CubeSize = 128;
    static const UInt32 CubeLevels = 8;
    static const UInt32 PrefilterSamples = 64;

    /** The pass property of the passes with the sky light, "gucef_sky_light" */
    static const char* const SkyLightProperty;

    COgreNextSkyLight( void );

    virtual ~COgreNextSkyLight();

    /** 'sky' has to stay until Destroy() */
    bool Create( Ogre::SceneManager* sceneManager, const COgreNextSky& sky, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** Between two frames, after the sky was updated */
    bool Update( const Float32 sunDirection[ 3 ], Float32 deltaSeconds, CORE::CString& problem );

    /** The next Update() makes a picture */
    void Invalidate( void );

    /** Factors on the diffuse light and on the reflections, 1 at first */
    void SetIntensity( const Float32 diffuse[ 3 ], Float32 reflection );

    void SetActive( bool isActive );

    bool IsActive( void ) const;

    UInt32 GetCaptureCount( void ) const;

    /** The harmonics of the radiance in the world */
    const MATH::CSphericalHarmonicsL2& GetHarmonics( void ) const;

    Ogre::TextureGpu* GetSourceCube( void ) const;

    Ogre::TextureGpu* GetPrefilteredCube( void ) const;

    /** The direction of the centre of a texel of the cubes */
    static void GetTexelDirection( UInt32 face, UInt32 column, UInt32 row, UInt32 size, Float32 direction[ 3 ] );

    /** The perceptual roughness that a level of the prefiltered cube is made for */
    static Float32 GetLevelRoughness( UInt32 level );

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The harmonics from the texels that came from the GPU */
    void ReadHarmonics( void );

    COgreNextSkyLight( const COgreNextSkyLight& src );              /**< not implemented */
    COgreNextSkyLight& operator=( const COgreNextSkyLight& src );   /**< not implemented */

    private:

    const COgreNextSky* m_sky;
    CORE::CString m_name;
    Ogre::TextureGpu* m_source;
    Ogre::TextureGpu* m_cube;
    Ogre::MaterialPtr m_skyMaterial;
    Ogre::MaterialPtr m_prefilter;
    COgreNextQuadTargets m_passes;
    Ogre::AsyncTextureTicket* m_ticket;
    bool m_isDownloading;
    const Ogre::HlmsSamplerblock* m_samplerblock;
    MATH::CSphericalHarmonicsL2 m_harmonics;
    Float32 m_diffuseFactor[ 3 ];
    Float32 m_reflectionFactor;
    Float32 m_sunDirection[ 3 ];
    Float32 m_secondsSinceCapture;
    bool m_isInvalid;
    UInt32 m_captureCount;
    bool m_isActive;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H ? */
