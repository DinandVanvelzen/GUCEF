/*
 *  gucefVECTORGFX: makes the drawings of the elements of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H
#define GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H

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

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

class CBoardConnectorRoute;
class CBoardController;
class CBoardContext;
class CBoardDrawingOptions;
class CBoardMeasure;

/*-------------------------------------------------------------------------*/

/** Makes the drawing of an element or a connector in the units of the scene. A node and its attachments are one drawing. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardDrawingBuilder
{
    public:

    static TDrawingNoLockPtr BuildElement( const CBoardContext& context, const CBoardMeasure& measure, UInt64 elementId, const CBoardDrawingOptions& options );

    static TDrawingNoLockPtr BuildConnector( const CBoardContext& context, UInt64 connectorId, const CBoardConnectorRoute& route, const CBoardDrawingOptions& options );

    static TDrawingNoLockPtr BuildOrderLabel( const CBoardContext& context, UInt32 number, const CBoardDrawingOptions& options );

    /** The text of a connector on a plate, which stands above the nodes. NULL for one without a text */
    static TDrawingNoLockPtr BuildConnectorLabel( const CBoardContext& context, UInt64 connectorId, const CBoardDrawingOptions& options );

    /** A short text or a symbol on a round plate: a badge, a mark, a live state or the count of a folded node */
    static TDrawingNoLockPtr BuildSymbol( const CBoardContext& context, const CORE::CString& text, const SRgba8& plate, const SRgba8& letters );

    /** What stands above an element or a connector, with its place in pixels of the view */
    class CSymbol
    {
        public:

        CSymbol( void );

        const CORE::CString& GetText( void ) const { return m_text; }
        void SetText( const CORE::CString& value ) { m_text = value; }

        const SRgba8& GetPlate( void ) const { return m_plate; }
        void SetPlate( const SRgba8& value ) { m_plate = value; }

        const SRgba8& GetLetters( void ) const { return m_letters; }
        void SetLetters( const SRgba8& value ) { m_letters = value; }

        /** As wide as the text needs */
        const CSceneRect& GetRect( void ) const { return m_rect; }
        void SetRect( const CSceneRect& value ) { m_rect = value; }

        /** Of the element or the row that a live state is about */
        const CSceneRect& GetOutline( void ) const { return m_outline; }
        void SetOutline( const CSceneRect& value ) { m_outline = value; }

        bool HasOutline( void ) const { return m_hasOutline; }
        void SetHasOutline( bool value ) { m_hasOutline = value; }

        /** 1 for a state that just came, down to 0 */
        Float32 GetActivity( void ) const { return m_activity; }
        void SetActivity( Float32 value ) { m_activity = value; }

        private:

        CORE::CString m_text;
        SRgba8 m_plate;
        SRgba8 m_letters;
        CSceneRect m_rect;
        CSceneRect m_outline;
        bool m_hasOutline;
        Float32 m_activity;
    };
    typedef GUCEF::vector< CSymbol > TSymbolVector;

    /** Marks, problems, live states, fold marks and the numbers of ordered connections, for elements that GetElementsIn() gave */
    static void GetSymbols( const CBoardController& controller, const GUCEF::vector< UInt64 >& ids, const CBoardDrawingOptions& options, UInt64 timeInMs, TSymbolVector& symbols );

    /** From each target of an ordered output to the next, in the scene */
    static void GetOrderArrows( const CBoardController& controller, const GUCEF::vector< UInt64 >& ids, GUCEF::vector< CBoardConnectorRoute >& arrows );

    /** An arrow of GetOrderArrows() */
    static TDrawingNoLockPtr BuildOrderArrow( const CBoardConnectorRoute& arrow, const CBoardDrawingOptions& options );

    /** Whether the letters of the element are too small at the zoom, so that a simplified card is drawn */
    static bool IsSimplifiedAt( const CBoardContext& context, UInt64 elementId, Float64 zoom );

    /** The height of the letters in pixels that can still be read */
    static const Float64 MinLetterSize;

    private:

    CBoardDrawingBuilder( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H ? */
