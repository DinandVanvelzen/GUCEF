/*
 *  AssetWorkbenchLib: the workflow of an item as a diagram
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

#ifndef ASSETWORKBENCHLIB_CPACKFLOWDIAGRAM_H
#define ASSETWORKBENCHLIB_CPACKFLOWDIAGRAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDCHANGERULE_H
#include "gucefVECTORGFX_CIBoardChangeRule.h"
#define GUCEF_VECTORGFX_CIBOARDCHANGERULE_H
#endif /* GUCEF_VECTORGFX_CIBOARDCHANGERULE_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H
#include "gucefVECTORGFX_CIBoardConnectionRule.h"
#define GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H
#endif /* GUCEF_VECTORGFX_CIBOARDCONNECTIONRULE_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDELEMENTRIGHTS_H
#include "gucefVECTORGFX_CIBoardElementRights.h"
#define GUCEF_VECTORGFX_CIBOARDELEMENTRIGHTS_H
#endif /* GUCEF_VECTORGFX_CIBOARDELEMENTRIGHTS_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDUNDOSOURCE_H
#include "gucefVECTORGFX_CIBoardUndoSource.h"
#define GUCEF_VECTORGFX_CIBOARDUNDOSOURCE_H
#endif /* GUCEF_VECTORGFX_CIBOARDUNDOSOURCE_H ? */

#ifndef GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H
#include "gucefVECTORGFX_CISceneDocumentListener.h"
#define GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H
#endif /* GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER { class CPackBuildPlan; class CPackProject; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackProjectSession;
/*-------------------------------------------------------------------------*/

/**
 *  The board with the workflow of an item: the source, the steps and the places in the packs from left to right, as CPackBuildPlanView
 *  describes them. The plan decides what is on it. A person moves nodes and adds notes, which are kept in the project by an operation
 *  and stay when the plan changes; connections and nodes cannot be made or removed. With one variant what is for others stands back,
 *  with all of them a frame goes around each branch. The states follow the build that runs.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackFlowDiagram : public VECTORGFX::CISceneDocumentListener ,
                                                      public VECTORGFX::CIBoardChangeRule       ,
                                                      public VECTORGFX::CIBoardConnectionRule   ,
                                                      public VECTORGFX::CIBoardElementRights    ,
                                                      public VECTORGFX::CIBoardUndoSource
{
    public:

    static const CORE::CString NodeTypeId;

    explicit CPackFlowDiagram( CPackProjectSession& session );
    virtual ~CPackFlowDiagram() GUCEF_VIRTUAL_OVERRIDE;

    /** The types of the nodes, ports and states of a workflow */
    static void RegisterTypes( VECTORGFX::CBoardContext& board );

    VECTORGFX::CBoardController& GetBoard( void );
    const VECTORGFX::CSceneDocument& GetDocument( void ) const;

    /** Shows the workflow of the item in the project and the plan as they are; an empty variant is all of them. True when the board changed */
    bool Show( const CORE::CString& itemId, const CORE::CString& variant );
    const CORE::CString& GetItemId( void ) const;

    /** Puts the states of the build that runs or ran on the nodes; true when one changed */
    bool ShowBuildStates( void );

    /** Puts what a person moved and noted into the project; true when there was something new. Not from within an event of the board */
    bool StoreAdditions( void );

    /** The step of the plan, "place/1" or "source" of an element; empty for a note */
    CORE::CString GetNodeId( UInt64 elementId ) const;
    /** 0 when it is not there */
    UInt64 FindElement( const CORE::CString& nodeId ) const;

    /** The step of the plan that is selected; empty for none */
    CORE::CString GetSelectedStep( void ) const;
    bool SelectNode( const CORE::CString& nodeId );

    bool AddNote( const CORE::CString& text );

    /** Every node goes where the arrangement puts it; the notes stay */
    bool Arrange( void );

    /** The moved nodes and the notes as the project has them: { "nodes": { id: { x, y } }, "notes": { id: { x, y, width, height, text } } } */
    void GetAdditions( CORE::CDataNode& diagram ) const;

    /** A PNG of the workflow, also without a window; it needs the font plugin */
    static bool ExportPicture( const ASSETCONVERTER::CPackProject& project, const ASSETCONVERTER::CPackBuildPlan& plan, const CORE::CString& itemId, const CORE::CString& pngVfsPath, CORE::CString& reason );

    virtual void OnOperationApplied( VECTORGFX::CSceneDocument& document, const VECTORGFX::CSceneOperation& operation, bool isUndo ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnDocumentReset( VECTORGFX::CSceneDocument& document ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void CheckChange( const VECTORGFX::CBoardContext& context, const VECTORGFX::CSceneOperation& batch, VECTORGFX::CBoardChangeAnswer& answer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual VECTORGFX::CBoardConnectionAnswer CheckConnection( const VECTORGFX::CBoardContext& context, const VECTORGFX::CBoardConnectionRequest& request ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual VECTORGFX::CBoardRights GetElementRights( const VECTORGFX::CSceneElement& element ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool CanUndo( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool CanRedo( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetUndoText( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetRedoText( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Undo( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Redo( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, UInt64 > TElementMap;
    class CPlace
    {
        public:

        Float64 GetX( void ) const { return m_x; }
        void SetX( Float64 value ) { m_x = value; }

        Float64 GetY( void ) const { return m_y; }
        void SetY( Float64 value ) { m_y = value; }

        private:

        Float64 m_x;
        Float64 m_y;
    };
    typedef GUCEF::map< CORE::CString, CPlace > TPlaceMap;

    CPackFlowDiagram( const CPackFlowDiagram& src );              /**< not implemented */
    CPackFlowDiagram& operator=( const CPackFlowDiagram& src );   /**< not implemented */

    bool Rebuild( const CORE::CDataNode& flow, const CORE::CString& variant );
    void AddBranches( const CORE::CDataNode& flow );
    UInt64 GetElementId( const CORE::CString& key );

    CPackProjectSession* m_session;
    VECTORGFX::CSceneDocument m_document;
    VECTORGFX::CBoardContext m_context;
    VECTORGFX::CBoardController* m_board;
    CORE::CString m_itemId;
    CORE::CString m_shown;          /**< the hash of what is on the board */
    TElementMap m_elements;         /**< of this item by "node:<id>", "note:<id>" and so on, so that an element keeps its id */
    TPlaceMap m_arranged;           /**< where the arrangement put the nodes */
    CORE::CString::StringMap m_buildStates;
    UInt32 m_nextNote;
    bool m_isBuilding;
    bool m_changed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKFLOWDIAGRAM_H ? */
