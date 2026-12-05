/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_DRAWINGIO_H
#define GUCEF_VECTORGFX_DRAWINGIO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CSVGPATHDATA_H
#include "gucefVECTORGFX_CSvgPathData.h"
#define GUCEF_VECTORGFX_CSVGPATHDATA_H
#endif /* GUCEF_VECTORGFX_CSVGPATHDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  Small helpers of the drawing classes for reading and writing their DataNode form: attributes hold text, numbers are written
 *  with at most six decimals.
 */

/** The text of an attribute, or 'fallback' when the node does not have it */
inline CORE::CString
DrawingReadText( const CORE::CDataNode& node, const char* name, const CORE::CString& fallback = CORE::CString() )
{
    return node.IsAttribute( name ) ? node.GetAttributeValue( name ).AsString( fallback ) : fallback;
}

/** Writes the text as an attribute, unless it is empty */
inline void
DrawingWriteText( CORE::CDataNode& node, const char* name, const CORE::CString& text )
{
    if ( text.Length() > 0 )
        node.SetAttribute( name, text );
}

inline CORE::CString
DrawingNumberText( Float64 value )
{
    return CSvgPathData::FormatNumber( value, 6 );
}

/** The numbers of an attribute that holds a list of numbers; false when the attribute is there and is not such a list */
inline bool
DrawingReadNumbers( const CORE::CDataNode& node, const char* name, GUCEF::vector< Float64 >& numbers )
{
    numbers.clear();
    if ( !node.IsAttribute( name ) )
        return true;
    return CSvgPathData::ParseNumberList( node.GetAttributeValue( name ).AsString(), numbers );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_DRAWINGIO_H ? */
