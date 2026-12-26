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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"

#ifndef GUCEF_CONFIG_H
#include "gucef_config.h"
#define GUCEF_CONFIG_H
#endif /* GUCEF_CONFIG_H ? */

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
 *  Shows a part of the pixels of an object, by one pattern for all objects: the ones whose value of the pattern lies between the two limits of the record of the
 *  object (COgreNextObjectData::SetLevelWindow()). Two levels of detail with neighbouring limits together show every pixel once, so that one takes the place of the
 *  other without blending. In shadow maps the record has limits of their own. A caster without an alpha test has no pixel shader: it casts its whole shadow
 *  unless its window is empty.
 *
 *  An object with a sway (COgreNextObjectData::SetSway()) bends in the wind of COgreNextGraphPassData, in shadow maps too. The bend goes by the place in the world alone, so all
 *  levels of an object bend alike.
 *
 *  For materials of COgreNextHlmsPbs; the shaders of other objects stay as they are.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextLevelFade
{
    public:

    /** The bit of Renderable::mCustomParameter that says that a renderable has a window */
    static const Ogre::uint8 RenderableFlag = 0x10;

    /** The property of the shaders of a renderable with a window */
    static const char* const Property;

    /** Gives a renderable, which has its datablock, the record and the shaders of the window; 0 takes both away */
    static void Assign( Ogre::Renderable& renderable, UInt32 record );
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H ? */
