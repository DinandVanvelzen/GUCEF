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

#ifndef GUCEF_PRODMAN_CUPDATEORDERRECORD_H
#define GUCEF_PRODMAN_CUPDATEORDERRECORD_H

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
 *  What a node keeps of one force push order it took on for one of its targets, so that a node that restarts in the
 *  middle of the order goes on with it and reports the right state: the trigger as the hub gave it (order id,
 *  product, channel, sequence, manifest digest), the state of the node in the order (the states a node reports, plus
 *  ABORTED for an order the hub told it to stop), why, and the sequence the node verified for it.
 *
 *  The records of a target are kept by CUpdateCoordinatorFleetHandler in the .patch directory of its install.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateOrderRecord : public CORE::CIDataNodeSerializable
{
    public:

    static const UInt32 CurrentVersion = 2;     /**< a record of a kind other than UPDATE is written as version 2: an older node that finds it does not read it as an update */

    CORE::CString orderId;
    CORE::CString targetId;
    CORE::CString product;
    CORE::CString channel;
    TFleetOrderKind kind;               /**< update, verify or repair */
    UInt64 sequence;                    /**< the sequence the order names; 0 for a verify or repair of whatever is installed */
    CORE::CString manifestSha256;       /**< the digest the order names; empty when it names none */
    TFleetNodeState state;
    CORE::CString detail;
    UInt64 verifiedSequence;            /**< the sequence of the release a prepare staged and verified for the order, 0 for none */
    UInt64 updatedUtcMs;                /**< when the state last changed */

    CUpdateOrderRecord( void );

    CUpdateOrderRecord( const CUpdateOrderRecord& src );

    virtual ~CUpdateOrderRecord();

    CUpdateOrderRecord& operator=( const CUpdateOrderRecord& src );

    bool operator==( const CUpdateOrderRecord& other ) const;

    bool operator!=( const CUpdateOrderRecord& other ) const;

    /** DONE, REFUSED, SKIPPED, FAILED, ROLLED_BACK and ABORTED */
    bool IsTerminal( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False without an order id, with an unknown state or of an unknown version */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

typedef GUCEF::vector< CUpdateOrderRecord > TUpdateOrderRecordVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATEORDERRECORD_H ? */
