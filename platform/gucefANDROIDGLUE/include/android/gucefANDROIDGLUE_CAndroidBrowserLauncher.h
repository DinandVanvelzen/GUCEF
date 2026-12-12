/*
 *  gucefANDROIDGLUE: GUCEF module that runs GUCEF applications in an Android activity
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

#ifndef GUCEF_ANDROIDGLUE_CANDROIDBROWSERLAUNCHER_H
#define GUCEF_ANDROIDGLUE_CANDROIDBROWSERLAUNCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_BROWSERLAUNCHER_H
#include "gucefCORE_BrowserLauncher.h"
#define GUCEF_CORE_BROWSERLAUNCHER_H
#endif /* GUCEF_CORE_BROWSERLAUNCHER_H ? */

#ifndef GUCEF_ANDROIDGLUE_MACROS_H
#include "gucefANDROIDGLUE_macros.h"
#define GUCEF_ANDROIDGLUE_MACROS_H
#endif /* GUCEF_ANDROIDGLUE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANDROIDGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Opens a URL on Android: the activity fires an ACTION_VIEW intent, which goes to the browser of the user or to whatever
 *  the system picks. Installed with the browser launcher hook of gucefCORE when the activity is attached.
 */
class GUCEF_ANDROIDGLUE_PUBLIC_CPP CAndroidBrowserLauncher : public CORE::CIBrowserLauncherHandler
{
    public:

    CAndroidBrowserLauncher( void );

    virtual ~CAndroidBrowserLauncher();

    virtual bool OpenUrl( const CORE::CString& url ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the place of the launcher of gucefCORE; the handler that was there stays and is put back by Uninstall() */
    void Install( void );

    void Uninstall( void );

    private:

    CAndroidBrowserLauncher( const CAndroidBrowserLauncher& src );
    CAndroidBrowserLauncher& operator=( const CAndroidBrowserLauncher& src );

    CORE::CIBrowserLauncherHandler* m_previous;
    bool m_installed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANDROIDGLUE_CANDROIDBROWSERLAUNCHER_H ? */
