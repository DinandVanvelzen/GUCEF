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

#ifndef GUCEF_OGRENEXT_TESTAPP_CGPUPROGRAMMANAGER_H
#define GUCEF_OGRENEXT_TESTAPP_CGPUPROGRAMMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreGpuProgramManager.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  The GpuProgramManager of a render system that has no programs. OgreNext makes it in the render systems that compile
 *  shaders; the NULL render system has none, and the scripts of the media need one to register their program
 *  declarations with.
 */
class CGpuProgramManager : public Ogre::GpuProgramManager
{
    public:

    CGpuProgramManager( void );

    virtual ~CGpuProgramManager() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual Ogre::Resource* createImpl( const Ogre::String& name                 ,
                                        Ogre::ResourceHandle handle              ,
                                        const Ogre::String& group                ,
                                        bool isManual                            ,
                                        Ogre::ManualResourceLoader* loader       ,
                                        const Ogre::NameValuePairList* params    ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::Resource* createImpl( const Ogre::String& name                 ,
                                        Ogre::ResourceHandle handle              ,
                                        const Ogre::String& group                ,
                                        bool isManual                            ,
                                        Ogre::ManualResourceLoader* loader       ,
                                        Ogre::GpuProgramType gptype              ,
                                        const Ogre::String& syntaxCode           ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGpuProgramManager( const CGpuProgramManager& src );
    CGpuProgramManager& operator=( const CGpuProgramManager& src );
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CGPUPROGRAMMANAGER_H ? */
