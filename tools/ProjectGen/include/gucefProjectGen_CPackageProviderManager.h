/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#define GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackageProviderManager;

/**
 *  The use of a package provider. While a lease on a provider exists, CPackageProviderManager::UnregisterPackageProvider()
 *  of that provider waits, so that the plugin the provider is in is not unloaded while the provider is used.
 *  A lease is used like a pointer to the provider; a null lease has no provider. Copies are leases of their own.
 *  Let go of a lease once the provider is not needed any more, and never hold one on the thread that unloads the plugin
 *  of its provider: the unregistering would wait for it forever.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageProviderLease
{
    public:

    CPackageProviderLease( void );
    CPackageProviderLease( const CPackageProviderLease& src );
    CPackageProviderLease& operator=( const CPackageProviderLease& src );
    ~CPackageProviderLease();

    CIPackageProvider* operator->( void ) const;
    CIPackageProvider& operator*( void ) const;
    CIPackageProvider* GetPointer( void ) const;
    bool IsNULL( void ) const;

    /** Ends the lease, the lease is null afterwards */
    void Release( void );

    private:
    friend class CPackageProviderManager;

    /** The manager counted the lease already */
    CPackageProviderLease( const CPackageProviderManager* manager, CIPackageProvider* provider );

    const CPackageProviderManager* m_manager;
    CIPackageProvider* m_provider;
};

inline bool operator==( const CPackageProviderLease& lease, const CIPackageProvider* provider ) { return lease.GetPointer() == provider; }
inline bool operator==( const CIPackageProvider* provider, const CPackageProviderLease& lease ) { return lease.GetPointer() == provider; }
inline bool operator!=( const CPackageProviderLease& lease, const CIPackageProvider* provider ) { return lease.GetPointer() != provider; }
inline bool operator!=( const CIPackageProvider* provider, const CPackageProviderLease& lease ) { return lease.GetPointer() != provider; }

/*-------------------------------------------------------------------------*/

/**
 *  The package providers by feed type. Plugins register theirs when loaded and unregister them when unloaded.
 *  Thread safety: all members can be used from any thread at any time. A provider is handed out as a lease
 *  (CPackageProviderLease): unregistering a provider waits until no lease of it is left.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageProviderManager
{
    public:

    CPackageProviderManager( void );

    ~CPackageProviderManager();

    void RegisterPackageProvider( CIPackageProvider* provider );

    /**
     *  After this the provider is not handed out any more; returns once the leases of it that are out have ended, so
     *  that the provider can be destroyed afterwards. Must not be called with a lease of the provider held on the calling thread
     */
    void UnregisterPackageProvider( CIPackageProvider* provider );

    /** A lease of the provider of a feed type, null when there is none */
    CPackageProviderLease GetPackageProvider( const CORE::CString& feedType ) const;

    /** The number of leases out on the provider: for tests and diagnostics */
    UInt32 GetLeaseCount( const CIPackageProvider* provider ) const;

    private:
    friend class CPackageProviderLease;

    CPackageProviderManager( const CPackageProviderManager& src );
    CPackageProviderManager& operator=( const CPackageProviderManager& src );

    void AddLease( const CIPackageProvider* provider ) const;
    void EndLease( const CIPackageProvider* provider ) const;

    typedef std::map< CORE::CString, CIPackageProvider* > TStringToPackageProviderMap;
    typedef std::map< const CIPackageProvider*, UInt32 > TLeaseCountMap;

    mutable MT::CMutex m_lock;                  // a leaf: nothing is called with it held
    TStringToPackageProviderMap m_providers;
    mutable TLeaseCountMap m_leaseCounts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H ? */
