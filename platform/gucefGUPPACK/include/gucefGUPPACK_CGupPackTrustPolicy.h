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

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H

#ifndef GUCEF_GUPPACK_IGUPPACKSTATESTORE_H
#include "gucefGUPPACK_IGupPackStateStore.h"
#define GUCEF_GUPPACK_IGUPPACKSTATESTORE_H
#endif /* GUCEF_GUPPACK_IGUPPACKSTATESTORE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCATALOG_H
#include "gucefGUPPACK_CGupPackCatalog.h"
#define GUCEF_GUPPACK_CGUPPACKCATALOG_H
#endif /* GUCEF_GUPPACK_CGUPPACKCATALOG_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H
#include "gucefGUPPACK_IGupPackKeyProvider.h"
#define GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H
#endif /* GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H ? */


namespace GUCEF {
namespace GUPPACK {

/**
 *  What an application demands of a pack (spec section 7): the profile, the keys that are trusted to sign, the
 *  title and packs that are accepted, the oldest generation and where content keys come from.
 *  The policy belongs to the application. Nothing in a pack, in a configuration file or in the settings of a mount
 *  can make a reader accept less than the policy requires.
 *
 *  Profiles: 0 open (nothing required), 1 integrity (signed, every block verified), 2 protected (and every block
 *  encrypted), 3 hidden (and sections protected and names hidden). Profile 4 is not implemented and is refused.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackTrustPolicy
{
    public:

    static const UInt32 AnyChannel = 0xFFFFFFFFu;

    CGupPackTrustPolicy( void );
    CGupPackTrustPolicy( const CGupPackTrustPolicy& src );
    CGupPackTrustPolicy& operator=( const CGupPackTrustPolicy& src );
    ~CGupPackTrustPolicy();

    void SetRequiredProfile( UInt32 profile );
    UInt32 GetRequiredProfile( void ) const;

    /** a public key that is trusted to sign packs of the channel, or of any channel */
    void AddTrustAnchor( const UInt8* publicKey32, UInt32 channel = AnyChannel );
    bool IsTrustAnchor( const UInt8* publicKey32, UInt32 channel ) const;
    UInt32 GetTrustAnchorCount( void ) const;
    bool GetTrustAnchor( UInt32 index, UInt8* publicKey32, UInt32& channel ) const;

    /** accept only packs of this title */
    void RestrictToTitle( const UInt8* titleId16 );
    bool IsTitleAllowed( const UInt8* titleId16 ) const;

    /** accept only the packs with these ids; with none added every pack is accepted */
    void AddAllowedPackId( const UInt8* packId16 );
    bool IsPackAllowed( const UInt8* packId16 ) const;

    /** refuse packs of an older generation (rollback protection by the application's own record) */
    void SetMinimumGeneration( UInt64 generation );
    UInt64 GetMinimumGeneration( void ) const;

    /**
     *  Lets a pack whose blocks are sealed be loaded without a key provider, for work that moves the sealed bytes of its blocks and
     *  never opens them: the block level updater and the compaction that reassembles the pack. The blocks of such a pack cannot be
     *  decoded, and a pack with protected sections still needs its key. The default is off, as a pack without its key is not read.
     */
    void SetAllowKeylessAccess( bool allow );
    bool GetAllowKeylessAccess( void ) const;

    /** the provider of content keys, not owned by the policy */
    void SetKeyProvider( IGupPackKeyProvider* provider );
    IGupPackKeyProvider* GetKeyProvider( void ) const;

    /**
     *  A pack that is signed is refused when the policy has no trust anchors, unless the policy accepts unverified
     *  packs, which is for development. The default is to refuse.
     */
    void SetAcceptUnverified( bool accept );
    bool GetAcceptUnverified( void ) const;

    /** the record of the highest generation accepted of every pack, not owned by the policy; a pack older than its record is refused and an accepted one is recorded */
    void SetStateStore( IGupPackStateStore* store );
    IGupPackStateStore* GetStateStore( void ) const;

    /** a release catalog that the pack has to be listed in and agree with; none means that no catalog is required */
    void SetCatalog( const TGupPackCatalogPtr& catalog );
    const TGupPackCatalogPtr& GetCatalog( void ) const;

    /**
     *  Adds the demands of another policy, from a less trusted place such as a configuration file, to this one. The result
     *  accepts nothing that this policy refuses for its protection, signature, title, pack or generation:
     *    the required profile and the minimum generation become the higher of the two;
     *    the trust anchors become those that both have, each for the channel that both allow. Without anchors in this
     *    policy those of the demands are taken only when it accepts unverified packs, which it then no longer does;
     *    the title and the ids of the packs become those that both allow;
     *    the key provider, the state store and the catalog are those of this policy, or those of the demands where it has none.
     *  The other permissions of the demands (SetAcceptUnverified(), SetAllowKeylessAccess()) are ignored.
     *  @param reason receives why no pack could satisfy both
     *  @return false, with this policy as it was, when no pack could satisfy both
     */
    bool Restrict( const CGupPackTrustPolicy& demands, CORE::CString& reason );

    private:

    struct SAnchor
    {
        UInt8 key[ 32 ];
        UInt32 channel;
    };
    struct SId
    {
        UInt8 id[ 16 ];
    };

    UInt32 m_requiredProfile;
    GUCEF::vector< SAnchor > m_anchors;
    bool m_restrictTitle;
    UInt8 m_titleId[ 16 ];
    GUCEF::vector< SId > m_allowedPacks;
    UInt64 m_minimumGeneration;
    IGupPackKeyProvider* m_keyProvider;
    bool m_acceptUnverified;
    bool m_allowKeylessAccess;
    IGupPackStateStore* m_stateStore;
    TGupPackCatalogPtr m_catalog;
};

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */
