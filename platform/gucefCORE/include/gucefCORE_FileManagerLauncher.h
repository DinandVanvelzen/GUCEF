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

#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CIFILEMANAGERHANDLER_H
#include "gucefCORE_CIFileManagerHandler.h"
#define GUCEF_CORE_CIFILEMANAGERHANDLER_H
#endif /* GUCEF_CORE_CIFILEMANAGERHANDLER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Whether a path may be handed to a file manager: not empty, at most 4096 bytes and free of control characters
 *  (a line break or a NUL in a path is never a path of a person).
 */
GUCEF_CORE_PUBLIC_CPP bool
IsShowablePath( const CString& nativePath );

/**
 *  Makes the command that shows a path in the file manager of a platform, without running it:
 *  Linux "xdg-open <folder>" (for a file the folder it is in), Windows "explorer.exe /select,<file>" or
 *  "explorer.exe <folder>", macOS "open -R <file>" or "open <folder>". A path that starts with a dash gets "./" in front of
 *  it on Linux and macOS so that the helper does not take it for an option.
 *  @param nativePath   the native path
 *  @param isFile       whether the path is a file
 *  @param platform     one of the GUCEF_PLATFORM_ values
 *  @param exe          receives the helper program
 *  @param args         receives its arguments, the path is one of them and no shell sees it
 *  @return false for a path that fails IsShowablePath() and for a platform that has no file manager helper
 */
GUCEF_CORE_PUBLIC_CPP bool
MakeFileManagerCommand( const CString& nativePath       ,
                        bool isFile                     ,
                        Int32 platform                  ,
                        CString& exe                    ,
                        CProcess::TStringVector& args   );

/** Makes the command for the platform this was built for */
GUCEF_CORE_PUBLIC_CPP bool
MakeFileManagerCommand( const CString& nativePath       ,
                        bool isFile                     ,
                        CString& exe                    ,
                        CProcess::TStringVector& args   );

/**
 *  Shows a file or a folder in the file manager of the system, without a shell and without waiting for the file manager:
 *  a folder is opened, a file is selected in its folder where the platform can (Windows, macOS) and else its folder is
 *  opened (Linux). The path has to exist and has to pass IsShowablePath().
 *  A handler installed with SetFileManagerHandler() takes the place of the platform code on every platform.
 *  Platforms without file manager code in gucefCORE (Android, the web) return false without a handler.
 *  @return true when the path was handed to a file manager
 */
GUCEF_CORE_PUBLIC_CPP bool
ShowPathInFileManager( const CString& nativePath );

/**
 *  Installs the handler that ShowPathInFileManager() uses, NULL goes back to the platform code.
 *  The handler is not owned: it must stay valid until it is replaced or removed.
 *  @return the handler that was installed before, NULL for none
 */
GUCEF_CORE_PUBLIC_CPP CIFileManagerHandler*
SetFileManagerHandler( CIFileManagerHandler* handler );

/** The installed handler, NULL for none */
GUCEF_CORE_PUBLIC_CPP CIFileManagerHandler*
GetFileManagerHandler( void );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */
