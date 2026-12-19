/*
 *  guidriverOgre_TestApp: Test application for the window backend Ogre (guidriverOgre)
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

#ifndef GUIDRIVEROGRE_TESTAPP_TESTFOREIGNEGLCONTEXT_H
#define GUIDRIVEROGRE_TESTAPP_TESTFOREIGNEGLCONTEXT_H

#ifndef GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#include "gucefCORE_CIThreadCurrentContextOwner.h"
#define GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H ? */

/**
 *  An OpenGL context of code outside the Ogre line: an EGL pbuffer context on its own display connection, made current
 *  by the test between two frames. It is an owner of the thread-current context: releasing it makes no context
 *  current, restoring it makes the pbuffer context current again.
 *  Only available where the test application links EGL (Linux); elsewhere Create() gives false.
 */
class CTestForeignEglContext : public GUCEF::CORE::CIThreadCurrentContextOwner
{
    public:

    CTestForeignEglContext( void );

    virtual ~CTestForeignEglContext();

    /** Makes the display, the pbuffer surface and the context. False when no EGL display or OpenGL context can be made */
    bool Create( void );

    /** Makes the context current on the calling thread */
    bool MakeCurrent( void );

    /** True when the context is the current EGL context of the calling thread */
    bool IsCurrent( void ) const;

    GUCEF::UInt32 GetReleaseCount( void ) const;

    GUCEF::UInt32 GetRestoreCount( void ) const;

    virtual void ReleaseThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RestoreThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUCEF::CORE::CString& GetThreadCurrentContextOwnerName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CTestForeignEglContext( const CTestForeignEglContext& src );            /**< not implemented */
    CTestForeignEglContext& operator=( const CTestForeignEglContext& src ); /**< not implemented */

    void Destroy( void );

    void* m_display;
    void* m_surface;
    void* m_context;
    GUCEF::UInt32 m_releaseCount;
    GUCEF::UInt32 m_restoreCount;
    GUCEF::CORE::CString m_name;
};

#endif /* GUIDRIVEROGRE_TESTAPP_TESTFOREIGNEGLCONTEXT_H ? */
