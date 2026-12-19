/*
 *  pluginglueOGRE: the look up textures of the atmosphere: transmittance, multiple scattering, sky view and aerial perspective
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#include "pluginglueOGRE_CFullscreenTriangle.h"
#define GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H ? */

#include "OgreTexture.h"
#include "OgreMaterial.h"
#include "OgreGpuProgramParams.h"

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
 *  The look up textures of the atmosphere model of Hillaire 2020 ("A Scalable and Production Ready Sky and Atmosphere
 *  Rendering Technique"), made with full screen passes into render textures of 16 bit floats: the transmittance to the
 *  top of the atmosphere (256 x 64), the multiple scattering per unit of sun illuminance (32 x 32), the sky view seen from
 *  the camera height per unit of sun illuminance (192 x 108) and the aerial perspective (32 slices of 32 x 32 kept side by
 *  side as an atlas of 1024 x 32, so no 3D render target is needed: the inscattering per unit of sun illuminance and the
 *  mean transmittance from the camera to the end of each slice, for the view directions relative to the sun). The
 *  transmittance and the multiple scattering are made again only when SetAtmosphere() changed the parameters; the sky view
 *  and the aerial perspective on every Update(). The materials are "GucefAtmosphere/<table>" of "GucefSky.material", the
 *  shader is "GucefAtmosphere_ps.glsl" with "GucefAtmosphereCommon.glsl" (the parameterisations of the tables) in the data
 *  of the module. The shaders work in kilometres; the parameters of the sky are SI units (metres, per metre).
 *
 *  The atmosphere is that of MATERIAL::CAtmosphereModel, whose CPU integrals are the reference of the tables: the transmittance
 *  table holds MATERIAL::CAtmosphereModel::Transmittance(), the multiple scattering table MATERIAL::CAtmosphereModel::MultipleScattering(), the
 *  sky view table MATERIAL::CAtmosphereModel::SkyLuminance() and the aerial perspective SkyLuminance() up to the slice distance.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CAtmosphereLuts
{
    public:

    enum ETable
    {
        TABLE_TRANSMITTANCE = 0,
        TABLE_MULTI_SCATTERING,
        TABLE_SKY_VIEW,
        TABLE_AERIAL_PERSPECTIVE,
        TABLE_COUNT
    };

    static const UInt32 TransmittanceWidth = 256;
    static const UInt32 TransmittanceHeight = 64;
    static const UInt32 MultiScatteringSize = 32;
    static const UInt32 SkyViewWidth = 192;
    static const UInt32 SkyViewHeight = 108;
    static const UInt32 AerialPerspectiveSlices = 32;     /**< and 32 x 32 texels per slice */
    static const Float32 DefaultAerialPerspectiveDistance;  /**< 32,000 metres */

    CAtmosphereLuts( void );

    ~CAtmosphereLuts();

    /** Makes the textures and passes in 'resourceGroup'; 'sceneManager' draws the passes */
    bool Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Sets the atmosphere; the transmittance and multiple scattering are made again on the next Update() */
    bool SetAtmosphere( const MATERIAL::CSceneLookDefinition::SSky& sky, CORE::CString& problem );

    /**
     *  Makes the textures that are out of date: the sky view for the sun direction (unit vector towards the sun, up is +Y)
     *  and the camera altitude in metres, the aerial perspective for the view distances up to 'maxDistance' metres
     *  (0 or less: DefaultAerialPerspectiveDistance).
     */
    bool Update( const Float32 sunDirection[ 3 ], Float32 cameraAltitude, Float32 maxDistance, CORE::CString& problem );

    /** Removes the textures and passes */
    void Destroy( void );

    bool IsCreated( void ) const;

    /** Counts up whenever SetAtmosphere() changed the parameters: lets users of the textures see that they changed */
    UInt32 GetRevision( void ) const;

    const Ogre::TexturePtr& GetTransmittanceLut( void ) const;

    const Ogre::TexturePtr& GetMultiScatteringLut( void ) const;

    const Ogre::TexturePtr& GetSkyViewLut( void ) const;

    const Ogre::TexturePtr& GetAerialPerspectiveAtlas( void ) const;

    /** The atmosphere of the last SetAtmosphere() */
    const MATERIAL::CSceneLookDefinition::SSky& GetAtmosphere( void ) const;

    /** The camera altitude in metres and the aerial perspective distance in metres of the last Update() */
    Float32 GetCameraAltitude( void ) const;

    Float32 GetAerialPerspectiveDistance( void ) const;

    /**
     *  Writes the atmosphere constants of the shaders (atmoRadii, atmoRayleigh, atmoMieScattering, atmoMieExtinction,
     *  atmoOzone, atmoOzoneShape, atmoGround, atmoView, atmoSun; see GucefAtmosphereCommon.glsl) into the parameters of
     *  a program that includes GucefAtmosphereCommon.glsl; constants the program lacks are left out (the parameters are set to
     *  ignore missing constants)
     */
    void SetShaderConstants( Ogre::GpuProgramParameters& parameters ) const;

    private:

    CAtmosphereLuts( const CAtmosphereLuts& src );              /**< not implemented */
    CAtmosphereLuts& operator=( const CAtmosphereLuts& src );   /**< not implemented */

    /** Draws the pass of a table into its texture */
    bool DrawTable( ETable table, CORE::CString& problem );

    Ogre::SceneManager* m_sceneManager;
    CORE::CString m_resourceGroup;
    MATERIAL::CSceneLookDefinition::SSky m_sky;
    Ogre::TexturePtr m_transmittance;
    Ogre::TexturePtr m_multiScattering;
    Ogre::TexturePtr m_skyView;
    Ogre::TexturePtr m_aerialPerspective;
    Ogre::MaterialPtr m_materials[ TABLE_COUNT ];
    Ogre::Viewport* m_viewports[ TABLE_COUNT ];
    CFullscreenTriangle m_triangle;
    Float32 m_sunDirection[ 3 ];
    Float32 m_cameraAltitude;
    Float32 m_maxDistance;
    UInt32 m_revision;
    bool m_isBaseDirty;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */
