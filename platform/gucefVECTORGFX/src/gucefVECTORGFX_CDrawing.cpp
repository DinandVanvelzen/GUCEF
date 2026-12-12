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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefVECTORGFX_CDrawing.h"
#include "gucefVECTORGFX_DrawingIo.h"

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

CDrawing::CDrawing( void )
    : CORE::CIDataNodeSerializable() ,
      m_width( 0.0 )                 ,
      m_height( 0.0 )                ,
      m_parameters()                 ,
      m_styles()                     ,
      m_fonts()                      ,
      m_rules()                      ,
      m_nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawing::CDrawing( const CDrawing& src )
    : CORE::CIDataNodeSerializable( src ) ,
      m_width( src.m_width )              ,
      m_height( src.m_height )            ,
      m_parameters( src.m_parameters )    ,
      m_styles( src.m_styles )            ,
      m_fonts( src.m_fonts )              ,
      m_rules( src.m_rules )              ,
      m_nodes()
{GUCEF_TRACE;

    for ( size_t i=0; i<src.m_nodes.size(); ++i )
        m_nodes.push_back( GUCEF_NEW CDrawingNode( *src.m_nodes[ i ] ) );
}

/*-------------------------------------------------------------------------*/

CDrawing::~CDrawing()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

CDrawing&
CDrawing::operator=( const CDrawing& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        Clear();
        m_width = src.m_width;
        m_height = src.m_height;
        m_parameters = src.m_parameters;
        m_styles = src.m_styles;
        m_fonts = src.m_fonts;
        m_rules = src.m_rules;
        for ( size_t i=0; i<src.m_nodes.size(); ++i )
            m_nodes.push_back( GUCEF_NEW CDrawingNode( *src.m_nodes[ i ] ) );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CDrawing::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_nodes.size(); ++i )
        delete m_nodes[ i ];
    m_nodes.clear();
    m_styles.clear();
    m_fonts.clear();
    m_rules.clear();
    m_parameters.Clear();
    m_width = 0.0;
    m_height = 0.0;
}

/*-------------------------------------------------------------------------*/

void
CDrawing::SetSize( Float64 width, Float64 height )
{GUCEF_TRACE;

    m_width = width;
    m_height = height;
}

/*-------------------------------------------------------------------------*/

Float64
CDrawing::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

Float64
CDrawing::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

CDrawingParameters&
CDrawing::GetParameters( void )
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

const CDrawingParameters&
CDrawing::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

CDrawing::TStyleMap&
CDrawing::GetStyles( void )
{GUCEF_TRACE;

    return m_styles;
}

/*-------------------------------------------------------------------------*/

const CDrawing::TStyleMap&
CDrawing::GetStyles( void ) const
{GUCEF_TRACE;

    return m_styles;
}

/*-------------------------------------------------------------------------*/

CDrawing::TFontMap&
CDrawing::GetFonts( void )
{GUCEF_TRACE;

    return m_fonts;
}

/*-------------------------------------------------------------------------*/

const CDrawing::TFontMap&
CDrawing::GetFonts( void ) const
{GUCEF_TRACE;

    return m_fonts;
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< SDrawingParameterRule >&
CDrawing::GetRules( void )
{GUCEF_TRACE;

    return m_rules;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< SDrawingParameterRule >&
CDrawing::GetRules( void ) const
{GUCEF_TRACE;

    return m_rules;
}

/*-------------------------------------------------------------------------*/

void
CDrawing::ResolveParameters( const CDrawingParameters& caller, CDrawingParameters& parameters ) const
{GUCEF_TRACE;

    // what the rules look at: the defaults with the values of the caller
    CDrawingParameters seen( m_parameters );
    seen.Merge( caller );
    parameters = m_parameters;
    for ( size_t i=0; i<m_rules.size(); ++i )
    {
        if ( !m_rules[ i ].when.Evaluate( seen ) )
            continue;

        // a value that holds $name takes the value of that parameter (as the caller sees it), so a rule can pick between the
        // parameters of the drawing, like the colours of a palette, instead of only between literals
        CDrawingParameters view( parameters );
        view.Merge( caller );
        const CDrawingParameters::TParameterMap& set = m_rules[ i ].set.GetMap();
        for ( CDrawingParameters::TParameterMap::const_iterator s = set.begin(); s != set.end(); ++s )
        {
            CORE::CString expanded;
            if ( s->second.HasSubstr( "$" ) >= 0 && CDrawingValue::Expand( s->second, view, expanded ) )
                parameters.Set( s->first, expanded );
            else
                parameters.Set( s->first, s->second );
        }
    }
    parameters.Merge( caller );
}

/*-------------------------------------------------------------------------*/

bool
CDrawing::ResolveNodeStyle( const CDrawingParameters& parameters, const CDrawingNode& node, SDrawingStyleSettings& settings ) const
{GUCEF_TRACE;

    settings = SDrawingStyleSettings();
    if ( node.styleName.Length() > 0 )
    {
        const CDrawingStyle* named = FindStyle( node.styleName );
        if ( GUCEF_NULL == named )
            return false;
        named->Resolve( parameters, settings );
    }
    SDrawingStyleSettings own;
    node.style.Resolve( parameters, own );
    settings.Apply( own );
    return true;
}

/*-------------------------------------------------------------------------*/

const CDrawingStyle*
CDrawing::FindStyle( const CORE::CString& name ) const
{GUCEF_TRACE;

    TStyleMap::const_iterator i = m_styles.find( name );
    return i == m_styles.end() ? GUCEF_NULL : &i->second;
}

/*-------------------------------------------------------------------------*/

CDrawingNode*
CDrawing::AddNode( CDrawingNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL != node )
        m_nodes.push_back( node );
    return node;
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< CDrawingNode* >&
CDrawing::GetNodes( void )
{GUCEF_TRACE;

    return m_nodes;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CDrawingNode* >&
CDrawing::GetNodes( void ) const
{GUCEF_TRACE;

    return m_nodes;
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawing::GetNodeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_nodes.size();
}

/*-------------------------------------------------------------------------*/

const CDrawingNode&
CDrawing::GetNode( UInt32 index ) const
{GUCEF_TRACE;

    return *m_nodes[ index ];
}

/*-------------------------------------------------------------------------*/

CDrawingNode&
CDrawing::GetNode( UInt32 index )
{GUCEF_TRACE;

    return *m_nodes[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CDrawing::operator==( const CDrawing& other ) const
{GUCEF_TRACE;

    if ( m_width != other.m_width || m_height != other.m_height || !( m_parameters == other.m_parameters ) || m_nodes.size() != other.m_nodes.size() || m_styles.size() != other.m_styles.size() || m_fonts != other.m_fonts || !( m_rules == other.m_rules ) )
        return false;
    for ( TStyleMap::const_iterator i = m_styles.begin(), j = other.m_styles.begin(); i != m_styles.end(); ++i, ++j )
    {
        if ( i->first != j->first || !( i->second == j->second ) )
            return false;
    }
    for ( size_t i=0; i<m_nodes.size(); ++i )
    {
        if ( !( *m_nodes[ i ] == *other.m_nodes[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawing::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", CORE::CVariant( CORE::CString( FormatName() ) ) );
    domRootNode.SetAttribute( "version", FormatVersion() );
    domRootNode.SetAttribute( "width", CORE::CVariant( DrawingNumberText( m_width ) ) );
    domRootNode.SetAttribute( "height", CORE::CVariant( DrawingNumberText( m_height ) ) );
    if ( m_parameters.GetCount() > 0 )
    {
        CORE::CDataNode* params = domRootNode.AddChild( "params" );
        if ( GUCEF_NULL == params || !m_parameters.Write( *params ) )
            return false;
    }
    if ( !m_fonts.empty() )
    {
        CORE::CDataNode* fonts = domRootNode.AddChild( "fonts" );
        if ( GUCEF_NULL == fonts )
            return false;
        for ( TFontMap::const_iterator i = m_fonts.begin(); i != m_fonts.end(); ++i )
            fonts->SetAttribute( i->first, CORE::CVariant( i->second ) );
    }
    if ( !m_rules.empty() )
    {
        CORE::CDataNode* rules = domRootNode.AddChild( "rules" );
        if ( GUCEF_NULL == rules )
            return false;
        for ( size_t i=0; i<m_rules.size(); ++i )
        {
            CORE::CDataNode* rule = rules->AddChild( "rule" );
            CORE::CDataNode* when = GUCEF_NULL != rule ? rule->AddChild( "when" ) : GUCEF_NULL;
            CORE::CDataNode* set = GUCEF_NULL != rule ? rule->AddChild( "set" ) : GUCEF_NULL;
            if ( GUCEF_NULL == when || GUCEF_NULL == set || !m_rules[ i ].when.Write( *when ) || !m_rules[ i ].set.Write( *set ) )
                return false;
        }
    }
    if ( !m_styles.empty() )
    {
        CORE::CDataNode* styles = domRootNode.AddChild( "styles" );
        if ( GUCEF_NULL == styles )
            return false;
        for ( TStyleMap::const_iterator i = m_styles.begin(); i != m_styles.end(); ++i )
        {
            CORE::CDataNode* style = styles->AddChild( i->first );
            if ( GUCEF_NULL == style || !i->second.Write( *style ) )
                return false;
        }
    }
    CORE::CDataNode* nodes = domRootNode.AddChild( "nodes" );
    if ( GUCEF_NULL == nodes )
        return false;
    for ( size_t i=0; i<m_nodes.size(); ++i )
    {
        if ( !m_nodes[ i ]->Write( *nodes ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawing::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( DrawingReadText( domRootNode, "format" ) != FormatName() || domRootNode.GetAttributeValue( "version" ).AsUInt32() > FormatVersion() )
        return false;
    CDrawing read;
    if ( !CSvgPathData::ParseNumber( DrawingReadText( domRootNode, "width", "0" ), read.m_width ) || !CSvgPathData::ParseNumber( DrawingReadText( domRootNode, "height", "0" ), read.m_height ) )
        return false;
    const CORE::CDataNode* params = domRootNode.FindChild( "params" );
    if ( GUCEF_NULL != params && !read.m_parameters.Read( *params ) )
        return false;
    const CORE::CDataNode* fonts = domRootNode.FindChild( "fonts" );
    for ( UInt32 i=0; GUCEF_NULL != fonts && i<fonts->GetAttCount(); ++i )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = fonts->GetAttribute( i );
        if ( GUCEF_NULL != attribute )
            read.m_fonts[ attribute->first ] = attribute->second.AsString();
    }
    const CORE::CDataNode* rules = domRootNode.FindChild( "rules" );
    for ( const CORE::CDataNode* rule = GUCEF_NULL != rules ? rules->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != rule; rule = rule->GetNext() )
    {
        SDrawingParameterRule parsed;
        const CORE::CDataNode* when = rule->FindChild( "when" );
        const CORE::CDataNode* set = rule->FindChild( "set" );
        if ( ( GUCEF_NULL != when && !parsed.when.Read( *when ) ) || GUCEF_NULL == set || !parsed.set.Read( *set ) )
            return false;
        read.m_rules.push_back( parsed );
    }
    const CORE::CDataNode* styles = domRootNode.FindChild( "styles" );
    if ( GUCEF_NULL != styles )
    {
        for ( const CORE::CDataNode* style = styles->GetFirstChild(); GUCEF_NULL != style; style = style->GetNext() )
        {
            CDrawingStyle parsed;
            if ( !parsed.Read( *style ) )
                return false;
            read.m_styles[ style->GetName() ] = parsed;
        }
    }
    const CORE::CDataNode* nodes = domRootNode.FindChild( "nodes" );
    if ( GUCEF_NULL != nodes )
    {
        for ( const CORE::CDataNode* node = nodes->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            CDrawingNode* added = GUCEF_NEW CDrawingNode();
            read.m_nodes.push_back( added );
            if ( !added->Read( *node ) )
                return false;
        }
    }
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CDrawing::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CDrawing( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDrawing::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::VECTORGFX::CDrawing";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
