/*
 *  AssetWorkbenchLib: the folders the asset tools of the workbench may name, upload folders above all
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchShell;

/**
 *  Mounts the folders of the tool roots of a workbench host in the VFS and gives the roots that can be used. The roots are
 *  settings of the owner; no tool adds or changes one, and the licence class of an upload root is the owner's alone.
 *
 *  A root is left out, with the reason, when it is not valid, when its folder is not there, or, for an upload root, when its
 *  folder holds or lies in a folder the workbench keeps store content or secrets in (SetProtectedFolders()): an upload from
 *  there could give content of a store pack the licence class of the upload root. Upload roots are mounted read only.
 *
 *  Not thread safe: one thread owns an instance. Unmount() or the destructor takes the mounts away.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchToolRoots
{
    public:

    static const CORE::CString VfsRootPrefix;      /**< "agentroots/": where a root without a VFS path of its own is mounted */

    CWorkbenchToolRoots( void );

    ~CWorkbenchToolRoots();

    /** The folders of the disk that no upload root may hold or lie in */
    void SetProtectedFolders( const CORE::CString::StringVector& diskFolders );

    /**
     *  Takes the earlier mounts away and mounts the roots; GetRoots() gives those that are usable. False when one was left out,
     *  with 'problem' naming each of them
     */
    bool Mount( const ASSETSTORE::TAssetToolRootVector& roots, CORE::CString& problem );

    void Unmount( void );

    const ASSETSTORE::TAssetToolRootVector& GetRoots( void ) const;

    /** The folders of the disk where the workbench keeps store content, working copies, caches and credentials */
    static void GetWorkbenchFolders( CWorkbenchShell& shell, CORE::CString::StringVector& diskFolders );

    /** Whether one of the two folders of the disk is the other or lies in it, symbolic links followed */
    static bool Overlaps( const CORE::CString& first, const CORE::CString& second );

    private:

    CWorkbenchToolRoots( const CWorkbenchToolRoots& src );
    CWorkbenchToolRoots& operator=( const CWorkbenchToolRoots& src );

    static CORE::CString Resolve( const CORE::CString& diskFolder );

    CORE::CString::StringVector m_protected;
    ASSETSTORE::TAssetToolRootVector m_roots;
    CORE::CString::StringVector m_mounts;
    UInt32 m_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H ? */
