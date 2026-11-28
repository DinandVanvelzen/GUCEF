/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_EAUTOUPDATEMODE_H
#define GUCEF_GUI_EAUTOUPDATEMODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_ETYPES_H
#include "gucefGUI_ETypes.h"
#define GUCEF_GUI_ETYPES_H
#endif /* GUCEF_GUI_ETYPES_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What an application does by itself when an update of the content it manages is available (CInstallSettings): nothing
 *  until the user asks (Off), get the update ready on the computer (DownloadOnly), or get it and put it in place (Install).
 */
enum EAutoUpdateMode
{
    AUTOUPDATEMODE_OFF              = 0 ,
    AUTOUPDATEMODE_DOWNLOAD_ONLY    = 1 ,
    AUTOUPDATEMODE_INSTALL          = 2 ,

    AUTOUPDATEMODE_COUNT                /**< the number of modes, not a mode */
};
typedef enum EAutoUpdateMode TAutoUpdateMode;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** "off", "downloadOnly" or "install", the words of the configuration; an empty string for a value outside the enumeration */
GUCEF_GUI_PUBLIC_CPP const CString& AutoUpdateModeToString( EAutoUpdateMode mode );

/** The words the user reads in the settings: "Off", "Download only", "Download and install"; an empty string for a value outside the enumeration */
GUCEF_GUI_PUBLIC_CPP const CString& AutoUpdateModeToDisplayString( EAutoUpdateMode mode );

/** The mode with the name (as AutoUpdateModeToString() gives it), case insensitive; 'fallback' for an empty or unknown name */
GUCEF_GUI_PUBLIC_CPP EAutoUpdateMode StringToAutoUpdateMode( const CString& name, EAutoUpdateMode fallback );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_EAUTOUPDATEMODE_H ? */
