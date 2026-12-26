/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgreMaterial.h"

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

class COgreNextHlmsPbs;

/**
 *  The light that spreads below the surface of the materials with the shading model subsurfaceProfile: a separable blur in the picture with the kernel of the
 *  profile (COgreNextSubsurfaceKernels), as in CSubsurfaceCompositor of pluginglueOGRE.
 *
 *  The scene is drawn as always. Another pass draws the objects with such a material again, only with their diffuse light (the property
 *  gucef_subsurface_split of the PBS of GUCEF), and what the blur changes of that light is added to the picture. UpdateObjects() therefore puts these objects
 *  into render queues of their own: V2Queue, or V1Queue for the objects of the namespace v1. Objects in a queue from 200 on, which are drawn after the
 *  opaque scene, and those in the queues of COgreNextOutline stay where they are and are lit without the blur.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSubsurface : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 1300;
    static const UInt8 V2Queue = 20;
    static const UInt8 V1Queue = 120;

    static const char* const LightTextureName;

    COgreNextSubsurface( void );

    virtual ~COgreNextSubsurface();

    bool Create( const CORE::CString& name, CORE::CString& problem );

    void Release( void );

    bool IsCreated( void ) const;

    /** Whether there are materials with a profile in the PBS. Puts their objects into the queues */
    bool UpdateObjects( const COgreNextHlmsPbs& hlms );

    /** The texture of the light uses the depth buffer 'depth' of the node */
    static void AddTextures( Ogre::CompositorNodeDef& node, const char* depth );

    /** The two passes of the objects, whose identifier is 'identifier'. 'occlusion' is a texture that their materials read, or NULL. SetActive() has to be true for them alone */
    static void AddScenePasses( Ogre::CompositorNodeDef& node, UInt32 identifier, const CORE::CString& shadowNode, const char* occlusion );

    /** The blur, added to 'scene' */
    void AddBlurPasses( Ogre::CompositorNodeDef& node, const char* viewDepth, const char* scene ) const;

    void Update( const Ogre::Camera& camera, const COgreNextHlmsPbs& hlms, UInt32 width, UInt32 height );

    /** Whether the passes that are drawn have the diffuse light of the profiles alone */
    void SetActive( bool isActive );

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextSubsurface( const COgreNextSubsurface& src );              /**< not implemented */
    COgreNextSubsurface& operator=( const COgreNextSubsurface& src );   /**< not implemented */

    private:

    CORE::CString m_name;
    Ogre::MaterialPtr m_materials[ 2 ];                                 /**< the blur along x, the one along y less the light itself */
    GUCEF::vector< Ogre::IdString > m_datablocks;
    UInt32 m_changeCount;                                               /**< of the materials of the PBS that m_datablocks is from */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H ? */
