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

#ifndef GUCEF_DRN_CDRNPLANBUILDER_H
#define GUCEF_DRN_CDRNPLANBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNSESSIONSETTINGS_H
#include "gucefDRN_CDRNSessionSettings.h"
#define GUCEF_DRN_CDRNSESSIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNSESSIONSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNDATAGRIDSETTINGS_H
#include "gucefDRN_CDRNDataGridSettings.h"
#define GUCEF_DRN_CDRNDATAGRIDSETTINGS_H
#endif /* GUCEF_DRN_CDRNDATAGRIDSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNPLANSETTINGS_H
#include "gucefDRN_CDRNPlanSettings.h"
#define GUCEF_DRN_CDRNPLANSETTINGS_H
#endif /* GUCEF_DRN_CDRNPLANSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNGRIDPLANSETTINGS_H
#include "gucefDRN_CDRNGridPlanSettings.h"
#define GUCEF_DRN_CDRNGRIDPLANSETTINGS_H
#endif /* GUCEF_DRN_CDRNGRIDPLANSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#include "gucefDRN_CDRNLinkPlan.h"
#define GUCEF_DRN_CDRNLINKPLAN_H
#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */

#ifndef GUCEF_DRN_CDRNGRIDPLAN_H
#include "gucefDRN_CDRNGridPlan.h"
#define GUCEF_DRN_CDRNGRIDPLAN_H
#endif /* GUCEF_DRN_CDRNGRIDPLAN_H ? */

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

class CDRNNodeSettings;

/**
 *  Makes the plans of a session out of its settings, checks them and says what came of them. A later one of these goes
 *  before an earlier one: the default of the plan, the machinery, the preset, the settings of node, session or grid where
 *  they differ from their default, CDRNPlanSettings::values, the values of the connection or grid.
 *
 *  Settings that exclude each other are refused with a message that names both; they are never repaired.
 *  Used at setup only. Machineries are looked up in CDRNGlobal::GetMachineryFactory().
 */
class GUCEF_DRN_EXPORT_CPP CDRNPlanBuilder
{
    public:

    /**
     *  The plans of the connections of a session, "main" first: the index in links is the index of the connection
     *  @param node the settings of the node, whose link timing is taken over where it differs from the default
     *  @param refusal why it was refused, for the application
     *  @return false when refused: links is empty then
     */
    static bool BuildLinks( const CDRNSessionSettings& session  ,
                            const CDRNPlanSettings& settings    ,
                            TDRNLinkPlanVector& links           ,
                            CORE::CString& refusal              ,
                            const CDRNNodeSettings* node = GUCEF_NULL );

    /**
     *  The plan of one grid. Grids are made while a session runs, so that each one gets its plan by itself.
     *  @param links the plans of the session
     */
    static bool BuildGrid( const CDRNDataGridSettings& grid             ,
                           const CDRNGridPlanSettings& gridSettings     ,
                           const CDRNPlanSettings& settings             ,
                           const TDRNLinkPlanVector& links              ,
                           CDRNGridPlan& plan                           ,
                           CORE::CString& refusal                       );

    /** The index of the connection that carries the transfers, DRN_INVALID_INDEX when it is not declared */
    static UInt32 GetTransfersConnection( const CDRNPlanSettings& settings, const TDRNLinkPlanVector& links );

    /** The index of a connection by name (empty = "main"), DRN_INVALID_INDEX when it is not declared */
    static UInt32 FindConnection( const TDRNLinkPlanVector& links, const CORE::CString& name );

    /**
     *  Takes over what the peer announced in the handshake
     *  @param localFeatures DRN_FEATURE_* this node announces, features of the peer that are not in it stay off
     */
    static void Negotiate( UInt32 localFeatures, UInt8 peerMinor, UInt32 peerFeatures, CDRNLinkPlan& plan );

    /**
     *  A hash over what the members of a session have to agree on: names, topology and channel of the connections and
     *  who yields to whom, whatever order they are declared in. When a connection is opened, the machinery and the tuning
     *  values are the choice of each member.
     *  @param hash DRN_HANDSHAKE_HASH_SIZE bytes
     */
    static void GetAgreementHash( const TDRNLinkPlanVector& links, UInt8* hash );

    /** The plans as text for logs and support: every value and where it came from */
    static CORE::CString DescribePlan( const TDRNLinkPlanVector& links, const TDRNGridPlanVector& grids );

    private:

    CDRNPlanBuilder( void );    /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPLANBUILDER_H ? */
