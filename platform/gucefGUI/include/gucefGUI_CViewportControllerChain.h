/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H
#define GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#include "gucefGUI_CIViewportController.h"
#define GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#endif /* GUCEF_GUI_CIVIEWPORTCONTROLLER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Several controllers behind one viewport, in an order: a gizmo, then the active tool, then the camera. A CViewportForm gets
 *  the chain as its controller.
 *
 *  The pointer, the wheel and the keys go to the controllers in order until one takes the event
 *  (CIViewportController::ConsumeEvent()); the chain then counts as having taken it, so chains can be nested. A drag stays
 *  consistent:
 *
 *    - the release of a button goes to every controller that got its press, whoever takes the release, so no controller is
 *      left in a drag; the controllers behind the one that took the press get neither;
 *    - while a button is held whose press a controller took, the moves do not go past that controller.
 *
 *  A lost pointer capture and the size of the surface go to all of them; a controller that is added is told the size at once
 *  when it is known. The controllers are not owned. A controller may add or remove controllers while it handles an event: a
 *  removed one gets nothing more, an added one takes part from the next event on. A controller that is removed during a drag
 *  is told that it lost the capture.
 */
class GUCEF_GUI_PUBLIC_CPP CViewportControllerChain : public CIViewportController
{
    public:

    CViewportControllerChain( void );

    virtual ~CViewportControllerChain();

    /** Puts a controller at the end; false for NULL, the chain itself or one that is in the chain already */
    bool Add( CIViewportController* controller );

    /** Puts a controller before the one at 'index' (at the end for an index past it); false as Add() */
    bool Insert( UInt32 index, CIViewportController* controller );

    /** Takes a controller out; false when it is not in the chain */
    bool Remove( CIViewportController* controller );

    void Clear( void );

    UInt32 GetCount( void ) const;

    /** The controller at this place, NULL for an index that is not there */
    CIViewportController* Get( UInt32 index ) const;

    bool Contains( const CIViewportController* controller ) const;

    virtual void OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerButton( Int32 x, Int32 y, TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerCaptureLost( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSurfaceResized( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SEntry
    {
        CIViewportController* controller;   /**< NULL: removed while an event was passed on */
        UInt32 pressed;                     /**< bit ( 1 << button ): it got the press of the button */
        UInt32 taken;                       /**< bit ( 1 << button ): it took the press of the button */
    };

    struct SPendingInsert
    {
        UInt32 index;
        CIViewportController* controller;
    };

    typedef GUCEF::vector< SEntry > TEntryVector;
    typedef GUCEF::vector< SPendingInsert > TPendingVector;

    void BeginDispatch( void );
    void EndDispatch( void );
    void InsertNow( UInt32 index, CIViewportController* controller );

    CViewportControllerChain( const CViewportControllerChain& src );
    CViewportControllerChain& operator=( const CViewportControllerChain& src );

    private:

    TEntryVector m_entries;
    TPendingVector m_pending;
    UInt32 m_dispatchDepth;
    UInt32 m_width;
    UInt32 m_height;
    bool m_sizeKnown;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CVIEWPORTCONTROLLERCHAIN_H ? */
