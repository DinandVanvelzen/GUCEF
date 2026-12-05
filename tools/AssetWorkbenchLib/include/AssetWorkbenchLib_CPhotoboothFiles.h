/*
 *  AssetWorkbenchLib: the settings and result files of the photobooth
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The files of the console and the command line of the photobooth: settings files (JSON, the section "Photobooth") and result
 *  files. A path is a path of the VFS or of the disk (a relative one from the working folder); all reading and writing goes
 *  through the VFS, a folder of the disk that no mount holds gets one for the time of the call. Writing replaces a file that
 *  is there, atomically.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothFiles
{
    public:

    /** The full path of the disk of a path of the disk, a relative one from the working folder */
    static CORE::CString GetFullDiskPath( const CORE::CString& path );

    /** Reads the settings of a file over 'settings'; false with the reason, and the settings unchanged */
    static bool LoadSettings( const CORE::CString& path, CPhotoboothSettings& settings, CORE::CString& problem );

    static bool SaveSettings( const CORE::CString& path, const CPhotoboothSettings& settings, CORE::CString& problem );

    /** Writes a tree as JSON to a file of the disk (its folder is made when missing) */
    static bool SaveJson( const CORE::CString& path, const CORE::CDataNode& tree, CORE::CString& problem );

    private:

    CPhotoboothFiles( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H ? */
