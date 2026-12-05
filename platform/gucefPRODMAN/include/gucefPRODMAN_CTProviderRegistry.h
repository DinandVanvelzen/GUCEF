/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CTREGISTRY_H
#include "CTRegistry.h"
#define GUCEF_CORE_CTREGISTRY_H
#endif /* GUCEF_CORE_CTREGISTRY_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The shape of the extension points of gucefPRODMAN (the pattern of CProductInfoListProviderRegistry): a registry of
 *  provider objects by name, on a CORE::CTRegistry, with shared pointers so a provider that is unregistered while a
 *  caller still holds it stays alive for that caller. A plugin registers its providers when it loads
 *  (GUCEFPlugin_Load) and unregisters them when it unloads (GUCEFPlugin_Unload).
 *
 *  A registry also knows which provider is in use (SetActiveProvider()): the one an application selects from its
 *  settings after the plugins have loaded, with a default that is used while none is selected and when the selected one
 *  unregisters (its plugin unloads), so a caller always has a provider.
 *
 *  Unlike the CTRegistry underneath, registering a name twice is not an exception but a refusal (a plugin that is
 *  loaded twice must not take the process down), and the names come back in the order they were registered, which is
 *  the load order of the plugins and so the order of the bootstrap ini. Thread safe.
 */
template< class TProvider >
class CTProviderRegistry
{
    public:

    typedef CORE::CTSharedPtr< TProvider, MT::CMutex > TProviderPtr;

    /** @param defaultId the id of the provider in use while none was selected, and when the selected one is gone */
    explicit CTProviderRegistry( const CORE::CString& defaultId = CORE::CString::Empty )
        : m_registry()
        , m_order()
        , m_defaultId( defaultId )
        , m_activeId( defaultId )
        , m_selections( 0 )
        , m_lock()
    {GUCEF_TRACE;

    }

    virtual ~CTProviderRegistry()
    {GUCEF_TRACE;

    }

    /** Registers the provider under the name; false for an empty name, no provider, or a name that is registered already */
    bool RegisterProvider( const CORE::CString& name, TProviderPtr provider )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        if ( name.IsNULLOrEmpty() || provider.IsNULL() || m_registry.IsRegistered( name ) )
            return false;
        m_registry.Register( name, provider );
        m_order.push_back( name );
        return true;
    }

    /** Removes the provider of the name; false when there is none */
    bool UnregisterProvider( const CORE::CString& name )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        if ( !m_registry.TryUnregister( name ) )
            return false;
        for ( CORE::CString::StringVector::iterator i = m_order.begin(); i != m_order.end(); ++i )
        {
            if ( (*i) == name )
            {
                m_order.erase( i );
                break;
            }
        }
        return true;
    }

    bool TryGetProvider( const CORE::CString& name, TProviderPtr& provider ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_registry.TryLookup( name, provider, true );
    }

    bool IsRegistered( const CORE::CString& name ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_registry.IsRegistered( name );
    }

    UInt32 GetProviderCount( void ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return (UInt32) m_order.size();
    }

    /** The names in the order of registration */
    void GetProviderNames( CORE::CString::StringVector& names ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        names = m_order;
    }

    /** Selects the provider in use; false when none is registered under the id */
    bool SetActiveProvider( const CORE::CString& providerId )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        if ( !m_registry.IsRegistered( providerId ) )
            return false;
        if ( m_activeId != providerId )
        {
            m_activeId = providerId;
            ++m_selections;
        }
        return true;
    }

    /** The id of the provider in use: the default one while none is selected or the selected one is gone */
    CORE::CString GetActiveProviderId( void ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_registry.IsRegistered( m_activeId ) ? m_activeId : m_defaultId;
    }

    /** The provider in use; an empty pointer when not even the default one is registered */
    TProviderPtr GetActiveProvider( void ) const
    {GUCEF_TRACE;

        TProviderPtr provider;
        MT::CScopeMutex lock( m_lock );
        m_registry.TryLookup( m_registry.IsRegistered( m_activeId ) ? m_activeId : m_defaultId, provider, true );
        return provider;
    }

    /** How often another provider was selected: a number that changes with the selection */
    UInt64 GetSelectionCount( void ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_selections;
    }

    void UnregisterAll( void )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        m_registry.UnregisterAll();
        m_order.clear();
        m_activeId = m_defaultId;
    }

    private:

    CTProviderRegistry( const CTProviderRegistry& src );                /**< not implemented */
    CTProviderRegistry& operator=( const CTProviderRegistry& src );     /**< not implemented */

    CORE::CTRegistry< TProvider, MT::CMutex > m_registry;
    CORE::CString::StringVector m_order;
    CORE::CString m_defaultId;
    CORE::CString m_activeId;
    UInt64 m_selections;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */
