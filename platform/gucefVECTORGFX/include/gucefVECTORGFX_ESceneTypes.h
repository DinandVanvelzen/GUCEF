/*
 *  gucefVECTORGFX: the enumerations of the scene and board layers, with their texts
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

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#define GUCEF_VECTORGFX_ESCENETYPES_H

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a value of an element holds  */
enum ESceneValueType
{
    SCENEVALUETYPE_NONE = 0 ,   /**< "none": nothing */
    SCENEVALUETYPE_BOOLEAN ,   /**< "boolean": true or false */
    SCENEVALUETYPE_NUMBER ,   /**< "number": a Float64 */
    SCENEVALUETYPE_TEXT ,   /**< "text": UTF-8 */
    SCENEVALUETYPE_PAIR ,   /**< "pair": two numbers that change together */
    SCENEVALUETYPE_NODE ,   /**< "node": a data tree */

    SCENEVALUETYPE_COUNT
};
typedef enum ESceneValueType TSceneValueType;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* SceneValueTypeToString( ESceneValueType value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool SceneValueTypeFromString( const CORE::CString& text, ESceneValueType& value );

/*-------------------------------------------------------------------------*/

/** What an operation of a scene document does  */
enum ESceneOperationType
{
    SCENEOPERATIONTYPE_CREATE = 0 ,   /**< "create": makes an element */
    SCENEOPERATIONTYPE_SET ,   /**< "set": sets a property */
    SCENEOPERATIONTYPE_DELETE ,   /**< "delete": removes an element */
    SCENEOPERATIONTYPE_BATCH ,   /**< "batch": a group of operations that is one step */

    SCENEOPERATIONTYPE_COUNT
};
typedef enum ESceneOperationType TSceneOperationType;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* SceneOperationTypeToString( ESceneOperationType value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool SceneOperationTypeFromString( const CORE::CString& text, ESceneOperationType& value );

/*-------------------------------------------------------------------------*/

/** The direction of a port  */
enum EBoardDirection
{
    BOARDDIRECTION_INPUT = 0 ,   /**< "input": connections end here */
    BOARDDIRECTION_OUTPUT ,   /**< "output": connections start here */

    BOARDDIRECTION_COUNT
};
typedef enum EBoardDirection TBoardDirection;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardDirectionToString( EBoardDirection value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardDirectionFromString( const CORE::CString& text, EBoardDirection& value );

/*-------------------------------------------------------------------------*/

/** A side of an element  */
enum EBoardSide
{
    BOARDSIDE_AUTO = 0 ,   /**< "auto": chosen by the routing */
    BOARDSIDE_LEFT ,   /**< "left" */
    BOARDSIDE_RIGHT ,   /**< "right" */
    BOARDSIDE_TOP ,   /**< "top" */
    BOARDSIDE_BOTTOM ,   /**< "bottom" */
    BOARDSIDE_CENTER ,   /**< "center": the middle of the element */

    BOARDSIDE_COUNT
};
typedef enum EBoardSide TBoardSide;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardSideToString( EBoardSide value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardSideFromString( const CORE::CString& text, EBoardSide& value );

/*-------------------------------------------------------------------------*/

/** How a connector runs  */
enum EBoardRouteStyle
{
    BOARDROUTESTYLE_STRAIGHT = 0 ,   /**< "straight" */
    BOARDROUTESTYLE_ELBOW ,   /**< "elbow": right angles */
    BOARDROUTESTYLE_CURVE ,   /**< "curve": a curve with its tangents along the sides */

    BOARDROUTESTYLE_COUNT
};
typedef enum EBoardRouteStyle TBoardRouteStyle;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardRouteStyleToString( EBoardRouteStyle value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardRouteStyleFromString( const CORE::CString& text, EBoardRouteStyle& value );

/*-------------------------------------------------------------------------*/

/** What a place on a board is  */
enum EBoardPlaceKind
{
    BOARDPLACEKIND_NONE = 0 ,   /**< "none" */
    BOARDPLACEKIND_EMPTY ,   /**< "empty": empty space */
    BOARDPLACEKIND_ELEMENT ,   /**< "element": an element */
    BOARDPLACEKIND_ZONE ,   /**< "zone": a place in a zone of a node */
    BOARDPLACEKIND_PORT ,   /**< "port" */
    BOARDPLACEKIND_CONNECTOR ,   /**< "connector" */
    BOARDPLACEKIND_CONNECTOR_END ,   /**< "connectorEnd": an end of a connector */
    BOARDPLACEKIND_ORDER_LABEL ,   /**< "orderLabel": the number of an ordered connection */
    BOARDPLACEKIND_FOLD_MARK ,   /**< "foldMark": the fold symbol of a node */
    BOARDPLACEKIND_RESIZE_HANDLE ,   /**< "resizeHandle" */
    BOARDPLACEKIND_BADGE ,   /**< "badge": a problem badge */
    BOARDPLACEKIND_MARK ,   /**< "mark": a mark */

    BOARDPLACEKIND_COUNT
};
typedef enum EBoardPlaceKind TBoardPlaceKind;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardPlaceKindToString( EBoardPlaceKind value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardPlaceKindFromString( const CORE::CString& text, EBoardPlaceKind& value );

/*-------------------------------------------------------------------------*/

/** The answer of the application to a change  */
enum EBoardAnswerKind
{
    BOARDANSWERKIND_ACCEPT = 0 ,   /**< "accept": the change is applied */
    BOARDANSWERKIND_EXTEND ,   /**< "extend": it is applied together with operations of the application, as one step */
    BOARDANSWERKIND_REFUSE ,   /**< "refuse": nothing changes */
    BOARDANSWERKIND_TAKEN_OVER ,   /**< "takenOver": nothing is applied, the application sends the operations that follow */

    BOARDANSWERKIND_COUNT
};
typedef enum EBoardAnswerKind TBoardAnswerKind;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardAnswerKindToString( EBoardAnswerKind value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardAnswerKindFromString( const CORE::CString& text, EBoardAnswerKind& value );

/*-------------------------------------------------------------------------*/

/** How grave a problem of a board is  */
enum EBoardProblemSeverity
{
    BOARDPROBLEMSEVERITY_NOTE = 0 ,   /**< "note" */
    BOARDPROBLEMSEVERITY_WARNING ,   /**< "warning" */
    BOARDPROBLEMSEVERITY_ERROR ,   /**< "error" */

    BOARDPROBLEMSEVERITY_COUNT
};
typedef enum EBoardProblemSeverity TBoardProblemSeverity;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardProblemSeverityToString( EBoardProblemSeverity value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardProblemSeverityFromString( const CORE::CString& text, EBoardProblemSeverity& value );

/*-------------------------------------------------------------------------*/

/** A layout of a graph  */
enum EBoardLayoutKind
{
    BOARDLAYOUTKIND_LAYERED = 0 ,   /**< "layered": layers along the direction of the connections */
    BOARDLAYOUTKIND_TREE ,   /**< "tree": children under their parent, in the order of the connections */

    BOARDLAYOUTKIND_COUNT
};
typedef enum EBoardLayoutKind TBoardLayoutKind;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardLayoutKindToString( EBoardLayoutKind value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardLayoutKindFromString( const CORE::CString& text, EBoardLayoutKind& value );

/*-------------------------------------------------------------------------*/

/** Where a layout grows to  */
enum EBoardLayoutDirection
{
    BOARDLAYOUTDIRECTION_RIGHT = 0 ,   /**< "right" */
    BOARDLAYOUTDIRECTION_DOWN ,   /**< "down" */

    BOARDLAYOUTDIRECTION_COUNT
};
typedef enum EBoardLayoutDirection TBoardLayoutDirection;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardLayoutDirectionToString( EBoardLayoutDirection value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardLayoutDirectionFromString( const CORE::CString& text, EBoardLayoutDirection& value );

/*-------------------------------------------------------------------------*/

/** An event for the tools of a board  */
enum EBoardInputEventType
{
    BOARDINPUTEVENTTYPE_POINTER_DOWN = 0 ,   /**< "pointerDown" */
    BOARDINPUTEVENTTYPE_POINTER_UP ,   /**< "pointerUp" */
    BOARDINPUTEVENTTYPE_POINTER_MOVE ,   /**< "pointerMove" */
    BOARDINPUTEVENTTYPE_POINTER_LEAVE ,   /**< "pointerLeave" */
    BOARDINPUTEVENTTYPE_DOUBLE_CLICK ,   /**< "doubleClick" */
    BOARDINPUTEVENTTYPE_WHEEL ,   /**< "wheel" */
    BOARDINPUTEVENTTYPE_KEY_DOWN ,   /**< "keyDown" */
    BOARDINPUTEVENTTYPE_KEY_UP ,   /**< "keyUp" */
    BOARDINPUTEVENTTYPE_TEXT ,   /**< "text" */
    BOARDINPUTEVENTTYPE_CANCEL ,   /**< "cancel": the gesture ends without a result */

    BOARDINPUTEVENTTYPE_COUNT
};
typedef enum EBoardInputEventType TBoardInputEventType;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardInputEventTypeToString( EBoardInputEventType value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardInputEventTypeFromString( const CORE::CString& text, EBoardInputEventType& value );

/*-------------------------------------------------------------------------*/

/** A button of a pointer  */
enum EBoardPointerButton
{
    BOARDPOINTERBUTTON_NONE = 0 ,   /**< "none" */
    BOARDPOINTERBUTTON_LEFT ,   /**< "left" */
    BOARDPOINTERBUTTON_MIDDLE ,   /**< "middle" */
    BOARDPOINTERBUTTON_RIGHT ,   /**< "right" */

    BOARDPOINTERBUTTON_COUNT
};
typedef enum EBoardPointerButton TBoardPointerButton;

/** The text of a value as it stands in files and results; empty for a value that does not exist */
GUCEF_VECTORGFX_PUBLIC_CPP const char* BoardPointerButtonToString( EBoardPointerButton value );

/** The value of a text; false, with nothing changed, for a text that no value has */
GUCEF_VECTORGFX_PUBLIC_CPP bool BoardPointerButtonFromString( const CORE::CString& text, EBoardPointerButton& value );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */
