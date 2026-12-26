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

#ifndef GUCEF_DRN_CDRNGRIDPLAN_H
#define GUCEF_DRN_CDRNGRIDPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNPLANVALUES_H
#include "gucefDRN_CDRNPlanValues.h"
#define GUCEF_DRN_CDRNPLANVALUES_H
#endif /* GUCEF_DRN_CDRNPLANVALUES_H ? */

#ifndef GUCEF_DRN_CDRNVARIANTCODEC_H
#include "gucefDRN_CDRNVariantCodec.h"
#define GUCEF_DRN_CDRNVARIANTCODEC_H
#endif /* GUCEF_DRN_CDRNVARIANTCODEC_H ? */

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

#ifndef GUCEF_CORE_DATATABLETYPES_H
#include "gucefCORE_DataTableTypes.h"
#define GUCEF_CORE_DATATABLETYPES_H
#endif /* GUCEF_CORE_DATATABLETYPES_H ? */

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
 *  How one grid works, decided at setup by CDRNPlanBuilder. The store and the grid read these members.
 */
class GUCEF_DRN_EXPORT_CPP CDRNGridPlan
{
    public:

    CORE::CString m_name;                         /**< of the grid */
    CORE::CString m_machinery;                    /**< whose store it uses */
    UInt32 m_connection;                          /**< index of the connection that carries it */
    TDRNSendClass m_sendClass;                    /**< of the unreliable deltas; the reliable ones are INTERACTIVE */
    UInt32 m_capacity;                            /**< keys the store makes room for at setup */
    UInt32 m_maxSubscribers;                      /**< subscribers the store makes room for at setup */
    bool m_relevance;                             /**< a relevance policy is asked; without it nothing of it is made */

    /**
     *  The type of every value, DATATABLE_TYPE_UNSUPPORTED = any. Publisher and replica have the same one: the format
     *  DRN_GRIDFORMAT_RUNS does not repeat it per value
     */
    CORE::TDataTableLogicalType m_valueType;

    CDRNQuantisation m_quantisation;              /**< of keys without one of their own, the same on both sides as well */
    bool m_reliable;                              /**< every key is reliable */

    UInt64 m_sendIntervalUs;                      /**< 0 = with every tick or commit */
    UInt64 m_maxBytesPerTick;                     /**< to one subscriber, DRN_UNLIMITED = no limit */
    UInt64 m_maxBytesPerSecond;                   /**< same */
    UInt64 m_relevanceIntervalUs;                 /**< how often the relevance policy is asked */

    CDRNPlanValues m_values;                      /**< what the members were made of, and where it came from */

    CDRNGridPlan( void );

    /** Sets the members that have a value; values that are not set leave their member alone */
    void ApplyValues( void );
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNGridPlan > TDRNGridPlanVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNGRIDPLAN_H ? */
