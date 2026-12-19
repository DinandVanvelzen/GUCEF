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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H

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
 *  Fades an object out with the distance from the camera by a pattern of pixels, so that it needs no blending: from the start to the end of the fade
 *  range of its record (COgreNextObjectData::SetFadeRange()) more and more of its pixels are left out. A record with an end of 0 does not fade.
 *  The pixels nearer than the near distance of the record (SetNearDistance()) are left out too.
 *  For materials of COgreNextHlmsPbs; the shaders of objects that do not fade stay as they are. Shadows do not fade.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextDistanceFade
{
    public:

    /** The bit of Renderable::mCustomParameter that says that a renderable fades */
    static const Ogre::uint8 RenderableFlag = 0x20;

    /** The property of the shaders of a renderable that fades */
    static const char* const Property;

    /** Gives a renderable, which has its datablock, the record and the shaders that fade; 0 takes both away */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H ? */
