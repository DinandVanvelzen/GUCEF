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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefDRN_CDRNRelayRouteSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNRelayRouteSettings::ClassTypeName = "GUCEF::DRN::CDRNRelayRouteSettings";

/*-------------------------------------------------------------------------*/

static bool
IsWithin( UInt32 value, UInt32 low, UInt32 high, const char* name, CORE::CString* whyNot )
{GUCEF_TRACE;

    if ( value >= low && value <= high )
        return true;
    if ( GUCEF_NULL != whyNot )
        *whyNot = CORE::CString( name ) + " is " + CORE::ToString( value ) + ", not within " + CORE::ToString( low ) + " to " + CORE::ToString( high );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNRelayRouteSettings::CDRNRelayRouteSettings( void )
    : CORE::CIConfigurable()
    , m_maxRelays( 4 )
    , m_samplesNeeded( 8 )
    , m_checkIntervalMs( 2000 )
    , m_minGainMs( 10 )
    , m_minGainPercent( 15 )
    , m_gainHoldMs( 10000 )
    , m_minChangeIntervalMs( 30000 )
    , m_relaySilenceMs( 1000 )
    , m_maxLossPermille( 50 )
    , m_returnAfterMs( 30000 )
    , m_returnAfterMaxMs( 600000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayRouteSettings::CDRNRelayRouteSettings( const CDRNRelayRouteSettings& src )
    : CORE::CITypeNamed( src )
    , CORE::CIConfigurable( src )
    , m_maxRelays( src.m_maxRelays )
    , m_samplesNeeded( src.m_samplesNeeded )
    , m_checkIntervalMs( src.m_checkIntervalMs )
    , m_minGainMs( src.m_minGainMs )
    , m_minGainPercent( src.m_minGainPercent )
    , m_gainHoldMs( src.m_gainHoldMs )
    , m_minChangeIntervalMs( src.m_minChangeIntervalMs )
    , m_relaySilenceMs( src.m_relaySilenceMs )
    , m_maxLossPermille( src.m_maxLossPermille )
    , m_returnAfterMs( src.m_returnAfterMs )
    , m_returnAfterMaxMs( src.m_returnAfterMaxMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayRouteSettings::~CDRNRelayRouteSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayRouteSettings&
CDRNRelayRouteSettings::operator=( const CDRNRelayRouteSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIConfigurable::operator=( src );
        m_maxRelays = src.m_maxRelays;
        m_samplesNeeded = src.m_samplesNeeded;
        m_checkIntervalMs = src.m_checkIntervalMs;
        m_minGainMs = src.m_minGainMs;
        m_minGainPercent = src.m_minGainPercent;
        m_gainHoldMs = src.m_gainHoldMs;
        m_minChangeIntervalMs = src.m_minChangeIntervalMs;
        m_relaySilenceMs = src.m_relaySilenceMs;
        m_maxLossPermille = src.m_maxLossPermille;
        m_returnAfterMs = src.m_returnAfterMs;
        m_returnAfterMaxMs = src.m_returnAfterMaxMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRouteSettings::IsValid( CORE::CString* whyNot ) const
{GUCEF_TRACE;

    if ( !IsWithin( m_maxRelays, 1, 64, "maxRelays", whyNot ) || !IsWithin( m_samplesNeeded, 1, 1000, "samplesNeeded", whyNot ) ||
         !IsWithin( m_checkIntervalMs, 10, 3600000, "checkIntervalMs", whyNot ) || !IsWithin( m_minGainPercent, 0, 100, "minGainPercent", whyNot ) ||
         !IsWithin( m_relaySilenceMs, 10, 3600000, "relaySilenceMs", whyNot ) || !IsWithin( m_maxLossPermille, 0, 1000, "maxLossPermille", whyNot ) )
        return false;
    if ( m_returnAfterMaxMs < m_returnAfterMs )
    {
        if ( GUCEF_NULL != whyNot )
            *whyNot = "returnAfterMaxMs is less than returnAfterMs";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRouteSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "maxRelays", m_maxRelays ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "samplesNeeded", m_samplesNeeded ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "checkIntervalMs", m_checkIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "minGainMs", m_minGainMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "minGainPercent", m_minGainPercent ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "gainHoldMs", m_gainHoldMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "minChangeIntervalMs", m_minChangeIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relaySilenceMs", m_relaySilenceMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxLossPermille", m_maxLossPermille ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "returnAfterMs", m_returnAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "returnAfterMaxMs", m_returnAfterMaxMs ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRouteSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_maxRelays = cfg.GetAttributeValueOrChildValueByName( "maxRelays" ).AsUInt32( m_maxRelays, true );
    m_samplesNeeded = cfg.GetAttributeValueOrChildValueByName( "samplesNeeded" ).AsUInt32( m_samplesNeeded, true );
    m_checkIntervalMs = cfg.GetAttributeValueOrChildValueByName( "checkIntervalMs" ).AsUInt32( m_checkIntervalMs, true );
    m_minGainMs = cfg.GetAttributeValueOrChildValueByName( "minGainMs" ).AsUInt32( m_minGainMs, true );
    m_minGainPercent = cfg.GetAttributeValueOrChildValueByName( "minGainPercent" ).AsUInt32( m_minGainPercent, true );
    m_gainHoldMs = cfg.GetAttributeValueOrChildValueByName( "gainHoldMs" ).AsUInt32( m_gainHoldMs, true );
    m_minChangeIntervalMs = cfg.GetAttributeValueOrChildValueByName( "minChangeIntervalMs" ).AsUInt32( m_minChangeIntervalMs, true );
    m_relaySilenceMs = cfg.GetAttributeValueOrChildValueByName( "relaySilenceMs" ).AsUInt32( m_relaySilenceMs, true );
    m_maxLossPermille = cfg.GetAttributeValueOrChildValueByName( "maxLossPermille" ).AsUInt32( m_maxLossPermille, true );
    m_returnAfterMs = cfg.GetAttributeValueOrChildValueByName( "returnAfterMs" ).AsUInt32( m_returnAfterMs, true );
    m_returnAfterMaxMs = cfg.GetAttributeValueOrChildValueByName( "returnAfterMaxMs" ).AsUInt32( m_returnAfterMaxMs, true );
    return IsValid();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNRelayRouteSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
