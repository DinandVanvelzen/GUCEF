/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefINPUT_CGamepadDescriptor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGamepadDescriptor::CGamepadDescriptor( void )
    : m_deviceId( -1 )
    , m_playerIndex( -1 )
    , m_displayName()
    , m_bus( GAMEPADBUS_UNKNOWN )
    , m_vendorId( 0 )
    , m_productId( 0 )
    , m_version( 0 )
    , m_mappingGuid()
    , m_family( GAMEPADFAMILY_GENERIC )
    , m_layoutSource( GAMEPADLAYOUTSOURCE_DRIVER )
    , m_capabilities( 0 )
    , m_paddleCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void CGamepadDescriptor::SetDeviceId( Int32 deviceId ) {GUCEF_TRACE; m_deviceId = deviceId; }
Int32 CGamepadDescriptor::GetDeviceId( void ) const {GUCEF_TRACE; return m_deviceId; }
void CGamepadDescriptor::SetPlayerIndex( Int32 playerIndex ) {GUCEF_TRACE; m_playerIndex = playerIndex; }
Int32 CGamepadDescriptor::GetPlayerIndex( void ) const {GUCEF_TRACE; return m_playerIndex; }
void CGamepadDescriptor::SetDisplayName( const CString& displayName ) {GUCEF_TRACE; m_displayName = displayName; }
const CString& CGamepadDescriptor::GetDisplayName( void ) const {GUCEF_TRACE; return m_displayName; }
void CGamepadDescriptor::SetBus( EGamepadBus bus ) {GUCEF_TRACE; m_bus = bus; }
EGamepadBus CGamepadDescriptor::GetBus( void ) const {GUCEF_TRACE; return m_bus; }
void CGamepadDescriptor::SetVendorId( UInt16 vendorId ) {GUCEF_TRACE; m_vendorId = vendorId; }
UInt16 CGamepadDescriptor::GetVendorId( void ) const {GUCEF_TRACE; return m_vendorId; }
void CGamepadDescriptor::SetProductId( UInt16 productId ) {GUCEF_TRACE; m_productId = productId; }
UInt16 CGamepadDescriptor::GetProductId( void ) const {GUCEF_TRACE; return m_productId; }
void CGamepadDescriptor::SetVersion( UInt16 version ) {GUCEF_TRACE; m_version = version; }
UInt16 CGamepadDescriptor::GetVersion( void ) const {GUCEF_TRACE; return m_version; }
void CGamepadDescriptor::SetMappingGuid( const CString& guid ) {GUCEF_TRACE; m_mappingGuid = guid.Lowercase(); }
const CString& CGamepadDescriptor::GetMappingGuid( void ) const {GUCEF_TRACE; return m_mappingGuid; }
void CGamepadDescriptor::SetFamily( EGamepadFamily family ) {GUCEF_TRACE; m_family = family; }
EGamepadFamily CGamepadDescriptor::GetFamily( void ) const {GUCEF_TRACE; return m_family; }
void CGamepadDescriptor::SetLayoutSource( EGamepadLayoutSource layoutSource ) {GUCEF_TRACE; m_layoutSource = layoutSource; }
EGamepadLayoutSource CGamepadDescriptor::GetLayoutSource( void ) const {GUCEF_TRACE; return m_layoutSource; }
void CGamepadDescriptor::SetCapabilities( UInt32 capabilityFlags ) {GUCEF_TRACE; m_capabilities = capabilityFlags; }
UInt32 CGamepadDescriptor::GetCapabilities( void ) const {GUCEF_TRACE; return m_capabilities; }
bool CGamepadDescriptor::HasCapability( EGamepadCapability capability ) const {GUCEF_TRACE; return 0 != ( m_capabilities & (UInt32) capability ); }
void CGamepadDescriptor::SetPaddleCount( UInt32 paddleCount ) {GUCEF_TRACE; m_paddleCount = paddleCount; }
UInt32 CGamepadDescriptor::GetPaddleCount( void ) const {GUCEF_TRACE; return m_paddleCount; }

/*-------------------------------------------------------------------------*/

CString
CGamepadDescriptor::GetReconnectIdentity( void ) const
{GUCEF_TRACE;

    if ( !m_mappingGuid.IsNULLOrEmpty() )
        return m_mappingGuid + "|" + m_displayName;
    return CORE::UInt32ToString( (UInt32) m_bus ) + ":" + CORE::UInt32ToString( m_vendorId ) + ":" +
           CORE::UInt32ToString( m_productId ) + "|" + m_displayName;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadDescriptor::operator==( const CGamepadDescriptor& other ) const
{GUCEF_TRACE;

    return m_deviceId == other.m_deviceId && m_playerIndex == other.m_playerIndex && m_displayName == other.m_displayName &&
           m_bus == other.m_bus && m_vendorId == other.m_vendorId && m_productId == other.m_productId &&
           m_version == other.m_version && m_mappingGuid == other.m_mappingGuid && m_family == other.m_family &&
           m_layoutSource == other.m_layoutSource && m_capabilities == other.m_capabilities && m_paddleCount == other.m_paddleCount;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadDescriptor::operator!=( const CGamepadDescriptor& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
