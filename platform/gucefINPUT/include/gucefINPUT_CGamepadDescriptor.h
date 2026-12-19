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

#ifndef GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#define GUCEF_INPUT_CGAMEPADDESCRIPTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#include "gucefINPUT_GamepadTypes.h"
#define GUCEF_INPUT_GAMEPADTYPES_H
#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a gamepad is: its ids, its name, how it is connected, its family, its capabilities and where its layout came
 *  from. Drivers fill it when a gamepad attaches; the input controller adds the device id and the player index.
 */
class GUCEF_INPUT_PUBLIC_CPP CGamepadDescriptor
{
    public:

    CGamepadDescriptor( void );

    void SetDeviceId( Int32 deviceId );
    Int32 GetDeviceId( void ) const;

    /** 0 .. GUCEF_INPUT_MAX_GAMEPAD_PLAYERS-1, or -1 before the controller assigned one */
    void SetPlayerIndex( Int32 playerIndex );
    Int32 GetPlayerIndex( void ) const;

    void SetDisplayName( const CString& displayName );
    const CString& GetDisplayName( void ) const;

    void SetBus( EGamepadBus bus );
    EGamepadBus GetBus( void ) const;

    void SetVendorId( UInt16 vendorId );
    UInt16 GetVendorId( void ) const;

    void SetProductId( UInt16 productId );
    UInt16 GetProductId( void ) const;

    void SetVersion( UInt16 version );
    UInt16 GetVersion( void ) const;

    /** The GUID of the gamepad mapping database: 32 hexadecimal digits, see CGamepadMappingDatabase::BuildGuid() */
    void SetMappingGuid( const CString& guid );
    const CString& GetMappingGuid( void ) const;

    void SetFamily( EGamepadFamily family );
    EGamepadFamily GetFamily( void ) const;

    void SetLayoutSource( EGamepadLayoutSource layoutSource );
    EGamepadLayoutSource GetLayoutSource( void ) const;

    /** A combination of EGamepadCapability flags */
    void SetCapabilities( UInt32 capabilityFlags );
    UInt32 GetCapabilities( void ) const;
    bool HasCapability( EGamepadCapability capability ) const;

    void SetPaddleCount( UInt32 paddleCount );
    UInt32 GetPaddleCount( void ) const;

    /**
     *  What identifies the same physical model on its return: the mapping GUID, or the bus, vendor and product with the
     *  name when there is no GUID. Used to give a returning pad its old player index.
     */
    CString GetReconnectIdentity( void ) const;

    bool operator==( const CGamepadDescriptor& other ) const;
    bool operator!=( const CGamepadDescriptor& other ) const;

    private:

    Int32 m_deviceId;
    Int32 m_playerIndex;
    CString m_displayName;
    EGamepadBus m_bus;
    UInt16 m_vendorId;
    UInt16 m_productId;
    UInt16 m_version;
    CString m_mappingGuid;
    EGamepadFamily m_family;
    EGamepadLayoutSource m_layoutSource;
    UInt32 m_capabilities;
    UInt32 m_paddleCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPADDESCRIPTOR_H ? */
