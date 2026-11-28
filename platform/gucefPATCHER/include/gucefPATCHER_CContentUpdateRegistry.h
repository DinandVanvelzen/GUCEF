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

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H
#include "gucefPATCHER_IContentUpdateStrategy.h"
#define GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H
#endif /* GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

class CGupPackContentUpdateSettings;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< IContentUpdateStrategy, MT::CMutex > TContentUpdateStrategyPtr;

/**
 *  The content update strategies by kind (notes of the delta packs, section 12.2): a registry of objects by name, on a
 *  list that keeps the order of registration, in the shape of the registries of the product manager. Shared pointers
 *  keep a strategy that is unregistered while a job uses it alive for that job. It is owned by the application and
 *  handed to the updater and the publisher; it is no process global.
 *
 *  Registering a kind twice is a refusal, not an exception. Thread safe.
 */
class GUCEF_PATCHER_EXPORT_CPP CContentUpdateRegistry
{
    public:

    CContentUpdateRegistry( void );
    ~CContentUpdateRegistry();

    /** Registers the strategy under its kind; false for an empty kind, no strategy or a kind that is registered */
    bool Register( const TContentUpdateStrategyPtr& strategy );

    /** Removes the strategy of the kind; false when there is none */
    bool Unregister( const CORE::CString& kind );

    /** The strategy of the kind; false when there is none */
    bool TryGet( const CORE::CString& kind, TContentUpdateStrategyPtr& strategy ) const;

    bool IsRegistered( const CORE::CString& kind ) const;

    /** The kinds in the order of registration */
    void GetKinds( CORE::CString::StringVector& kinds ) const;

    UInt32 GetCount( void ) const;

    void Clear( void );

    /**
     *  Registers the strategy of the kind "guppack" (CGupPackContentUpdateStrategy) on the registry, with the keys, the
     *  channel and the profile of the settings as what a pack has to prove. This is the one call the service, the
     *  publisher and the launcher make to deliver guppacks as deltas. False for invalid settings (a key that is not
     *  64 lower case hex digits) or when the kind is registered already; the problem is put in the log.
     */
    static bool RegisterGupPackStrategy( CContentUpdateRegistry& registry, const CGupPackContentUpdateSettings& settings );

    /** As above, with the keys only: channel and profile are the defaults of the settings */
    static bool RegisterGupPackStrategy( CContentUpdateRegistry& registry, const CORE::CString::StringVector& trustedPackKeys );

    private:

    typedef GUCEF::map< CORE::CString, TContentUpdateStrategyPtr > TStrategyMap;

    CContentUpdateRegistry( const CContentUpdateRegistry& src );                /**< not implemented */
    CContentUpdateRegistry& operator=( const CContentUpdateRegistry& src );     /**< not implemented */

    TStrategyMap m_strategies;
    CORE::CString::StringVector m_order;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */
