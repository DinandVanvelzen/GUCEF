/*
 *  gucefVECTORGFX: runs a board without a window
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

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

#ifndef GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H
#include "gucefVECTORGFX_CISceneDocumentListener.h"
#define GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H
#endif /* GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H
#include "gucefVECTORGFX_CBoardConnectionAnswer.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONANSWER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDVIEWSTATE_H
#include "gucefVECTORGFX_CBoardViewState.h"
#define GUCEF_VECTORGFX_CBOARDVIEWSTATE_H
#endif /* GUCEF_VECTORGFX_CBOARDVIEWSTATE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDROUTECACHE_H
#include "gucefVECTORGFX_CBoardRouteCache.h"
#define GUCEF_VECTORGFX_CBOARDROUTECACHE_H
#endif /* GUCEF_VECTORGFX_CBOARDROUTECACHE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEINDEX_H
#include "gucefVECTORGFX_CSceneIndex.h"
#define GUCEF_VECTORGFX_CSCENEINDEX_H
#endif /* GUCEF_VECTORGFX_CSCENEINDEX_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEUNDOSTACK_H
#include "gucefVECTORGFX_CSceneUndoStack.h"
#define GUCEF_VECTORGFX_CSCENEUNDOSTACK_H
#endif /* GUCEF_VECTORGFX_CSCENEUNDOSTACK_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H
#include "gucefVECTORGFX_CBoardOverlayState.h"
#define GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H
#endif /* GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#include "gucefVECTORGFX_CBoardPlace.h"
#define GUCEF_VECTORGFX_CBOARDPLACE_H
#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPROBLEM_H
#include "gucefVECTORGFX_CBoardProblem.h"
#define GUCEF_VECTORGFX_CBOARDPROBLEM_H
#endif /* GUCEF_VECTORGFX_CBOARDPROBLEM_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDRIGHTS_H
#include "gucefVECTORGFX_CBoardRights.h"
#define GUCEF_VECTORGFX_CBOARDRIGHTS_H
#endif /* GUCEF_VECTORGFX_CBOARDRIGHTS_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#include "gucefVECTORGFX_CBoardConnectorEnd.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */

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

class CBoardLayoutRequest;
class CBoardChangeOutcome;
class CBoardConnectionRequest;
class CBoardContext;
class CBoardInputEvent;
class CBoardPlace;
class CIBoardTool;
class CSceneDocument;
class CSceneOperation;

/*-------------------------------------------------------------------------*/

typedef GUCEF::map< CORE::CString, CIBoardTool* > TBoardToolMap;

/**
 *  Runs a board: takes events, gives them to the active tool, puts proposed batches to the connection rules and the
 *  change rule, applies them and keeps history, measures and ways up to date. A view shows what it holds; tests and
 *  scripts use it without one.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardController : public CISceneDocumentListener
{
    public:

    /** The context with its document is not owned and outlives the controller */
    explicit CBoardController( CBoardContext& context );

    virtual ~CBoardController() GUCEF_VIRTUAL_OVERRIDE;

    CBoardContext& GetContext( void );

    const CBoardContext& GetContext( void ) const;

    CBoardViewState& GetView( void );
    const CBoardViewState& GetView( void ) const;

    const CBoardMeasure& GetMeasure( void ) const;

    const CBoardRouteCache& GetRoutes( void ) const;

    const CSceneIndex& GetIndex( void ) const;

    CBoardOverlayState& GetOverlay( void );
    const CBoardOverlayState& GetOverlay( void ) const;

    /** Owned from now on; a tool with an id that is there replaces it */
    void RegisterTool( CIBoardTool* tool );

    void RegisterBuiltInTools( void );

    bool SetActiveTool( const CORE::CString& toolId );

    CIBoardTool* GetActiveTool( void ) const;
    CIBoardTool* FindTool( const CORE::CString& toolId ) const;

    /** The tool gets this event and all others until its gesture ends; the active tool stays the active one */
    bool StartGesture( const CORE::CString& toolId, const CBoardInputEvent& event );

    /** The active tool becomes the one that makes elements of the type */
    bool StartCreate( const CORE::CString& typeId );

    /** False for an event that nobody used, which goes to the application */
    bool HandleEvent( const CBoardInputEvent& event );

    /** A change of a person or a script: put to the rules, applied, one step of the history */
    bool Propose( const CSceneOperation& batch, CBoardChangeOutcome& outcome );

    /** The same, and the elements that the batch makes are selected afterwards */
    bool ProposeAndSelect( const CSceneOperation& batch, CBoardChangeOutcome& outcome );

    /** Asks the drop handler, then proposes what it answers */
    bool CanDrop( const CORE::CString& kind, const CORE::CDataNode& payload, const CBoardPlace& place, CORE::CString& reason ) const;
    bool Drop( const CORE::CString& kind, const CORE::CDataNode& payload, const CBoardPlace& place, CBoardChangeOutcome& outcome );

    /** Arranges nodes on request; the anchor of the request stays where it is in the view, also when the change comes later */
    bool Layout( const CBoardLayoutRequest& request, CBoardChangeOutcome& outcome );

    /** What was refused last, for the view; empty when the last change was taken */
    const CORE::CString& GetMessage( void ) const;
    void SetMessage( const CORE::CString& message );

    /** A change of the application: not put to its own rule; in the history only without an undo source */
    bool ApplyFromApplication( const CSceneOperation& batch, CORE::CString& reason );

    bool Undo( void );

    bool Redo( void );

    bool CanUndo( void ) const;

    bool CanRedo( void ) const;
    CORE::CString GetUndoText( void ) const;
    CORE::CString GetRedoText( void ) const;

    bool HitTest( Float64 viewX, Float64 viewY, CBoardPlace& place ) const;

    /** For something of the element type that is dropped (CSceneHitTester::HitTestDrop) */
    bool HitTestDrop( const CORE::CString& typeId, Float64 viewX, Float64 viewY, CBoardPlace& place ) const;

    /** Neither folded away nor hidden by its properties, its parent or its layer */
    bool IsVisible( UInt64 elementId ) const;
    const GUCEF::set< UInt64 >& GetHiddenIds( void ) const;

    /** What is visible and touches the area, from the back to the front: frames, connectors, then all others. Attachments and groups are not named */
    void GetElementsIn( const CSceneRect& sceneArea, GUCEF::vector< UInt64 >& ids ) const;

    /** Around all visible elements, or around the selected ones */
    bool GetContentBounds( bool selectionOnly, CSceneRect& bounds ) const;

    /** CBoardConnectionOrder::GetNumber(), kept until the connections change */
    UInt32 GetOrderNumber( UInt64 connectorId ) const;

    /** Whether the node has something below it that folding hides */
    bool CanFold( UInt64 elementId ) const;
    void SetFolded( UInt64 elementId, bool folded );

    /** The nodes that the folded one hides, with their gravest problem and the state that matters most; an empty state id for none */
    bool GetFoldSummary( UInt64 elementId, UInt32& count, bool& hasProblem, EBoardProblemSeverity& severity, CORE::CString& stateId ) const;

    /** Those of the application, of the connection rules and of the types, for required ports and types that are not known */
    const TBoardProblemVector& GetProblems( void ) const;
    bool GetProblemSeverity( UInt64 elementId, EBoardProblemSeverity& severity ) const;

    /** Puts every connection of the document to the rules, as after loading */
    void CheckDocument( TBoardProblemVector& problems ) const;

    /** Of the overlay, then those of the document */
    void GetMarks( UInt64 elementId, TBoardMarkVector& marks ) const;

    /** The ends that the rules allow for a connection with the given end; a reconnected connector is named */
    void GetAllowedEnds( const CBoardConnectorEnd& fixedEnd, bool fixedIsSource, UInt64 replacedConnectorId, GUCEF::vector< CBoardConnectorEnd >& ends ) const;

    /** Types of nodes with a port that fits the end; 'portId' is that port */
    void GetFittingTypes( const CBoardConnectorEnd& end, bool endIsSource, const CORE::CString& words, CORE::CString::StringVector& typeIds, CORE::CString::StringVector& portIds ) const;

    /** Selects the element, unfolds what hides it and shows it */
    bool GoTo( UInt64 elementId );
    void FitAll( void );
    void FitSelection( void );

    /** Asks the state source and applies the states, once per frame. True when something changed */
    bool PollStates( void );

    /** An element that becomes active is brought into the view */
    void SetFollowing( bool following );
    bool IsFollowing( void ) const;

    /** Order arrows between the targets of an ordered port */
    void SetShowOrderArrows( bool show );
    bool GetShowOrderArrows( void ) const;

    /** Rises with everything that changes the picture, but not with the live states, the view and the selection */
    UInt64 GetRevision( void ) const;

    /** Another value when the drawing of the element or the route of the connector is another one */
    UInt64 GetElementRevision( UInt64 elementId ) const;

    /** Rises with changes other than places */
    UInt64 GetStructureRevision( void ) const;

    // what a gesture shows until it ends

    /** The elements are shown with the offset, and their connections follow */
    void SetPreviewOffsets( const TBoardOffsetMap& offsets );
    void SetPreviewRect( const CSceneRect& rect, bool visible );
    bool GetPreviewRect( CSceneRect& rect ) const;
    /** NULL for none */
    void SetPreviewRoute( const CBoardConnectorRoute* route, const GUCEF::vector< CBoardConnectorEnd >& allowedEnds );
    const CBoardConnectorRoute* GetPreviewRoute( void ) const;
    const GUCEF::vector< CBoardConnectorEnd >& GetAllowedPreviewEnds( void ) const;
    void ClearPreview( void );

    // requests to the view and the application, each taken once

    /** A double click on a node, or a click on a badge or a mark */
    void RequestActivation( const CBoardPlace& place );
    bool TakeActivation( CBoardPlace& place );
    /** The search for a node to make at the place, for a connection when the end names an element */
    void RequestSearch( const CBoardPlace& place, const CBoardConnectorEnd& end, bool endIsSource );
    bool TakeSearchRequest( CBoardPlace& place, CBoardConnectorEnd& end, bool& endIsSource );

    /** Where the pointer was last, in pixels of the view */
    void GetPointer( Float64& viewX, Float64& viewY ) const;

    /** The built in rules, then those of the context */
    CBoardConnectionAnswer CheckConnection( const CBoardConnectionRequest& request ) const;

    virtual void OnOperationApplied( CSceneDocument& document, const CSceneOperation& operation, bool isUndo ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnDocumentReset( CSceneDocument& document ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CBoardController( const CBoardController& src );              /**< not implemented */
    CBoardController& operator=( const CBoardController& src );   /**< not implemented */

    void Flush( void ) const;
    void MarkMoved( UInt64 elementId );
    void MarkChanged( UInt64 elementId );
    void Track( const CSceneOperation& operation );
    void MarkOffsets( const TBoardOffsetMap& offsets );
    bool HandleKey( const CBoardInputEvent& event );
    bool CheckRights( const CSceneOperation& batch ) const;
    bool Complete( CSceneDocument& trial, CSceneOperation& batch, CORE::CString& reason ) const;
    CBoardConnectionAnswer CheckBatch( const CSceneDocument& trial, const CSceneOperation& batch ) const;
    bool ApplyBatch( const CSceneOperation& batch, CORE::CString& reason );
    void UpdateOrderNumbers( void ) const;
    void UpdateProblems( void ) const;

    CBoardContext* m_context;
    CBoardViewState m_view;
    mutable CBoardMeasure m_measure;
    mutable CBoardRouteCache m_routes;
    mutable CSceneIndex m_index;
    CSceneUndoStack m_history;
    CBoardOverlayState m_overlay;
    TBoardToolMap m_tools;   /**< owned */
    CIBoardTool* m_activeTool;
    CIBoardTool* m_gestureTool;
    bool m_spaceIsDown;
    Float64 m_pointerX;
    Float64 m_pointerY;

    mutable GUCEF::set< UInt64 > m_moved;    /**< places and routes to compute before the next question */
    mutable bool m_allMoved;
    mutable GUCEF::map< UInt64, UInt64 > m_elementRevisions;
    mutable UInt64 m_revision;
    UInt64 m_structureRevision;

    mutable GUCEF::set< UInt64 > m_hidden;
    mutable UInt64 m_hiddenStructure;
    mutable UInt64 m_hiddenFolding;
    mutable GUCEF::map< UInt64, UInt32 > m_orderNumbers;
    mutable UInt64 m_orderStructure;
    mutable TBoardProblemVector m_problems;
    mutable GUCEF::map< UInt64, UInt32 > m_severities;
    mutable UInt64 m_problemStructure;
    mutable UInt64 m_problemSourceRevision;
    mutable GUCEF::map< UInt64, TBoardMarkVector > m_marks;
    mutable UInt64 m_marksStructure;
    mutable UInt64 m_marksOverlay;

    CSceneRect m_previewRect;
    bool m_hasPreviewRect;
    CBoardConnectorRoute m_previewRoute;
    bool m_hasPreviewRoute;
    GUCEF::vector< CBoardConnectorEnd > m_allowedPreviewEnds;

    GUCEF::vector< CBoardPlace > m_activations;
    CBoardPlace m_searchPlace;
    CBoardConnectorEnd m_searchEnd;
    bool m_searchEndIsSource;
    bool m_hasSearch;
    CORE::CString m_message;
    bool m_following;
    bool m_showOrderArrows;
    UInt64 m_waitingAnchor;                  /**< of a layout that the application took over */
    CVector2D m_waitingAnchorView;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */
