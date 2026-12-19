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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreArchiveManager.h"
#include "Threading/OgreThreads.h"

#include "OgreNextTest_CEnvironment.h"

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

CEnvironment::CEnvironment( void )
    : m_vfs( GUCEF::VFS::CVfsGlobal::Instance()->GetVfs() )
    , m_threadListener()
    , m_logListener()
    , m_archiveFactory( m_vfs )
    , m_logManager( GUCEF_NULL )
    , m_root( GUCEF_NULL )
    , m_renderSystem( GUCEF_NULL )
    , m_gpuProgramManager( GUCEF_NULL )
    , m_hlmsPbs( GUCEF_NULL )
    , m_hlmsUnlit( GUCEF_NULL )
    , m_threadListenerSet( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvironment::~CEnvironment()
{GUCEF_TRACE;

    DestroyRoot();
    DestroyRenderSystem();
    DestroyLogManager();
    ClearThreadListener();
}

/*-------------------------------------------------------------------------*/

GUCEF::VFS::CVFS&
CEnvironment::GetVfs( void )
{GUCEF_TRACE;

    return m_vfs;
}

/*-------------------------------------------------------------------------*/

Ogre::String
CEnvironment::GetArchiveType( void ) const
{GUCEF_TRACE;

    return m_archiveFactory.getType();
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::SetThreadListener( void )
{GUCEF_TRACE;

    Ogre::Threads::SetThreadListener( &m_threadListener );
    m_threadListenerSet = true;
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::ClearThreadListener( void )
{GUCEF_TRACE;

    if ( m_threadListenerSet )
    {
        Ogre::Threads::SetThreadListener( GUCEF_NULL );
        m_threadListenerSet = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::CreateLogManager( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_logManager )
        return;

    m_logManager = OGRE_NEW Ogre::LogManager();

    // a logical log: no file is written, so the listener is where the messages go
    Ogre::Log* log = m_logManager->createLog( "OgreNext_TestApp", true, false, true );
    log->addListener( &m_logListener );
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::DestroyLogManager( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_logManager )
        return;

    Ogre::Log* log = m_logManager->getDefaultLog();
    if ( GUCEF_NULL != log )
        log->removeListener( &m_logListener );
    OGRE_DELETE m_logManager;
    m_logManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::CreateRoot( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_root )
        return;

    const Ogre::AbiCookie abiCookie = Ogre::generateAbiCookie();
    m_root = OGRE_NEW Ogre::Root( &abiCookie );
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::DestroyRoot( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_root )
        return;

    m_hlmsPbs = GUCEF_NULL;
    m_hlmsUnlit = GUCEF_NULL;
    OGRE_DELETE m_gpuProgramManager;
    m_gpuProgramManager = GUCEF_NULL;
    OGRE_DELETE m_root;
    m_root = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::CreateRenderSystem( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_renderSystem || GUCEF_NULL == m_root )
        return;

    m_renderSystem = OGRE_NEW Ogre::NULLRenderSystem();
    m_root->addRenderSystem( m_renderSystem );
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::DestroyRenderSystem( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem )
        return;

    OGRE_DELETE m_renderSystem;
    m_renderSystem = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::CreateGpuProgramManager( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_gpuProgramManager && GUCEF_NULL != m_root )
        m_gpuProgramManager = OGRE_NEW CGpuProgramManager();
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::AddArchiveFactory( void )
{GUCEF_TRACE;

    Ogre::ArchiveManager::getSingleton().addArchiveFactory( &m_archiveFactory );
}

/*-------------------------------------------------------------------------*/

CThreadListener&
CEnvironment::GetThreadListener( void )
{GUCEF_TRACE;

    return m_threadListener;
}

/*-------------------------------------------------------------------------*/

CLogListener&
CEnvironment::GetLogListener( void )
{GUCEF_TRACE;

    return m_logListener;
}

/*-------------------------------------------------------------------------*/

Ogre::LogManager*
CEnvironment::GetLogManager( void )
{GUCEF_TRACE;

    return m_logManager;
}

/*-------------------------------------------------------------------------*/

Ogre::Root*
CEnvironment::GetRoot( void )
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

Ogre::NULLRenderSystem*
CEnvironment::GetRenderSystem( void )
{GUCEF_TRACE;

    return m_renderSystem;
}

/*-------------------------------------------------------------------------*/

void
CEnvironment::SetHlms( Ogre::HlmsPbs* pbs, Ogre::HlmsUnlit* unlit )
{GUCEF_TRACE;

    m_hlmsPbs = pbs;
    m_hlmsUnlit = unlit;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPbs*
CEnvironment::GetHlmsPbs( void )
{GUCEF_TRACE;

    return m_hlmsPbs;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsUnlit*
CEnvironment::GetHlmsUnlit( void )
{GUCEF_TRACE;

    return m_hlmsUnlit;
}

}

/*-------------------------------------------------------------------------*/
