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

#ifndef GUCEF_DRN_CDRNCONNECTIONSETTINGS_H
#define GUCEF_DRN_CDRNCONNECTIONSETTINGS_H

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

/** When a connection is made */
enum TDRNConnectionOpen
{
    DRN_CONNECTIONOPEN_AT_JOIN      = 0,
    DRN_CONNECTIONOPEN_ON_DEMAND    = 1     /**< with the first use; until then it costs nothing */
};

/** Between whom a connection is made */
enum TDRNConnectionTopology
{
    DRN_CONNECTIONTOPOLOGY_AS_SESSION   = 0,
    DRN_CONNECTIONTOPOLOGY_DIRECT       = 1     /**< between any two members, whatever the topology of the session */
};

/*-------------------------------------------------------------------------*/

/**
 *  One of the connections between the same two members of a session, each with the machinery made for its use. Child
 *  "connection" of the section "connections" of CDRNPlanSettings.
 *
 *  The connection "main" always exists, is opened at the join and alone decides whether a member is there.
 */
class GUCEF_DRN_EXPORT_CPP CDRNConnectionSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    /** "main" */
    static const CORE::CString MainConnectionName;

    CORE::CString m_name;
    CORE::CString m_machinery;                /**< name of the machinery, empty = that of the session */
    TDRNConnectionOpen m_open;                /**< default ON_DEMAND, for "main" always AT_JOIN */
    UInt32 m_closeAfterIdleMs;                /**< closes a connection that was opened on demand, 0 = never; default 30000 */
    TDRNConnectionTopology m_topology;        /**< default AS_SESSION */
    CORE::CString m_channel;                  /**< channel type, empty = that of the session */
    CORE::CString::StringVector m_yieldTo;    /**< the connections that go first on a shared path; default "main", for "main" none */
    CDRNPlanValues m_values;                  /**< tuning values that differ from those of the machinery and the preset */

    CDRNConnectionSettings( void );

    /** The defaults for a connection of this name */
    explicit CDRNConnectionSettings( const CORE::CString& connectionName );

    CDRNConnectionSettings( const CDRNConnectionSettings& src );
    virtual ~CDRNConnectionSettings();
    CDRNConnectionSettings& operator=( const CDRNConnectionSettings& src );

    bool IsMain( void ) const;

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    /** @return false when the section names no connection, or holds a name or a value that does not exist */
    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNConnectionSettings > TDRNConnectionSettingsVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNCONNECTIONSETTINGS_H ? */
