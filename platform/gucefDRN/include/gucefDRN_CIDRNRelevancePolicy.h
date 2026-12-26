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

#ifndef GUCEF_DRN_CIDRNRELEVANCEPOLICY_H
#define GUCEF_DRN_CIDRNRELEVANCEPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CIDRNGRIDSTORE_H
#include "gucefDRN_CIDRNGridStore.h"
#define GUCEF_DRN_CIDRNGRIDSTORE_H
#endif /* GUCEF_DRN_CIDRNGRIDSTORE_H ? */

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

/**
 *  Decides which keys of a grid each subscriber gets. An application makes one and gives it to the grid; the grid does
 *  not own it. Asked at a rate of its own (CDRNGridPlan::relevanceIntervalUs), not with every update, from the thread
 *  that runs the node.
 *
 *  A value with relevance 0 is in no packet to the subscriber, so that nothing at its side can show it.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNRelevancePolicy
{
    public:

    CIDRNRelevancePolicy( void );

    virtual ~CIDRNRelevancePolicy();

    /**
     *  @param peerId the subscriber
     *  @param keys the key indices asked about
     *  @param relevance has the size of keys and holds 1 everywhere: 0 = not sent to this subscriber, 1 = normal, more = earlier
     */
    virtual void GetRelevance( UInt32 peerId, const GUCEF::vector< UInt32 >& keys, TDRNRelevanceVector& relevance ) = 0;

    private:

    CIDRNRelevancePolicy( const CIDRNRelevancePolicy& src );
    CIDRNRelevancePolicy& operator=( const CIDRNRelevancePolicy& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNRELEVANCEPOLICY_H ? */
