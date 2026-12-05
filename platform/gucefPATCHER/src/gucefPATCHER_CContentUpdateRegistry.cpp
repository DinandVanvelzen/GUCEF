/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_GUCEFLOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_GUCEFLOGGING_H
#endif /* GUCEF_CORE_GUCEFLOGGING_H ? */

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H
#include "gucefPATCHER_CGupPackContentUpdateStrategy.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H ? */

#include "gucefPATCHER_CContentUpdateRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CContentUpdateRegistry::CContentUpdateRegistry( void )
    : m_strategies()
    , m_order()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentUpdateRegistry::~CContentUpdateRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CContentUpdateRegistry::Register( const TContentUpdateStrategyPtr& strategy )
{GUCEF_TRACE;

    if ( strategy.IsNULL() )
        return false;
    const CORE::CString kind = strategy->GetKind();
    MT::CScopeMutex lock( m_lock );
    if ( kind.IsNULLOrEmpty() || m_strategies.find( kind ) != m_strategies.end() )
        return false;
    m_strategies[ kind ] = strategy;
    m_order.push_back( kind );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentUpdateRegistry::Unregister( const CORE::CString& kind )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TStrategyMap::iterator i = m_strategies.find( kind );
    if ( i == m_strategies.end() )
        return false;
    m_strategies.erase( i );
    for ( CORE::CString::StringVector::iterator o = m_order.begin(); o != m_order.end(); ++o )
    {
        if ( (*o) == kind )
        {
            m_order.erase( o );
            break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentUpdateRegistry::TryGet( const CORE::CString& kind, TContentUpdateStrategyPtr& strategy ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TStrategyMap::const_iterator i = m_strategies.find( kind );
    if ( i == m_strategies.end() )
        return false;
    strategy = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentUpdateRegistry::IsRegistered( const CORE::CString& kind ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_strategies.find( kind ) != m_strategies.end();
}

/*-------------------------------------------------------------------------*/

void
CContentUpdateRegistry::GetKinds( CORE::CString::StringVector& kinds ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    kinds = m_order;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentUpdateRegistry::GetCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_order.size();
}

/*-------------------------------------------------------------------------*/

void
CContentUpdateRegistry::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_strategies.clear();
    m_order.clear();
}

/*-------------------------------------------------------------------------*/

bool
CContentUpdateRegistry::RegisterGupPackStrategy( CContentUpdateRegistry& registry, const CGupPackContentUpdateSettings& settings )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !settings.IsValid( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ContentUpdateRegistry: the guppack strategy is not registered: " << problem );
        return false;
    }
    if ( !registry.Register( TContentUpdateStrategyPtr( GUCEF_NEW CGupPackContentUpdateStrategy( settings ) ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ContentUpdateRegistry: the guppack strategy is not registered: the kind \"" << CGupPackContentUpdateStrategy::KindName << "\" is registered already" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentUpdateRegistry::RegisterGupPackStrategy( CContentUpdateRegistry& registry, const CORE::CString::StringVector& trustedPackKeys )
{GUCEF_TRACE;

    CGupPackContentUpdateSettings settings;
    settings.trustedPackKeys = trustedPackKeys;
    return RegisterGupPackStrategy( registry, settings );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
