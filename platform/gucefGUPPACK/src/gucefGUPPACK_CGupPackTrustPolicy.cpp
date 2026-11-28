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

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
