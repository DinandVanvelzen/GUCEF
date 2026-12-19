/*
 *  pluginglueOGRE: the hardware skinning of the shader generator for the applications of GUCEF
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H
#define GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#include "OgreMaterial.h"

namespace Ogre { class RenderSystem; }
namespace Ogre { namespace RTShader { class ShaderGenerator; } }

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
 *  Sets the hardware skinning of the shader generator up (the line "hardware_skinning <bones> <weights>" of the
 *  rtshader_system section of a pass):
 *    - the bone limit: a material that asks for more bones is skinned by the CPU. The generator has a limit of 70 bones by
 *      itself, which is what the least capable hardware takes; the limit here comes from the constants that the vertex
 *      programs of the render system have (GetBoneLimitOf()), up to the 256 bones that a sub mesh can address;
 *    - the shadow casters: one material per count of weights, which the generator gives every skinned material that names no
 *      shadow caster of its own. Without them the shadow textures show the mesh in its binding pose. They cast as
 *      "Ogre/TextureShadowCaster" does: opaque, with the culling of the front side view. A material with a cut out texture
 *      or with both sides names a shadow caster of its own.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHardwareSkinningSetup
{
    public:

    static const UInt32 MaxInfluences = 4;              /**< the weights per vertex that the generator can handle */
    static const UInt32 MaxBones = 256;                 /**< the bones that a sub mesh can address */
    static const UInt32 DefaultBoneLimit = 70;          /**< the limit of the generator, which 256 vertex constants hold */

    CHardwareSkinningSetup( void );

    ~CHardwareSkinningSetup();

    /** The bones that fit in the constants of a vertex program besides those of the lighting; DefaultBoneLimit when the render system does not tell */
    static UInt32 GetBoneLimitOf( const Ogre::RenderSystem& renderSystem );

    /**
     *  Sets the limit and makes the shadow casters, for a generator that runs and has its scripts. 'boneLimit' 0 takes the
     *  limit of the render system. False, with the reason in the log, when the shadow casters cannot be made: the limit is
     *  set then
     */
    bool Install( Ogre::RTShader::ShaderGenerator& generator, UInt32 boneLimit );

    /** Sets a limit of 0: every material is skinned by the CPU */
    void InstallDisabled( void );

    /** Takes the shadow casters away and gives the generator its own limit back. The generator and the materials have to be there still */
    void Uninstall( void );

    /** The limit that Install() set, 0 while nothing is installed */
    UInt32 GetBoneLimit( void ) const;

    /** The shadow caster of materials with this count of weights (1 to MaxInfluences), empty while nothing is installed */
    Ogre::MaterialPtr GetShadowCaster( UInt32 influences ) const;

    /** The depth bias of the shadow casters, for an application that gives its own shadow caster one */
    void SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias );

    private:

    CHardwareSkinningSetup( const CHardwareSkinningSetup& src );             /**< not implemented */
    CHardwareSkinningSetup& operator=( const CHardwareSkinningSetup& src );  /**< not implemented */

    private:

    UInt32 m_boneLimit;
    Ogre::MaterialPtr m_shadowCasters[ MaxInfluences ];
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H ? */
