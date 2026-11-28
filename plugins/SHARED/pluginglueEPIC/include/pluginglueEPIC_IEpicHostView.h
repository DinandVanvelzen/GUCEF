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

#ifndef GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H
#define GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The kind of machine the detection looks at, which decides where the files of the Epic launcher can be */
enum EEpicHostPlatform
{
    EPICHOST_WINDOWS = 0    ,
    EPICHOST_MACOS = 1      ,
    EPICHOST_LINUX = 2      ,
    EPICHOST_OTHER = 3          /**< a platform without a desktop Epic launcher: only what a game folder and a command line say is detected */
};

typedef enum EEpicHostPlatform TEpicHostPlatform;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the Epic detection sees of the machine it runs on: the operating system, the home directory, the environment,
 *  the files and the command line of the process. The detection reads nothing else, so a test gives it a view of a made
 *  up machine (CSystemEpicHostView is the view of the real one). Everything here is a read: a view never changes the machine.
 *
 *  The command line is text and can hold a secret (the exchange code of the launcher in -AUTH_PASSWORD): whoever asks for
 *  it wipes the copy it was given (CORE::SecureWipeString()) when it is done.
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP IEpicHostView
{
    public:

    IEpicHostView( void );

    virtual ~IEpicHostView();

    virtual TEpicHostPlatform GetPlatform( void ) const = 0;

    /** The home directory of the user, no trailing separator; empty when there is none */
    virtual CORE::CString GetHomeDirectory( void ) const = 0;

    /** The value of an environment variable, empty when there is none */
    virtual CORE::CString GetEnvironmentValue( const CORE::CString& name ) const = 0;

    virtual bool DirectoryExists( const CORE::CString& path ) const = 0;

    virtual bool FileExists( const CORE::CString& path ) const = 0;

    /** The file as text. False when it is not there, cannot be read or is larger than maxBytes (then nothing is read) */
    virtual bool ReadTextFile( const CORE::CString& path, UInt32 maxBytes, CORE::CString& content ) const = 0;

    /** The names (no path) of the files and folders directly in the folder, without "." and "..". False when the folder is not there or cannot be listed; the list is empty then */
    virtual bool ListDirectory( const CORE::CString& path, CORE::CString::StringVector& names ) const = 0;

    /** The command line of this process as one text, the way the platform would show it: arguments with a blank or a quote in them are in double quotes. Empty when there is none */
    virtual CORE::CString GetCommandLineText( void ) const = 0;

    private:

    IEpicHostView( const IEpicHostView& src );
    IEpicHostView& operator=( const IEpicHostView& src );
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

#endif /* GUCEF_PLUGINGLUE_EPIC_IEPICHOSTVIEW_H ? */
