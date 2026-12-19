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

#include "OgreNextTest_CGpuProgram.h"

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

CGpuProgram::CGpuProgram( Ogre::ResourceManager* creator ,
                          const Ogre::String& name       ,
                          Ogre::ResourceHandle handle    ,
                          const Ogre::String& group      ,
                          bool isManual                  ,
                          Ogre::ManualResourceLoader* loader )
    : Ogre::GpuProgram( creator, name, handle, group, isManual, loader )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGpuProgram::~CGpuProgram()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGpuProgram::getLanguage( void ) const
{GUCEF_TRACE;

    return mSyntaxCode;
}

/*-------------------------------------------------------------------------*/

void
CGpuProgram::loadFromSource( void )
{GUCEF_TRACE;

    // nothing is compiled: the program is not supported by the NULL render system and is never used
}

/*-------------------------------------------------------------------------*/

void
CGpuProgram::unloadImpl( void )
{GUCEF_TRACE;

}

}

/*-------------------------------------------------------------------------*/
