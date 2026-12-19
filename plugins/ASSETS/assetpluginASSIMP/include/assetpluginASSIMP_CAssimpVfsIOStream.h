/*
 *  assetpluginASSIMP: CAssimpVfsIOStream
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPVFSIOSTREAM_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPVFSIOSTREAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <assimp/IOStream.hpp>

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#include "assetpluginASSIMP_macros.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A read only stream of assimp over a file of the VFS: the reads, seeks and the size of the file come from the access
 *  object of the VFS resource. Writing is not supported (the import only reads).
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpVfsIOStream : public Assimp::IOStream
{
    public:

    /** The stream of an open VFS resource; the stream keeps the resource open until it is deleted */
    CAssimpVfsIOStream( const VFS::TBasicVfsResourcePtr& resource );

    virtual ~CAssimpVfsIOStream();

    virtual size_t Read( void* buffer, size_t size, size_t count ) GUCEF_VIRTUAL_OVERRIDE;

    /** Always 0: the stream is read only */
    virtual size_t Write( const void* buffer, size_t size, size_t count ) GUCEF_VIRTUAL_OVERRIDE;

    virtual aiReturn Seek( size_t offset, aiOrigin origin ) GUCEF_VIRTUAL_OVERRIDE;

    virtual size_t Tell( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual size_t FileSize( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the resource has a readable access object */
    bool IsValid( void ) const;

    private:

    CAssimpVfsIOStream( const CAssimpVfsIOStream& src );            /**< not implemented */
    CAssimpVfsIOStream& operator=( const CAssimpVfsIOStream& src ); /**< not implemented */

    VFS::TBasicVfsResourcePtr m_resource;
    CORE::IOAccessPtr m_access;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPVFSIOSTREAM_H ? */
