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

#ifndef GUCEF_OGRENEXT_TESTAPP_CVFSARCHIVEFACTORY_H
#define GUCEF_OGRENEXT_TESTAPP_CVFSARCHIVEFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreArchiveFactory.h"

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  The factory of CVfsArchive for the archive type "GucefVfsTest". Registered with the ArchiveManager of the test.
 */
class CVfsArchiveFactory : public Ogre::ArchiveFactory
{
    public:

    static const char* const ArchiveType;

    explicit CVfsArchiveFactory( GUCEF::VFS::CVFS& vfs );

    virtual ~CVfsArchiveFactory() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    using Ogre::ArchiveFactory::createInstance;

    virtual Ogre::Archive* createInstance( const Ogre::String& name, bool readOnly ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void destroyInstance( Ogre::Archive* archive ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CVfsArchiveFactory( const CVfsArchiveFactory& src );
    CVfsArchiveFactory& operator=( const CVfsArchiveFactory& src );

    private:

    GUCEF::VFS::CVFS& m_vfs;
    Ogre::String m_type;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CVFSARCHIVEFACTORY_H ? */
