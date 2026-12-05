/*
 *  prodmanpluginEPIC: gucefPRODMAN plugin: the store integration of the Epic Games launcher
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

#ifndef GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H
#define GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#include "pluginglueEPIC_IEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#include "gucefPRODMAN_CStoreInstallContext.h"
#define GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#endif /* GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H ? */

#ifndef GUCEF_PRODMANPLUGIN_EPIC_MACROS_H
#include "prodmanpluginEPIC_macros.h"
#define GUCEF_PRODMANPLUGIN_EPIC_MACROS_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The view of the machine that the detection of one install uses: the view of the machine the integration was given (the
 *  system view, or a made up one in a test) with the arguments and the environment of the program that manages the install
 *  laid over it.
 *
 *  The store install context of gucefPRODMAN carries the command line arguments and the environment variables of the program
 *  that manages the install (the Epic launcher passes its marks there: -epicapp and the exchange-code arguments), so that a
 *  service or a test can describe any situation. The detection of pluginglueEPIC reads them through its host view, so this
 *  class answers the command line from the arguments of the context when the context has any, and from the underlying view
 *  otherwise; an environment variable from the context when it has a value for it. Everything else is the underlying view.
 *
 *  THE SECRET. The arguments can hold the exchange code (-AUTH_PASSWORD). The command line text made here is given to the
 *  detection, which wipes its copy as the contract of the host view says (CORE::SecureWipeString()); the pieces this class
 *  makes on the way are wiped here, and nothing is logged. Neither the view nor the context is owned: the object lives for the
 *  duration of one call of the integration.
 */
class GUCEF_PRODMANPLUGIN_EPIC_EXPORT_CPP CEpicContextHostView : public PLUGINGLUE::EPIC::IEpicHostView
{
    public:

    CEpicContextHostView( const PLUGINGLUE::EPIC::IEpicHostView& view ,
                          const PRODMAN::CStoreInstallContext& context );

    virtual ~CEpicContextHostView();

    virtual PLUGINGLUE::EPIC::TEpicHostPlatform GetPlatform( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetHomeDirectory( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The variable of the context when it has a value for it, else the variable of the underlying view */
    virtual CORE::CString GetEnvironmentValue( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DirectoryExists( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FileExists( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadTextFile( const CORE::CString& path, UInt32 maxBytes, CORE::CString& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ListDirectory( const CORE::CString& path, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The arguments of the context as one command line text when it has arguments, else the command line of the underlying view. The caller wipes the text */
    virtual CORE::CString GetCommandLineText( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CEpicContextHostView( const CEpicContextHostView& src );                /**< not implemented */
    CEpicContextHostView& operator=( const CEpicContextHostView& src );     /**< not implemented */

    private:

    const PLUGINGLUE::EPIC::IEpicHostView& m_view;
    const PRODMAN::CStoreInstallContext& m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H ? */
