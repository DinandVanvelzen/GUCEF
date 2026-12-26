/*
 *  gucefVECTORGFX: how the size of an element follows from its content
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

#ifndef GUCEF_VECTORGFX_CBOARDSIZERULE_H
#define GUCEF_VECTORGFX_CBOARDSIZERULE_H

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

/** how the size of an element follows from its content */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardSizeRule
{
    public:

    CBoardSizeRule( void );

    Float64 GetMinWidth( void ) const { return m_minWidth; }
    void SetMinWidth( Float64 value ) { m_minWidth = value; }

    Float64 GetMinHeight( void ) const { return m_minHeight; }
    void SetMinHeight( Float64 value ) { m_minHeight = value; }

    /** The text breaks at this width */
    Float64 GetMaxWidth( void ) const { return m_maxWidth; }
    void SetMaxWidth( Float64 value ) { m_maxWidth = value; }

    Float64 GetPadding( void ) const { return m_padding; }
    void SetPadding( Float64 value ) { m_padding = value; }

    /** The size of the letters */
    Float64 GetTitleSize( void ) const { return m_titleSize; }
    void SetTitleSize( Float64 value ) { m_titleSize = value; }

    Float64 GetTextSize( void ) const { return m_textSize; }
    void SetTextSize( Float64 value ) { m_textSize = value; }

    /** Of an attachment */
    Float64 GetRowHeight( void ) const { return m_rowHeight; }
    void SetRowHeight( Float64 value ) { m_rowHeight = value; }

    /** False: the property "size" holds */
    bool IsFromContent( void ) const { return m_fromContent; }
    void SetIsFromContent( bool value ) { m_fromContent = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    Float64 m_minWidth;
    Float64 m_minHeight;
    Float64 m_maxWidth;
    Float64 m_padding;
    Float64 m_titleSize;
    Float64 m_textSize;
    Float64 m_rowHeight;
    bool m_fromContent;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDSIZERULE_H ? */
