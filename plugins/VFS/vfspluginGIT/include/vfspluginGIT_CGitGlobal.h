/*
 *  vfspluginGIT: GUCEF VFS plugin presenting a Git repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITGLOBAL_H
#define GUCEF_VFSPLUGIN_GIT_CGITGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_VFS_CARCHIVE_H
#include "gucefVFS_CArchive.h"
#define GUCEF_VFS_CARCHIVE_H
#endif /* GUCEF_VFS_CARCHIVE_H ? */

#ifndef GUCEF_VFSPLUGIN_GIT_CGITARCHIVE_H
#include "vfspluginGIT_CGitArchive.h"
#define GUCEF_VFSPLUGIN_GIT_CGITARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GIT_CGITARCHIVE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GIT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The global state of the plugin, as every module has its Global class: made on first use (Instance()), which registers
 *  the archive type "git" with the VFS, and gone with Deinstance() (the unload of the plugin, or an application that
 *  linked the plugin and wants the type gone), which unregisters it.
 *
 *  An application that links the plugin asks for the Instance() before it mounts an archive of type "git"; an
 *  application that loads the plugin needs no code (the load function of the plugin does the same).
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitGlobal
{
    public:

    typedef CORE::CTFactory< VFS::CArchive, CGitArchive, MT::CMutex > TArchiveFactory;

    static CGitGlobal* Instance( void );

    static void Deinstance( void );

    /** Whether the archive type is registered with the VFS by this global */
    bool IsArchiveTypeRegistered( void ) const;

    private:

    CGitGlobal( void );
    ~CGitGlobal();
    CGitGlobal( const CGitGlobal& src );                /**< not implemented */
    CGitGlobal& operator=( const CGitGlobal& src );     /**< not implemented */

    void Initialize( void );

    static MT::CMutex g_dataLock;
    static CGitGlobal* g_instance;

    TArchiveFactory* m_archiveFactory;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GIT_CGITGLOBAL_H ? */
