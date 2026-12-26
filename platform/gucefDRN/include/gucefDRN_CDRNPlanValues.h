/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNPLANVALUES_H
#define GUCEF_DRN_CDRNPLANVALUES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The tuning values of a plan: numbers a machinery works with. The names in a configuration are given behind them */
enum TDRNPlanValue
{
    // of a link
    DRN_PLANVALUE_CONTROLLER                = 0,    /**< controller: name of the congestion controller, see CDRNGlobal::GetCongestionControllerFactory() */
    DRN_PLANVALUE_ACK_DELAY_US              = 1,    /**< ackDelayUs: longest wait before an acknowledgement goes out on its own */
    DRN_PLANVALUE_ACK_EVERY_PACKETS         = 2,    /**< ackEveryPackets: so many packets are acknowledged without waiting, 0 = by time only */
    DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US = 3,    /**< minRetransmitTimeoutUs */
    DRN_PLANVALUE_ALLOWED_QUEUE_US          = 4,    /**< allowedQueueUs: the delay the link may cause in the queues of the path */
    DRN_PLANVALUE_COLLECT_DELAY_US          = 5,    /**< collectDelayUs: how long a packet that is not full may wait for more, 0 = not at all */
    DRN_PLANVALUE_REDUNDANCY                = 6,    /**< redundancy: in how many later packets a small unreliable message is repeated, 0 = none */
    DRN_PLANVALUE_LINK_TIMEOUT_US           = 7,    /**< linkTimeoutUs: a link that receives nothing for this long is closed */
    DRN_PLANVALUE_ECHO_INTERVAL_US          = 8,    /**< echoIntervalUs: a link that has nothing to send says so this often */
    DRN_PLANVALUE_MAX_PACKET_SIZE           = 9,    /**< maxPacketSize: of datagrams, before packet protection */
    DRN_PLANVALUE_MAX_BYTES_PER_SECOND      = 10,   /**< maxBytesPerSecond, 0 = no limit */
    DRN_PLANVALUE_MAX_BYTES_PER_TICK        = 11,   /**< maxBytesPerTick: of grids and streams, 0 = no limit */
    DRN_PLANVALUE_FIXED_BYTES_PER_SECOND    = 12,   /**< fixedBytesPerSecond: the rate of the controller "fixed", 0 = no limit */
    DRN_PLANVALUE_INITIAL_PACKETS           = 13,   /**< initialPackets: what may leave before the first acknowledgement */
    DRN_PLANVALUE_WEIGHT_INTERACTIVE        = 14,   /**< weightInteractive: share of DRN_SENDCLASS_INTERACTIVE on a full link */
    DRN_PLANVALUE_WEIGHT_STATE              = 15,   /**< weightState */
    DRN_PLANVALUE_WEIGHT_BACKGROUND         = 16,   /**< weightBackground */

    // of a grid
    DRN_PLANVALUE_GRID_SEND_INTERVAL_US     = 17,   /**< gridSendIntervalUs, 0 = with every tick or commit */
    DRN_PLANVALUE_GRID_BYTES_PER_TICK       = 18,   /**< gridMaxBytesPerTick: to one subscriber, 0 = no limit */
    DRN_PLANVALUE_GRID_BYTES_PER_SECOND     = 19,   /**< gridMaxBytesPerSecond: to one subscriber, 0 = no limit */
    DRN_PLANVALUE_GRID_RELEVANCE_US         = 20,   /**< gridRelevanceIntervalUs: how often a relevance policy is asked, 0 = the grid has none */

    // of a link as well
    DRN_PLANVALUE_MAX_PROBE_INTERVAL_US     = 21,   /**< maxProbeIntervalUs: the longest time between two probes while nothing is acknowledged */
    DRN_PLANVALUE_STATE_BYTES_PER_SECOND    = 22,   /**< maxStateBytesPerSecond: of grids and streams, 0 = no limit */

    DRN_PLANVALUE_PROBE_FROM_OLDEST         = 23,   /**< probeFromOldest (true or false): the first probe counts from when the oldest packet in flight left, not from the last acknowledgement */
    DRN_PLANVALUE_STEADY_PROBING_US         = 24,   /**< steadyProbingUs: how long the time between two probes stays the same while nothing is acknowledged, before it doubles; 0 = it doubles at once */
    DRN_PLANVALUE_LEAST_LATENCY_BYTES       = 25,   /**< leastLatencyBytesPerSecond: what messages other than files and streams may send whatever the congestion controller says, 0 = nothing. It ends while a large part of it is lost */

    DRN_PLANVALUE_COUNT
};

/** Where a value of a plan came from, a later one goes before an earlier one */
enum TDRNPlanValueOrigin
{
    DRN_PLANORIGIN_NONE         = 0,    /**< not set */
    DRN_PLANORIGIN_DEFAULT      = 1,    /**< of the plan */
    DRN_PLANORIGIN_MACHINERY    = 2,
    DRN_PLANORIGIN_PRESET       = 3,
    DRN_PLANORIGIN_BASE_SETTING = 4,    /**< of CDRNNodeSettings, CDRNSessionSettings or CDRNDataGridSettings */
    DRN_PLANORIGIN_SETTING      = 5,    /**< of the application: CDRNPlanSettings::values, or set in code */
    DRN_PLANORIGIN_CONNECTION   = 6,    /**< of the connection or of the grid itself */
    DRN_PLANORIGIN_PEER         = 7     /**< agreed with the other side */
};

/*-------------------------------------------------------------------------*/

/**
 *  A set of tuning values, each of which is set or not and knows where it came from. The defaults of a machinery, a
 *  preset and the settings of a connection are such sets; merged one over the other they give the values of a plan.
 *  Used at setup only: running code reads the members of CDRNLinkPlan and CDRNGridPlan.
 *
 *  In a configuration every value that was set by the application is an attribute with the name of the value.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPlanValues : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    CDRNPlanValues( void );
    CDRNPlanValues( const CDRNPlanValues& src );
    virtual ~CDRNPlanValues();
    CDRNPlanValues& operator=( const CDRNPlanValues& src );

    void Clear( void );

    void Set( TDRNPlanValue id, const CORE::CVariant& value, TDRNPlanValueOrigin origin = DRN_PLANORIGIN_SETTING );

    void Unset( TDRNPlanValue id );

    bool IsSet( TDRNPlanValue id ) const;

    TDRNPlanValueOrigin GetOrigin( TDRNPlanValue id ) const;

    UInt64 GetNumber( TDRNPlanValue id, UInt64 defaultValue ) const;

    CORE::CString GetText( TDRNPlanValue id, const CORE::CString& defaultValue ) const;

    /** Takes over every value that is set in the other one, with its origin */
    void Merge( const CDRNPlanValues& other );

    /** One line per value that is set: name, value and origin */
    CORE::CString Describe( void ) const;

    /** Saves the values with the origin SETTING or CONNECTION */
    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Sets the values the configuration names, the others stay as they are
     *  @return false when a value named there is not one it can have; it is left out and logged
     */
    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name in a configuration */
    static const char* GetValueName( TDRNPlanValue id );

    static const char* GetOriginName( TDRNPlanValueOrigin origin );

    /** @return false when no value has this name in a configuration */
    static bool FindValueName( const CORE::CString& name, TDRNPlanValue& id );

    /** Whether it is a value of a grid; the others are values of a link */
    static bool IsGridValue( TDRNPlanValue id );

    /** @return false when the value is set to what it cannot be, with why in whyNot */
    bool Check( TDRNPlanValue id, CORE::CString& whyNot ) const;

    /** @return false unless the value is written as a whole number of at most maximum */
    static bool ParseNumber( const CORE::CVariant& value, UInt64 maximum, UInt64& number );

    /** @return false unless the value is written as true, false, yes, no, 1 or 0 */
    static bool ParseFlag( const CORE::CVariant& value, bool& flag );

    private:

    CORE::CVariant m_values[ DRN_PLANVALUE_COUNT ];
    TDRNPlanValueOrigin m_origins[ DRN_PLANVALUE_COUNT ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPLANVALUES_H ? */
