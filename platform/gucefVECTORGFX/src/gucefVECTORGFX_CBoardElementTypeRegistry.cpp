/*
 *  gucefVECTORGFX: the element types of a board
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEVALUE_H
#include "gucefVECTORGFX_CSceneValue.h"
#define GUCEF_VECTORGFX_CSCENEVALUE_H
#endif /* GUCEF_VECTORGFX_CSCENEVALUE_H ? */

#include "gucefVECTORGFX_CBoardElementTypeRegistry.h"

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

namespace {

CScenePropertyDescriptor
MakeProperty( const CORE::CString& name, const char* displayName, ESceneValueType type, const char* editor, bool changesSize )
{
    CScenePropertyDescriptor descriptor;
    descriptor.SetName( name );
    descriptor.SetDisplayName( displayName );
    descriptor.SetType( type );
    descriptor.SetEditor( editor );
    descriptor.SetChangesSize( changesSize );
    return descriptor;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardElementType
MakeShape( const CORE::CString& id, const char* name, const char* keywords )
{
    CBoardElementType type;
    type.SetId( id );
    type.SetName( name );
    type.SetCategory( "Shapes" );
    type.SetKeywords( CORE::CString( keywords ).ParseElements( ' ', false ) );
    type.SetTitleProperty( CSceneProperties::Text );
    type.GetSizeRule().SetIsFromContent( false );
    type.GetSizeRule().SetMinHeight( 60.0 );
    type.GetProperties().Add( MakeProperty( CSceneProperties::Text, "Text", SCENEVALUETYPE_TEXT, "multiline", true ) );
    type.GetProperties().Add( MakeProperty( CSceneProperties::Fill, "Fill", SCENEVALUETYPE_TEXT, "colour", false ) );
    type.GetProperties().Add( MakeProperty( CSceneProperties::Stroke, "Line", SCENEVALUETYPE_TEXT, "colour", false ) );
    return type;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Whether the text has the word in it, whatever the case of the letters */
bool
HasWord( const CORE::CString& text, const CORE::CString& lowerCaseWord )
{
    return text.Lowercase().HasSubstr( lowerCaseWord ) >= 0;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardElementTypeRegistry::CBoardElementTypeRegistry( void )
    : m_common( GUCEF_NULL )
    , m_types()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardElementTypeRegistry::~CBoardElementTypeRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoardElementTypeRegistry::RegisterBuiltIns( void )
{GUCEF_TRACE;

    Register( MakeShape( CBoardElementType::ShapeRectangle, "Rectangle", "box square" ) );
    Register( MakeShape( CBoardElementType::ShapeRounded, "Rounded rectangle", "box" ) );
    Register( MakeShape( CBoardElementType::ShapeEllipse, "Ellipse", "circle oval" ) );
    Register( MakeShape( CBoardElementType::ShapeDiamond, "Diamond", "decision" ) );

    CBoardElementType note = MakeShape( CBoardElementType::Note, "Note", "sticky comment" );
    note.GetSizeRule().SetMinWidth( 160.0 );
    note.GetSizeRule().SetMinHeight( 100.0 );
    note.GetProperties().Add( MakeProperty( CSceneProperties::TiedTo, "Tied to", SCENEVALUETYPE_TEXT, "element", false ) );
    Register( note );

    CBoardElementType text = MakeShape( CBoardElementType::Text, "Text", "label caption" );
    text.GetSizeRule().SetIsFromContent( true );
    text.GetSizeRule().SetMinWidth( 20.0 );
    text.GetSizeRule().SetMinHeight( 20.0 );
    text.GetSizeRule().SetMaxWidth( 480.0 );
    text.GetSizeRule().SetPadding( 2.0 );
    text.GetSizeRule().SetTitleSize( 16.0 );
    Register( text );

    CBoardElementType frame = MakeShape( CBoardElementType::Frame, "Frame", "area section" );
    frame.SetTitleProperty( CSceneProperties::Name );
    frame.SetProperties( CScenePropertySchema() );
    frame.GetProperties().Add( MakeProperty( CSceneProperties::Name, "Name", SCENEVALUETYPE_TEXT, "", false ) );
    frame.GetProperties().Add( MakeProperty( CSceneProperties::Fill, "Fill", SCENEVALUETYPE_TEXT, "colour", false ) );
    frame.GetSizeRule().SetMinWidth( 240.0 );
    frame.GetSizeRule().SetMinHeight( 160.0 );
    frame.SetIsContainer( true );
    Register( frame );

    CBoardElementType group;
    group.SetId( CBoardElementType::Group );
    group.SetName( "Group" );
    group.SetIsContainer( true );
    group.SetIsHiddenFromPalette( true );
    Register( group );

    CBoardElementType connector;
    connector.SetId( CBoardElementType::Connector );
    connector.SetName( "Connection" );
    connector.SetTitleProperty( CSceneProperties::Text );
    connector.SetIsHiddenFromPalette( true );
    connector.GetProperties().Add( MakeProperty( CSceneProperties::Text, "Label", SCENEVALUETYPE_TEXT, "", false ) );
    CScenePropertyDescriptor style = MakeProperty( CSceneProperties::RouteStyle, "Line", SCENEVALUETYPE_TEXT, "enum", false );
    for ( Int32 i=0; i<BOARDROUTESTYLE_COUNT; ++i )
        style.GetChoices().push_back( BoardRouteStyleToString( (EBoardRouteStyle) i ) );
    style.SetDefaultValue( CSceneValue::FromText( BoardRouteStyleToString( BOARDROUTESTYLE_ELBOW ) ) );
    connector.GetProperties().Add( style );
    Register( connector );

    CBoardElementType layer;
    layer.SetId( CBoardElementType::LayerElement );
    layer.SetName( "Layer" );
    layer.SetIsHiddenFromPalette( true );
    layer.GetProperties().Add( MakeProperty( CSceneProperties::Name, "Name", SCENEVALUETYPE_TEXT, "", false ) );
    layer.GetProperties().Add( MakeProperty( CSceneProperties::Visible, "Visible", SCENEVALUETYPE_BOOLEAN, "", false ) );
    layer.GetProperties().Add( MakeProperty( CSceneProperties::Locked, "Locked", SCENEVALUETYPE_BOOLEAN, "", false ) );
    Register( layer );
}

/*-------------------------------------------------------------------------*/

void
CBoardElementTypeRegistry::SetCommon( const CBoardElementTypeRegistry* common )
{GUCEF_TRACE;

    m_common = common;
}

/*-------------------------------------------------------------------------*/

void
CBoardElementTypeRegistry::Register( const CBoardElementType& type )
{GUCEF_TRACE;

    m_types.push_back( type );
}

/*-------------------------------------------------------------------------*/

const CBoardElementType*
CBoardElementTypeRegistry::Find( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=m_types.size(); i>0; --i )
        if ( m_types[ i-1 ].GetId() == id )
            return &m_types[ i-1 ];
    return GUCEF_NULL != m_common ? m_common->Find( id ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CBoardElementTypeRegistry::Search( const CORE::CString& words, CORE::CString::StringVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    const CORE::CString::StringVector wanted = words.Lowercase().ParseElements( ' ', false );
    GUCEF::set< CORE::CString > seen;
    CORE::CString::StringVector found[ 2 ];
    for ( const CBoardElementTypeRegistry* registry = this; GUCEF_NULL != registry; registry = registry->m_common )
    {
        for ( size_t i=0; i<registry->m_types.size(); ++i )
        {
            // the last registration of an id is the one that counts
            if ( !seen.insert( registry->m_types[ i ].GetId() ).second )
                continue;
            const CBoardElementType& type = *Find( registry->m_types[ i ].GetId() );
            if ( type.IsHiddenFromPalette() )
                continue;
            bool fits = true;
            bool inName = !wanted.empty();
            for ( size_t n=0; fits && n<wanted.size(); ++n )
            {
                const bool nameFits = HasWord( type.GetName(), wanted[ n ] );
                inName = inName && nameFits;
                fits = nameFits || HasWord( type.GetCategory(), wanted[ n ] ) || HasWord( type.GetId(), wanted[ n ] );
                for ( size_t k=0; !fits && k<type.GetKeywords().size(); ++k )
                    fits = HasWord( type.GetKeywords()[ k ], wanted[ n ] );
            }
            if ( fits )
                found[ inName ? 0 : 1 ].push_back( type.GetId() );
        }
    }
    // what fits by its name comes first
    ids = found[ 0 ];
    ids.insert( ids.end(), found[ 1 ].begin(), found[ 1 ].end() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
