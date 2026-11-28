/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H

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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#include "vfspluginPATCHER_CPatcherViewArchive.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWARCHIVE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The global state of the plugin, as every module has its Global class: made on first use (Instance()), which registers
 *  the archive type "patcher" with the VFS, and gone with Deinstance() (the unload of the plugin, or an application that
 *  linked the plugin and wants the type gone), which unregisters it.
 *
 *  An application that links the plugin asks for the Instance() before it mounts an archive of type "patcher"; an
 *  application that loads the plugin needs no code (the load function of the plugin does the same).
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewGlobal
{
    public:

    typedef CORE::CTFactory< VFS::CArchive, CPatcherViewArchive, MT::CMutex > TArchiveFactory;

    static CPatcherViewGlobal* Instance( void );

    static void Deinstance( void );

    /** Whether the archive type is registered with the VFS by this global */
    bool IsArchiveTypeRegistered( void ) const;

    private:

    CPatcherViewGlobal( void );
    ~CPatcherViewGlobal();
    CPatcherViewGlobal( const CPatcherViewGlobal& src );                /**< not implemented */
    CPatcherViewGlobal& operator=( const CPatcherViewGlobal& src );     /**< not implemented */

    void Initialize( void );

    static MT::CMutex g_dataLock;
    static CPatcherViewGlobal* g_instance;

    TArchiveFactory* m_archiveFactory;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H ? */
