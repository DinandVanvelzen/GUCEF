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

#ifndef GUCEF_PRODMAN_CFLEETNODETARGET_H
#define GUCEF_PRODMAN_CFLEETNODETARGET_H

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
 *  One managed install on a node as the node announces it to a fleet coordinator: which product it follows on which
 *  channel, what it has installed, and whether it lets the hub decide when it updates.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetNodeTarget : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString product;
    CORE::CString channel;
    UInt64 installedSequence;           /**< the release sequence installed now, 0 when nothing is installed */
    CORE::CString installedVersion;     /**< the version text of that release, for display */
    TFleetForcePushPolicy forcePush;    /**< FLEETFORCEPUSH_REFUSE unless the target is configured to accept */

    CFleetNodeTarget( void );

    CFleetNodeTarget( const CFleetNodeTarget& src );

    virtual ~CFleetNodeTarget();

    CFleetNodeTarget& operator=( const CFleetNodeTarget& src );

    bool operator==( const CFleetNodeTarget& other ) const;

    bool operator!=( const CFleetNodeTarget& other ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False when the product is missing or the force push policy is not a known name */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CFleetNodeTarget > TFleetNodeTargetVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETNODETARGET_H ? */
