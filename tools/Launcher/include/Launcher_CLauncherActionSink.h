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

#ifndef LAUNCHER_CLAUNCHERACTIONSINK_H
#define LAUNCHER_CLAUNCHERACTIONSINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#include "gucefPRODMAN_CInstalledProducts.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#include "gucefPRODMANGUI_CProductManagerActionSink.h"
#define GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H ? */

#ifndef LAUNCHER_CLAUNCHERSETTINGS_H
#include "Launcher_CLauncherSettings.h"
#define LAUNCHER_CLAUNCHERSETTINGS_H
#endif /* LAUNCHER_CLAUNCHERSETTINGS_H ? */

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
 *  What the buttons of the launcher do: the actions of gucefPRODMANGUI's sink over the product manager, with the choices that
 *  belong to the launcher on top. An install goes to the install root and the channel the settings give the product
 *  (the section Products of Launcher.json), else to the default location below the install base; the other actions are the
 *  manager's. Also the actions of the options menu that the manager has no call for:
 *
 *  - Uninstall() removes the files of an install through the VFS and its record from the registry. It is refused for a product
 *    a store manages (the store removes it), one that runs or is busy, one that has children that are installed, and one
 *    that is not installed. What the launcher did not install (a store's files) is never touched.
 *
 *
 *  For the thread of the GUI. The manager, the registry, the VFS and the settings are not owned and outlive the sink.
 */
class CLauncherActionSink : public PRODMANGUI::CProductManagerActionSink
{
    public:

    CLauncherActionSink( PRODMAN::CProductManager* manager, PRODMAN::CInstalledProducts* installed, VFS::CVFS& vfs, const CLauncherSettings* settings );

    virtual ~CLauncherActionSink() GUCEF_VIRTUAL_OVERRIDE;

    /** The actions of the buttons: an install goes where the settings say, the others are the manager's */
    virtual bool Invoke( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    /** The coordinator whose update target of a product is taken away when the product is uninstalled; not owned */
    void SetCoordinator( PRODMAN::CUpdateCoordinator* coordinator );

    /**
     *  On every pulse: the update target of a product that was uninstalled while it was busy (a check of its release, say) is taken
     *  away as soon as it is idle, and the model looks at the product again
     */
    void Update( void );

    /** Opens an address the manager handed back (the store address of a launch plan, a purchase page) and counts it */
    virtual bool OpenUri( const CORE::CString& uri, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    /** Removes an install: false with the reason when it is not allowed or does not work */
    bool Uninstall( const CORE::CString& productId, CORE::CString& reason );

    /** Whether Uninstall() would go ahead now; the reason when not */
    bool IsUninstallAllowed( const CORE::CString& productId, CORE::CString& reason ) const;

    /** How many actions went through the sink, and how many Play actions were accepted */
    UInt32 GetInvokedCount( void ) const;

    UInt32 GetPlayAcceptedCount( void ) const;

    /** How many addresses were opened successfully */
    UInt32 GetUriOpenedCount( void ) const;

    /** The product whose Play was accepted last, empty for none */
    const CORE::CString& GetLastPlayedProduct( void ) const;

    private:

    CLauncherActionSink( const CLauncherActionSink& src );                  /**< not implemented */
    CLauncherActionSink& operator=( const CLauncherActionSink& src );       /**< not implemented */

    PRODMAN::CProductManager* m_manager;
    PRODMAN::CInstalledProducts* m_installed;
    PRODMAN::CUpdateCoordinator* m_coordinator;
    VFS::CVFS* m_vfs;
    const CLauncherSettings* m_settings;
    UInt32 m_invoked;
    UInt32 m_playAccepted;
    UInt32 m_uriOpened;
    CORE::CString m_lastPlayed;
    CORE::CString::StringVector m_pendingTargetRemovals;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERACTIONSINK_H ? */
