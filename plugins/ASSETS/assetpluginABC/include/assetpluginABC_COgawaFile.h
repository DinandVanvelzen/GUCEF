/*
 *  assetpluginABC: COgawaFile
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

#ifndef GUCEF_ASSETPLUGIN_ABC_COGAWAFILE_H
#define GUCEF_ASSETPLUGIN_ABC_COGAWAFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The container of an Alembic archive written by the Ogawa core: a tree of groups and data blobs in one file. The file
 *  starts with the 16 bytes "Ogawa", a flag that is 0xFF once the writer closed the file, a 16 bit version and the position
 *  of the root group. A group is a count of children followed by one 64 bit value per child; a child value with the top bit
 *  set is a data blob (the position of a 64 bit size followed by the bytes), without it a group, 0 for an empty group. The
 *  numbers are little endian. The file is read by position, on demand, through the VFS, so a cache of any size can be read.
 *  Every read is checked against the size of the file.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP COgawaFile
{
    public:

    COgawaFile( void );

    ~COgawaFile();

    /** Opens the file and checks the header; 'error' tells why not */
    bool Open( const CORE::CString& path, CORE::CString& error );

    void Close( void );

    UInt64 GetSize( void ) const;

    UInt16 GetVersion( void ) const;

    /** The child value of the root group */
    UInt64 GetRootGroup( void ) const;

    /** Whether the child value is a data blob */
    static bool IsData( UInt64 child );

    /** The number of children of a group (0 for an empty group); false for a position outside the file or a child that is data */
    bool GetChildCount( UInt64 group, UInt64& count ) const;

    /** The child value at 'index' of a group */
    bool ReadChild( UInt64 group, UInt64 index, UInt64& child ) const;

    /** All child values of a group */
    bool ReadGroup( UInt64 group, GUCEF::vector< UInt64 >& children ) const;

    /** The size in bytes of a data blob; 0 for the empty blob */
    bool GetDataSize( UInt64 data, UInt64& size ) const;

    /** Reads bytes of a data blob */
    bool ReadData( UInt64 data, UInt64 offset, UInt64 size, void* destination ) const;

    /** Reads a whole data blob */
    bool ReadAllData( UInt64 data, GUCEF::vector< UInt8 >& bytes ) const;

    private:

    COgawaFile( const COgawaFile& src );
    COgawaFile& operator=( const COgawaFile& src );

    bool ReadAt( UInt64 position, UInt64 size, void* destination ) const;
    bool ReadUInt64At( UInt64 position, UInt64& value ) const;

    VFS::TBasicVfsResourcePtr m_resource;
    mutable CORE::IOAccessPtr m_access;
    UInt64 m_size;
    UInt64 m_rootGroup;
    UInt16 m_version;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_COGAWAFILE_H ? */
