/*
 *  AssetStoreConverterHook: the bounded cache of the contact sheets of the render hook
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

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURECACHE_H
#define ASSETSTORECONVERTERHOOK_CCAPTURECACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURESHEET_H
#include "AssetStoreConverterHook_CCaptureSheet.h"
#define ASSETSTORECONVERTERHOOK_CCAPTURESHEET_H
#endif /* ASSETSTORECONVERTERHOOK_CCAPTURESHEET_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Contact sheets kept in a folder of the VFS under a key that stands for everything the picture is made of (the
 *  content of the files of the asset, the stage, the tile size, the build of the workbench): "<key>.png" and
 *  "<key>.json" (the SHA-256 and size of the PNG, what was captured, the owning packs, the last use). The key is 64 lower
 *  case hex digits.
 *
 *  The cache knows nothing about licences: whoever asks it decides first whether the content may be shown, and drops
 *  the sheets of a pack that may not (PurgeOwner()).
 *
 *  Bounded: when a sheet is stored the least recently used ones go until the bytes and the number of entries are within
 *  their limits again; a sheet larger than the byte limit is not kept. A sheet whose PNG is not the one its entry
 *  names (half written, damaged) is dropped when it is asked for. Opening the folder removes what an interrupted write
 *  left; only files named as the cache names them are touched. Several processes may use one folder: files are
 *  replaced atomically, and the folder is read again now and then so the limits hold over all of them.
 *
 *  Thread safe.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CCaptureCache
{
    public:

    static const UInt32 MaxEntryDocumentBytes = 262144;
    static const UInt32 MaxSheetBytes = 8 * 1024 * 1024;
    static const UInt32 StoresBetweenScans = 32;

    CCaptureCache( void );
    ~CCaptureCache();

    /** Takes the folder of the VFS (writable); limits of 0 keep nothing */
    void Open( const CORE::CString& vfsFolder, UInt64 maxBytes, UInt32 maxEntries );

    /** The sheet of the key; 'owners' are added to those of the entry. False when it is not there or is damaged */
    bool Find( const CORE::CString& key, const CORE::CString::StringSet& owners, CCaptureSheet& sheet );

    /** Keeps the sheet under the key */
    bool Store( const CORE::CString& key, const CCaptureSheet& sheet );

    /** Removes every sheet that shows content of the owner; the number removed */
    UInt32 PurgeOwner( const CORE::CString& owner );

    UInt32 GetEntryCount( void ) const;

    UInt64 GetByteCount( void ) const;

    /** 64 lower case hex digits */
    static bool IsValidKey( const CORE::CString& key );

    private:

    struct SEntry
    {
        UInt64 bytes;
        UInt64 lastUsedMs;
        CORE::CString::StringSet owners;

        SEntry( void ) : bytes( 0 ), lastUsedMs( 0 ), owners() {}
    };
    typedef GUCEF::map< CORE::CString, SEntry > TEntryMap;

    CCaptureCache( const CCaptureCache& src );              /**< not implemented */
    CCaptureCache& operator=( const CCaptureCache& src );   /**< not implemented */

    CORE::CString PngPath( const CORE::CString& key ) const;
    CORE::CString DocumentPath( const CORE::CString& key ) const;

    bool LoadDocumentLocked( const CORE::CString& key, SEntry& entry, CORE::CString& digest, CORE::CDataNode& info ) const;
    bool WriteDocumentLocked( const CORE::CString& key, const SEntry& entry, const CORE::CString& digest, const CORE::CDataNode& info ) const;
    void ScanLocked( void );
    void EvictLocked( void );
    void RemoveLocked( const CORE::CString& key );

    mutable MT::CMutex m_lock;
    CORE::CString m_folder;
    UInt64 m_maxBytes;
    UInt32 m_maxEntries;
    TEntryMap m_entries;
    UInt64 m_bytes;
    UInt32 m_storesSinceScan;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CCAPTURECACHE_H ? */
