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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRENEXT_COgreNextThreadCurrentContextOwner.h"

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

COgreNextThreadCurrentContextOwner::COgreNextThreadCurrentContextOwner( void )
    : CORE::CIThreadCurrentContextOwner()
    , m_name( "OgreNext" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextThreadCurrentContextOwner::~COgreNextThreadCurrentContextOwner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextThreadCurrentContextOwner::ReleaseThreadCurrentContext( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root )
        return;
    Ogre::RenderSystem* renderSystem = root->getRenderSystem();
    if ( GUCEF_NULL == renderSystem )
        return;

    try
    {
        renderSystem->preExtraThreadsStarted();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextThreadCurrentContextOwner: The render system failed to release its context: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextThreadCurrentContextOwner::RestoreThreadCurrentContext( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root )
        return;
    Ogre::RenderSystem* renderSystem = root->getRenderSystem();
    if ( GUCEF_NULL == renderSystem )
        return;

    try
    {
        renderSystem->postExtraThreadsStarted();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextThreadCurrentContextOwner: The render system failed to make its context current: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextThreadCurrentContextOwner::GetThreadCurrentContextOwnerName( void ) const
{GUCEF_TRACE;

    return m_name;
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
