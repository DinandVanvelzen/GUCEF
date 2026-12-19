/*
 *  gucefINPUT: GUCEF module providing input device interaction
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <stddef.h>

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"   /* plugin API structs */
#define INPUTDRIVERPLUGINSTRUCTS_H
#endif /* INPUTDRIVERPLUGINSTRUCTS_H ? */

#include "CInputDriverPlugin.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum
{
        INPUTDRIVERPLUG_INIT            = 0        ,
        INPUTDRIVERPLUG_SHUTDOWN                   ,
        INPUTDRIVERPLUG_NAME                       ,
        INPUTDRIVERPLUG_COPYRIGHT                  ,
        INPUTDRIVERPLUG_VERSION                    ,

        INPUTDRIVERPLUG_UPDATE                     ,

        INPUTDRIVERPLUG_CREATECONTEXT              ,
        INPUTDRIVERPLUG_DESTROYCONTEXT             ,

        /* optional: a driver that does not export it reports false */
        INPUTDRIVERPLUG_HASHARDWAREKEYBOARD        ,

        /* optional: a driver without rumble or a haptic actuator of the device does not export them */
        INPUTDRIVERPLUG_SETGAMEPADRUMBLE           ,
        INPUTDRIVERPLUG_PLAYDEVICEHAPTIC           ,

        /* optional: a driver that finds devices without being told does not export it */
        INPUTDRIVERPLUG_NOTIFYDEVICECHANGE         ,

        INPUTDRIVERPLUG_LASTPTR
};

/*-------------------------------------------------------------------------*/

typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_Init )                   ( void** plugdata, const int argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_Shutdown )                 ( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef const char* ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_Name )              ( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef const char* ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_Copyright )         ( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef const CORE::TVersion* ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_Version ) ( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_Update )      ( void* plugdata, void* contextdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_CreateContext )  ( void* plugdata, void** contextdata, int argc, const char** argv, const TInputCallbacks* callbacks ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_DestroyContext ) ( void* plugdata, void* contextdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_HasHardwareKeyboard ) ( const void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_SetGamepadRumble ) ( void* plugdata, Int32 deviceID, Float32 lowFrequency, Float32 highFrequency, Float32 leftTrigger, Float32 rightTrigger, UInt32 durationInMs ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_PlayDeviceHaptic ) ( void* plugdata, UInt32 pattern ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TINPUTDRIVERPLUGFPTR_NotifyDeviceChange ) ( void* plugdata ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Class for internal use only.
 *  Used to store our per-context data
 */
class CPluginInputContext : public CInputContext
{
    private:

    void* m_contextData;

    public:

    CPluginInputContext( CInputDriverPlugin* pluginAPI  ,
                         const CORE::CValueList& params ,
                         void* data = GUCEF_NULL              )
     : CInputContext( *pluginAPI, params )  ,
       m_contextData( data )
    {GUCEF_TRACE;
    }

    virtual ~CPluginInputContext()
    {GUCEF_TRACE;

    }

    inline CInputDriverPlugin* GetPluginAPI( void )
    {GUCEF_TRACE;

        return static_cast< CInputDriverPlugin* >( GetDriver() );
    }

    inline void* GetContextData( void )
    {GUCEF_TRACE;

        return m_contextData;
    }

    inline void** GetContextDataPtr( void )
    {
        return &m_contextData;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnMouseAttached( void* userData       ,
                                     const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->AddMouse( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnMouseDetached( void* userData       ,
                                     const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->RemoveMouse( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnKeyboardAttached( void* userData       ,
                                        const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->AddKeyboard( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnKeyboardDetached( void* userData       ,
                                        const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->RemoveKeyboard( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnDeviceAttached( void* userData       ,
                                      const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->AddDevice( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnDeviceDetached( void* userData       ,
                                      const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->RemoveDevice( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnMouseButtonDown( void* userData           ,
                                       const Int32 deviceID     ,
                                       const UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->InjectMouseButtonChange( context->GetID() ,
                                                      deviceID         ,
                                                      buttonindex      ,
                                                      true             );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnMouseButtonUp( void* userData           ,
                                     const Int32 deviceID     ,
                                     const UInt32 buttonindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->InjectMouseButtonChange( context->GetID() ,
                                                      deviceID         ,
                                                      buttonindex      ,
                                                      false            );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnMouseMove( void* userData        ,
                                 const Int32 deviceID  ,
                                 const Int32 xPos      ,
                                 const Int32 yPos      ,
                                 const Int32 xDelta    ,
                                 const Int32 yDelta    ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->InjectMouseMove( context->GetID() ,
                                              deviceID         ,
                                              xPos             ,
                                              yPos             ,
                                              xDelta           ,
                                              yDelta           );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnMouseVarChanged( void* userData         ,
                                       const Int32 deviceID   ,
                                       const UInt32 varIndex  ,
                                       const Int32 value      ,
                                       const Int32 valueDelta ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->InjectMouseVariableChange( context->GetID() ,
                                                        deviceID         ,
                                                        varIndex         ,
                                                        value            ,
                                                        valueDelta       );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnKeyboardText( void* userData       ,
                                    const Int32 deviceID ,
                                    const char* utf8Text ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL == utf8Text || '\0' == *utf8Text )
        return;
    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->InjectKeyboardText( context->GetID(), deviceID, utf8Text );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnKeyboardKeyDown( void* userData            ,
                                       const Int32 deviceID      ,
                                       const KeyCode keyCode     ,
                                       const UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->InjectKeyboardKeyChange( context->GetID() ,
                                                      deviceID         ,
                                                      keyCode          ,
                                                      true             );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnKeyboardKeyUp( void* userData            ,
                                     const Int32 deviceID      ,
                                     const KeyCode keyCode     ,
                                     const UInt32 keyModStates ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->InjectKeyboardKeyChange( context->GetID() ,
                                                      deviceID         ,
                                                      keyCode          ,
                                                      false            );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnDeviceBooleanOff( void* userData          ,
                                        const Int32 deviceid    ,
                                        const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->InjectDeviceBooleanChange( deviceid, stateindex, false );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnDeviceBooleanOn( void* userData          ,
                                       const Int32 deviceid    ,
                                       const UInt32 stateindex ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->InjectDeviceBooleanChange( deviceid, stateindex, true );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnDeviceVarChanged( void* userData          ,
                                        const Int32 deviceid    ,
                                        const UInt32 stateindex ,
                                        const Float32 value     ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->InjectDeviceVariableChange( deviceid, stateindex, value );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnGamepadAttached( void* userData                        ,
                                       const Int32 deviceID                  ,
                                       const TGamepadDescriptorC* descriptor ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL == descriptor )
        return;

    // only the members the driver's struct has are read
    CGamepadDescriptor gamepad;
    const UInt32 size = descriptor->structSize;
    if ( size >= offsetof( TGamepadDescriptorC, mappingGuid ) + sizeof( descriptor->mappingGuid ) )
    {
        char name[ sizeof( descriptor->displayName ) + 1 ];
        memcpy( name, descriptor->displayName, sizeof( descriptor->displayName ) );
        name[ sizeof( descriptor->displayName ) ] = '\0';
        char guid[ sizeof( descriptor->mappingGuid ) + 1 ];
        memcpy( guid, descriptor->mappingGuid, sizeof( descriptor->mappingGuid ) );
        guid[ sizeof( descriptor->mappingGuid ) ] = '\0';

        gamepad.SetBus( descriptor->bus < (UInt16) GAMEPADBUS_COUNT ? (EGamepadBus) descriptor->bus : GAMEPADBUS_UNKNOWN );
        gamepad.SetVendorId( descriptor->vendorId );
        gamepad.SetProductId( descriptor->productId );
        gamepad.SetVersion( descriptor->version );
        gamepad.SetFamily( descriptor->family < (UInt32) GAMEPADFAMILY_COUNT ? (EGamepadFamily) descriptor->family : GAMEPADFAMILY_GENERIC );
        gamepad.SetLayoutSource( descriptor->layoutSource < (UInt32) GAMEPADLAYOUTSOURCE_COUNT ? (EGamepadLayoutSource) descriptor->layoutSource : GAMEPADLAYOUTSOURCE_RAW );
        gamepad.SetCapabilities( descriptor->capabilities );
        gamepad.SetPaddleCount( descriptor->paddleCount );
        gamepad.SetDisplayName( name );
        gamepad.SetMappingGuid( guid );
    }
    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->AddGamepad( deviceID, gamepad );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnGamepadDetached( void* userData       ,
                                       const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->RemoveGamepad( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnGamepadButton( void* userData       ,
                                     const Int32 deviceID ,
                                     const UInt32 button  ,
                                     const UInt32 pressed ,
                                     const UInt64 timeUs  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( button >= (UInt32) GAMEPADBUTTON_COUNT )
        return;
    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->InjectGamepadButtonChange( deviceID, (EGamepadButton) button, 0 != pressed, timeUs );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnGamepadAxis( void* userData       ,
                                   const Int32 deviceID ,
                                   const UInt32 axis    ,
                                   const Float32 value  ,
                                   const UInt64 timeUs  ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( axis >= (UInt32) GAMEPADAXIS_COUNT )
        return;
    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->InjectGamepadAxisChange( deviceID, (EGamepadAxis) axis, value, timeUs );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnTouchSurfaceAttached( void* userData       ,
                                            const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    CPluginInputContext* context = static_cast<CPluginInputContext*>( userData );
    context->GetPluginAPI()->AddTouchSurface( deviceID, context->GetID() );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnTouchSurfaceDetached( void* userData       ,
                                            const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->RemoveTouchSurface( deviceID );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnTouch( void* userData            ,
                             const Int32 deviceID      ,
                             const TTouchPointC* point ,
                             const UInt64 timeUs       ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL == point )
        return;
    CTouchPoint touch;
    touch.SetTouchId( point->touchId );
    touch.SetPhase( point->phase < (UInt32) TOUCHPHASE_COUNT ? (ETouchPhase) point->phase : TOUCHPHASE_CANCELLED );
    touch.SetPosition( point->x, point->y );
    touch.SetPressure( point->pressure );
    touch.SetContactSize( point->majorAxisInMm, point->minorAxisInMm );
    touch.SetToolType( point->toolType < (UInt32) TOUCHTOOLTYPE_COUNT ? (ETouchToolType) point->toolType : TOUCHTOOLTYPE_UNKNOWN );
    touch.SetFlags( point->flags );
    touch.SetTimestampInMicroseconds( timeUs );
    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->InjectTouchPoint( deviceID, touch, timeUs );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
CInputDriverPlugin::OnTouchFrame( void* userData       ,
                                  const Int32 deviceID ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    static_cast<CPluginInputContext*>( userData )->GetPluginAPI()->InjectTouchFrameEnd( deviceID, 0 );
}

/*-------------------------------------------------------------------------*/

CInputDriverPlugin::CInputDriverPlugin( void )
        : CInputDriver()     ,
          m_sohandle( GUCEF_NULL ) ,
          m_plugdata( GUCEF_NULL ) ,
          m_metaData()
{GUCEF_TRACE;

    memset( m_fptable, 0, sizeof( m_fptable ) );
}

/*-------------------------------------------------------------------------*/

CInputDriverPlugin::~CInputDriverPlugin()
{GUCEF_TRACE;

    Unlink();
}

/*-------------------------------------------------------------------------*/

const CORE::TVersion*
CInputDriverPlugin::GetVersion( void )
{GUCEF_TRACE;

    return ( (TINPUTDRIVERPLUGFPTR_Version) m_fptable[ INPUTDRIVERPLUG_VERSION ] )( &m_plugdata );
}

/*-------------------------------------------------------------------------*/

bool
CInputDriverPlugin::HasHardwareKeyboard( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_fptable[ INPUTDRIVERPLUG_HASHARDWAREKEYBOARD ] )
        return false;
    return 0 != ( (TINPUTDRIVERPLUGFPTR_HasHardwareKeyboard) m_fptable[ INPUTDRIVERPLUG_HASHARDWAREKEYBOARD ] )( m_plugdata );
}

/*-------------------------------------------------------------------------*/

bool
CInputDriverPlugin::SetGamepadRumble( const Int32 deviceID        ,
                                      const Float32 lowFrequency  ,
                                      const Float32 highFrequency ,
                                      const Float32 leftTrigger   ,
                                      const Float32 rightTrigger  ,
                                      const UInt32 durationInMs   )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_fptable[ INPUTDRIVERPLUG_SETGAMEPADRUMBLE ] )
        return false;
    return 0 != ( (TINPUTDRIVERPLUGFPTR_SetGamepadRumble) m_fptable[ INPUTDRIVERPLUG_SETGAMEPADRUMBLE ] )( m_plugdata, deviceID, lowFrequency, highFrequency, leftTrigger, rightTrigger, durationInMs );
}

/*-------------------------------------------------------------------------*/

bool
CInputDriverPlugin::PlayDeviceHaptic( const EDeviceHapticPattern pattern )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_fptable[ INPUTDRIVERPLUG_PLAYDEVICEHAPTIC ] )
        return false;
    return 0 != ( (TINPUTDRIVERPLUGFPTR_PlayDeviceHaptic) m_fptable[ INPUTDRIVERPLUG_PLAYDEVICEHAPTIC ] )( m_plugdata, (UInt32) pattern );
}

/*-------------------------------------------------------------------------*/

bool
CInputDriverPlugin::NotifyDeviceChange( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_fptable[ INPUTDRIVERPLUG_NOTIFYDEVICECHANGE ] )
        return false;
    ( (TINPUTDRIVERPLUGFPTR_NotifyDeviceChange) m_fptable[ INPUTDRIVERPLUG_NOTIFYDEVICECHANGE ] )( m_plugdata );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputDriverPlugin::Link( void* modulePtr                         ,
                          CORE::TPluginMetaDataPtr pluginMetaData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == modulePtr ) return false;

    Unlink();
    m_sohandle = modulePtr;

    /*
     *      Link up generic module utilities
     */
    m_fptable[ INPUTDRIVERPLUG_INIT ] = CORE::GetFunctionAddress( m_sohandle                                      ,
                                                                  "INPUTDRIVERPLUG_Init"                          ,
                                                                  sizeof(void**)+sizeof(int)+sizeof(const char**) ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_SHUTDOWN ] = CORE::GetFunctionAddress( m_sohandle                 ,
                                                                      "INPUTDRIVERPLUG_Shutdown" ,
                                                                      1*sizeof(void*)            ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_NAME ] = CORE::GetFunctionAddress( m_sohandle             ,
                                                                  "INPUTDRIVERPLUG_Name" ,
                                                                  1*sizeof(void*)        ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_COPYRIGHT ] = CORE::GetFunctionAddress( m_sohandle                  ,
                                                                       "INPUTDRIVERPLUG_Copyright" ,
                                                                       1*sizeof(void*)             ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_VERSION ] = CORE::GetFunctionAddress( m_sohandle                ,
                                                                     "INPUTDRIVERPLUG_Version" ,
                                                                     1*sizeof(void*)           ).funcPtr;


    /*
     *      Link up driver utilities
     */


    m_fptable[ INPUTDRIVERPLUG_UPDATE ] = CORE::GetFunctionAddress( m_sohandle               ,
                                                                    "INPUTDRIVERPLUG_Update" ,
                                                                    2*sizeof(void*)          ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_CREATECONTEXT ] = CORE::GetFunctionAddress( m_sohandle                      ,
                                                                           "INPUTDRIVERPLUG_CreateContext" ,
                                                                           4*sizeof(void*)                 ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_DESTROYCONTEXT ] = CORE::GetFunctionAddress( m_sohandle                       ,
                                                                            "INPUTDRIVERPLUG_DestroyContext" ,
                                                                            2*sizeof(void*)                  ).funcPtr;

    // optional
    m_fptable[ INPUTDRIVERPLUG_HASHARDWAREKEYBOARD ] = CORE::GetFunctionAddress( m_sohandle                             ,
                                                                                 "INPUTDRIVERPLUG_HasHardwareKeyboard" ,
                                                                                 1*sizeof(void*)                        ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_SETGAMEPADRUMBLE ] = CORE::GetFunctionAddress( m_sohandle                          ,
                                                                              "INPUTDRIVERPLUG_SetGamepadRumble" ,
                                                                              sizeof(void*)+6*sizeof(UInt32)     ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_PLAYDEVICEHAPTIC ] = CORE::GetFunctionAddress( m_sohandle                          ,
                                                                              "INPUTDRIVERPLUG_PlayDeviceHaptic" ,
                                                                              sizeof(void*)+sizeof(UInt32)       ).funcPtr;
    m_fptable[ INPUTDRIVERPLUG_NOTIFYDEVICECHANGE ] = CORE::GetFunctionAddress( m_sohandle                            ,
                                                                                "INPUTDRIVERPLUG_NotifyDeviceChange" ,
                                                                                1*sizeof(void*)                       ).funcPtr;


    if ( ( !m_fptable[ INPUTDRIVERPLUG_INIT ] ) ||
         ( !m_fptable[ INPUTDRIVERPLUG_SHUTDOWN ] ) ||
         ( !m_fptable[ INPUTDRIVERPLUG_NAME ] ) ||
         ( !m_fptable[ INPUTDRIVERPLUG_COPYRIGHT ] ) ||
         ( !m_fptable[ INPUTDRIVERPLUG_VERSION ] ) ||
         ( !m_fptable[ INPUTDRIVERPLUG_UPDATE ] ) ||
         ( !m_fptable[ INPUTDRIVERPLUG_CREATECONTEXT ] ) ||
         ( !m_fptable[ INPUTDRIVERPLUG_DESTROYCONTEXT ] ) )
    {
            memset( m_fptable, 0, sizeof(void*) * INPUTDRIVERPLUG_LASTPTR );
            m_sohandle = GUCEF_NULL;

            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input driver module: " + CORE::PointerToString( modulePtr ) );
            return false;
    }

    /*
     *      Intialize the plugin module
     */
    CORE::CValueList params;
    pluginMetaData->GetParams( params );
    char** argv = 0; int argc = 0;
    CreateArgMatrix( params, argv, argc );
    ( (TINPUTDRIVERPLUGFPTR_Init) m_fptable[ INPUTDRIVERPLUG_INIT ] )( &m_plugdata, argc, const_cast<const char**>( argv ) );
    DestroyArgMatrix( argv, argc );

    // Fill in the plugin metadata based on what the actual module can tell us
    CORE::TPluginMetaDataStoragePtr metaData = CORE::TPluginMetaDataStoragePtr( new CORE::CPluginMetaData( *pluginMetaData ) );
    metaData->SetDescription( ( (TINPUTDRIVERPLUGFPTR_Name) m_fptable[ INPUTDRIVERPLUG_NAME ] )( m_plugdata ) );
    metaData->SetCopyright( ( (TINPUTDRIVERPLUGFPTR_Copyright) m_fptable[ INPUTDRIVERPLUG_COPYRIGHT ] )( m_plugdata ) );
    metaData->SetVersion( *( ( (TINPUTDRIVERPLUGFPTR_Version) m_fptable[ INPUTDRIVERPLUG_VERSION ] )( m_plugdata ) ) );
    m_metaData = metaData;

    return true;

}

/*-------------------------------------------------------------------------*/

void
CInputDriverPlugin::Unlink( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sohandle )
    {
        ( (TINPUTDRIVERPLUGFPTR_Shutdown) m_fptable[ INPUTDRIVERPLUG_SHUTDOWN ] )( m_plugdata );
    }
    m_metaData.Unlink();
    memset( m_fptable, 0, sizeof(void*) * INPUTDRIVERPLUG_LASTPTR );
    m_sohandle = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CInputDriverPlugin::OnUpdate( const UInt64 tickcount               ,
                              const Float64 updateDeltaInMilliSecs ,
                              CInputContext* context               )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sohandle )
    {
        return ( (TINPUTDRIVERPLUGFPTR_Update) m_fptable[ INPUTDRIVERPLUG_UPDATE ] )( m_plugdata, static_cast<CPluginInputContext*>( context )->GetContextData() ) > 0;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInputDriverPlugin::CreateArgMatrix( const CORE::CValueList& params, char**& argv, int& argc )
{GUCEF_TRACE;

    if ( 0 == params.GetKeyCount() )
    {
        argc = 0;
        argv = 0;
        return;
    }

    argc = params.GetKeyCount()*2;
    argv = new char*[ argc ];

    UInt32 n=0;
    CORE::CString value, key;
    for ( UInt32 i=0; i<params.GetKeyCount(); ++i )
    {
        value = params.GetValue( i );
        key = params.GetKey( i );

        argv[ n ] = new char[ ( key.ByteSize() > 0 ? key.ByteSize() - 1 : 0 )+2 ];
        argv[ n ][ 0 ] = '-';
        memcpy( ((argv[ n ])+1), key.C_String(), ( key.ByteSize() > 0 ? key.ByteSize() - 1 : 0 )+1 );
        ++n;

        argv[ n ] = new char[ ( value.ByteSize() > 0 ? value.ByteSize() - 1 : 0 )+1 ];
        memcpy( argv[ n ], value.C_String(), ( value.ByteSize() > 0 ? value.ByteSize() - 1 : 0 )+1 );
        ++n;
    }
}

/*-------------------------------------------------------------------------*/

void
CInputDriverPlugin::DestroyArgMatrix( char** argv, int argc )
{GUCEF_TRACE;

    for ( int i=0; i<argc; ++i )
    {
        delete [](argv[ i ]);
    }
    delete []argv;
}

/*-------------------------------------------------------------------------*/

CInputContext*
CInputDriverPlugin::CreateContext( const CORE::CValueList& params )
{GUCEF_TRACE;

    CPluginInputContext* context( new CPluginInputContext( this, params ) );

    TInputCallbacks callbacks;
    callbacks.onMouseButtonDown  = OnMouseButtonDown;
    callbacks.onMouseButtonUp    = OnMouseButtonUp;
    callbacks.onMouseMove        = OnMouseMove;
    callbacks.onMouseVarChanged  = OnMouseVarChanged;
    callbacks.onKeyboardKeyDown  = OnKeyboardKeyDown;
    callbacks.onKeyboardKeyUp    = OnKeyboardKeyUp;
    callbacks.onDeviceBooleanOff = OnDeviceBooleanOff;
    callbacks.onDeviceBooleanOn  = OnDeviceBooleanOn;
    callbacks.onDeviceVarChanged = OnDeviceVarChanged;
    callbacks.onMouseAttached    = OnMouseAttached;
    callbacks.onKeyboardAttached = OnKeyboardAttached;
    callbacks.onDeviceAttached   = OnDeviceAttached;
    callbacks.onMouseDetached    = OnMouseDetached;
    callbacks.onKeyboardDetached = OnKeyboardDetached;
    callbacks.onDeviceDetached   = OnDeviceDetached;
    callbacks.userData = context;
    callbacks.onKeyboardText     = OnKeyboardText;
    callbacks.onGamepadAttached  = OnGamepadAttached;
    callbacks.onGamepadDetached  = OnGamepadDetached;
    callbacks.onGamepadButton    = OnGamepadButton;
    callbacks.onGamepadAxis      = OnGamepadAxis;
    callbacks.onTouchSurfaceAttached = OnTouchSurfaceAttached;
    callbacks.onTouchSurfaceDetached = OnTouchSurfaceDetached;
    callbacks.onTouch            = OnTouch;
    callbacks.onTouchFrame       = OnTouchFrame;

    char** argv = 0;
    int argc = 0;
    CreateArgMatrix( params, argv, argc );
    if ( ( (TINPUTDRIVERPLUGFPTR_CreateContext) m_fptable[ INPUTDRIVERPLUG_CREATECONTEXT ] )( m_plugdata, context->GetContextDataPtr(), argc, const_cast<const char**>( argv ), &callbacks ) )
    {
        DestroyArgMatrix( argv, argc );
        return context;
    }
    delete context;
    DestroyArgMatrix( argv, argc );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CInputDriverPlugin::DeleteContext( CInputContext* context )
{GUCEF_TRACE;

    ( (TINPUTDRIVERPLUGFPTR_DestroyContext) m_fptable[ INPUTDRIVERPLUG_DESTROYCONTEXT ] )( m_plugdata, static_cast<CPluginInputContext*>( context )->GetContextData() );
    delete static_cast<CPluginInputContext*>( context );
}

/*-------------------------------------------------------------------------*/

CORE::TPluginMetaDataPtr
CInputDriverPlugin::GetMetaData( void ) const
{GUCEF_TRACE;

    return m_metaData;
}

/*-------------------------------------------------------------------------*/

void*
CInputDriverPlugin::GetModulePointer( void )
{GUCEF_TRACE;

    return m_sohandle;
}

/*-------------------------------------------------------------------------*/

CString
CInputDriverPlugin::GetName( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sohandle )
    {
        return ( (TINPUTDRIVERPLUGFPTR_Name) m_fptable[ INPUTDRIVERPLUG_NAME ] )( m_plugdata );
    }
    return CString();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
