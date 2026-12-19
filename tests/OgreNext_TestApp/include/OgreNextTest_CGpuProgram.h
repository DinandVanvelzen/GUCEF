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

#ifndef GUCEF_OGRENEXT_TESTAPP_CGPUPROGRAM_H
#define GUCEF_OGRENEXT_TESTAPP_CGPUPROGRAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreGpuProgram.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  A GPU program that holds the declaration of a program of a script and nothing else. The NULL render system compiles
 *  no shader, so the programs the scripts of the media declare are only kept.
 */
class CGpuProgram : public Ogre::GpuProgram
{
    public:

    CGpuProgram( Ogre::ResourceManager* creator ,
                 const Ogre::String& name       ,
                 Ogre::ResourceHandle handle    ,
                 const Ogre::String& group      ,
                 bool isManual                  ,
                 Ogre::ManualResourceLoader* loader );

    virtual ~CGpuProgram() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getLanguage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void loadFromSource( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void unloadImpl( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGpuProgram( const CGpuProgram& src );
    CGpuProgram& operator=( const CGpuProgram& src );
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CGPUPROGRAM_H ? */
