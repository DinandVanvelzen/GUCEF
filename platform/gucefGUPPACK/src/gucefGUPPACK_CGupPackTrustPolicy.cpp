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

#include <string.h>

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

namespace GUCEF {
namespace GUPPACK {

CGupPackTrustPolicy::CGupPackTrustPolicy( void )
    : m_requiredProfile( 0 )
    , m_anchors()
    , m_restrictTitle( false )
    , m_allowedPacks()
    , m_minimumGeneration( 0 )
    , m_keyProvider( GUCEF_NULL )
    , m_acceptUnverified( false )
    , m_allowKeylessAccess( false )
    , m_stateStore( GUCEF_NULL )
    , m_catalog()
{GUCEF_TRACE;

    memset( m_titleId, 0, sizeof( m_titleId ) );
}

/*-------------------------------------------------------------------------*/

CGupPackTrustPolicy::CGupPackTrustPolicy( const CGupPackTrustPolicy& src )
    : m_requiredProfile( src.m_requiredProfile )
    , m_anchors( src.m_anchors )
    , m_restrictTitle( src.m_restrictTitle )
    , m_allowedPacks( src.m_allowedPacks )
    , m_minimumGeneration( src.m_minimumGeneration )
    , m_keyProvider( src.m_keyProvider )
    , m_acceptUnverified( src.m_acceptUnverified )
    , m_allowKeylessAccess( src.m_allowKeylessAccess )
    , m_stateStore( src.m_stateStore )
    , m_catalog( src.m_catalog )
{GUCEF_TRACE;

    memcpy( m_titleId, src.m_titleId, sizeof( m_titleId ) );
}

/*-------------------------------------------------------------------------*/

CGupPackTrustPolicy&
CGupPackTrustPolicy::operator=( const CGupPackTrustPolicy& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_requiredProfile = src.m_requiredProfile;
        m_anchors = src.m_anchors;
        m_restrictTitle = src.m_restrictTitle;
        memcpy( m_titleId, src.m_titleId, sizeof( m_titleId ) );
        m_allowedPacks = src.m_allowedPacks;
        m_minimumGeneration = src.m_minimumGeneration;
        m_keyProvider = src.m_keyProvider;
        m_acceptUnverified = src.m_acceptUnverified;
        m_allowKeylessAccess = src.m_allowKeylessAccess;
        m_stateStore = src.m_stateStore;
        m_catalog = src.m_catalog;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackTrustPolicy::~CGupPackTrustPolicy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void CGupPackTrustPolicy::SetRequiredProfile( UInt32 profile ) { m_requiredProfile = profile; }
UInt32 CGupPackTrustPolicy::GetRequiredProfile( void ) const { return m_requiredProfile; }

/*-------------------------------------------------------------------------*/

void
CGupPackTrustPolicy::AddTrustAnchor( const UInt8* publicKey32, UInt32 channel )
{GUCEF_TRACE;

    SAnchor anchor;
    memcpy( anchor.key, publicKey32, 32 );
    anchor.channel = channel;
    m_anchors.push_back( anchor );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTrustPolicy::IsTrustAnchor( const UInt8* publicKey32, UInt32 channel ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_anchors.size(); ++i )
        if ( 0 == memcmp( m_anchors[ i ].key, publicKey32, 32 ) && ( m_anchors[ i ].channel == AnyChannel || m_anchors[ i ].channel == channel ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32 CGupPackTrustPolicy::GetTrustAnchorCount( void ) const { return (UInt32) m_anchors.size(); }

/*-------------------------------------------------------------------------*/

void CGupPackTrustPolicy::SetAllowKeylessAccess( bool allow ) { m_allowKeylessAccess = allow; }
bool CGupPackTrustPolicy::GetAllowKeylessAccess( void ) const { return m_allowKeylessAccess; }

bool
CGupPackTrustPolicy::GetTrustAnchor( UInt32 index, UInt8* publicKey32, UInt32& channel ) const
{GUCEF_TRACE;

    if ( index >= m_anchors.size() )
        return false;
    memcpy( publicKey32, m_anchors[ index ].key, 32 );
    channel = m_anchors[ index ].channel;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupPackTrustPolicy::RestrictToTitle( const UInt8* titleId16 )
{GUCEF_TRACE;

    memcpy( m_titleId, titleId16, 16 );
    m_restrictTitle = true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTrustPolicy::IsTitleAllowed( const UInt8* titleId16 ) const
{GUCEF_TRACE;

    return !m_restrictTitle || 0 == memcmp( m_titleId, titleId16, 16 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackTrustPolicy::AddAllowedPackId( const UInt8* packId16 )
{GUCEF_TRACE;

    SId id;
    memcpy( id.id, packId16, 16 );
    m_allowedPacks.push_back( id );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackTrustPolicy::IsPackAllowed( const UInt8* packId16 ) const
{GUCEF_TRACE;

    if ( m_allowedPacks.empty() )
        return true;
    for ( size_t i = 0; i < m_allowedPacks.size(); ++i )
        if ( 0 == memcmp( m_allowedPacks[ i ].id, packId16, 16 ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void CGupPackTrustPolicy::SetMinimumGeneration( UInt64 generation ) { m_minimumGeneration = generation; }
UInt64 CGupPackTrustPolicy::GetMinimumGeneration( void ) const { return m_minimumGeneration; }
void CGupPackTrustPolicy::SetKeyProvider( IGupPackKeyProvider* provider ) { m_keyProvider = provider; }
IGupPackKeyProvider* CGupPackTrustPolicy::GetKeyProvider( void ) const { return m_keyProvider; }
void CGupPackTrustPolicy::SetAcceptUnverified( bool accept ) { m_acceptUnverified = accept; }
bool CGupPackTrustPolicy::GetAcceptUnverified( void ) const { return m_acceptUnverified; }
void CGupPackTrustPolicy::SetStateStore( IGupPackStateStore* store ) { m_stateStore = store; }
IGupPackStateStore* CGupPackTrustPolicy::GetStateStore( void ) const { return m_stateStore; }
void CGupPackTrustPolicy::SetCatalog( const TGupPackCatalogPtr& catalog ) { m_catalog = catalog; }
const TGupPackCatalogPtr& CGupPackTrustPolicy::GetCatalog( void ) const { return m_catalog; }

/*-------------------------------------------------------------------------*/

bool
CGupPackTrustPolicy::Restrict( const CGupPackTrustPolicy& demands, CORE::CString& reason )
{GUCEF_TRACE;

    CGupPackTrustPolicy result( *this );
    if ( demands.m_requiredProfile > result.m_requiredProfile )
        result.m_requiredProfile = demands.m_requiredProfile;
    if ( demands.m_minimumGeneration > result.m_minimumGeneration )
        result.m_minimumGeneration = demands.m_minimumGeneration;

    if ( !demands.m_anchors.empty() )
    {
        if ( !m_anchors.empty() )
        {
            // an anchor for any channel gives way to the same key for one channel
            result.m_anchors.clear();
            for ( size_t d = 0; d < demands.m_anchors.size(); ++d )
            {
                for ( size_t a = 0; a < m_anchors.size(); ++a )
                {
                    if ( 0 != memcmp( demands.m_anchors[ d ].key, m_anchors[ a ].key, 32 ) )
                        continue;
                    const UInt32 wanted = demands.m_anchors[ d ].channel;
                    const UInt32 allowed = m_anchors[ a ].channel;
                    if ( wanted == allowed || AnyChannel == allowed )
                        result.m_anchors.push_back( demands.m_anchors[ d ] );
                    else
                    if ( AnyChannel == wanted )
                        result.m_anchors.push_back( m_anchors[ a ] );
                }
            }
            if ( result.m_anchors.empty() )
            {
                reason = "None of the trust anchors is one that the policy of the application accepts";
                return false;
            }
        }
        else
        if ( m_acceptUnverified )
        {
            result.m_anchors = demands.m_anchors;
            result.m_acceptUnverified = false;
        }
        // without anchors the policy refuses every signed pack: anchors from elsewhere would make it accept some
    }

    if ( demands.m_restrictTitle )
    {
        if ( !IsTitleAllowed( demands.m_titleId ) )
        {
            reason = "The title is not the one that the policy of the application accepts";
            return false;
        }
        result.RestrictToTitle( demands.m_titleId );
    }

    if ( !demands.m_allowedPacks.empty() )
    {
        result.m_allowedPacks.clear();
        for ( size_t i = 0; i < demands.m_allowedPacks.size(); ++i )
            if ( IsPackAllowed( demands.m_allowedPacks[ i ].id ) )
                result.m_allowedPacks.push_back( demands.m_allowedPacks[ i ] );
        if ( result.m_allowedPacks.empty() )
        {
            reason = "None of the packs is one that the policy of the application accepts";
            return false;
        }
    }

    if ( GUCEF_NULL == result.m_keyProvider )
        result.m_keyProvider = demands.m_keyProvider;
    if ( GUCEF_NULL == result.m_stateStore )
        result.m_stateStore = demands.m_stateStore;
    if ( result.m_catalog.IsNULL() )
        result.m_catalog = demands.m_catalog;
    *this = result;
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
