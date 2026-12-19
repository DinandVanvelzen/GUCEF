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

#ifndef GUCEF_OGRENEXT_TESTAPP_CVFSARCHIVE_H
#define GUCEF_OGRENEXT_TESTAPP_CVFSARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreArchive.h"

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
 *  A read only OgreNext archive over a directory of the VFS: the name of the archive is the VFS path of its root.
 *  OgreNext reads no files by itself in this code base, so the test brings this minimal archive for the data of the
 *  OgreNext modules (the HLMS templates and the scripts), which the VFS mounts as module data.
 *  Every name is relative to the root and written with '/'. The listings are made from the VFS when they are asked for.
 */
class CVfsArchive : public Ogre::Archive
{
    public:

    CVfsArchive( const Ogre::String& name     ,
                 const Ogre::String& archType ,
                 GUCEF::VFS::CVFS& vfs        );

    virtual ~CVfsArchive() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool isCaseSensitive( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void load( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void unload( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::DataStreamPtr open( const Ogre::String& filename, bool readOnly = true ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::StringVectorPtr list( bool recursive = true, bool dirs = false ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::FileInfoListPtr listFileInfo( bool recursive = true, bool dirs = false ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::StringVectorPtr find( const Ogre::String& pattern, bool recursive = true, bool dirs = false ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool exists( const Ogre::String& filename ) GUCEF_VIRTUAL_OVERRIDE;

    virtual time_t getModifiedTime( const Ogre::String& filename ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::FileInfoListPtr findFileInfo( const Ogre::String& pattern, bool recursive = true, bool dirs = false ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CVfsArchive( const CVfsArchive& src );
    CVfsArchive& operator=( const CVfsArchive& src );

    /** The names below the root as the VFS lists them, made relative to the root */
    void GetNames( bool recursive, bool dirs, Ogre::StringVector& names ) const;

    /** The name without the root in front of it, empty when the name is not below the root */
    Ogre::String RelativeToRoot( const Ogre::String& name ) const;

    Ogre::String GetVfsPath( const Ogre::String& name ) const;

    private:

    GUCEF::VFS::CVFS& m_vfs;
    Ogre::String m_root;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CVFSARCHIVE_H ? */
