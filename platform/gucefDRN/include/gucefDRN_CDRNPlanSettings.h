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

#ifndef GUCEF_DRN_CDRNPLANSETTINGS_H
#define GUCEF_DRN_CDRNPLANSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTIONSETTINGS_H
#include "gucefDRN_CDRNConnectionSettings.h"
#define GUCEF_DRN_CDRNCONNECTIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNCONNECTIONSETTINGS_H ? */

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
 *  What an application says about the machinery of a session and its connections, beside CDRNSessionSettings. With the
 *  defaults a session has one connection, "main", with the machinery "balanced".
 *
 *  In a configuration: attributes preset, machinery, transfersConnection and the names of CDRNPlanValues, and a child
 *  "connections" with a child "connection" per CDRNConnectionSettings. The section holds nothing else: LoadConfig()
 *  refuses names and values it does not know.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPlanSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    CORE::CString m_preset;                       /**< a name of CDRNPlanPresets, empty = none */
    CORE::CString m_machinery;                    /**< for the connections that name none; empty = that of the preset, else "balanced" */
    CDRNPlanValues m_values;                      /**< for all connections and grids, before their own */
    TDRNConnectionSettingsVector m_connections;   /**< "main" is added when it is not declared */
    CORE::CString m_transfersConnection;          /**< carries the transfers of files and resources, empty = "main" */

    CDRNPlanSettings( void );
    CDRNPlanSettings( const CDRNPlanSettings& src );
    virtual ~CDRNPlanSettings();
    CDRNPlanSettings& operator=( const CDRNPlanSettings& src );

    /** NULL when no connection of this name is declared */
    const CDRNConnectionSettings* FindConnection( const CORE::CString& name ) const;

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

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

#endif /* GUCEF_DRN_CDRNPLANSETTINGS_H ? */
