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

#include "OgreResourceGroupManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextTest_CGpuProgram.h"
#include "OgreNextTest_CGpuProgramManager.h"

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

CGpuProgramManager::CGpuProgramManager( void )
    : Ogre::GpuProgramManager()
{GUCEF_TRACE;

    Ogre::ResourceGroupManager::getSingleton()._registerResourceManager( mResourceType, this );
}

/*-------------------------------------------------------------------------*/

CGpuProgramManager::~CGpuProgramManager()
{GUCEF_TRACE;

    Ogre::ResourceGroupManager::getSingleton()._unregisterResourceManager( mResourceType );
}

/*-------------------------------------------------------------------------*/

Ogre::Resource*
CGpuProgramManager::createImpl( const Ogre::String& name                 ,
                                Ogre::ResourceHandle handle              ,
                                const Ogre::String& group                ,
                                bool isManual                            ,
                                Ogre::ManualResourceLoader* loader       ,
                                const Ogre::NameValuePairList* params    )
{GUCEF_TRACE;

    return OGRE_NEW CGpuProgram( this, name, handle, group, isManual, loader );
}

/*-------------------------------------------------------------------------*/

Ogre::Resource*
CGpuProgramManager::createImpl( const Ogre::String& name                 ,
                                Ogre::ResourceHandle handle              ,
                                const Ogre::String& group                ,
                                bool isManual                            ,
                                Ogre::ManualResourceLoader* loader       ,
                                Ogre::GpuProgramType gptype              ,
                                const Ogre::String& syntaxCode           )
{GUCEF_TRACE;

    return OGRE_NEW CGpuProgram( this, name, handle, group, isManual, loader );
}

}

/*-------------------------------------------------------------------------*/
