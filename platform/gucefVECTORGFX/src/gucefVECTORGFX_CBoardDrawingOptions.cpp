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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#include "gucefVECTORGFX_CBoardDrawingOptions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBoardDrawingOptions::CBoardDrawingOptions( void )
    : m_zoom( 1.0 )
    , m_selected( false )
    , m_simplified( false )
    , m_showOrderArrows( false )
    , m_highlighted( false )
    , m_theme()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SRgba8
CBoardDrawingOptions::GetColour( const CORE::CString& nameOrColour ) const
{GUCEF_TRACE;

    static const char* const builtIn[][ 2 ] =
    {
        { "board"         , "#171a20" } ,
        { "grid"          , "#262b34" } ,
        { "node"          , "#2a303b" } ,
        { "nodeLine"      , "#5d6779" } ,
        { "title"         , "#f2f4f8" } ,
        { "text"          , "#b9c0cc" } ,
        { "row"           , "#394150" } ,
        { "rowText"       , "#dde2ea" } ,
        { "shape"         , "#33455f" } ,
        { "shapeLine"     , "#7394c4" } ,
        { "shapeText"     , "#f2f4f8" } ,
        { "note"          , "#f3d673" } ,
        { "noteLine"      , "#c9ab45" } ,
        { "noteText"      , "#2b2612" } ,
        { "frame"         , "#1f242c" } ,
        { "frameLine"     , "#4a5362" } ,
        { "frameText"     , "#aab3c2" } ,
        { "connector"     , "#8d98ab" } ,
        { "connectorText" , "#d5dbe5" } ,
        { "port"          , "#a9b7cc" } ,
        { "accent"        , "#4c9ffe" } ,
        { "highlight"     , "#f0b45a" } ,
        { "allowed"       , "#58c98b" } ,
        { "orderText"     , "#0b1220" } ,
        { "problemNote"   , "#6fa8dc" } ,
        { "problemWarning", "#f0b45a" } ,
        { "problemError"  , "#f06a6a" } ,
        { "problemText"   , "#1a1206" } ,
        { "state"         , "#8d98ab" }
    };
    SRgba8 colour( 141, 152, 171 );
    if ( CDrawingValue::ParseColour( nameOrColour, colour ) )
        return colour;
    if ( m_theme.IsAttribute( nameOrColour ) && CDrawingValue::ParseColour( m_theme.GetAttributeValue( nameOrColour ).AsString(), colour ) )
        return colour;
    for ( size_t i=0; i<sizeof( builtIn ) / sizeof( builtIn[ 0 ] ); ++i )
        if ( nameOrColour == builtIn[ i ][ 0 ] )
            CDrawingValue::ParseColour( builtIn[ i ][ 1 ], colour );
    return colour;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
