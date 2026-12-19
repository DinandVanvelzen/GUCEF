/*
 *  AssetWorkbenchStageOGRENEXT: the stage frame callback adapter of the cook target "ogrenext"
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

#include "AssetWorkbenchStageOGRENEXT_COgreNextFrameCallbackAdapter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextFrameCallbackAdapter::COgreNextFrameCallbackAdapter( ASSETWORKBENCH::CIStageFrameCallback& callback )
    : Ogre::FrameListener()
    , m_callback( callback )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextFrameCallbackAdapter::~COgreNextFrameCallbackAdapter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextFrameCallbackAdapter::frameStarted( const Ogre::FrameEvent& evt )
{GUCEF_TRACE;

    m_callback.OnStageFrameStarted( (Float32) evt.timeSinceLastFrame );
    return true;
}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCH::CIStageFrameCallback&
COgreNextFrameCallbackAdapter::GetCallback( void ) const
{GUCEF_TRACE;

    return m_callback;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
