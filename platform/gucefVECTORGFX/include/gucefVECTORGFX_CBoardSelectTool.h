/*
 *  gucefVECTORGFX: selects and moves elements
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

#ifndef GUCEF_VECTORGFX_CBOARDSELECTTOOL_H
#define GUCEF_VECTORGFX_CBOARDSELECTTOOL_H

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

#ifndef GUCEF_VECTORGFX_CIBOARDTOOL_H
#include "gucefVECTORGFX_CIBoardTool.h"
#define GUCEF_VECTORGFX_CIBOARDTOOL_H
#endif /* GUCEF_VECTORGFX_CIBOARDTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#include "gucefVECTORGFX_CBoardPlace.h"
#define GUCEF_VECTORGFX_CBOARDPLACE_H
#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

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

class CBoardController;
class CBoardInputEvent;

/*-------------------------------------------------------------------------*/

/** Selects by click and box, moves the selection (with Shift everything below it), resizes, reconnects the ends of connectors and folds. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardSelectTool : public CIBoardTool
{
    public:

    static const CORE::CString ToolId;

    CBoardSelectTool( void );

    virtual ~CBoardSelectTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnEvent( CBoardController& controller, const CBoardInputEvent& event ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBusy( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetPreview( CSceneOperation& preview ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Along the connections: to the source, to the first target, to the previous or the next target of the same source */
    static bool Walk( CBoardController& controller, EBoardSide direction );

    private:

    enum EGesture
    {
        GESTURE_NONE = 0,
        GESTURE_PRESSED,      /**< the pointer is down and did not move yet */
        GESTURE_MOVE,
        GESTURE_BOX,
        GESTURE_RESIZE,
        GESTURE_ATTACHMENT
    };

    bool OnPointerDown( CBoardController& controller, const CBoardInputEvent& event );
    bool OnPointerMove( CBoardController& controller, const CBoardInputEvent& event );
    bool OnPointerUp( CBoardController& controller, const CBoardInputEvent& event );
    bool OnDoubleClick( CBoardController& controller, const CBoardInputEvent& event );
    bool OnKey( CBoardController& controller, const CBoardInputEvent& event );
    void Reset( CBoardController& controller );

    EGesture m_gesture;
    CBoardPlace m_place;       /**< where the pointer went down */
    CBoardPlace m_drop;
    Float64 m_startX;
    Float64 m_startY;
    Float64 m_offsetX;
    Float64 m_offsetY;
    bool m_withBelow;
    bool m_wasSelected;
    bool m_modified;           /**< Shift or Ctrl was down at the start */
    CSceneRect m_rect;         /**< of a box or a new size */
    GUCEF::set< UInt64 > m_before;
    CSceneOperation m_preview;

    CBoardSelectTool( const CBoardSelectTool& src );              /**< not implemented */
    CBoardSelectTool& operator=( const CBoardSelectTool& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDSELECTTOOL_H ? */
