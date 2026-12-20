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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsUnlit.h>

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#include "pluginglueOGRENEXT_COgreNextGraphPassData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHPASSDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H
#include "pluginglueOGRENEXT_COgreNextHlmsListener.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUNLITPASSDATA_H
#include "pluginglueOGRENEXT_COgreNextUnlitPassData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUNLITPASSDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUNLITPASSDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
 *  The Unlit of OgreNext with the air of the look of a scene: the height fog, the volumetric fog and the aerial perspective, with the light of the
 *  sun that the clouds let through, on the materials without light. Its type is HLMS_UNLIT, so datablocks, material files and scenes are
 *  those of the stock HLMS. In passes without such a feature the shaders are those of the stock HLMS.
 *
 *  What the air does follows the blending of the datablock:
 *  - a material that replaces or covers the picture is dimmed and gets the light of the air, by its opacity when that is in its colour,
 *  - one that adds to the picture is only dimmed, because the light of the air is on what is behind it,
 *  - one that multiplies the picture goes to the factor that changes nothing.
 *
 *  Objects with an identity projection, which are drawn in the space of the picture, and datablocks with SetIsInAir( false ) get none.
 *
 *  Pass features: the list of GetListener(), for COgreNextHeightFog, COgreNextCloudShadow, COgreNextAerialPerspective and
 *  COgreNextVolumetricFog. They take the direction to the sun from GetGraphPassData(). Their textures are in the slots before those of the
 *  datablocks.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextHlmsUnlit : public Ogre::HlmsUnlit
{
    public:

    /** The folder with the hooks of the Unlit below the data files of the module pluginglueOGRENEXT */
    static const char* const LibraryFolder;

    /** The folder with the pieces that the Unlit and the PBS of GUCEF share */
    static const char* const AirLibraryFolder;

    COgreNextHlmsUnlit( Ogre::Archive* dataFolder, Ogre::ArchiveVec* libraryFolders );

    virtual ~COgreNextHlmsUnlit();

    /** The Unlit of GUCEF that a HLMS manager has, NULL when it has none or the stock one */
    static COgreNextHlmsUnlit* Get( Ogre::HlmsManager* hlmsManager );

    /** The list of the features of the passes */
    COgreNextHlmsListener& GetListener( void );

    /** What the features read of a pass, as in the PBS. The sun is the one thing of it that has to be set */
    COgreNextGraphPassData& GetGraphPassData( void );

    /** Whether a datablock gets the air of the scene (default true), for the lines and marks of tools */
    void SetIsInAir( Ogre::HlmsDatablock& datablock, bool isInAir );

    bool IsInAir( const Ogre::HlmsDatablock& datablock ) const;

    virtual Ogre::HlmsCache preparePassHash( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void setupRootLayout( Ogre::RootLayout& rootLayout ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void calculateHashForPreCreate( Ogre::Renderable* renderable, Ogre::PiecesMap* inOutPieces ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyPropertiesMergedPreGenerationStep( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::HlmsDatablock* createDatablockImpl( Ogre::IdString datablockName, const Ogre::HlmsMacroblock* macroblock, const Ogre::HlmsBlendblock* blendblock, const Ogre::HlmsParamVec& paramVec ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::set< const Ogre::HlmsDatablock* > TDatablockSet;

    COgreNextHlmsUnlit( const COgreNextHlmsUnlit& src );              /**< not implemented */
    COgreNextHlmsUnlit& operator=( const COgreNextHlmsUnlit& src );   /**< not implemented */

    private:

    COgreNextHlmsListener m_listener;
    COgreNextGraphPassData m_graphPassData;
    COgreNextUnlitPassData m_passData;
    TDatablockSet m_datablocksWithoutAir;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H ? */
