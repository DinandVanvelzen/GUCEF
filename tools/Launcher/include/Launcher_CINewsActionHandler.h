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

#ifndef LAUNCHER_INEWSACTIONHANDLER_H
#define LAUNCHER_INEWSACTIONHANDLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  What the shell does for the actions of a news item (CNewsActionRunner): one function for each action of the fixed set,
 *  and nothing else. The runner has checked the arguments before a function is called: a product id is a plain id, a
 *  link is an http or https link that CORE::IsOpenableBrowserUrl() accepts and a store page belongs to the store of the
 *  program. The functions are called on the thread of the GUI.
 */
class CINewsActionHandler
{
    public:

    CINewsActionHandler( void );

    virtual ~CINewsActionHandler();

    /** Shows the product (the rail selects it) */
    virtual bool SelectProduct( const CORE::CString& productId, CORE::CString& reason ) = 0;

    /** Starts the install of the product, with the same checks as the button of the product */
    virtual bool InstallProduct( const CORE::CString& productId, CORE::CString& reason ) = 0;

    /** Opens the link in the browser of the system. The default is CORE::OpenUrlInSystemBrowser() */
    virtual bool OpenUrl( const CORE::CString& url, CORE::CString& reason );

    /** Shows the release notes: 'target' is the id of a product or a link */
    virtual bool ShowReleaseNotes( const CORE::CString& target, bool isLink, CORE::CString& reason ) = 0;

    private:

    CINewsActionHandler( const CINewsActionHandler& src );
    CINewsActionHandler& operator=( const CINewsActionHandler& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_INEWSACTIONHANDLER_H ? */
