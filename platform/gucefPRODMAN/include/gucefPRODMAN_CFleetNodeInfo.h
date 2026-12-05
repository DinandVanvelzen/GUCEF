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

#ifndef GUCEF_PRODMAN_CFLEETNODEINFO_H
#define GUCEF_PRODMAN_CFLEETNODEINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODETARGET_H
#include "gucefPRODMAN_CFleetNodeTarget.h"
#define GUCEF_PRODMAN_CFLEETNODETARGET_H
#endif /* GUCEF_PRODMAN_CFLEETNODETARGET_H ? */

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
 *  What a fleet coordinator knows of one node: its identity and platform, whether the hub verified it, whether it is
 *  connected now, and the targets it manages. Only approved nodes are ever addressed by an order.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetNodeInfo : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString machineId;                /**< the verified machine id, the key of the node */
    CORE::CString name;                     /**< the machine name, what name patterns of an order match */
    CORE::CString os;                       /**< for example "linux", "windows", "macos" */
    CORE::CString arch;                     /**< for example "x86_64", "arm64" */
    CORE::CString::StringVector capabilities;
    UInt32 orderKindMask;                   /**< the kinds of order the node announced it carries out (FleetOrderKindBit()); 0 for a node that announced none: an older node, which knows updates only */
    bool approved;                          /**< the hub verified the machine: only approved nodes are eligible */
    bool connected;                         /**< a link to the node exists now */
    TFleetNodeTargetVector targets;

    CFleetNodeInfo( void );

    CFleetNodeInfo( const CFleetNodeInfo& src );

    virtual ~CFleetNodeInfo();

    CFleetNodeInfo& operator=( const CFleetNodeInfo& src );

    bool operator==( const CFleetNodeInfo& other ) const;

    bool operator!=( const CFleetNodeInfo& other ) const;

    /** The target for the product (exact name), GUCEF_NULL when the node does not manage it */
    const CFleetNodeTarget* FindTarget( const CORE::CString& product ) const;

    /** Whether the node carries out orders of the kind; an update always, as every node does, the other kinds when it announced them */
    bool SupportsOrderKind( TFleetOrderKind kind ) const;

    /** Whether the node lists the capability, ignoring case */
    bool HasCapability( const CORE::CString& capability ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False when the machine id is missing or a target cannot be read */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CFleetNodeInfo > TFleetNodeInfoVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETNODEINFO_H ? */
