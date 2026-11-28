/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_CIFILEMANAGERHANDLER_H
#define GUCEF_CORE_CIFILEMANAGERHANDLER_H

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
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Replaces the platform code of ShowPathInFileManager(). A plugin that knows how to show a path on a platform
 *  gucefCORE does not (an Android Intent) installs one, tests install one that records the path instead of starting
 *  a file manager.
 */
class GUCEF_CORE_PUBLIC_CPP CIFileManagerHandler
{
    public:

    CIFileManagerHandler( void );

    virtual ~CIFileManagerHandler();

    /**
     *  Shows the path in the file manager of the system. Only called with a path that passed the checks of
     *  ShowPathInFileManager(). May be called from any thread.
     *  @param nativePath   the native path of an existing file or folder
     *  @param isFile       true when the path is a file (the file manager may select it), false for a folder (it is opened)
     *  @return true when the path was handed to a file manager
     */
    virtual bool ShowPath( const CString& nativePath, bool isFile ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CIFILEMANAGERHANDLER_H ? */
