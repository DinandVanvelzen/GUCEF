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

#ifndef GUCEF_DRN_CDRNRELAYROUTESETTINGS_H
#define GUCEF_DRN_CDRNRELAYROUTESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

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
 *  Which relay a pair of nodes uses when both are bound at several, a part of CDRNNodeSettings, section "RelayRoute".
 *  Those of the end that made the link count
 */
class GUCEF_DRN_EXPORT_CPP CDRNRelayRouteSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    UInt32 m_maxRelays;                       /**< a member binds at so many relays at most */
    UInt32 m_samplesNeeded;                   /**< of the ping of each relay before the first choice between them */
    UInt32 m_checkIntervalMs;                 /**< how often a better relay is looked for */
    UInt32 m_minGainMs;                       /**< another relay has to be better by this ... */
    UInt32 m_minGainPercent;                  /**< ... and by this */
    UInt32 m_gainHoldMs;                      /**< ... in every look for this long */
    UInt32 m_minChangeIntervalMs;             /**< the time between two changes of a pair for a better ping */
    UInt32 m_relaySilenceMs;                  /**< a relay that sends nothing for this long has failed */
    UInt32 m_maxLossPermille;                 /**< a relay that loses more than this is treated as failed, 0 = not looked at */
    UInt32 m_returnAfterMs;                   /**< a relay that failed is used again when it worked for this long; doubles with each failure */
    UInt32 m_returnAfterMaxMs;

    CDRNRelayRouteSettings( void );
    CDRNRelayRouteSettings( const CDRNRelayRouteSettings& src );
    virtual ~CDRNRelayRouteSettings();
    CDRNRelayRouteSettings& operator=( const CDRNRelayRouteSettings& src );

    /** Whether the values go together; whyNot receives what does not */
    bool IsValid( CORE::CString* whyNot = GUCEF_NULL ) const;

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

#endif /* GUCEF_DRN_CDRNRELAYROUTESETTINGS_H ? */
