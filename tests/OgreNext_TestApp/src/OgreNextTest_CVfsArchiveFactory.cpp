/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include "OgreNextTest_CVfsArchive.h"
#include "OgreNextTest_CVfsArchiveFactory.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CVfsArchiveFactory::ArchiveType = "GucefVfsTest";

/*-------------------------------------------------------------------------*/

CVfsArchiveFactory::CVfsArchiveFactory( GUCEF::VFS::CVFS& vfs )
    : Ogre::ArchiveFactory()
    , m_vfs( vfs )
    , m_type( ArchiveType )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVfsArchiveFactory::~CVfsArchiveFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVfsArchiveFactory::getType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

Ogre::Archive*
CVfsArchiveFactory::createInstance( const Ogre::String& name, bool readOnly )
{GUCEF_TRACE;

    return OGRE_NEW CVfsArchive( name, m_type, m_vfs );
}

/*-------------------------------------------------------------------------*/

void
CVfsArchiveFactory::destroyInstance( Ogre::Archive* archive )
{GUCEF_TRACE;

    OGRE_DELETE archive;
}

}

/*-------------------------------------------------------------------------*/
