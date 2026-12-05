/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#include "pluginglueEPIC_IEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_MACROS_H
#include "pluginglueEPIC_macros.h"
#define GUCEF_PLUGINGLUE_EPIC_MACROS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the Epic Games launcher keeps the files the detection reads, per platform, and which facts are verified.
 *
 *  Sources named below: [EOS docs] the Epic Online Services developer documentation (Epic Account Services, the exchange
 *  code login and the launch arguments of the launcher); [observed] what the launcher writes on installs, not documented by
 *  Epic. The owner verifies every [observed] and every UNVERIFIED line in the Epic partner portal.
 *
 *  Windows
 *      %ProgramData%\Epic\UnrealEngineLauncher\LauncherInstalled.dat           [observed]
 *      %ProgramData%\Epic\EpicGamesLauncher\Data\Manifests (the .item files)    [observed]
 *  macOS
 *      ~/Library/Application Support/Epic/UnrealEngineLauncher/LauncherInstalled.dat       [observed]
 *      ~/Library/Application Support/Epic/EpicGamesLauncher/Data/Manifests/ (the .item files)  UNVERIFIED: the root is the one of
 *                                  LauncherInstalled.dat, the layout below it is the one of Windows
 *  Linux
 *      The Epic Games launcher has no Linux build. The folders of the launchers that play Epic games on Linux (Heroic, Legendary,
 *      a Wine prefix with ProgramData below drive_c) are UNVERIFIED and are not read: nothing in this tree names them.
 *
 *  The paths are built from the environment (%ProgramData%) and the home directory of the host view, never typed in by the caller.
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicLauncherLocations
{
    public:

    explicit CEpicLauncherLocations( const IEpicHostView* view = GUCEF_NULL );

    ~CEpicLauncherLocations();

    void SetHostView( const IEpicHostView* view );

    /** The folder with the launcher data (the "Epic" folder); false on a platform that has none or when the environment does not say */
    bool GetEpicDataRoot( CORE::CString& folder ) const;

    /** The full path of LauncherInstalled.dat; false when the platform has none */
    bool GetLauncherInstalledPath( CORE::CString& path ) const;

    /** The folder with the .item manifests; false when the platform has none */
    bool GetManifestsFolder( CORE::CString& folder ) const;

    private:

    CEpicLauncherLocations( const CEpicLauncherLocations& src );
    CEpicLauncherLocations& operator=( const CEpicLauncherLocations& src );

    private:

    const IEpicHostView* m_view;
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H ? */
