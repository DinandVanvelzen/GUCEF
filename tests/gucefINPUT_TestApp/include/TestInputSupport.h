/*
 *  gucefINPUT_TestApp: GUCEF test application for the INPUT module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_INPUT_TESTAPP_TESTINPUTSUPPORT_H
#define GUCEF_INPUT_TESTAPP_TESTINPUTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#include <math.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF
{

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A driver without hardware: the tests feed it input the way a real driver does */
class CTestInputDriver : public INPUT::CInputDriver
{
    public:

    virtual const CORE::TVersion* GetVersion( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        static CORE::TVersion version = { 1, 0, 0, 0 };
        return &version;
    }

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestInput"; }

    void Mouse( const Int32 deviceId ) { AddMouse( deviceId ); }
    void NoMouse( const Int32 deviceId ) { RemoveMouse( deviceId ); }
    void Keyboard( const Int32 deviceId ) { AddKeyboard( deviceId ); }
    void NoKeyboard( const Int32 deviceId ) { RemoveKeyboard( deviceId ); }

    void Button( const Int32 deviceId, const UInt32 button, const bool pressed ) { InjectMouseButtonChange( 1, deviceId, button, pressed ); }
    void Move( const Int32 deviceId, const Int32 x, const Int32 y ) { InjectMouseMove( 1, deviceId, x, y, 0, 0 ); }
    void Wheel( const Int32 deviceId, const UInt32 variable, const Int32 value, const Int32 delta ) { InjectMouseVariableChange( 1, deviceId, variable, value, delta ); }
    void Key( const Int32 deviceId, const INPUT::KeyCode key, const bool pressed ) { InjectKeyboardKeyChange( 1, deviceId, key, pressed ); }
    void Text( const Int32 deviceId, const CORE::CString& text ) { InjectKeyboardText( 1, deviceId, text ); }

    protected:

    virtual bool OnUpdate( const UInt64 tickcount, const Float64 updateDeltaInMilliSecs, INPUT::CInputContext* context ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual INPUT::CInputContext* CreateContext( const CORE::CValueList& params ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW INPUT::CInputContext( *this, params ); }

    virtual void DeleteContext( INPUT::CInputContext* context ) GUCEF_VIRTUAL_OVERRIDE { ++deletedContexts; GUCEF_DELETE context; }

    public:

    UInt32 deletedContexts;

    CTestInputDriver( void ) : INPUT::CInputDriver(), deletedContexts( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/** Records the events of an action evaluator as "<action>:<event>" entries */
class CActionRecorder : public CORE::CObserver
{
    public:

    CORE::CString::StringVector events;

    CActionRecorder( void ) : CORE::CObserver(), events() {}

    virtual ~CActionRecorder() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL == eventData )
            return;
        if ( INPUT::CInputActionEvaluator::ActionTriggeredEvent == eventId || INPUT::CInputActionEvaluator::ActionStartedEvent == eventId ||
             INPUT::CInputActionEvaluator::ActionOngoingEvent == eventId || INPUT::CInputActionEvaluator::ActionCompletedEvent == eventId ||
             INPUT::CInputActionEvaluator::ActionCanceledEvent == eventId )
        {
            const INPUT::CInputActionEventData* data = static_cast< const INPUT::CInputActionEventData* >( eventData );
            events.push_back( data->GetActionName() + ":" + INPUT::CInputActionEventData::EventToString( data->GetEvent() ) );
        }
    }

    /** The events since the last call as one text, entries separated by a space, and forgets them */
    CORE::CString Take( void )
    {
        CORE::CString text;
        for ( size_t i=0; i<events.size(); ++i )
        {
            if ( i > 0 )
                text += ' ';
            text += events[ i ];
        }
        events.clear();
        return text;
    }
};

/*-------------------------------------------------------------------------*/

inline bool
Near( const Float32 a, const Float32 b, const Float32 tolerance = 0.0001f )
{
    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

inline bool
NearValue( const INPUT::CInputValue& value, const Float32 x, const Float32 y = 0.0f, const Float32 z = 0.0f, const Float32 tolerance = 0.0001f )
{
    return Near( value.GetX(), x, tolerance ) && Near( value.GetY(), y, tolerance ) && Near( value.GetZ(), z, tolerance );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_TESTAPP_TESTINPUTSUPPORT_H ? */
