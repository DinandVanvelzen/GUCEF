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

#ifndef GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#define GUCEF_GUPPACK_CGUPPACKVERSIONID_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

enum EGupPackVersionKind
{
    GUPPACK_VERSION_UNKNOWN = 0,
    GUPPACK_VERSION_SIGNED_ROOT = 1,        /**< the digest is the SHA-256 of the signed root of a signed pack */
    GUPPACK_VERSION_CONTENT_CATALOG = 2     /**< the digest is the content catalog digest: the paths, the sizes and the SHA-256 of the content of all entries */
};

/**
 *  The logical identity of one version of a pack: the pack, the generation and a digest of what the version holds.
 *  The digest is that of the signed root of a signed pack, and the content catalog digest for every other root, so that
 *  two physical layouts of the same version are the same version. A delta pack names the version it applies to and the
 *  version it makes by this identity.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackVersionId
{
    public:

    CGupPackVersionId( void );
    CGupPackVersionId( const CGupPackVersionId& src );
    CGupPackVersionId& operator=( const CGupPackVersionId& src );
    ~CGupPackVersionId();

    /** the identity of the pack, stable across its versions */
    const UInt8* GetPackId( void ) const;
    void SetPackId( const UInt8* value16 );

    /** the title or product the pack belongs to */
    const UInt8* GetTitleId( void ) const;
    void SetTitleId( const UInt8* value16 );

    /** the generation of the version */
    UInt64 GetGeneration( void ) const;
    void SetGeneration( UInt64 value );

    /** what the digest is the digest of */
    EGupPackVersionKind GetKind( void ) const;
    void SetKind( EGupPackVersionKind value );

    /** the digest of the logical content of the version */
    const UInt8* GetDigest( void ) const;
    void SetDigest( const UInt8* value32 );

    /** whether the kind is known and so the identity says something */
    bool IsKnown( void ) const;

    /** the same pack: pack id and title id are equal */
    bool IsSamePack( const CGupPackVersionId& other ) const;

    /** the same version: the same pack, generation, kind and digest */
    bool IsSameVersion( const CGupPackVersionId& other ) const;

    /** a short text for logs and the inspect output: pack id and digest as hexadecimal text, the generation and the kind */
    CORE::CString Describe( void ) const;

    private:

    UInt8 m_packId[ 16 ];
    UInt8 m_titleId[ 16 ];
    UInt64 m_generation;
    EGupPackVersionKind m_kind;
    UInt8 m_digest[ 32 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKVERSIONID_H ? */
