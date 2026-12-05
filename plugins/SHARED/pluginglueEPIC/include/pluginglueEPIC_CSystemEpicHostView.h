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

#ifndef GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#define GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H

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
 *  The view of the machine the process runs on. Files are read through gucefCORE; the home directory is the one of the
 *  user ($HOME, the profile folder).
 *
 *  The command line is the one of this process: GetCommandLineW() on Windows, /proc/self/cmdline on Linux and the
 *  arguments of the process on macOS, with the arguments that need it put in double quotes the way CommandLineToArgvW()
 *  reads them. An application that has the text already (or wants another one) gives it with SetCommandLine().
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CSystemEpicHostView : public IEpicHostView
{
    public:

    CSystemEpicHostView( void );

    virtual ~CSystemEpicHostView();

    /** The one view of the real machine; it keeps no state */
    static const CSystemEpicHostView& Instance( void );

    virtual TEpicHostPlatform GetPlatform( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetHomeDirectory( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetEnvironmentValue( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DirectoryExists( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FileExists( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadTextFile( const CORE::CString& path, UInt32 maxBytes, CORE::CString& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ListDirectory( const CORE::CString& path, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetCommandLineText( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Makes up the command line of this view; an instance of its own (not Instance()) is the place for it */
    void SetCommandLine( const CORE::CString& commandLine );

    private:

    CSystemEpicHostView( const CSystemEpicHostView& src );
    CSystemEpicHostView& operator=( const CSystemEpicHostView& src );

    private:

    bool m_hasCommandLine;
    CORE::CString m_commandLine;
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

#endif /* GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H ? */
