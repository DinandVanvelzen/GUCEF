/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefGUI_CGuiTarget.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CGuiTarget::ClampAnchor( Float32 value )
{GUCEF_TRACE;

    if ( value < 0.0f )
        return 0.0f;
    if ( value > 1.0f )
        return 1.0f;
    return value;
}

/*-------------------------------------------------------------------------*/

CGuiTarget::CGuiTarget( void )
    : CORE::CIDataNodeSerializable()
    , m_kind( TARGETKIND_NONE )
    , m_widgetPath()
    , m_scheme()
    , m_key()
    , m_pointX( 0 )
    , m_pointY( 0 )
    , m_anchorX( 0.5f )
    , m_anchorY( 0.5f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiTarget::CGuiTarget( const CGuiTarget& src )
    : CORE::CIDataNodeSerializable( src )
    , m_kind( src.m_kind )
    , m_widgetPath( src.m_widgetPath )
    , m_scheme( src.m_scheme )
    , m_key( src.m_key )
    , m_pointX( src.m_pointX )
    , m_pointY( src.m_pointY )
    , m_anchorX( src.m_anchorX )
    , m_anchorY( src.m_anchorY )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiTarget::~CGuiTarget()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiTarget&
CGuiTarget::operator=( const CGuiTarget& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_kind = src.m_kind;
        m_widgetPath = src.m_widgetPath;
        m_scheme = src.m_scheme;
        m_key = src.m_key;
        m_pointX = src.m_pointX;
        m_pointY = src.m_pointY;
        m_anchorX = src.m_anchorX;
        m_anchorY = src.m_anchorY;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CGuiTarget::operator==( const CGuiTarget& other ) const
{GUCEF_TRACE;

    return m_kind == other.m_kind &&
           m_widgetPath == other.m_widgetPath &&
           m_scheme == other.m_scheme &&
           m_key == other.m_key &&
           m_pointX == other.m_pointX &&
           m_pointY == other.m_pointY &&
           m_anchorX == other.m_anchorX &&
           m_anchorY == other.m_anchorY;
}

/*-------------------------------------------------------------------------*/

bool
CGuiTarget::operator!=( const CGuiTarget& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CGuiTarget
CGuiTarget::FromWidgetPath( const CString& widgetPath ,
                            Float32 anchorX           ,
                            Float32 anchorY           )
{GUCEF_TRACE;

    CGuiTarget target;
    target.m_kind = TARGETKIND_WIDGET_PATH;
    target.m_widgetPath = widgetPath;
    target.m_anchorX = ClampAnchor( anchorX );
    target.m_anchorY = ClampAnchor( anchorY );
    return target;
}

/*-------------------------------------------------------------------------*/

CGuiTarget
CGuiTarget::FromLocatorKey( const CString& locatorKey ,
                            Float32 anchorX           ,
                            Float32 anchorY           )
{GUCEF_TRACE;

    CGuiTarget target;
    target.m_kind = TARGETKIND_LOCATOR_KEY;
    target.SetLocatorKey( locatorKey );
    target.m_anchorX = ClampAnchor( anchorX );
    target.m_anchorY = ClampAnchor( anchorY );
    return target;
}

/*-------------------------------------------------------------------------*/

CGuiTarget
CGuiTarget::FromPoint( Int32 x, Int32 y )
{GUCEF_TRACE;

    CGuiTarget target;
    target.m_kind = TARGETKIND_POINT;
    target.m_pointX = x;
    target.m_pointY = y;
    return target;
}

/*-------------------------------------------------------------------------*/

CString
CGuiTarget::TargetKindToString( TTargetKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case TARGETKIND_WIDGET_PATH: return "WidgetPath";
        case TARGETKIND_LOCATOR_KEY: return "LocatorKey";
        case TARGETKIND_POINT:       return "Point";
        case TARGETKIND_NONE:
        default:                     return "None";
    }
}

/*-------------------------------------------------------------------------*/

CGuiTarget::TTargetKind
CGuiTarget::StringToTargetKind( const CString& text )
{GUCEF_TRACE;

    if ( text == "WidgetPath" )
        return TARGETKIND_WIDGET_PATH;
    if ( text == "LocatorKey" )
        return TARGETKIND_LOCATOR_KEY;
    if ( text == "Point" )
        return TARGETKIND_POINT;
    return TARGETKIND_NONE;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::SetKind( TTargetKind kind )
{GUCEF_TRACE;

    m_kind = kind;
}

/*-------------------------------------------------------------------------*/

CGuiTarget::TTargetKind
CGuiTarget::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::SetWidgetPath( const CString& widgetPath )
{GUCEF_TRACE;

    m_widgetPath = widgetPath;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiTarget::GetWidgetPath( void ) const
{GUCEF_TRACE;

    return m_widgetPath;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::SetScheme( const CString& scheme )
{GUCEF_TRACE;

    m_scheme = scheme;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiTarget::GetScheme( void ) const
{GUCEF_TRACE;

    return m_scheme;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::SetKey( const CString& key )
{GUCEF_TRACE;

    m_key = key;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiTarget::GetKey( void ) const
{GUCEF_TRACE;

    return m_key;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::SetLocatorKey( const CString& locatorKey )
{GUCEF_TRACE;

    Int32 colonPos = locatorKey.HasChar( ':', true );
    if ( colonPos >= 0 )
    {
        m_scheme = locatorKey.SubstrToIndex( (UInt32) colonPos, true );
        m_key = locatorKey.CutChars( (UInt32) colonPos + 1, true, 0 );
    }
    else
    {
        m_scheme.Clear();
        m_key = locatorKey;
    }
}

/*-------------------------------------------------------------------------*/

CString
CGuiTarget::GetLocatorKey( void ) const
{GUCEF_TRACE;

    if ( m_scheme.IsNULLOrEmpty() )
        return m_key;
    return m_scheme + ":" + m_key;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::SetPoint( Int32 x, Int32 y )
{GUCEF_TRACE;

    m_pointX = x;
    m_pointY = y;
}

/*-------------------------------------------------------------------------*/

Int32
CGuiTarget::GetPointX( void ) const
{GUCEF_TRACE;

    return m_pointX;
}

/*-------------------------------------------------------------------------*/

Int32
CGuiTarget::GetPointY( void ) const
{GUCEF_TRACE;

    return m_pointY;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::SetAnchor( Float32 anchorX, Float32 anchorY )
{GUCEF_TRACE;

    m_anchorX = ClampAnchor( anchorX );
    m_anchorY = ClampAnchor( anchorY );
}

/*-------------------------------------------------------------------------*/

Float32
CGuiTarget::GetAnchorX( void ) const
{GUCEF_TRACE;

    return m_anchorX;
}

/*-------------------------------------------------------------------------*/

Float32
CGuiTarget::GetAnchorY( void ) const
{GUCEF_TRACE;

    return m_anchorY;
}

/*-------------------------------------------------------------------------*/

void
CGuiTarget::Clear( void )
{GUCEF_TRACE;

    m_kind = TARGETKIND_NONE;
    m_widgetPath.Clear();
    m_scheme.Clear();
    m_key.Clear();
    m_pointX = 0;
    m_pointY = 0;
    m_anchorX = 0.5f;
    m_anchorY = 0.5f;
}

/*-------------------------------------------------------------------------*/

bool
CGuiTarget::Serialize( CORE::CDataNode& domRootNode                        ,
                       const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    (void) settings;

    domRootNode.SetAttribute( "kind", TargetKindToString( m_kind ) );
    if ( !m_widgetPath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "widgetPath", m_widgetPath );
    if ( !m_scheme.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "scheme", m_scheme );
    if ( !m_key.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "key", m_key );
    domRootNode.SetAttribute( "pointX", m_pointX );
    domRootNode.SetAttribute( "pointY", m_pointY );
    domRootNode.SetAttribute( "anchorX", m_anchorX );
    domRootNode.SetAttribute( "anchorY", m_anchorY );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiTarget::Deserialize( const CORE::CDataNode& domRootNode                  ,
                         const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    (void) settings;

    Clear();
    m_kind = StringToTargetKind( domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( "None", true ) );
    m_widgetPath = domRootNode.GetAttributeValueOrChildValueByName( "widgetPath" ).AsString( CString::Empty, true );
    m_scheme = domRootNode.GetAttributeValueOrChildValueByName( "scheme" ).AsString( CString::Empty, true );
    m_key = domRootNode.GetAttributeValueOrChildValueByName( "key" ).AsString( CString::Empty, true );
    if ( m_scheme.IsNULLOrEmpty() && m_key.IsNULLOrEmpty() )
    {
        CString locatorKey = domRootNode.GetAttributeValueOrChildValueByName( "locatorKey" ).AsString( CString::Empty, true );
        if ( !locatorKey.IsNULLOrEmpty() )
            SetLocatorKey( locatorKey );
    }
    m_pointX = domRootNode.GetAttributeValueOrChildValueByName( "pointX" ).AsInt32( 0, true );
    m_pointY = domRootNode.GetAttributeValueOrChildValueByName( "pointY" ).AsInt32( 0, true );
    m_anchorX = ClampAnchor( domRootNode.GetAttributeValueOrChildValueByName( "anchorX" ).AsFloat32( 0.5f, true ) );
    m_anchorY = ClampAnchor( domRootNode.GetAttributeValueOrChildValueByName( "anchorY" ).AsFloat32( 0.5f, true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGuiTarget::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGuiTarget( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGuiTarget::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUI::CGuiTarget";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
