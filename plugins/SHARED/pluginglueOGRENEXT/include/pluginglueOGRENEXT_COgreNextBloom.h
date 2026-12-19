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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"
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

/**
 *  Bloom in a node of the compositor of OgreNext: the scene is drawn into a float texture, its bright part spreads over a pyramid of
 *  six levels, and the scene times the exposure plus the bloom goes to the target. The filter is that of CSceneLookBloom of
 *  pluginglueOGRE (the compositor GucefSceneLook/Bloom), so the same settings look the same on both lines.
 *
 *  The owner of a node definition calls Prepare(), AddTextures(), reserves GetTargetPassCount() target passes besides its own, draws its
 *  scene into the target SceneTextureName and calls AddPasses() with the name of the target that gets the picture. The materials belong
 *  to this object: the workspace goes before it, or before Release(). The programs are data of this module (data/shaders/GucefBloom*).
 *  Use from the thread that renders
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextBloom
{
    public:

    static const char* const SceneTextureName;      /**< "gucefBloomScene": the local texture that the scene is drawn into, with a depth buffer */

    static const char* const BloomTextureName;      /**< "gucefBloomUp0": the local texture with the bloom, at half the size, without the intensity */

    COgreNextBloom( void );

    ~COgreNextBloom();

    /** The scene and its bloom are multiplied by 2 to the power of this; 0 at first */
    void SetExposureEv( Float32 exposureEv );
    Float32 GetExposureEv( void ) const;

    /** The strength of the bloom in the picture; 0.675 at first */
    void SetIntensity( Float32 intensity );
    Float32 GetIntensity( void ) const;

    /** The luminance above which a colour blooms, -1 for every colour; 1 at first, so that only what is brighter than white does */
    void SetThreshold( Float32 threshold );
    Float32 GetThreshold( void ) const;

    /** How far the light spreads, 0 to 1; 0.7 at first */
    void SetScatter( Float32 scatter );
    Float32 GetScatter( void ) const;

    /**
     *  The name of a texture of the node with the adapted exposure (COgreNextExposureMeter), which multiplies that of SetExposureEv(). Empty
     *  at first, for none. Before AddPasses() and AddPyramidPasses()
     */
    void SetExposureTexture( const CORE::CString& name );

    /** Makes the programs and the materials with the settings as they are, under names that start with 'prefix'. False with the reason */
    bool Prepare( const CORE::CString& prefix, CORE::CString& problem );

    bool IsPrepared( void ) const;

    /** Gives the materials the settings as they are: the workspace stays */
    void Update( void );

    /** Takes the materials away */
    void Release( void );

    /** Without the levels only the one that the scene is drawn into */
    void AddTextures( Ogre::CompositorNodeDef& node, bool withLevels = true ) const;

    static UInt32 GetTargetPassCount( void );

    void AddPasses( Ogre::CompositorNodeDef& node, const CORE::CString& targetName ) const;

    /** The bloom alone, in the texture BloomTextureName: one target pass less than AddPasses() has */
    void AddPyramidPasses( Ogre::CompositorNodeDef& node ) const;

    private:

    enum EPass
    {
        PASS_PREFILTER = 0,
        PASS_DOWN,
        PASS_UP,
        PASS_COMPOSITE,
        PASS_COUNT
    };

    COgreNextBloom( const COgreNextBloom& src );               /**< not implemented */
    COgreNextBloom& operator=( const COgreNextBloom& src );    /**< not implemented */

    private:

    CORE::CString GetMaterialName( Int32 pass ) const;

    CORE::CString m_prefix;                 /**< empty while there are no materials */
    CORE::CString m_exposureTexture;
    Ogre::MaterialPtr m_materials[ PASS_COUNT ];
    Float32 m_exposureEv;
    Float32 m_intensity;
    Float32 m_threshold;
    Float32 m_scatter;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H ? */
