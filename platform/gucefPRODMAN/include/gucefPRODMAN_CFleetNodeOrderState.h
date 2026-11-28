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

#ifndef GUCEF_PRODMAN_CFLEETNODEORDERSTATE_H
#define GUCEF_PRODMAN_CFLEETNODEORDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_FLEETTYPES_H
#include "gucefPRODMAN_FleetTypes.h"
#define GUCEF_PRODMAN_FLEETTYPES_H
#endif /* GUCEF_PRODMAN_FLEETTYPES_H ? */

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
 *  Where one node stands in one order, as the fleet coordinator records it.
 *  The state is the recorded one (never UNREACHABLE); GetDisplayState() gives what an operator sees.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetNodeOrderState : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString machineId;
    CORE::CString name;             /**< the name of the node when it joined the order; waves are sorted by it */
    TFleetNodeState state;
    UInt32 wave;                    /**< the wave the node applies in; 0 for all nodes of the all at once strategy */
    bool applyIssued;               /**< the node was told to apply: it is never told to abort from then on */
    bool connected;                 /**< filled in by queries: whether the node is connected now; not restored */
    CORE::CString detail;           /**< the detail text of the last accepted report */
    UInt64 lastChangeMs;            /**< when the state last changed */
    UInt64 lastCommandMs;           /**< when the node was last told to prepare or apply, 0 when never */

    CFleetNodeOrderState( void );

    CFleetNodeOrderState( const CFleetNodeOrderState& src );

    virtual ~CFleetNodeOrderState();

    CFleetNodeOrderState& operator=( const CFleetNodeOrderState& src );

    bool operator==( const CFleetNodeOrderState& other ) const;

    bool operator!=( const CFleetNodeOrderState& other ) const;

    /** The state, except UNREACHABLE for a PENDING node that is not connected */
    TFleetNodeState GetDisplayState( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False when the machine id is missing or the state is not a recorded one */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CFleetNodeOrderState > TFleetNodeOrderStateVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETNODEORDERSTATE_H ? */
