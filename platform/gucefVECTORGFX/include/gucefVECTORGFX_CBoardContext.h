/*
 *  gucefVECTORGFX: what belongs to a board beside its document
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

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPEREGISTRY_H
#include "gucefVECTORGFX_CBoardElementTypeRegistry.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPEREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPORTTYPETABLE_H
#include "gucefVECTORGFX_CBoardPortTypeTable.h"
#define GUCEF_VECTORGFX_CBOARDPORTTYPETABLE_H
#endif /* GUCEF_VECTORGFX_CBOARDPORTTYPETABLE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDSTATETYPETABLE_H
#include "gucefVECTORGFX_CBoardStateTypeTable.h"
#define GUCEF_VECTORGFX_CBOARDSTATETYPETABLE_H
#endif /* GUCEF_VECTORGFX_CBOARDSTATETYPETABLE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMARKTYPE_H
#include "gucefVECTORGFX_CBoardMarkType.h"
#define GUCEF_VECTORGFX_CBOARDMARKTYPE_H
#endif /* GUCEF_VECTORGFX_CBOARDMARKTYPE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDRIGHTS_H
#include "gucefVECTORGFX_CBoardRights.h"
#define GUCEF_VECTORGFX_CBOARDRIGHTS_H
#endif /* GUCEF_VECTORGFX_CBOARDRIGHTS_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPORT_H
#include "gucefVECTORGFX_CBoardPort.h"
#define GUCEF_VECTORGFX_CBOARDPORT_H
#endif /* GUCEF_VECTORGFX_CBOARDPORT_H ? */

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

class CIBoardChangeRule;
class CIBoardClipboard;
class CIBoardConnectionRule;
class CIBoardDropHandler;
class CIBoardElementRights;
class CIBoardProblemSource;
class CIBoardStateSource;
class CIBoardUndoSource;
class CSceneDocument;
class CSceneElement;

/*-------------------------------------------------------------------------*/

/**
 *  Holds a document together with its types, rules and helpers. The tools, the measuring, the layouts and the drawing
 *  work on it, with or without a window. What is given by pointer is not owned and may be NULL.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardContext
{
    public:

    CBoardContext( void );

    CSceneDocument* GetDocument( void ) const { return m_document; }
    void SetDocument( CSceneDocument* value ) { m_document = value; }

    const CBoardElementTypeRegistry& GetElementTypes( void ) const { return m_elementTypes; }
    CBoardElementTypeRegistry& GetElementTypes( void ) { return m_elementTypes; }
    void SetElementTypes( const CBoardElementTypeRegistry& value ) { m_elementTypes = value; }

    const CBoardPortTypeTable& GetPortTypes( void ) const { return m_portTypes; }
    CBoardPortTypeTable& GetPortTypes( void ) { return m_portTypes; }
    void SetPortTypes( const CBoardPortTypeTable& value ) { m_portTypes = value; }

    const CBoardStateTypeTable& GetStateTypes( void ) const { return m_stateTypes; }
    CBoardStateTypeTable& GetStateTypes( void ) { return m_stateTypes; }
    void SetStateTypes( const CBoardStateTypeTable& value ) { m_stateTypes = value; }

    const TBoardMarkTypeVector& GetMarkTypes( void ) const { return m_markTypes; }
    TBoardMarkTypeVector& GetMarkTypes( void ) { return m_markTypes; }

    /** After the built in rules, in this order */
    const GUCEF::vector< const CIBoardConnectionRule* >& GetConnectionRules( void ) const { return m_connectionRules; }
    GUCEF::vector< const CIBoardConnectionRule* >& GetConnectionRules( void ) { return m_connectionRules; }

    CIBoardChangeRule* GetChangeRule( void ) const { return m_changeRule; }
    void SetChangeRule( CIBoardChangeRule* value ) { m_changeRule = value; }

    CIBoardUndoSource* GetUndoSource( void ) const { return m_undoSource; }
    void SetUndoSource( CIBoardUndoSource* value ) { m_undoSource = value; }

    CIBoardDropHandler* GetDropHandler( void ) const { return m_dropHandler; }
    void SetDropHandler( CIBoardDropHandler* value ) { m_dropHandler = value; }

    CIBoardClipboard* GetClipboard( void ) const { return m_clipboard; }
    void SetClipboard( CIBoardClipboard* value ) { m_clipboard = value; }

    CIBoardProblemSource* GetProblemSource( void ) const { return m_problemSource; }
    void SetProblemSource( CIBoardProblemSource* value ) { m_problemSource = value; }

    CIBoardStateSource* GetStateSource( void ) const { return m_stateSource; }
    void SetStateSource( CIBoardStateSource* value ) { m_stateSource = value; }

    CIBoardElementRights* GetElementRights( void ) const { return m_elementRights; }
    void SetElementRights( CIBoardElementRights* value ) { m_elementRights = value; }

    const CBoardRights& GetRights( void ) const { return m_rights; }
    CBoardRights& GetRights( void ) { return m_rights; }
    void SetRights( const CBoardRights& value ) { m_rights = value; }

    /** For measuring and drawing */
    const TGlyphOutlineFontPtr& GetFont( void ) const { return m_font; }
    void SetFont( const TGlyphOutlineFontPtr& value ) { m_font = value; }

    /** That the element types name; the parameters are width, height, title and fill */
    const GUCEF::map< CORE::CString, TDrawingNoLockPtr >& GetDrawings( void ) const { return m_drawings; }
    GUCEF::map< CORE::CString, TDrawingNoLockPtr >& GetDrawings( void ) { return m_drawings; }

    /** Moved and made elements snap to it, 0 for no grid */
    Float64 GetGridSize( void ) const { return m_gridSize; }
    void SetGridSize( Float64 value ) { m_gridSize = value; }

    /** Dragging moves what is below as well, and Shift turns it off */
    bool MovesEverythingBelow( void ) const { return m_movesEverythingBelow; }
    void SetMovesEverythingBelow( bool value ) { m_movesEverythingBelow = value; }

    /** A note goes with the element it is tied to; else it stays and is free */
    bool DeletesTiedNotes( void ) const { return m_deletesTiedNotes; }
    void SetDeletesTiedNotes( bool value ) { m_deletesTiedNotes = value; }

    /** NULL for a type that nobody registered */
    const CBoardElementType* FindType( const CSceneElement& element ) const;

    /** The type, or for one that is not registered that of a plain card */
    CBoardElementType GetType( const CSceneElement& element ) const;

    /** A row on a node: its type says so, or it has a zone */
    bool IsAttachment( const CSceneElement& element ) const;

    static bool IsConnector( const CSceneElement& element );

    static bool IsLayer( const CSceneElement& element );

    /** Its type says so, or it is a group or a frame */
    bool IsContainer( const CSceneElement& element ) const;

    /** An element that connections make a graph of: a node of its type, one that is not known, or a shape that has a connection */
    bool IsGraphNode( const CSceneElement& element ) const;

    /** The node of an attachment, and the element itself for all others */
    UInt64 GetNodeId( const CSceneDocument& inDocument, UInt64 elementId ) const;

    /** The port of an element of the document, which can be another one than that of the context */
    bool FindPort( const CSceneDocument& inDocument, UInt64 elementId, const CORE::CString& portId, CBoardPort& port ) const;

    /** Whether the connections of the output port have an order */
    bool IsOrderedPort( const CSceneDocument& inDocument, UInt64 elementId, const CORE::CString& portId ) const;

    /** The element, one it is in, or its layer is locked */
    bool IsLocked( const CSceneElement& element ) const;

    /** Those of the board and of the element together; a locked element cannot be changed */
    CBoardRights GetRights( const CSceneElement& element ) const;

    private:

    CSceneDocument* m_document;
    CBoardElementTypeRegistry m_elementTypes;
    CBoardPortTypeTable m_portTypes;
    CBoardStateTypeTable m_stateTypes;
    TBoardMarkTypeVector m_markTypes;
    GUCEF::vector< const CIBoardConnectionRule* > m_connectionRules;
    CIBoardChangeRule* m_changeRule;
    CIBoardUndoSource* m_undoSource;
    CIBoardDropHandler* m_dropHandler;
    CIBoardClipboard* m_clipboard;
    CIBoardProblemSource* m_problemSource;
    CIBoardStateSource* m_stateSource;
    CIBoardElementRights* m_elementRights;
    CBoardRights m_rights;
    TGlyphOutlineFontPtr m_font;
    GUCEF::map< CORE::CString, TDrawingNoLockPtr > m_drawings;
    Float64 m_gridSize;
    bool m_movesEverythingBelow;
    bool m_deletesTiedNotes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */
