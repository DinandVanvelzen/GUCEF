/*
 *  Launcher: product launcher and updater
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

#ifndef LAUNCHER_CLAUNCHERSHOTS_H
#define LAUNCHER_CLAUNCHERSHOTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef LAUNCHER_CLAUNCHERSHELLFORM_H
#include "Launcher_CLauncherShellForm.h"
#define LAUNCHER_CLAUNCHERSHELLFORM_H
#endif /* LAUNCHER_CLAUNCHERSHELLFORM_H ? */

#ifndef LAUNCHER_CSTATICCONTENTFEED_H
#include "Launcher_CStaticContentFeed.h"
#define LAUNCHER_CSTATICCONTENTFEED_H
#endif /* LAUNCHER_CSTATICCONTENTFEED_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The states of the launcher for --shot and for the tests (PatcherLauncher design section 12): the shell with made up products
 *  whose statuses are given, made up art and news, so that every state of the window can be captured without a repository, a
 *  catalogue or a network. The states are those of CLauncherCommandLine::GetShotStates(): loading, product-list,
 *  update-available, downloading, applying, ready, running, failed, offline, store-managed, news-present, news-absent.
 *
 *  The art is made in the process: gradients with a mark at the focal point of each image, a logo and an icon per product, in the
 *  16 to 9 and the 21 to 9 shape, written as PNG into a folder the caller names (and mounts in the VFS), so the whole path of
 *  the art (feed, hero panel, crop around the focal point, safe area, accent colour) is the real one.
 *
 *  The products are made up (no real names).
 */
class CLauncherShots
{
    public:

    /** The ids of the made up products */
    static const char* const ProductNebula;         /**< "nebula-run": the product the states are about */
    static const char* const ProductFrontier;       /**< "nebula-run-frontier": its expansion */
    static const char* const ProductHarbor;         /**< "iron-harbor" */
    static const char* const ProductForge;          /**< "sky-forge" */

    CLauncherShots( void );

    ~CLauncherShots();

    /** Chooses the state; false for a state that is not one of the shot states */
    bool Prepare( const CORE::CString& state );

    const CORE::CString& GetState( void ) const;

    /**
     *  Writes the art (PNG files and the folder layout of a pack) into a folder of the VFS that is mounted writeable; the same
     *  path is what Apply() gets as the art base path. False with the reason when a file cannot be written
     */
    static bool WriteArt( VFS::CVFS& vfs, const CORE::CString& vfsFolder, CORE::CString& problem );

    /** The art of every made up product, as the pack would say it (paths relative to the folder of WriteArt()) */
    static void MakeProductArt( PRODMAN::CContentProductArt::TVector& products );

    /** The statuses of the state, the first is the selected product */
    const PRODMAN::CProductStatus::TVector& GetProducts( void ) const;

    const PRODMAN::CResolvedNewsItem::TVector& GetNews( void ) const;

    /**
     *  Puts the state in the shell: the products, a feed with the art and the news (made here, given back in 'feed', which the
     *  caller keeps until the shell is gone), the loading and offline flags, the store badge, the downloads panel.
     *  'artBasePath' is the VFS folder the art of WriteArt() is mounted at
     */
    void Apply( CLauncherShellForm& shell, const CORE::CString& artBasePath, PRODMAN::CContentFeedPtr& feed );

    private:

    CLauncherShots( const CLauncherShots& src );                /**< not implemented */
    CLauncherShots& operator=( const CLauncherShots& src );     /**< not implemented */

    void MakeProducts( PRODMAN::CProductStatus::TProductState state );

    CORE::CString m_state;
    PRODMAN::CProductStatus::TVector m_products;
    PRODMAN::CResolvedNewsItem::TVector m_news;
    bool m_loading;
    bool m_offline;
    bool m_storeManaged;
    bool m_downloads;
    bool m_selfUpdate;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERSHOTS_H ? */
