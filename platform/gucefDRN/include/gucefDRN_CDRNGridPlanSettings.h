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

#ifndef GUCEF_DRN_CDRNGRIDPLANSETTINGS_H
#define GUCEF_DRN_CDRNGRIDPLANSETTINGS_H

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

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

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
 *  What an application says about the machinery of a grid, beside CDRNDataGridSettings: attributes machinery, connection,
 *  maxSubscribers, relevance, sendClass and the names of CDRNPlanValues, in a section of its own: LoadConfig() refuses
 *  names and values it does not know.
 */
class GUCEF_DRN_EXPORT_CPP CDRNGridPlanSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    CORE::CString m_machinery;            /**< whose store the grid uses, empty = that of its connection */
    CORE::CString m_connection;           /**< empty = "main" */
    TDRNSendClass m_sendClass;            /**< of its unreliable deltas, default STATE; the reliable ones are INTERACTIVE */
    UInt32 m_maxSubscribers;              /**< what the store makes room for at setup, default 16; it grows when there are more */
    bool m_relevance;                     /**< a relevance policy decides per subscriber which keys it gets, default false: then nothing of it is made */
    CDRNPlanValues m_values;              /**< tuning values that differ from those of the session */

    CDRNGridPlanSettings( void );
    CDRNGridPlanSettings( const CDRNGridPlanSettings& src );
    virtual ~CDRNGridPlanSettings();
    CDRNGridPlanSettings& operator=( const CDRNGridPlanSettings& src );

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    /** @return false for a name or a value that does not exist */
    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNGRIDPLANSETTINGS_H ? */
