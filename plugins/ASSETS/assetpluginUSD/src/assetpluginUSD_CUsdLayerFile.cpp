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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#include "assetpluginUSD_CUsdCrateReader.h"
#include "assetpluginUSD_CUsdTextReader.h"
#include "assetpluginUSD_CUsdPackage.h"

#include "assetpluginUSD_CUsdLayerFile.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdLayerFile::EFormat
CUsdLayerFile::Detect( const UInt8* bytes, UInt64 size )
{GUCEF_TRACE;

    if ( CUsdCrateReader::IsCrate( bytes, size ) )
        return FORMAT_CRATE;
    if ( CUsdTextReader::IsText( bytes, size ) )
        return FORMAT_TEXT;
    if ( CUsdPackage::IsPackage( bytes, size ) )
        return FORMAT_PACKAGE;
    return FORMAT_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CUsdLayerFile::Read( const CORE::CDynamicBuffer& bytes, CUsdLayer& out, CORE::CString& error )
{GUCEF_TRACE;

    const UInt8* data = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
    switch ( Detect( data, bytes.GetDataSize() ) )
    {
        case FORMAT_CRATE:
        {
            CUsdCrateReader reader;
            return reader.Read( bytes, out, error );
        }
        case FORMAT_TEXT:
        {
            CUsdTextReader reader;
            return reader.Read( bytes, out, error );
        }
        case FORMAT_PACKAGE:
        {
            CUsdPackage package;
            if ( !package.Open( bytes, error ) )
                return false;
            CORE::CDynamicBuffer layerBytes;
            if ( !package.ReadFile( package.GetDefaultLayerPath(), layerBytes ) )
            {
                error = "The default layer " + package.GetDefaultLayerPath() + " cannot be read from the usdz package";
                return false;
            }
            const UInt8* layerData = static_cast< const UInt8* >( layerBytes.GetConstBufferPtr() );
            const EFormat layerFormat = Detect( layerData, layerBytes.GetDataSize() );
            if ( FORMAT_CRATE != layerFormat && FORMAT_TEXT != layerFormat )
            {
                error = "The default layer " + package.GetDefaultLayerPath() + " of the usdz package is not a USD layer";
                return false;
            }
            return Read( layerBytes, out, error );
        }
        default:
            error = "The data is not a USD file: it starts with neither PXR-USDC, #usda nor a zip header";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

CUsdLayerFile::EFormat
CUsdLayerFile::DetectFile( const CORE::CString& path )
{GUCEF_TRACE;

    UInt8 head[ 16 ];
    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( path, "rb", false );
    if ( !resource.IsNULL() && !resource->GetAccess().IsNULL() )
    {
        CORE::IOAccessPtr access = resource->GetAccess();
        return Detect( head, access->Read( head, 1, 16 ) );
    }
    // not in the virtual file system: a file on disk
    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
        return FORMAT_UNKNOWN;
    return Detect( head, file.Read( head, 1, 16 ) );
}

/*-------------------------------------------------------------------------*/

bool
CUsdLayerFile::ReadFile( const CORE::CString& path, CUsdLayer& out, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path ) && !bytes.LoadContentFromFile( path ) )
    {
        error = "The file " + path + " cannot be read";
        return false;
    }
    return Read( bytes, out, error );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
