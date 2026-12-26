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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefVECTORGFX_ESceneTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/** In the order of ESceneValueType */
static const char* const SceneValueTypeNames[ SCENEVALUETYPE_COUNT ] =
{
    "none",
    "boolean",
    "number",
    "text",
    "pair",
    "node"
};

/*-------------------------------------------------------------------------*/

const char*
SceneValueTypeToString( ESceneValueType value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) SCENEVALUETYPE_COUNT ? SceneValueTypeNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
SceneValueTypeFromString( const CORE::CString& text, ESceneValueType& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) SCENEVALUETYPE_COUNT; ++i )
    {
        if ( text == SceneValueTypeNames[ i ] )
        {
            value = (ESceneValueType) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of ESceneOperationType */
static const char* const SceneOperationTypeNames[ SCENEOPERATIONTYPE_COUNT ] =
{
    "create",
    "set",
    "delete",
    "batch"
};

/*-------------------------------------------------------------------------*/

const char*
SceneOperationTypeToString( ESceneOperationType value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) SCENEOPERATIONTYPE_COUNT ? SceneOperationTypeNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
SceneOperationTypeFromString( const CORE::CString& text, ESceneOperationType& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) SCENEOPERATIONTYPE_COUNT; ++i )
    {
        if ( text == SceneOperationTypeNames[ i ] )
        {
            value = (ESceneOperationType) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardDirection */
static const char* const BoardDirectionNames[ BOARDDIRECTION_COUNT ] =
{
    "input",
    "output"
};

/*-------------------------------------------------------------------------*/

const char*
BoardDirectionToString( EBoardDirection value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDDIRECTION_COUNT ? BoardDirectionNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardDirectionFromString( const CORE::CString& text, EBoardDirection& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDDIRECTION_COUNT; ++i )
    {
        if ( text == BoardDirectionNames[ i ] )
        {
            value = (EBoardDirection) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardSide */
static const char* const BoardSideNames[ BOARDSIDE_COUNT ] =
{
    "auto",
    "left",
    "right",
    "top",
    "bottom",
    "center"
};

/*-------------------------------------------------------------------------*/

const char*
BoardSideToString( EBoardSide value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDSIDE_COUNT ? BoardSideNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardSideFromString( const CORE::CString& text, EBoardSide& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDSIDE_COUNT; ++i )
    {
        if ( text == BoardSideNames[ i ] )
        {
            value = (EBoardSide) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardRouteStyle */
static const char* const BoardRouteStyleNames[ BOARDROUTESTYLE_COUNT ] =
{
    "straight",
    "elbow",
    "curve"
};

/*-------------------------------------------------------------------------*/

const char*
BoardRouteStyleToString( EBoardRouteStyle value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDROUTESTYLE_COUNT ? BoardRouteStyleNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardRouteStyleFromString( const CORE::CString& text, EBoardRouteStyle& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDROUTESTYLE_COUNT; ++i )
    {
        if ( text == BoardRouteStyleNames[ i ] )
        {
            value = (EBoardRouteStyle) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardPlaceKind */
static const char* const BoardPlaceKindNames[ BOARDPLACEKIND_COUNT ] =
{
    "none",
    "empty",
    "element",
    "zone",
    "port",
    "connector",
    "connectorEnd",
    "orderLabel",
    "foldMark",
    "resizeHandle",
    "badge",
    "mark"
};

/*-------------------------------------------------------------------------*/

const char*
BoardPlaceKindToString( EBoardPlaceKind value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDPLACEKIND_COUNT ? BoardPlaceKindNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardPlaceKindFromString( const CORE::CString& text, EBoardPlaceKind& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDPLACEKIND_COUNT; ++i )
    {
        if ( text == BoardPlaceKindNames[ i ] )
        {
            value = (EBoardPlaceKind) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardAnswerKind */
static const char* const BoardAnswerKindNames[ BOARDANSWERKIND_COUNT ] =
{
    "accept",
    "extend",
    "refuse",
    "takenOver"
};

/*-------------------------------------------------------------------------*/

const char*
BoardAnswerKindToString( EBoardAnswerKind value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDANSWERKIND_COUNT ? BoardAnswerKindNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardAnswerKindFromString( const CORE::CString& text, EBoardAnswerKind& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDANSWERKIND_COUNT; ++i )
    {
        if ( text == BoardAnswerKindNames[ i ] )
        {
            value = (EBoardAnswerKind) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardProblemSeverity */
static const char* const BoardProblemSeverityNames[ BOARDPROBLEMSEVERITY_COUNT ] =
{
    "note",
    "warning",
    "error"
};

/*-------------------------------------------------------------------------*/

const char*
BoardProblemSeverityToString( EBoardProblemSeverity value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDPROBLEMSEVERITY_COUNT ? BoardProblemSeverityNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardProblemSeverityFromString( const CORE::CString& text, EBoardProblemSeverity& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDPROBLEMSEVERITY_COUNT; ++i )
    {
        if ( text == BoardProblemSeverityNames[ i ] )
        {
            value = (EBoardProblemSeverity) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardLayoutKind */
static const char* const BoardLayoutKindNames[ BOARDLAYOUTKIND_COUNT ] =
{
    "layered",
    "tree"
};

/*-------------------------------------------------------------------------*/

const char*
BoardLayoutKindToString( EBoardLayoutKind value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDLAYOUTKIND_COUNT ? BoardLayoutKindNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardLayoutKindFromString( const CORE::CString& text, EBoardLayoutKind& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDLAYOUTKIND_COUNT; ++i )
    {
        if ( text == BoardLayoutKindNames[ i ] )
        {
            value = (EBoardLayoutKind) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardLayoutDirection */
static const char* const BoardLayoutDirectionNames[ BOARDLAYOUTDIRECTION_COUNT ] =
{
    "right",
    "down"
};

/*-------------------------------------------------------------------------*/

const char*
BoardLayoutDirectionToString( EBoardLayoutDirection value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDLAYOUTDIRECTION_COUNT ? BoardLayoutDirectionNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardLayoutDirectionFromString( const CORE::CString& text, EBoardLayoutDirection& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDLAYOUTDIRECTION_COUNT; ++i )
    {
        if ( text == BoardLayoutDirectionNames[ i ] )
        {
            value = (EBoardLayoutDirection) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardInputEventType */
static const char* const BoardInputEventTypeNames[ BOARDINPUTEVENTTYPE_COUNT ] =
{
    "pointerDown",
    "pointerUp",
    "pointerMove",
    "pointerLeave",
    "doubleClick",
    "wheel",
    "keyDown",
    "keyUp",
    "text",
    "cancel"
};

/*-------------------------------------------------------------------------*/

const char*
BoardInputEventTypeToString( EBoardInputEventType value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDINPUTEVENTTYPE_COUNT ? BoardInputEventTypeNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardInputEventTypeFromString( const CORE::CString& text, EBoardInputEventType& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDINPUTEVENTTYPE_COUNT; ++i )
    {
        if ( text == BoardInputEventTypeNames[ i ] )
        {
            value = (EBoardInputEventType) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** In the order of EBoardPointerButton */
static const char* const BoardPointerButtonNames[ BOARDPOINTERBUTTON_COUNT ] =
{
    "none",
    "left",
    "middle",
    "right"
};

/*-------------------------------------------------------------------------*/

const char*
BoardPointerButtonToString( EBoardPointerButton value )
{GUCEF_TRACE;

    return (Int32) value >= 0 && (Int32) value < (Int32) BOARDPOINTERBUTTON_COUNT ? BoardPointerButtonNames[ value ] : "";
}

/*-------------------------------------------------------------------------*/

bool
BoardPointerButtonFromString( const CORE::CString& text, EBoardPointerButton& value )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) BOARDPOINTERBUTTON_COUNT; ++i )
    {
        if ( text == BoardPointerButtonNames[ i ] )
        {
            value = (EBoardPointerButton) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
