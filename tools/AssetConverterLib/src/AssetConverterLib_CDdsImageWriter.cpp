/*
 *  AssetConverterLib: half float DDS textures over IMAGE::CDdsFile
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefCORE_Logging.h"

#include "AssetConverterLib_CDdsImageWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDdsImageWriter::MakeRgba16F( UInt32 width, UInt32 height, const Float32* rgba, IMAGE::CDdsFile& dds )
{GUCEF_TRACE;

    if ( 0 == width || 0 == height || GUCEF_NULL == rgba )
        return false;
    IMAGE::CDdsFile made;
    if ( !made.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, width, height, 1, 1, 1, false ) )
        return false;
    const size_t count = (size_t) width * height * 4;
    GUCEF::vector< UInt16 > halves( count );
    for ( size_t i=0; i<count; ++i )
        halves[ i ] = MATH::CFloat16::FromFloat32( rgba[ i ] ).GetBits();
    // the bytes of a half float are those of an UInt16 in the byte order of the machine; DDS holds them little endian
    GUCEF::vector< UInt8 > bytes( count * 2 );
    for ( size_t i=0; i<count; ++i )
    {
        bytes[ i * 2 ] = (UInt8) ( halves[ i ] & 0xFF );
        bytes[ i * 2 + 1 ] = (UInt8) ( halves[ i ] >> 8 );
    }
    if ( !made.SetLevelData( 0, 0, &bytes[ 0 ], bytes.size() ) )
        return false;
    dds = made;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageWriter::ToBuffer( UInt32 width, UInt32 height, const Float32* rgba, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    IMAGE::CDdsFile dds;
    if ( !MakeRgba16F( width, height, rgba, dds ) )
        return false;
    CORE::CDynamicBufferAccess access( bytes );
    return dds.Save( access );
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageWriter::Store( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const Float32* rgba )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !ToBuffer( width, height, rgba, bytes ) )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = CORE::StripFilename( vfsPath );
    if ( !folder.IsNULLOrEmpty() )
        vfs.CreateDir( folder );
    if ( !vfs.StoreAsFile( vfsPath, bytes, 0, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageWriter: Cannot write " << vfsPath );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
