/*
 *  gucefVECTORGFX: finds what is at a point of a board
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

#ifndef GUCEF_VECTORGFX_CSCENEHITTESTER_H
#define GUCEF_VECTORGFX_CSCENEHITTESTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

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

class CBoardController;
class CBoardPlace;

/*-------------------------------------------------------------------------*/

/** finds what is at a point of a board */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneHitTester
{
    public:

    static const Float64 MinTargetSize;

    CSceneHitTester( void );

    ~CSceneHitTester();

    /** The topmost thing; ports, handles and labels have at least MinTargetSize pixels */
    bool HitTest( const CBoardController& controller, Float64 viewX, Float64 viewY, CBoardPlace& place ) const;

    /**
     *  The place for something that is dropped: a zone with the index when the type is one of attachments and a node takes
     *  it there, else what HitTest() finds. Empty space inside a frame names the frame as its element
     */
    bool HitTestDrop( const CBoardController& controller, const CORE::CString& typeId, Float64 viewX, Float64 viewY, CBoardPlace& place ) const;

    /** Where the fold mark, the badge or a mark of an element or a connector is drawn, in pixels of the view */
    static bool GetSymbolRect( const CBoardController& controller, UInt64 elementId, EBoardPlaceKind kind, UInt32 index, CSceneRect& rect );

    /** The number of an ordered connection, in pixels of the view */
    static bool GetOrderLabelRect( const CBoardController& controller, UInt64 connectorId, CSceneRect& rect );

    /** The eight handles of the only selected element when it can be resized: from the left top corner clockwise */
    static bool GetResizeHandle( const CBoardController& controller, UInt32 index, UInt64& elementId, Float64& viewX, Float64& viewY );

    /** The size of symbols in pixels */
    static const Float64 SymbolSize;

    private:

    CSceneHitTester( const CSceneHitTester& src );              /**< not implemented */
    CSceneHitTester& operator=( const CSceneHitTester& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEHITTESTER_H ? */
