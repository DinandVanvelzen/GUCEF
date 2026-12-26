/*
 *  AssetConverterLib: the results of build steps by key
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#define ASSETCONVERTERLIB_CPACKBUILDCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackBuildCacheEntry;
class CPackBuildStepResult;

/*-------------------------------------------------------------------------*/

/**
 *  The results of build steps by key, in "<folder>/<2 digits>/<key>/files/". An entry is made in a temporary folder of the
 *  same depth and renamed when it is complete; its files are checked against their digests when it is used, and a damaged
 *  one is dropped. It also holds what the key of each step was made of when it ran last, to tell why a step runs again.
 *  Safe to use from several threads, and by several processes on one folder.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildCache
{
    public:

    CPackBuildCache( void );

    ~CPackBuildCache();

    /** 'limitInBytes' 0 for no limit. Nothing is written until the first entry is made */
    bool Open( const CORE::CString& vfsFolder, UInt64 limitInBytes );

    /** An entry whose files are as they were written: every file is read. A damaged entry is removed */
    bool Find( const CORE::CString& key, CPackBuildCacheEntry& entry );

    /** An entry whose files are all there with their sizes; reads no file and changes nothing, for planning */
    bool Peek( const CORE::CString& key, CPackBuildCacheEntry& entry ) const;

    /** The folder a step writes to */
    bool BeginEntry( const CORE::CString& key, CORE::CString& temporaryVfsFolder );

    /** Keeps the files that the result names. When there is an entry with the key by now, that one is given back */
    bool CommitEntry( const CORE::CString& key, const CORE::CString& temporaryVfsFolder, const CORE::CDataNode& keyParts, const CPackBuildStepResult& result, CPackBuildCacheEntry& entry );

    void AbandonEntry( const CORE::CString& temporaryVfsFolder );

    /** Notes that the entry is used now, for Trim() */
    void MarkUsed( const CORE::CString& key );

    /** Removes the entries used longest ago until the limit is kept, never those in use; the number removed */
    UInt32 Trim( const CORE::CString::StringVector& keysInUse );

    /** What the key of a step was made of when it ran last. 'stepName' tells the step from all others that use the cache */
    bool StoreKeyParts( const CORE::CString& stepName, const CORE::CDataNode& keyParts );

    bool LoadKeyParts( const CORE::CString& stepName, CORE::CDataNode& keyParts ) const;

    const CORE::CString& GetFolder( void ) const;

    private:

    CPackBuildCache( const CPackBuildCache& src );              /**< not implemented */
    CPackBuildCache& operator=( const CPackBuildCache& src );   /**< not implemented */

    CORE::CString GetEntryFolder( const CORE::CString& key ) const;

    bool LoadEntry( const CORE::CString& key, CPackBuildCacheEntry& entry ) const;

    void RemoveAbandoned( void );

    MT::CMutex m_lock;
    CORE::CString m_vfsFolder;
    UInt64 m_limitInBytes;
    bool m_isSwept;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHE_H ? */
