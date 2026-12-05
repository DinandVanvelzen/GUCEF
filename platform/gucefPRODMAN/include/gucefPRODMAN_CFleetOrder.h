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

#ifndef GUCEF_PRODMAN_CFLEETORDER_H
#define GUCEF_PRODMAN_CFLEETORDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETTARGETSELECTOR_H
#include "gucefPRODMAN_CFleetTargetSelector.h"
#define GUCEF_PRODMAN_CFLEETTARGETSELECTOR_H
#endif /* GUCEF_PRODMAN_CFLEETTARGETSELECTOR_H ? */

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
 *  A force push order: the operator's instruction to a set of nodes to update a product to a named release now, in a
 *  controlled sequence. The order is a trigger, never a payload: it names the release (product, channel, sequence and
 *  the digest of its manifest), each node fetches and verifies the signed release itself.
 *
 *  Going back to older code is a new release with a higher sequence, never a rollback of the order: a halt only stops
 *  further work.
 *
 *  An order has a kind (contract gucef.patch 1.1). UPDATE, the default, is all of the above. VERIFY and REPAIR work on
 *  what a node has installed: the order names the release the nodes are expected to have (sequence and digest), or
 *  with sequence 0 and no digest any installed release, and a node that has another release skips it. The nodes carry
 *  them out as the apply step of the order, so the strategy (all at once, canary and waves), the failure threshold,
 *  the deadline, halt, resume and cancel work as for an update; the mode must be prepare and apply, since there is
 *  nothing to stage. A node that does not know the kind refuses the order. A document of a kind other than UPDATE
 *  carries version 2, so an older hub that finds it stored refuses to read it instead of taking it for an update.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetOrder : public CORE::CIDataNodeSerializable
{
    public:

    static const UInt32 CurrentVersion = 2;
    static const UInt32 MaxIdLength = 128;

    CORE::CString orderId;
    UInt64 createdUtcMs;                /**< milliseconds since 1970-01-01 UTC */
    UInt64 deadlineUtcMs;               /**< 0 for none; at or after it the order expires */
    CORE::CString product;
    CORE::CString channel;
    TFleetOrderKind kind;               /**< update (default), verify or repair */
    UInt64 sequence;                    /**< the release sequence to install, above 0; for a verify or repair 0 means whatever is installed */
    CORE::CString manifestSha256;       /**< of the release manifest, 64 lower case hex digits; for a verify or repair empty when the sequence is 0 */
    CFleetTargetSelector selector;
    TFleetOrderMode mode;
    TFleetOrderStrategy strategy;
    CORE::CString::StringVector canaryNames;    /**< name patterns of the nodes of the first wave (waves only) */
    UInt32 waveSizeCount;               /**< nodes per wave; 0 to use waveSizePercent */
    UInt32 waveSizePercent;             /**< 0..100, of the nodes the order acts on, rounded up */
    UInt64 pauseBetweenWavesMs;         /**< after a wave ended, before the next is told to apply */
    UInt32 abortFailureCount;           /**< halt when this many nodes failed or rolled back; 0 = not used */
    UInt32 abortFailurePercent;         /**< halt when this percentage of the nodes failed or rolled back; 0 = not used */

    CFleetOrder( void );

    CFleetOrder( const CFleetOrder& src );

    virtual ~CFleetOrder();

    CFleetOrder& operator=( const CFleetOrder& src );

    bool operator==( const CFleetOrder& other ) const;

    bool operator!=( const CFleetOrder& other ) const;

    /**
     *  Whether the order can be carried out: ids present and of a plain form, a sequence above 0, a manifest digest of
     *  64 lower case hex digits (a verify or repair: both given, or both left out, and the mode prepare and apply), percentages of at most 100, a wave size for the waves strategy, a selector that names
     *  targets, and a deadline after the creation time when one is set.
     *
     *  @param reason receives why it is not valid, empty when it is
     */
    bool IsValid( CORE::CString& reason ) const;

    bool IsValid( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False when the document is of an unknown version or has an unknown mode or strategy; validity is IsValid() */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETORDER_H ? */
