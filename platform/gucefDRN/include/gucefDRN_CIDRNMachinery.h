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

#ifndef GUCEF_DRN_CIDRNMACHINERY_H
#define GUCEF_DRN_CIDRNMACHINERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_DRN_CIDRNLINKSENDER_H
#include "gucefDRN_CIDRNLinkSender.h"
#define GUCEF_DRN_CIDRNLINKSENDER_H
#endif /* GUCEF_DRN_CIDRNLINKSENDER_H ? */

#ifndef GUCEF_DRN_CIDRNLINKRECEIVER_H
#include "gucefDRN_CIDRNLinkReceiver.h"
#define GUCEF_DRN_CIDRNLINKRECEIVER_H
#endif /* GUCEF_DRN_CIDRNLINKRECEIVER_H ? */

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
 *  A family of parts that are made for each other: how a link sends and receives and how a grid keeps its values. The
 *  module has "latency", "throughput" and "balanced"; an application or plugin can register its own under another name
 *  with CDRNGlobal::GetMachineryFactory().
 *
 *  The parts of one link come from one family. A grid can use the store of another one. Peers with different families work
 *  together, since all speak the same protocol. A family is used at setup only: the parts are held directly afterwards and
 *  stay valid when it is gone.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNMachinery
{
    public:

    CIDRNMachinery( void );

    virtual ~CIDRNMachinery();

    /** The name it is registered under */
    virtual const CORE::CString& GetMachineryName( void ) const = 0;

    /** Sets the tuning values this family works best with, with the origin DEFAULT; what it leaves out keeps the default of the plan */
    virtual void GetDefaultValues( CDRNPlanValues& values ) const = 0;

    /** When to send, filling of packets, repair. Still needs its Reset(). NULL when the plan cannot be carried out */
    virtual CIDRNLinkSenderPtr CreateLinkSender( const CDRNLinkPlan& plan ) = 0;

    /** Acknowledgement and handing over. Still needs its Reset() */
    virtual CIDRNLinkReceiverPtr CreateLinkReceiver( const CDRNLinkPlan& plan ) = 0;

    /** Layout of the values, changes, encoder */
    virtual CIDRNGridStorePtr CreateGridStore( const CDRNGridPlan& plan ) = 0;

    private:

    CIDRNMachinery( const CIDRNMachinery& src );
    CIDRNMachinery& operator=( const CIDRNMachinery& src );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIDRNMachinery, MT::CMutex >                         CIDRNMachineryPtr;
typedef CORE::CTAbstractFactory< CORE::CString, CIDRNMachinery, MT::CMutex >    CDRNMachineryFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNMACHINERY_H ? */
