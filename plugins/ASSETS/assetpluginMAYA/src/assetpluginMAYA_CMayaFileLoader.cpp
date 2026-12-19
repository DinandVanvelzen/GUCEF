/*
 *  assetpluginMAYA: CMayaFileLoader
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

#include "assetpluginMAYA_CMayaFileLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaFileLoader::CMayaFileLoader( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaFileLoader::Load( const CORE::CString& path, GUCEF::vector< UInt8 >& bytes, CORE::CString& error )
{GUCEF_TRACE;

    bytes.clear();
    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( path, "rb", false );
    CORE::IOAccessPtr access;
    if ( !resource.IsNULL() && !resource->GetAccess().IsNULL() )
        access = resource->GetAccess();
    else
        access = CORE::IOAccessPtr( GUCEF_NEW CORE::CFileAccess( path, "rb" ) );
    if ( access.IsNULL() || !access->IsValid() )
    {
        error = "The file " + path + " cannot be opened";
        return false;
    }
    const UInt64 size = access->GetSize();
    if ( size > 0x7FFFFFFFULL )
    {
        error = "The file " + path + " is larger than 2 GB";
        return false;
    }
    bytes.resize( (size_t) size );
    if ( 0 == size )
        return true;
    if ( 0 != access->Setpos( 0 ) || (UInt32) size != access->Read( &bytes[ 0 ], 1, (UInt32) size ) )
    {
        bytes.clear();
        error = "The file " + path + " cannot be read";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
