/*
 *  AssetWorkbenchLib: a folder or a file of the preview of an output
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

#ifndef ASSETWORKBENCHLIB_CPACKTREEENTRY_H
#define ASSETWORKBENCHLIB_CPACKTREEENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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

/** a folder or a file of the preview of an output */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackTreeEntry
{
    public:

    CPackTreeEntry( void );

    /** In the pack */
    const CORE::CString& GetPath( void ) const { return m_path; }
    void SetPath( const CORE::CString& value ) { m_path = value; }

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    UInt32 GetLevel( void ) const { return m_level; }
    void SetLevel( UInt32 value ) { m_level = value; }

    bool IsFolder( void ) const { return m_isFolder; }
    void SetIsFolder( bool value ) { m_isFolder = value; }

    UInt32 GetFileCount( void ) const { return m_fileCount; }
    void SetFileCount( UInt32 value ) { m_fileCount = value; }

    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    /** For an entry that came with another item */
    const CORE::CString& GetOwnerItemId( void ) const { return m_ownerItemId; }
    void SetOwnerItemId( const CORE::CString& value ) { m_ownerItemId = value; }

    const CORE::CString& GetFormat( void ) const { return m_format; }
    void SetFormat( const CORE::CString& value ) { m_format = value; }

    UInt64 GetSize( void ) const { return m_size; }
    void SetSize( UInt64 value ) { m_size = value; }

    bool IsSizeKnown( void ) const { return m_sizeKnown; }
    void SetIsSizeKnown( bool value ) { m_sizeKnown = value; }

    ASSETCONVERTER::TPackItemStatus GetStatus( void ) const { return m_status; }
    void SetStatus( ASSETCONVERTER::TPackItemStatus value ) { m_status = value; }

    /** The item has no file yet */
    bool IsGap( void ) const { return m_isGap; }
    void SetIsGap( bool value ) { m_isGap = value; }

    /** Another item with the same path, empty for none */
    const CORE::CString& GetConflictItemId( void ) const { return m_conflictItemId; }
    void SetConflictItemId( const CORE::CString& value ) { m_conflictItemId = value; }

    /** Against a built pack: "added", "changed", "missing", or empty */
    const CORE::CString& GetDifference( void ) const { return m_difference; }
    CORE::CString& GetDifference( void ) { return m_difference; }
    void SetDifference( const CORE::CString& value ) { m_difference = value; }

    private:

    CORE::CString m_path;
    CORE::CString m_name;
    UInt32 m_level;
    bool m_isFolder;
    UInt32 m_fileCount;
    CORE::CString m_itemId;
    CORE::CString m_ownerItemId;
    CORE::CString m_format;
    UInt64 m_size;
    bool m_sizeKnown;
    ASSETCONVERTER::TPackItemStatus m_status;
    bool m_isGap;
    CORE::CString m_conflictItemId;
    CORE::CString m_difference;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackTreeEntry > TPackTreeEntryVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKTREEENTRY_H ? */
