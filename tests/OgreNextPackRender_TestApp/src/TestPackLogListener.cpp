/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#include "OgreLogManager.h"

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#include "TestPackLogListener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackLogListener::CPackLogListener( void )
    : Ogre::LogListener()
    , m_lock()
    , m_messages()
{GUCEF_TRACE;

    Ogre::LogManager::getSingleton().getDefaultLog()->addListener( this );
}

/*-------------------------------------------------------------------------*/

CPackLogListener::~CPackLogListener()
{GUCEF_TRACE;

    Ogre::LogManager::getSingleton().getDefaultLog()->removeListener( this );
}

/*-------------------------------------------------------------------------*/

void
CPackLogListener::messageLogged( const Ogre::String& message, Ogre::LogMessageLevel lml, bool, const Ogre::String&, bool& )
{GUCEF_TRACE;

    if ( Ogre::LML_CRITICAL != lml )
        return;
    MT::CObjectScopeLock lock( m_lock );
    m_messages.push_back( CORE::ToString( message ) );
}

/*-------------------------------------------------------------------------*/

void
CPackLogListener::Take( CORE::CString::StringVector& messages )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( m_lock );
    messages.insert( messages.end(), m_messages.begin(), m_messages.end() );
    m_messages.clear();
}

/*-------------------------------------------------------------------------*/
