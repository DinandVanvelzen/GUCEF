/*
 *  pluginglueOGRENEXT: the sky of a look behind the scene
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CCLOUDFIELD_H
#include "gucefMATERIAL_CCloudField.h"
#define GUCEF_MATERIAL_CCLOUDFIELD_H
#endif /* GUCEF_MATERIAL_CCLOUDFIELD_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CSKYCONSTANTS_H
#include "gucefMATERIAL_CSkyConstants.h"
#define GUCEF_MATERIAL_CSKYCONSTANTS_H
#endif /* GUCEF_MATERIAL_CSKYCONSTANTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"
#include "OgreMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

class COgreNextSkyAtmosphere;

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
 *  The sky of a look (MATERIAL::CSceneLookDefinition::SSky) behind everything, with its stars, sun disc and clouds: the kinds atmosphere, gradient,
 *  sphere, cubemap, equirect and unityProcedural, with the formulas of CSkyRenderable of pluginglueOGRE. Its colours are linear light
 *  before the exposure. The kind "mesh" is a mesh of the scene and has nothing to draw here.
 *
 *  The sky is a rectangle at the depth of the far plane in the first render queue, so what is transparent is drawn over it. A cube texture
 *  has the direction ( x, y, z ) of the world at the texel ( x, y, z ).
 *
 *  Set what changed, then Update() before a frame. The atmosphere has to be up to date by then
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSky
{
    public:

    typedef MATERIAL::CSceneLookDefinition::SSky TSky;

    static const UInt8 RenderQueue = 0;

    COgreNextSky( void );

    ~COgreNextSky();

    /**
     *  'atmosphere' has the tables for the skies of MATERIAL::CSkyConstants::NeedsAtmosphere() and has to stay until Destroy(). A sky that is not
     *  'visible' in the scene can still be drawn into a cube
     */
    bool Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, const TSky& sky, const COgreNextSkyAtmosphere* atmosphere, bool visible, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    const TSky& GetSky( void ) const;

    void SetVisible( bool visible );

    /** Towards the sun, and its illuminance above the atmosphere */
    void SetSun( const Float32 direction[ 3 ], const Float32 illuminance[ 3 ] );

    /** On at first */
    void SetCloudsEnabled( bool enabled );

    /** Whether clouds are drawn */
    bool HasClouds( void ) const;

    /** The clouds: set their time and the position of the camera here */
    MATERIAL::CCloudField& GetClouds( void );

    /** NULL without clouds */
    Ogre::TextureGpu* GetCloudShapeVolume( void ) const;

    void Update( void );

    /** A material for COgreNextQuadTargets that draws this sky without its sun disc into a face of a cube: passParams has the face and the texels along its side */
    Ogre::MaterialPtr MakeCubeMaterial( const CORE::CString& name, CORE::CString& problem ) const;

    /** Gives such a material the state of now */
    void UpdateCubeMaterial( const Ogre::MaterialPtr& material ) const;

    private:

    Ogre::MaterialPtr MakeMaterial( const CORE::CString& name, bool forCube, CORE::CString& problem ) const;

    void SetConstants( Ogre::GpuProgramParameters& parameters, bool withSunDisc ) const;

    bool LoadTexture( const CORE::CString& resourceGroup, CORE::CString& problem );

    static Ogre::TextureGpu* MakeVolume( const CORE::CString& name, UInt32 size, const MATERIAL::CCloudNoise::TByteVector& texels );

    COgreNextSky( const COgreNextSky& src );              /**< not implemented */
    COgreNextSky& operator=( const COgreNextSky& src );   /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    const COgreNextSkyAtmosphere* m_atmosphere;
    CORE::CString m_name;
    TSky m_sky;
    MATERIAL::CSkyConstants::EKind m_kind;
    MATERIAL::CCloudField m_clouds;
    bool m_areCloudsEnabled;
    Ogre::TextureGpu* m_texture;            /**< the cube or the panorama */
    bool m_isTextureEncoded;
    Ogre::TextureGpu* m_volumes[ 2 ];       /**< the shape and the detail of the clouds */
    Ogre::MaterialPtr m_material;
    Ogre::Rectangle2D* m_rectangle;
    Float32 m_sunDirection[ 3 ];
    Float32 m_sunIlluminance[ 3 ];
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H ? */
