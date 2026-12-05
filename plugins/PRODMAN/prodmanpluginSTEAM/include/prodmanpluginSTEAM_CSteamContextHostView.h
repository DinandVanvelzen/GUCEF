/*
 *  prodmanpluginSTEAM: gucefPRODMAN plugin: the store integration of Steam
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

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H
#define GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#include "pluginglueSTEAM_ISteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#include "gucefPRODMAN_CStoreInstallContext.h"
#define GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#endif /* GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_MACROS_H
#include "prodmanpluginSTEAM_macros.h"
#define GUCEF_PRODMANPLUGIN_STEAM_MACROS_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace STEAM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The view of the machine that the detection of one install uses: the view of the machine the integration was given (the
 *  system view, or a made up one in a test) with the environment of the program that manages the install laid over it.
 *
 *  The store install context of gucefPRODMAN carries the environment variables of the program that manages the install
 *  (a store that started the launcher passes its marks there, SteamAppId and SteamGameId for Steam), so that a service or a
 *  test can describe any situation. The detection of pluginglueSTEAM reads the environment through its host view, so this
 *  class answers an environment variable from the context when the context has it and from the underlying view otherwise.
 *  Everything else is the underlying view. Neither the view nor the context is owned: the object lives for the duration of
 *  one call of the integration.
 */
class GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP CSteamContextHostView : public AUTHPLUGIN::STEAM::ISteamHostView
{
    public:

    CSteamContextHostView( const AUTHPLUGIN::STEAM::ISteamHostView& view ,
                           const PRODMAN::CStoreInstallContext& context  );

    virtual ~CSteamContextHostView();

    virtual AUTHPLUGIN::STEAM::TSteamHostPlatform GetPlatform( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetHomeDirectory( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The variable of the context when it has a value for it, else the variable of the underlying view */
    virtual CORE::CString GetEnvironmentValue( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DirectoryExists( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FileExists( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadTextFile( const CORE::CString& path, UInt32 maxBytes, CORE::CString& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsProcessRunning( UInt32 processId, const CORE::CString& nameHint ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadRegistryString( const CORE::CString& key, const CORE::CString& valueName, CORE::CString& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadRegistryDword( const CORE::CString& key, const CORE::CString& valueName, UInt32& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadMachineRegistryString( const CORE::CString& key, const CORE::CString& valueName, CORE::CString& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ListDirectory( const CORE::CString& path, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSteamContextHostView( const CSteamContextHostView& src );              /**< not implemented */
    CSteamContextHostView& operator=( const CSteamContextHostView& src );   /**< not implemented */

    private:

    const AUTHPLUGIN::STEAM::ISteamHostView& m_view;
    const PRODMAN::CStoreInstallContext& m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H ? */
