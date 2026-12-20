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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHEIGHTFOG_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHEIGHTFOG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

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
 *  The fog of the look of a scene (MATERIAL::CSceneLookDefinition::SFog) for all materials of the PBS of GUCEF: exponential height fog with two
 *  layers in closed form and an inscattering towards the sun, squared exponential or linear fog. The formulas are those of
 *  CHeightFogSubRenderState of pluginglueOGRE. The sun is that of COgreNextGraphPassData::SetSun().
 *
 *  Register it with COgreNextHlmsPbs::GetListener() and COgreNextHlmsUnlit::GetListener(), one at a time per pass: the shaders have the fog of one. It is off in passes that
 *  are drawn while SetActive() is false. Shadow maps and passes of depth or normals have no fog. Low level
 *  materials get none.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextHeightFog : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 1000;

    COgreNextHeightFog( void );

    virtual ~COgreNextHeightFog();

    void SetFog( const MATERIAL::CSceneLookDefinition::SFog& fog );

    /** The share of the light of the sun that the clouds let through to the camera, 1 at first. A cloud shadow (COgreNextCloudShadow) replaces it by that along the ray */
    void SetSunTransmittance( Float32 transmittance );

    void SetActive( bool isActive );

    /** Whether the pass that is drawn next has fog */
    bool IsActive( void ) const;

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextHeightFog( const COgreNextHeightFog& src );              /**< not implemented */
    COgreNextHeightFog& operator=( const COgreNextHeightFog& src );   /**< not implemented */

    private:

    MATERIAL::CSceneLookDefinition::SFog m_fog;
    Float32 m_sunTransmittance;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHEIGHTFOG_H ? */
