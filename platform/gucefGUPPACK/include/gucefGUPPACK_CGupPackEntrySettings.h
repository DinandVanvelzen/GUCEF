/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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


#ifndef GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H
#define GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EGupPackCompressionScope
{
    GUPPACK_SCOPE_NONE = 0,         /**< stored as is */
    GUPPACK_SCOPE_BLOCK,            /**< every block compressed separately, random access */
    GUPPACK_SCOPE_STREAM            /**< the whole entry is one compressed stream, cut into blocks for storage */
};

/**
 *  How one entry of a pack is stored: compression scope and codec, passthrough, archive type and modification time.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackEntrySettings
{
    public:

    CGupPackEntrySettings( void );
    CGupPackEntrySettings( const CGupPackEntrySettings& src );
    CGupPackEntrySettings& operator=( const CGupPackEntrySettings& src );
    ~CGupPackEntrySettings();

    EGupPackCompressionScope GetScope( void ) const;
    void SetScope( EGupPackCompressionScope value );

    /** default CompressionCodec */
    const CORE::CString& GetCodecFamily( void ) const;
    void SetCodecFamily( const CORE::CString& value );

    /** default deflate */
    const CORE::CString& GetCodecType( void ) const;
    void SetCodecType( const CORE::CString& value );

    const CORE::CString::StringMap& GetCodecParams( void ) const;
    void SetCodecParams( const CORE::CString::StringMap& value );
    void SetCodecParamValue( const CORE::CString& key, const CORE::CString& value );

    /** stored raw and contiguous so that it can be mounted without copying (nested archives) */
    bool GetPassthrough( void ) const;
    void SetPassthrough( bool value );

    /** whether a small entry may go into a shared block when the pack has solid blocks, default true */
    bool GetAllowSolid( void ) const;
    void SetAllowSolid( bool value );

    /** the entry is an archive that a consumer can mount (a VFS, a tool) */
    bool GetIsArchive( void ) const;
    void SetIsArchive( bool value );

    /** the archive type of such an entry, for example guppack or zip */
    const CORE::CString& GetArchiveType( void ) const;
    void SetArchiveType( const CORE::CString& value );

    /** milliseconds since the Unix epoch, UTC, 0 = not stored */
    UInt64 GetModificationTimeMs( void ) const;
    void SetModificationTimeMs( UInt64 value );

    private:

    EGupPackCompressionScope m_scope;
    CORE::CString m_codecFamily;
    CORE::CString m_codecType;
    CORE::CString::StringMap m_codecParams;
    bool m_passthrough;
    bool m_allowSolid;
    bool m_isArchive;
    CORE::CString m_archiveType;
    UInt64 m_modificationTimeMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H ? */
