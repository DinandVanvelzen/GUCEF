/*
 *  inputdriverANDROID: GUCEF input driver module for Android
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_INPUT_ANDROID_CINPUTCONTEXT_H
#define GUCEF_INPUT_ANDROID_CINPUTCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */

#ifndef GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
#include "gucefANDROIDGLUE_CAndroidAppContext.h"
#define GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H
#endif /* GUCEF_ANDROIDGLUE_CANDROIDAPPCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace ANDROIDINPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns the motion, key and text events of the activity into the mouse and keyboard callbacks of the input module.
 *
 *  A mouse or trackpad is a mouse: movement, buttons and the scroll wheel (vertical is wheel variable 0, horizontal 1).
 *  A finger is a mouse that only exists while it touches:
 *   - a short touch that stays within the slop is a click of the left button at that point
 *   - moving beyond the slop starts scrolling: a step of the wheel for each scroll step of vertical drag (dragging down
 *     scrolls up, like a touch screen); the pointer is not moved by the drag
 *   - holding still for the long press time is a click of the right button
 *  Only the first finger counts. The distances are in dp, so they are the same size on every screen.
 *  Keys of a hardware keyboard are keys; the text a key makes, and the text of the soft keyboard, is keyboard text.
 */
class CInputContext : public CORE::CObserver
{
    public:

    CInputContext( const TInputCallbacks* callbacks );

    virtual ~CInputContext();

    /** The position of the pointer in pixels */
    void GetMousePos( UInt32& x, UInt32& y ) const;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CInputContext( const CInputContext& src );
    CInputContext& operator=( const CInputContext& src );

    void OnMotion( const ANDROIDGLUE::SAndroidMotionEvent& event );

    void OnMouseMotion( const ANDROIDGLUE::SAndroidMotionEvent& event );

    void OnTouchMotion( const ANDROIDGLUE::SAndroidMotionEvent& event );

    void OnKey( const ANDROIDGLUE::SAndroidKeyEvent& event );

    void MoveMouseTo( Int32 x, Int32 y );

    void Click( UInt32 buttonIndex );

    void SendWheel( UInt32 varIndex, Int32 delta );

    void CheckLongPress( void );

    float GetScale( void ) const;

    TInputCallbacks m_callbacks;
    Int32 m_mouseX;
    Int32 m_mouseY;
    Int32 m_wheel;
    Int32 m_horizontalWheel;
    float m_scrollRemainder;
    float m_horizontalScrollRemainder;
    Int32 m_buttonState;

    bool m_touchActive;
    Int32 m_touchPointerId;
    float m_touchStartX;
    float m_touchStartY;
    float m_scrollAnchorY;
    UInt32 m_touchDownTick;
    bool m_touchScrolling;
    bool m_touchLongPressed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDINPUT */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_ANDROID_CINPUTCONTEXT_H ? */
