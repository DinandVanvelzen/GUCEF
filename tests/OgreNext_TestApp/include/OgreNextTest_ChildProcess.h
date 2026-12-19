/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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


#ifndef GUCEF_OGRENEXT_TESTAPP_CHILDPROCESS_H
#define GUCEF_OGRENEXT_TESTAPP_CHILDPROCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/** The name of the environment variable that makes this test application run one helper instead of the cases */
extern const char* const HelperEnvironmentVariable;

/** The name of the environment variable that holds the path of the log file of a helper */
extern const char* const HelperLogEnvironmentVariable;

/** Remembers how this test application was started: the tools and plug-ins that are built beside it are found from there */
void
SetTestAppPath( const char* argv0 );

/** The path of this test application as it was started, absolute when it could be made absolute */
GUCEF::CORE::CString
GetTestAppPath( void );

/** The path of an executable that is built beside this test application, empty when there is none */
GUCEF::CORE::CString
FindBuiltTool( const GUCEF::CORE::CString& moduleName );

/** The path of a plug-in library that is built beside this test application (debug and release names), empty when there is none */
GUCEF::CORE::CString
FindBuiltPlugin( const GUCEF::CORE::CString& moduleName );

/**
 *  Starts a program, collects what it writes to its standard output and error and waits for it to end.
 *  @return false when the program could not be started or did not end within the time. The exit code is in 'exitCode'
 */
bool
RunChildProcess( const GUCEF::CORE::CString& exePath                        ,
                 const GUCEF::CORE::CProcess::TStringVector& args           ,
                 const GUCEF::CORE::CString& workingDir                     ,
                 const GUCEF::CORE::CProcess::TStringMap& envOverrides      ,
                 GUCEF::Int32& exitCode                                     ,
                 GUCEF::CORE::CString& output                               ,
                 GUCEF::UInt32 timeoutInMs                                  );

/** The text of a file of at most a few megabytes, empty when the file does not exist */
GUCEF::CORE::CString
ReadTextFile( const GUCEF::CORE::CString& path );

/** The directory the cases of this test application make their files in. It is made on the first call */
GUCEF::CORE::CString
GetTestWorkDir( const GUCEF::CORE::CString& name );

/** Removes a directory of GetTestWorkDir() and, when it is the last, the work directory of this test application */
void
RemoveTestWorkDir( const GUCEF::CORE::CString& name );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CHILDPROCESS_H ? */
