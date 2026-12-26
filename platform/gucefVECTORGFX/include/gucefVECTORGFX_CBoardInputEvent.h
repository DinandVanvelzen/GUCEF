/*
 *  gucefVECTORGFX: an event for the tools of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDINPUTEVENT_H
#define GUCEF_VECTORGFX_CBOARDINPUTEVENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#include "gucefVECTORGFX_ESceneTypes.h"
#define GUCEF_VECTORGFX_ESCENETYPES_H
#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** an event for the tools of a board */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardInputEvent
{
    public:

    CBoardInputEvent( void );

    TBoardInputEventType GetType( void ) const { return m_type; }
    void SetType( TBoardInputEventType value ) { m_type = value; }

    /** Pixels of the view */
    Float64 GetX( void ) const { return m_x; }
    void SetX( Float64 value ) { m_x = value; }

    Float64 GetY( void ) const { return m_y; }
    void SetY( Float64 value ) { m_y = value; }

    Float64 GetWheel( void ) const { return m_wheel; }
    void SetWheel( Float64 value ) { m_wheel = value; }

    TBoardPointerButton GetButton( void ) const { return m_button; }
    void SetButton( TBoardPointerButton value ) { m_button = value; }

    bool IsShiftDown( void ) const { return m_shift; }
    void SetIsShiftDown( bool value ) { m_shift = value; }

    bool IsControlDown( void ) const { return m_control; }
    void SetIsControlDown( bool value ) { m_control = value; }

    bool IsAltDown( void ) const { return m_alt; }
    void SetIsAltDown( bool value ) { m_alt = value; }

    /** The name of the key */
    const CORE::CString& GetKey( void ) const { return m_key; }
    void SetKey( const CORE::CString& value ) { m_key = value; }

    /** Of text input */
    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    private:

    TBoardInputEventType m_type;
    Float64 m_x;
    Float64 m_y;
    Float64 m_wheel;
    TBoardPointerButton m_button;
    bool m_shift;
    bool m_control;
    bool m_alt;
    CORE::CString m_key;
    CORE::CString m_text;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDINPUTEVENT_H ? */
