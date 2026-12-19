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

#ifndef GUCEF_OGRENEXT_TESTAPP_CENVIRONMENT_H
#define GUCEF_OGRENEXT_TESTAPP_CENVIRONMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRoot.h"
#include "OgreLogManager.h"
#include "OgreAbiUtils.h"
#include "OgreNULLRenderSystem.h"
#include "OgreGpuProgramManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsUnlit.h"

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "OgreNextTest_CGpuProgramManager.h"
#include "OgreNextTest_CLogListener.h"
#include "OgreNextTest_CThreadListener.h"
#include "OgreNextTest_CVfsArchiveFactory.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  The OgreNext systems that the cases of the test share, in the order OgreNext needs them: the thread listener, the
 *  LogManager with a default log that has no file and forwards to GUCEF logging, the Root, the NULL render system.
 *  Each step is a function of its own, so that the cases are the ones that check what the steps do.
 *  The destroy functions undo their step and may be called without it. The destructor undoes what is left.
 */
class CEnvironment
{
    public:

    CEnvironment( void );

    ~CEnvironment();

    GUCEF::VFS::CVFS& GetVfs( void );

    /** The name of the archive type of the test archives (CVfsArchiveFactory) */
    Ogre::String GetArchiveType( void ) const;

    /** Registers the listener of the threads that OgreNext starts */
    void SetThreadListener( void );

    /** Clears the thread listener again. Do this after the Root is gone: its threads are joined by then */
    void ClearThreadListener( void );

    /** Makes the LogManager and its default log, which has no file and forwards to GUCEF logging */
    void CreateLogManager( void );

    void DestroyLogManager( void );

    /** Makes the Root with the ABI cookie of this build and the default (empty) file names */
    void CreateRoot( void );

    void DestroyRoot( void );

    /** Makes the NULL render system and adds it to the Root. The Root does not own it */
    void CreateRenderSystem( void );

    void DestroyRenderSystem( void );

    /**
     *  Makes the GpuProgramManager. The NULL render system has none, and the scripts of the media declare programs, which
     *  they register with it. It is deleted before the Root, as the resource managers need the ResourceGroupManager
     */
    void CreateGpuProgramManager( void );

    /** Registers the archive factory of the test with the ArchiveManager of the Root */
    void AddArchiveFactory( void );

    CThreadListener& GetThreadListener( void );

    CLogListener& GetLogListener( void );

    Ogre::LogManager* GetLogManager( void );

    Ogre::Root* GetRoot( void );

    Ogre::NULLRenderSystem* GetRenderSystem( void );

    /** The HLMS implementations that the HLMS case made. The HlmsManager owns them */
    void SetHlms( Ogre::HlmsPbs* pbs, Ogre::HlmsUnlit* unlit );

    Ogre::HlmsPbs* GetHlmsPbs( void );

    Ogre::HlmsUnlit* GetHlmsUnlit( void );

    private:

    CEnvironment( const CEnvironment& src );
    CEnvironment& operator=( const CEnvironment& src );

    private:

    GUCEF::VFS::CVFS& m_vfs;
    CThreadListener m_threadListener;
    CLogListener m_logListener;
    CVfsArchiveFactory m_archiveFactory;
    Ogre::LogManager* m_logManager;
    Ogre::Root* m_root;
    Ogre::NULLRenderSystem* m_renderSystem;
    CGpuProgramManager* m_gpuProgramManager;
    Ogre::HlmsPbs* m_hlmsPbs;
    Ogre::HlmsUnlit* m_hlmsUnlit;
    bool m_threadListenerSet;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CENVIRONMENT_H ? */
