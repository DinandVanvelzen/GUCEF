/*
 *  pluginglueOGRE: Whether a render target keeps high dynamic range colours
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

#include "OgrePixelFormat.h"
#include "OgreRenderTarget.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#include "pluginglueOGRE_CHdrRenderPath.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CHdrRenderPath::IsHdrTarget( const Ogre::RenderTarget* target )
{GUCEF_TRACE;

    if ( GUCEF_NULL == target )
        return false;
    const Ogre::PixelFormat format = target->suggestPixelFormat();
    return Ogre::PixelUtil::isFloatingPoint( format );
}

/*-------------------------------------------------------------------------*/

float
CHdrRenderPath::GetOutputUniform( const Ogre::RenderTarget* target )
{GUCEF_TRACE;

    return IsHdrTarget( target ) ? 1.0f : 0.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
