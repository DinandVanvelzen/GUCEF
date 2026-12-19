/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPACKAGE_H
#define GUCEF_ASSETPLUGIN_USD_CUSDPACKAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A .usdz package: a zip archive with stored (not compressed) entries that each start on a 64 byte boundary, whose
 *  first file is the default layer. The archive is mounted through the "zip" archive type of the virtual file system
 *  (the vfspluginZIP plugin has to be loaded), from memory, under a mount point of its own that is removed again on
 *  Close() and when the object is destroyed.
 *  Not thread-safe.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdPackage
{
    public:

    CUsdPackage( void );

    ~CUsdPackage();

    /** True when the bytes start with a zip local file header */
    static bool IsPackage( const UInt8* bytes, UInt64 size );

    /** Mounts the package from memory (the bytes are copied); 'error' says why a package was refused */
    bool Open( const CORE::CDynamicBuffer& bytes, CORE::CString& error );

    /** Reads the file at 'path' (a VFS path or a path on disk) and mounts it */
    bool OpenFile( const CORE::CString& path, CORE::CString& error );

    void Close( void );

    bool IsOpen( void ) const;

    /** The name of the mount of the package in the virtual file system; its files are at "<mount name>/<path in package>" */
    const CORE::CString& GetMountName( void ) const;

    /** The name of the first file of the package, the default layer; empty when the package is not open */
    const CORE::CString& GetDefaultLayerPath( void ) const;

    /** The paths of all the files of the package */
    bool GetFileList( CORE::CString::StringVector& files ) const;

    /** Loads one file of the package */
    bool ReadFile( const CORE::CString& pathInPackage, CORE::CDynamicBuffer& content ) const;

    private:

    CUsdPackage( const CUsdPackage& src );                  /**< not implemented */
    CUsdPackage& operator=( const CUsdPackage& src );       /**< not implemented */

    private:

    CORE::CDynamicBuffer m_memory;
    CORE::CString m_mountName;
    CORE::CString m_defaultLayer;
    bool m_isOpen;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPACKAGE_H ? */
