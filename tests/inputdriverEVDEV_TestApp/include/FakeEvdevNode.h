/*
 *  inputdriverEVDEV_TestApp: GUCEF test application for the evdev input driver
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

#ifndef GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVNODE_H
#define GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <linux/input.h>

#ifndef GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#include "inputdriverEVDEV_CIEvdevSystem.h"
#define GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H
#endif /* GUCEF_INPUT_EVDEV_CIEVDEVSYSTEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An event node of a test: the identity, keys, absolute axes and force feedback it reports through ioctl, the events
 *  queued for reading and what the driver wrote to it.
 */
class CFakeEvdevNode
{
    public:

    CFakeEvdevNode( const CORE::CString& name, const CORE::CString& deviceName, UInt16 bus, UInt16 vendorId, UInt16 productId, UInt16 version );

    const CORE::CString& GetName( void ) const;

    void AddKey( UInt32 code );
    void AddAbs( UInt32 code, Int32 minimum, Int32 maximum, Int32 value );
    void SetRumble( bool hasRumble );

    /** The state the node reports through EVIOCGKEY and EVIOCGABS (the events queued do not change it) */
    void SetKeyDown( UInt32 code, bool down );
    void SetAbsValue( UInt32 code, Int32 value );

    /** Open() fails with this errno; 0 opens */
    void SetOpenError( Int32 errorNumber );
    Int32 GetOpenError( void ) const;

    /** Opening for writing fails with EACCES; reading works */
    void SetWriteDenied( bool writeDenied );
    bool IsWriteDenied( void ) const;

    void SetClockIdSupported( bool supported );

    /** Reads fail with ENODEV */
    void SetGone( bool gone );

    void QueueEvent( UInt16 type, UInt16 code, Int32 value, UInt64 timeInMicroseconds );
    void QueueKey( UInt32 code, bool down, UInt64 timeInMicroseconds );
    void QueueAbs( UInt32 code, Int32 value, UInt64 timeInMicroseconds );
    void QueueReport( UInt64 timeInMicroseconds );
    void QueueDropped( UInt64 timeInMicroseconds );

    Int32 Read( void* buffer, UInt32 size );
    Int32 Write( const void* buffer, UInt32 size );
    Int32 Ioctl( UInt64 request, void* argument );

    UInt32 GetUploadCount( void ) const;
    UInt32 GetRemoveCount( void ) const;
    Int32 GetLastEffectId( void ) const;
    UInt16 GetLastStrongMagnitude( void ) const;
    UInt16 GetLastWeakMagnitude( void ) const;
    UInt16 GetLastLength( void ) const;
    UInt32 GetPlayCount( void ) const;
    Int32 GetLastPlayValue( void ) const;
    Int32 GetClockId( void ) const;

    private:

    typedef GUCEF::vector< struct input_event > TEventVector;

    static void SetBit( UInt8* bits, UInt32 bit, bool value );
    static Int32 CopyBits( const UInt8* bits, UInt32 bitsSize, void* argument, UInt32 size );

    CORE::CString m_name;
    CORE::CString m_deviceName;
    UInt16 m_bus;
    UInt16 m_vendorId;
    UInt16 m_productId;
    UInt16 m_version;
    UInt8 m_keyBits[ KEY_CNT / 8 + 1 ];
    UInt8 m_keyState[ KEY_CNT / 8 + 1 ];
    UInt8 m_absBits[ ABS_CNT / 8 + 1 ];
    struct input_absinfo m_absInfo[ ABS_CNT ];
    bool m_hasKeys;
    bool m_hasAbs;
    bool m_hasRumble;
    Int32 m_openError;
    bool m_writeDenied;
    bool m_clockIdSupported;
    bool m_gone;
    TEventVector m_queue;
    UInt32 m_readPosition;
    UInt32 m_uploadCount;
    UInt32 m_removeCount;
    Int32 m_nextEffectId;
    Int32 m_lastEffectId;
    UInt16 m_lastStrong;
    UInt16 m_lastWeak;
    UInt16 m_lastLength;
    UInt32 m_playCount;
    Int32 m_lastPlayValue;
    Int32 m_clockId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_EVDEV_TESTAPP_FAKEEVDEVNODE_H ? */
