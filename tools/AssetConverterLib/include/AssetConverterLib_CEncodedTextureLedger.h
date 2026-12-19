/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#ifndef ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H
#define ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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

/**
 *  Which texture files this process has encoded and from what. Assets that are cooked at the same time share textures: the
 *  first cook that asks for a file encodes it, another one waits for it and takes the file that is there.
 *
 *  A cook calls Begin() with the VFS path of the file and the key of what it is made from, and End() after it in every
 *  case. The members may be called from several threads.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CEncodedTextureLedger
{
    public:

    CEncodedTextureLedger( void );

    ~CEncodedTextureLedger();

    /**
     *  Waits until no other cook works on the file and keeps it for the caller until End(). True when the file was made from
     *  the same key and is there: there is nothing to encode
     */
    bool Begin( const CORE::CString& vfsPath, const CORE::CString& key );

    /** 'isWritten': the file is there and was made from the key of Begin() */
    void End( const CORE::CString& vfsPath, bool isWritten );

    private:

    class CEntry
    {
        public:

        MT::CMutex busy;
        CORE::CString key;      /**< empty: not written */
        UInt32 users;           /**< the calls of Begin() without their End() */
    };
    typedef GUCEF::map< CORE::CString, CEntry* > TEntryMap;

    /** The files that are remembered at most; the ones nobody works on are forgotten beyond it */
    static const UInt32 MaxEntries = 16384;

    void DropIdleEntries( void );

    CEncodedTextureLedger( const CEncodedTextureLedger& src );            /**< not implemented */
    CEncodedTextureLedger& operator=( const CEncodedTextureLedger& src ); /**< not implemented */

    private:

    MT::CMutex m_lock;
    TEntryMap m_entries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CENCODEDTEXTURELEDGER_H ? */
