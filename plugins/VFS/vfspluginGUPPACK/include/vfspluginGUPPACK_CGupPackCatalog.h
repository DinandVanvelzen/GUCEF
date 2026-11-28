/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCATALOG_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCATALOG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H
#include "vfspluginGUPPACK_IGupPackStateStore.h"
#define GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKSTATESTORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

class CGupPackTrustPolicy;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A row of a release catalog (spec section 4.18) */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackCatalogEntry
{
    SGupPackCatalogEntry( void );

    UInt8 packId[ 16 ];
    UInt64 generation;          /**< the current generation of the pack */
    UInt64 minGeneration;       /**< the oldest generation that is still acceptable */
    UInt8 rootDigest[ 32 ];     /**< of the current generation */
    UInt32 flags;               /**< bit 0: the pack is revoked */
};

/**
 *  The release catalog: a small signed list of the current generation of the packs of a title (spec section 4.18).
 *  An application that has loaded a catalog into its trust policy refuses a pack that the catalog does not list,
 *  that it revoked, that is older than the minimum or newer than the catalog knows, and a pack whose root digest is
 *  not the one of the generation that the catalog names. A catalog is accepted only when a trust anchor of the
 *  policy for its channel signed it, it is not expired, it is of the title and channel that the application expects
 *  and it is not older than the newest catalog that the state store has seen.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackCatalog
{
    public:

    enum EFlags
    {
        FlagRevoked = 0x00000001
    };

    enum ELimits
    {
        MaxSize = 16 * 1024 * 1024,
        MaxSignatures = 4
    };

    CGupPackCatalog( void );

    // writing

    void SetTitleId( const UInt8* titleId16 );
    void SetChannel( UInt32 channel );
    void SetCatalogVersion( UInt64 version );
    void SetValidity( UInt64 issuedUtcMs, UInt64 expiresUtcMs );
    void AddEntry( const SGupPackCatalogEntry& entry );

    /** serialises the catalog and signs it with the Ed25519 key of the seed */
    bool Save( const UInt8* signingSeed32, CORE::CDynamicBuffer& output ) const;

    // reading

    /**
     *  Checks and reads a catalog. Nothing of the catalog is used before the signature is verified.
     *  @param nowUtcMs the time to check the expiry against, milliseconds since the Unix epoch
     *  @param store the record of the newest catalog version seen; NULL to skip the check
     */
    bool Load( const void* data                         ,
               UInt32 size                              ,
               const CGupPackTrustPolicy& policy        ,
               UInt32 expectedChannel                   ,
               const UInt8* expectedTitleId16           ,
               UInt64 nowUtcMs                          ,
               IGupPackStateStore* store                ,
               CORE::CString& error                     );

    const SGupPackCatalogEntry* Find( const UInt8* packId16 ) const;
    UInt32 GetEntryCount( void ) const;
    UInt64 GetCatalogVersion( void ) const;
    UInt32 GetChannel( void ) const;
    UInt64 GetExpiresUtcMs( void ) const;

    private:

    static void MakeStoreKey( const UInt8* titleId16, UInt32 channel, UInt8* key16 );

    UInt8 m_titleId[ 16 ];
    UInt32 m_channel;
    UInt64 m_catalogVersion;
    UInt64 m_issuedUtcMs;
    UInt64 m_expiresUtcMs;
    GUCEF::vector< SGupPackCatalogEntry > m_entries;
};

typedef CORE::CTSharedPtr< CGupPackCatalog, MT::CMutex > TGupPackCatalogPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCATALOG_H ? */
