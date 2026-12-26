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
    , maxRelays( 4 )
    , samplesNeeded( 8 )
    , checkIntervalMs( 2000 )
    , minGainMs( 10 )
    , minGainPercent( 15 )
    , gainHoldMs( 10000 )
    , minChangeIntervalMs( 30000 )
    , relaySilenceMs( 1000 )
    , maxLossPermille( 50 )
    , returnAfterMs( 30000 )
    , returnAfterMaxMs( 600000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayRouteSettings::CDRNRelayRouteSettings( const CDRNRelayRouteSettings& src )
    : CORE::CITypeNamed( src )
    , CORE::CIConfigurable( src )
    , maxRelays( src.maxRelays )
    , samplesNeeded( src.samplesNeeded )
    , checkIntervalMs( src.checkIntervalMs )
    , minGainMs( src.minGainMs )
    , minGainPercent( src.minGainPercent )
    , gainHoldMs( src.gainHoldMs )
    , minChangeIntervalMs( src.minChangeIntervalMs )
    , relaySilenceMs( src.relaySilenceMs )
    , maxLossPermille( src.maxLossPermille )
    , returnAfterMs( src.returnAfterMs )
    , returnAfterMaxMs( src.returnAfterMaxMs )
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
        maxRelays = src.maxRelays;
        samplesNeeded = src.samplesNeeded;
        checkIntervalMs = src.checkIntervalMs;
        minGainMs = src.minGainMs;
        minGainPercent = src.minGainPercent;
        gainHoldMs = src.gainHoldMs;
        minChangeIntervalMs = src.minChangeIntervalMs;
        relaySilenceMs = src.relaySilenceMs;
        maxLossPermille = src.maxLossPermille;
        returnAfterMs = src.returnAfterMs;
        returnAfterMaxMs = src.returnAfterMaxMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRouteSettings::IsValid( CORE::CString* whyNot ) const
{GUCEF_TRACE;

    if ( !IsWithin( maxRelays, 1, 64, "maxRelays", whyNot ) || !IsWithin( samplesNeeded, 1, 1000, "samplesNeeded", whyNot ) ||
         !IsWithin( checkIntervalMs, 10, 3600000, "checkIntervalMs", whyNot ) || !IsWithin( minGainPercent, 0, 100, "minGainPercent", whyNot ) ||
         !IsWithin( relaySilenceMs, 10, 3600000, "relaySilenceMs", whyNot ) || !IsWithin( maxLossPermille, 0, 1000, "maxLossPermille", whyNot ) )
        return false;
    if ( returnAfterMaxMs < returnAfterMs )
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
    totalSuccess = cfg.SetAttribute( "maxRelays", maxRelays ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "samplesNeeded", samplesNeeded ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "checkIntervalMs", checkIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "minGainMs", minGainMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "minGainPercent", minGainPercent ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "gainHoldMs", gainHoldMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "minChangeIntervalMs", minChangeIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "relaySilenceMs", relaySilenceMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxLossPermille", maxLossPermille ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "returnAfterMs", returnAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "returnAfterMaxMs", returnAfterMaxMs ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRouteSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    maxRelays = cfg.GetAttributeValueOrChildValueByName( "maxRelays" ).AsUInt32( maxRelays, true );
    samplesNeeded = cfg.GetAttributeValueOrChildValueByName( "samplesNeeded" ).AsUInt32( samplesNeeded, true );
    checkIntervalMs = cfg.GetAttributeValueOrChildValueByName( "checkIntervalMs" ).AsUInt32( checkIntervalMs, true );
    minGainMs = cfg.GetAttributeValueOrChildValueByName( "minGainMs" ).AsUInt32( minGainMs, true );
    minGainPercent = cfg.GetAttributeValueOrChildValueByName( "minGainPercent" ).AsUInt32( minGainPercent, true );
    gainHoldMs = cfg.GetAttributeValueOrChildValueByName( "gainHoldMs" ).AsUInt32( gainHoldMs, true );
    minChangeIntervalMs = cfg.GetAttributeValueOrChildValueByName( "minChangeIntervalMs" ).AsUInt32( minChangeIntervalMs, true );
    relaySilenceMs = cfg.GetAttributeValueOrChildValueByName( "relaySilenceMs" ).AsUInt32( relaySilenceMs, true );
    maxLossPermille = cfg.GetAttributeValueOrChildValueByName( "maxLossPermille" ).AsUInt32( maxLossPermille, true );
    returnAfterMs = cfg.GetAttributeValueOrChildValueByName( "returnAfterMs" ).AsUInt32( returnAfterMs, true );
    returnAfterMaxMs = cfg.GetAttributeValueOrChildValueByName( "returnAfterMaxMs" ).AsUInt32( returnAfterMaxMs, true );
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
