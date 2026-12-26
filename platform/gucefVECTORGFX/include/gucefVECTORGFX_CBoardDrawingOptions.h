/*
 *  gucefVECTORGFX: how the elements of a board are drawn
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

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#define GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** how the elements of a board are drawn */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardDrawingOptions
{
    public:

    CBoardDrawingOptions( void );

    Float64 GetZoom( void ) const { return m_zoom; }
    void SetZoom( Float64 value ) { m_zoom = value; }

    bool IsSelected( void ) const { return m_selected; }
    void SetIsSelected( bool value ) { m_selected = value; }

    /** Title and state only */
    bool IsSimplified( void ) const { return m_simplified; }
    void SetIsSimplified( bool value ) { m_simplified = value; }

    bool ShowsOrderArrows( void ) const { return m_showOrderArrows; }
    void SetShowsOrderArrows( bool value ) { m_showOrderArrows = value; }

    /** On the path from the selection to its roots */
    bool IsHighlighted( void ) const { return m_highlighted; }
    void SetIsHighlighted( bool value ) { m_highlighted = value; }

    /** An attribute per colour name; names that it does not have get the built in colour */
    const CORE::CDataNode& GetTheme( void ) const { return m_theme; }
    void SetTheme( const CORE::CDataNode& value ) { m_theme = value; }

    /** The colour of a name, or of a text such as "#ff8800" */
    SRgba8 GetColour( const CORE::CString& nameOrColour ) const;

    private:

    Float64 m_zoom;
    bool m_selected;
    bool m_simplified;
    bool m_showOrderArrows;
    bool m_highlighted;
    CORE::CDataNode m_theme;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H ? */
