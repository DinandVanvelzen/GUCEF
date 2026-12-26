/*
 *  gucefGUI_TestApp: Tests of the diagram canvas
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

#ifndef GUCEFGUI_TESTAPP_GUCEFGUI_TESTDIAGRAMCANVAS_H
#define GUCEFGUI_TESTAPP_GUCEFGUI_TESTDIAGRAMCANVAS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_GUI_CDIAGRAMCANVAS_H
#include "gucefGUI_CDiagramCanvas.h"
#define GUCEF_GUI_CDIAGRAMCANVAS_H
#endif /* GUCEF_GUI_CDIAGRAMCANVAS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A board for the tests of the canvas and the form, with a canvas to look at it and the input of a person. The types are "step" (a node
 *  with an input, an ordered output, and rows of the type "check") and the built in ones
 */
class CDiagramRig
{
    public:

    CDiagramRig( void );
    ~CDiagramRig();

    /** Fills the board: five steps with connections and rows, two shapes, a note, a frame */
    void AddSample( void );

    GUCEF::UInt64 Add( const char* typeId, GUCEF::Float64 x, GUCEF::Float64 y, const char* title );
    GUCEF::UInt64 AddRow( GUCEF::UInt64 nodeId, const char* title );
    GUCEF::UInt64 Connect( GUCEF::UInt64 sourceId, GUCEF::UInt64 targetId, const char* routeStyle = "" );
    bool Set( GUCEF::UInt64 id, const GUCEF::CORE::CString& property, const GUCEF::VECTORGFX::CSceneValue& value );

    /** A canvas as large as the context; false without the plugin for the outlines of the font */
    bool ShowCanvas( GUCEF::GUI::CGUIContext* guiContext );
    void Frames( GUCEF::UInt32 count = 3 );

    /** The pixel in the context at a part of the element: 0.5, 0.5 for its middle */
    void GetPixel( GUCEF::UInt64 id, GUCEF::Float64 partX, GUCEF::Float64 partY, GUCEF::Int32& x, GUCEF::Int32& y ) const;
    bool GetPortPixel( GUCEF::UInt64 id, const char* portId, GUCEF::Int32& x, GUCEF::Int32& y ) const;
    void Click( GUCEF::Int32 x, GUCEF::Int32 y );
    void ClickOn( GUCEF::UInt64 id );
    void Drag( GUCEF::Int32 fromX, GUCEF::Int32 fromY, GUCEF::Int32 toX, GUCEF::Int32 toY, GUCEF::UInt32 modifiers = 0 );
    void Key( GUCEF::INPUT::KeyCode key, GUCEF::UInt32 modifiers = 0 );

    GUCEF::CORE::CString GetText( GUCEF::UInt64 id, const GUCEF::CORE::CString& property ) const;
    /** In the scene, also for an element in a frame */
    bool HasPosition( GUCEF::UInt64 id, GUCEF::Float64 x, GUCEF::Float64 y ) const;
    GUCEF::UInt32 CountOf( const char* typeId ) const;

    GUCEF::VECTORGFX::CSceneDocument document;
    GUCEF::VECTORGFX::CBoardContext context;
    GUCEF::VECTORGFX::CBoardController* board;
    GUCEF::GUI::CGUIContext* gui;
    GUCEF::GUI::CDiagramCanvas* canvas;   /**< of ShowCanvas(), or of the form of the test */
    GUCEF::UInt64 first;                  /**< the steps of the sample: first goes to second and third, second to fourth and fifth */
    GUCEF::UInt64 second;
    GUCEF::UInt64 third;
    GUCEF::UInt64 fourth;
    GUCEF::UInt64 fifth;
    GUCEF::UInt64 row;                    /**< on the second */
    GUCEF::UInt64 toSecond;               /**< the connections from the first */
    GUCEF::UInt64 toThird;

    private:

    CDiagramRig( const CDiagramRig& src );
    CDiagramRig& operator=( const CDiagramRig& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Tests the diagram canvas */
void PerformGuiDiagramCanvasTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEFGUI_TESTAPP_GUCEFGUI_TESTDIAGRAMCANVAS_H ? */
