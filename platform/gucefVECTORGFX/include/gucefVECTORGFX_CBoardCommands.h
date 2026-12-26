/*
 *  gucefVECTORGFX: the commands of a board that menus, keys and scripts share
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

#ifndef GUCEF_VECTORGFX_CBOARDCOMMANDS_H
#define GUCEF_VECTORGFX_CBOARDCOMMANDS_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CBoardConnectorEnd;
class CBoardController;
class CBoardLayoutRequest;
class CBoardPlace;
class CSceneElement;
class CSceneOperation;

/*-------------------------------------------------------------------------*/

/** Each makes a batch for CBoardController::Propose(). None of them changes the order of connections by moving, or the places of elements by ordering. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardCommands
{
    public:

    /** The selected elements that are not below another selected one, from the back to the front; no connectors */
    static void GetTopSelection( const CBoardController& controller, GUCEF::vector< UInt64 >& ids );

    /**
     *  What a move of the selection takes along: tied notes and, on request, the nodes below that nothing else leads to.
     *  Elements that must not move, and those that go with one they are in, are left out
     */
    static void GetMoveSet( const CBoardController& controller, bool withEverythingBelow, GUCEF::set< UInt64 >& ids );

    /** An element of the type at the place of the scene, with the values its type starts with */
    static bool MakeCreate( CBoardController& controller, const CORE::CString& typeId, const CBoardPlace& place, UInt64& elementId, CSceneOperation& batch );

    /** The same with a connection from or to the end, at the first port of the type that fits */
    static bool MakeCreateConnected( CBoardController& controller, const CORE::CString& typeId, const CBoardPlace& place, const CBoardConnectorEnd& end, bool endIsSource, UInt64& elementId, CSceneOperation& batch );

    /** The attachments go to the zone and the index; the place is one of CBoardController::HitTestDrop() */
    static bool MakeMoveAttachment( const CBoardController& controller, UInt64 attachmentId, const CBoardPlace& place, CSceneOperation& batch );

    /** The number of the connection, or of the only ordered one to the selected node, goes up or down by the steps */
    static bool MakeReorder( const CBoardController& controller, UInt64 elementId, Int32 steps, CSceneOperation& batch );

    /** The element itself when it is a numbered connection, or the only one that leads to it; 0 for none */
    static UInt64 FindNumberedConnection( const CBoardController& controller, UInt64 elementId );

    /** Changes the parents of what lies in the frame, or in none with 0, without moving it on the screen */
    static bool MakeReparent( const CBoardController& controller, const GUCEF::set< UInt64 >& elementIds, UInt64 frameId, Float64 deltaX, Float64 deltaY, CSceneOperation& batch );

    /** The selection with the connections to it */
    static bool MakeDelete( const CBoardController& controller, CSceneOperation& batch );

    static bool MakeDuplicate( CBoardController& controller, Float64 offsetX, Float64 offsetY, CSceneOperation& batch );

    static bool MakeAlign( const CBoardController& controller, EBoardSide side, CSceneOperation& batch );

    static bool MakeGroup( CBoardController& controller, CSceneOperation& batch );

    static bool MakeUngroup( const CBoardController& controller, CSceneOperation& batch );

    static bool MakeMove( const CBoardController& controller, Float64 deltaX, Float64 deltaY, bool withEverythingBelow, CSceneOperation& batch );

    static bool MakeToFront( const CBoardController& controller, CSceneOperation& batch );

    static bool MakeToBack( const CBoardController& controller, CSceneOperation& batch );

    static bool MakeConnect( CBoardController& controller, const CBoardConnectorEnd& source, const CBoardConnectorEnd& target, CSceneOperation& batch );

    static bool MakeReconnect( const CBoardController& controller, UInt64 connectorId, bool sourceEnd, const CBoardConnectorEnd& end, CSceneOperation& batch );

    static bool MakeInsertIntoConnection( CBoardController& controller, UInt64 connectorId, const CSceneElement& node, CSceneOperation& batch );

    static bool MakeLayout( const CBoardController& controller, const CBoardLayoutRequest& request, CSceneOperation& batch );

    static bool Copy( const CBoardController& controller, CORE::CString& text );

    static bool MakePaste( CBoardController& controller, const CORE::CString& text, const CBoardPlace& place, CSceneOperation& batch, CORE::CString& reason );

    private:

    CBoardCommands( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCOMMANDS_H ? */
