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

#ifndef GUCEF_PRODMAN_CFLEETORDERSTATE_H
#define GUCEF_PRODMAN_CFLEETORDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETORDER_H
#include "gucefPRODMAN_CFleetOrder.h"
#define GUCEF_PRODMAN_CFLEETORDER_H
#endif /* GUCEF_PRODMAN_CFLEETORDER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEORDERSTATE_H
#include "gucefPRODMAN_CFleetNodeOrderState.h"
#define GUCEF_PRODMAN_CFLEETNODEORDERSTATE_H
#endif /* GUCEF_PRODMAN_CFLEETNODEORDERSTATE_H ? */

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
 *  The state of one order as the fleet coordinator reports it: the order itself, its status, the wave it is in, and
 *  every node it addresses sorted by machine id. The counts per state are of the display states (UNREACHABLE for a
 *  PENDING node that is not connected) and follow from the nodes: RecountStates() makes them so after a change.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetOrderState : public CORE::CIDataNodeSerializable
{
    public:

    CFleetOrder order;
    TFleetOrderStatus status;
    CORE::CString statusReason;     /**< why the order is halted, expired, cancelled or complete */
    UInt64 statusChangedMs;
    UInt32 currentWave;             /**< the wave that may apply; earlier waves have ended */
    UInt32 waveCount;
    bool currentWaveEnded;          /**< every node of the current wave reached a terminal state */
    UInt64 currentWaveEndedMs;      /**< when it did; the next wave starts pauseBetweenWavesMs later */
    TFleetNodeOrderStateVector nodes;

    CFleetOrderState( void );

    CFleetOrderState( const CFleetOrderState& src );

    virtual ~CFleetOrderState();

    CFleetOrderState& operator=( const CFleetOrderState& src );

    /** The number of nodes in the display state */
    UInt32 GetStateCount( TFleetNodeState displayState ) const;

    /** The nodes that failed or rolled back: what the abort policy counts */
    UInt32 GetFailureCount( void ) const;

    /** The node with the machine id, GUCEF_NULL when the order does not address it */
    const CFleetNodeOrderState* FindNode( const CORE::CString& machineId ) const;

    /** Makes the counts per state follow the nodes */
    void RecountStates( void );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False when the order, the status or a node cannot be read */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    UInt32 m_stateCounts[ FLEETNODESTATE_COUNT ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETORDERSTATE_H ? */
