/*
 *  gucefVECTORGFX: measures the elements of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#define GUCEF_VECTORGFX_CBOARDMEASURE_H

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

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#include "gucefVECTORGFX_ESceneTypes.h"
#define GUCEF_VECTORGFX_ESCENETYPES_H
#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASUREDELEMENT_H
#include "gucefVECTORGFX_CBoardMeasuredElement.h"
#define GUCEF_VECTORGFX_CBOARDMEASUREDELEMENT_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASUREDELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#include "gucefVECTORGFX_STextLayoutResult.h"
#define GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H
#endif /* GUCEF_VECTORGFX_STEXTLAYOUTRESULT_H ? */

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
class CBoardElementType;
class CSceneElement;
class CBoardContext;
class CSceneRect;

/*-------------------------------------------------------------------------*/

typedef GUCEF::map< UInt64, CBoardMeasuredElement > TBoardMeasuredElementMap;
typedef GUCEF::map< UInt64, CVector2D > TBoardOffsetMap;

/**
 *  The size of an element, the places of its ports and the rectangles of its attachments, from its type, its content and
 *  the glyph metrics of the font (CTextLayout), without a window. Results are kept until the content changes.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardMeasure
{
    public:

    CBoardMeasure( void );

    ~CBoardMeasure();

    bool Measure( const CBoardContext& context, UInt64 elementId, CBoardMeasuredElement& measured ) const;

    /** In the scene */
    bool GetBounds( const CBoardContext& context, UInt64 elementId, CSceneRect& bounds ) const;

    bool GetPortPosition( const CBoardContext& context, const CBoardConnectorEnd& end, CVector2D& position, EBoardSide& side ) const;

    /**
     *  While a gesture moves elements they are taken to be this far from their place, with all that is in them. The
     *  document does not change
     */
    void SetPreviewOffsets( const TBoardOffsetMap& offsets );

    const TBoardOffsetMap& GetPreviewOffsets( void ) const;

    /** What is drawn as the title: the title property, or the name of the type */
    static CORE::CString GetTitle( const CBoardContext& context, const CSceneElement& element );

    /** The lines below the title: "name: value", or the value alone for a type with a single one */
    static void GetTextLines( const CBoardContext& context, const CSceneElement& element, CORE::CString::StringVector& lines );

    /** The text in the row of an attachment */
    static CORE::CString GetRowText( const CBoardContext& context, const CSceneElement& attachment );

    /** The text as it is measured and drawn; it breaks at the width. False without a font or a text, with the size that is assumed for it */
    static bool LayoutText( const CBoardContext& context, const CORE::CString& text, Float64 size, Float64 width, STextLayoutResult& layout );

    /** Room for the icon before the title, 0 without one */
    static Float64 GetIconWidth( const CBoardElementType& type );

    /** The element, or the node of an attachment, is measured again */
    void Invalidate( UInt64 elementId );

    void Clear( void );

    private:

    CBoardMeasure( const CBoardMeasure& src );              /**< not implemented */
    CBoardMeasure& operator=( const CBoardMeasure& src );   /**< not implemented */

    bool MeasureElement( const CBoardContext& context, const CSceneElement& element, CBoardMeasuredElement& measured ) const;
    void PlacePorts( const CBoardContext& context, const CSceneElement& element, const CBoardElementType& type, CBoardMeasuredElement& measured ) const;

    mutable TBoardMeasuredElementMap m_measured;
    TBoardOffsetMap m_offsets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */
