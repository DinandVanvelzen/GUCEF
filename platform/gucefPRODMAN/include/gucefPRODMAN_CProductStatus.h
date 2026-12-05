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

#ifndef GUCEF_PRODMAN_CPRODUCTSTATUS_H
#define GUCEF_PRODMAN_CPRODUCTSTATUS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H
#include "gucefPRODMAN_CIEntitlementProvider.h"
#define GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H
#endif /* GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H ? */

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
 *  Everything a GUI shows of one product at one moment (gucefPRODMAN design section 3.3): the state, the progress, the
 *  rate and the time left, the last error, the entitlement, and which actions are available. It is a snapshot, a plain
 *  value that is safe to keep and to hand over to another thread; CProductManager::GetStatus() makes one.
 *
 *  States: NOT_INSTALLED, UPDATE_AVAILABLE (also a staged update that waits for the product to stop), QUEUED (a request
 *  waits for its turn), DOWNLOADING, VERIFYING (checking what is there and the health of a new release), APPLYING,
 *  READY, RUNNING, REPAIRING, FAILED (a permanent condition: the player acts) and UNAVAILABLE (no source is reachable:
 *  the last known state is kept in GetLastKnownState() and the product retries by itself, see GetRetryInMs()).
 *
 *  Actions: the buttons that make sense now. INSTALL and UPDATE start the work; PLAY starts the product; PAUSE stops
 *  the work (a pause is remembered across restarts) and RESUME takes it up again; RETRY tries again after a failure or
 *  an unreachable source; REPAIR verifies the install and restores what differs; BUY hands the purchase of a product the
 *  player does not own to the store integration. No action is offered that the state does not allow, so a GUI that shows
 *  exactly the actions never offers two meanings at once.
 *
 *  A product with children (expansions, modifications, add-ons) also tells what its descendants do: how many there are,
 *  how many have an update, are busy or failed, and the aggregate state of the whole family that a rail badge shows.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductStatus : public CORE::CIDataNodeSerializable
{
    public:

    enum EProductState
    {
        PRODUCTSTATE_NOT_INSTALLED = 0  ,
        PRODUCTSTATE_UPDATE_AVAILABLE   ,
        PRODUCTSTATE_QUEUED             ,
        PRODUCTSTATE_DOWNLOADING        ,
        PRODUCTSTATE_VERIFYING          ,
        PRODUCTSTATE_APPLYING           ,
        PRODUCTSTATE_READY              ,
        PRODUCTSTATE_RUNNING            ,
        PRODUCTSTATE_REPAIRING          ,
        PRODUCTSTATE_FAILED             ,
        PRODUCTSTATE_UNAVAILABLE
    };
    typedef enum EProductState TProductState;

    enum EProductAction
    {
        PRODUCTACTION_INSTALL = 0   ,
        PRODUCTACTION_UPDATE        ,
        PRODUCTACTION_PLAY          ,
        PRODUCTACTION_PAUSE         ,
        PRODUCTACTION_RESUME        ,
        PRODUCTACTION_RETRY         ,
        PRODUCTACTION_REPAIR        ,
        PRODUCTACTION_BUY
    };
    typedef enum EProductAction TProductAction;

    typedef GUCEF::vector< CProductStatus > TVector;

    CProductStatus( void );

    CProductStatus( const CProductStatus& src );

    virtual ~CProductStatus();

    CProductStatus& operator=( const CProductStatus& src );

    bool operator==( const CProductStatus& other ) const;

    bool operator!=( const CProductStatus& other ) const;

    void SetProductId( const CORE::CString& productId );
    const CORE::CString& GetProductId( void ) const;

    void SetName( const CORE::CString& name );
    const CORE::CString& GetName( void ) const;

    void SetDescription( const CORE::CString& description );
    const CORE::CString& GetDescription( void ) const;

    /** The parent product of a child, empty for an independent product */
    void SetParentId( const CORE::CString& parentId );
    const CORE::CString& GetParentId( void ) const;

    void SetState( TProductState state );
    TProductState GetState( void ) const;

    /** The state the product was in before it became UNAVAILABLE; the state itself otherwise */
    void SetLastKnownState( TProductState state );
    TProductState GetLastKnownState( void ) const;

    /** The state of the product with all its descendants, see the class description */
    void SetAggregateState( TProductState state );
    TProductState GetAggregateState( void ) const;

    void SetChannel( const CORE::CString& channel );
    const CORE::CString& GetChannel( void ) const;

    void SetInstalledVersion( const CORE::CString& version );
    const CORE::CString& GetInstalledVersion( void ) const;

    void SetInstalledSequence( UInt64 sequence );
    UInt64 GetInstalledSequence( void ) const;

    /** The version and sequence of the newer release a check found; empty and 0 when none is known */
    void SetAvailableVersion( const CORE::CString& version );
    const CORE::CString& GetAvailableVersion( void ) const;

    void SetAvailableSequence( UInt64 sequence );
    UInt64 GetAvailableSequence( void ) const;

    /** What the engine does now in words: "checking", "downloading", "verifying", "applying", "waiting"; empty when nothing runs */
    void SetPhaseText( const CORE::CString& phaseText );
    const CORE::CString& GetPhaseText( void ) const;

    void SetBytesDone( UInt64 bytesDone );
    UInt64 GetBytesDone( void ) const;

    void SetBytesTotal( UInt64 bytesTotal );
    UInt64 GetBytesTotal( void ) const;

    /** Bytes done over bytes total, 0 to 1; 0 when the total is not known */
    Float32 GetProgress( void ) const;

    /** The transfer rate, bytes per second, averaged over a few seconds; 0 when nothing transfers */
    void SetBytesPerSecond( Float64 bytesPerSecond );
    Float64 GetBytesPerSecond( void ) const;

    /** The time left at this rate, milliseconds; -1 when it cannot be told */
    void SetEtaMs( Int64 etaMs );
    Int64 GetEtaMs( void ) const;

    void SetLastError( const CORE::CString& lastError );
    const CORE::CString& GetLastError( void ) const;

    /** While a transient failure is retried by itself: the time to the next try, milliseconds, and the number of tries so far; 0 and 0 otherwise */
    void SetRetryInMs( UInt64 retryInMs );
    UInt64 GetRetryInMs( void ) const;

    void SetRetryCount( UInt32 retryCount );
    UInt32 GetRetryCount( void ) const;

    void SetPaused( bool paused );
    bool IsPaused( void ) const;

    /** The install is owned by a store: store-owned components are not touched, the launcher owns its content root only */
    void SetStoreManaged( bool storeManaged );
    bool IsStoreManaged( void ) const;

    void SetStoreId( const CORE::CString& storeId );
    const CORE::CString& GetStoreId( void ) const;

    void SetEntitlement( CIEntitlementProvider::TEntitlementState entitlement );
    CIEntitlementProvider::TEntitlementState GetEntitlement( void ) const;

    /** The price of a purchasable product as the store shows it, opaque; empty when not known */
    void SetPriceText( const CORE::CString& priceText );
    const CORE::CString& GetPriceText( void ) const;

    /** The product can be started: it is installed (or installed by a store) and it, or an ancestor, has a launch plan */
    void SetLaunchable( bool launchable );
    bool IsLaunchable( void ) const;

    void SetUpdatePolicy( const CORE::CString& updatePolicy );
    const CORE::CString& GetUpdatePolicy( void ) const;

    /** The descendants: how many there are, how many have an update available, are busy, have failed */
    void SetChildCount( UInt32 childCount );
    UInt32 GetChildCount( void ) const;

    void SetChildrenWithUpdate( UInt32 count );
    UInt32 GetChildrenWithUpdate( void ) const;

    void SetChildrenBusy( UInt32 count );
    UInt32 GetChildrenBusy( void ) const;

    void SetChildrenFailed( UInt32 count );
    UInt32 GetChildrenFailed( void ) const;

    /** The bytes done and to do of the product and its descendants together, while any of them transfers */
    void SetAggregateBytesDone( UInt64 bytesDone );
    UInt64 GetAggregateBytesDone( void ) const;

    void SetAggregateBytesTotal( UInt64 bytesTotal );
    UInt64 GetAggregateBytesTotal( void ) const;

    Float32 GetAggregateProgress( void ) const;

    /** The actions that make sense now, see the class description */
    void SetActions( UInt32 actionMask );
    UInt32 GetActionMask( void ) const;

    void AddAction( TProductAction action );
    bool HasAction( TProductAction action ) const;
    void GetActions( GUCEF::vector< TProductAction >& actions ) const;

    /** Whether the state is one of work in progress: QUEUED, DOWNLOADING, VERIFYING, APPLYING or REPAIRING */
    bool IsBusy( void ) const;

    static bool IsBusyState( TProductState state );

    static const char* StateToString( TProductState state );
    static bool TryParseState( const CORE::CString& text, TProductState& state );

    static const char* ActionToString( TProductAction action );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_productId;
    CORE::CString m_name;
    CORE::CString m_description;
    CORE::CString m_parentId;
    TProductState m_state;
    TProductState m_lastKnownState;
    TProductState m_aggregateState;
    CORE::CString m_channel;
    CORE::CString m_installedVersion;
    UInt64 m_installedSequence;
    CORE::CString m_availableVersion;
    UInt64 m_availableSequence;
    CORE::CString m_phaseText;
    UInt64 m_bytesDone;
    UInt64 m_bytesTotal;
    Float64 m_bytesPerSecond;
    Int64 m_etaMs;
    CORE::CString m_lastError;
    UInt64 m_retryInMs;
    UInt32 m_retryCount;
    bool m_paused;
    bool m_storeManaged;
    CORE::CString m_storeId;
    CIEntitlementProvider::TEntitlementState m_entitlement;
    CORE::CString m_priceText;
    bool m_launchable;
    CORE::CString m_updatePolicy;
    UInt32 m_childCount;
    UInt32 m_childrenWithUpdate;
    UInt32 m_childrenBusy;
    UInt32 m_childrenFailed;
    UInt64 m_aggregateBytesDone;
    UInt64 m_aggregateBytesTotal;
    UInt32 m_actionMask;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTSTATUS_H ? */
