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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreHlmsDatablock.h"
#include "OgreRenderable.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H
#include "pluginglueOGRENEXT_COgreNextDistanceFade.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#include "pluginglueOGRENEXT_COgreNextObjectDataBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextDistanceFade::Property = "gucef_distance_fade";

/*-------------------------------------------------------------------------*/

void
COgreNextDistanceFade::Assign( Ogre::Renderable& renderable, UInt32 record )
{GUCEF_TRACE;

    COgreNextObjectDataBuffer::Assign( renderable, record );
    const Ogre::uint8 flags = 0 != record ? (Ogre::uint8) ( renderable.mCustomParameter | RenderableFlag ) : (Ogre::uint8) ( renderable.mCustomParameter & ~RenderableFlag );
    if ( flags == renderable.mCustomParameter )
        return;
    renderable.mCustomParameter = flags;
    // the HLMS looks at the flag when a renderable gets its datablock
    Ogre::HlmsDatablock* datablock = renderable.getDatablock();
    if ( GUCEF_NULL == datablock )
        return;
    renderable._setNullDatablock();
    renderable.setDatablock( datablock );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
