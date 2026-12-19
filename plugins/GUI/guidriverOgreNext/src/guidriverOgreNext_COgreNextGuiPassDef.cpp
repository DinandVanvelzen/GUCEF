/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "guidriverOgreNext_COgreNextGuiPassDef.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGuiPassDef::COgreNextGuiPassDef( Ogre::CompositorTargetDef* parentTargetDef, bool isOverlayWorkspacePass )
    : Ogre::CompositorPassDef( Ogre::PASS_CUSTOM, parentTargetDef )
    , m_isOverlayWorkspacePass( isOverlayWorkspacePass )
{GUCEF_TRACE;

    // the load actions must all be Load: the scissor and stencil changes of the overlays begin the render pass
    // descriptor again inside the pass, and a Clear would clear again on each begin
    setAllLoadActions( Ogre::LoadAction::Load );
}

/*-------------------------------------------------------------------------*/

COgreNextGuiPassDef::~COgreNextGuiPassDef()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiPassDef::IsOverlayWorkspacePass( void ) const
{GUCEF_TRACE;

    return m_isOverlayWorkspacePass;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
