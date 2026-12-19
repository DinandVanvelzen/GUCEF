/*
 *  assetpluginUNITY: what the conversion of the UI of one asset shares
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#include "assetpluginUNITY_CUnityUiBuildContext.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityUiBuildContext::CUnityUiBuildContext( CUnityProject& project, const CUnityUiTree& tree )
    : m_project( project )
    , m_tree( tree )
    , m_resources()
    , m_consumed( tree.GetCount(), false )
    , m_rounded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityProject&
CUnityUiBuildContext::GetProject( void )
{GUCEF_TRACE;

    return m_project;
}

/*-------------------------------------------------------------------------*/

const CUnityUiTree&
CUnityUiBuildContext::GetTree( void ) const
{GUCEF_TRACE;

    return m_tree;
}

/*-------------------------------------------------------------------------*/

CUnityUiResources&
CUnityUiBuildContext::GetResources( void )
{GUCEF_TRACE;

    return m_resources;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiBuildContext::IsConsumed( UInt32 node ) const
{GUCEF_TRACE;

    return node < m_consumed.size() && m_consumed[ node ];
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::Consume( UInt32 node )
{GUCEF_TRACE;

    if ( node < m_consumed.size() )
        m_consumed[ node ] = true;
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::ConsumeSubtree( UInt32 node )
{GUCEF_TRACE;

    if ( node >= m_consumed.size() )
        return;
    m_consumed[ node ] = true;
    const CUnityUiNodeInfo& info = m_tree.Get( node );
    for ( size_t c=0; c<info.children.size(); ++c )
        ConsumeSubtree( info.children[ c ] );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::SetProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, const CORE::CString& value ) const
{GUCEF_TRACE;

    if ( value.IsNULLOrEmpty() )
        return;
    GUI::CFormLayout::SetWidgetNodeProperty( widget, property, value );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::SetBoolProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, bool value ) const
{GUCEF_TRACE;

    GUI::CFormLayout::SetWidgetNodeProperty( widget, property, value ? "true" : "false" );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::SetIntProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, Int32 value ) const
{GUCEF_TRACE;

    GUI::CFormLayout::SetWidgetNodeProperty( widget, property, CORE::Int32ToString( value ) );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::SetFloatProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, Float32 value ) const
{GUCEF_TRACE;

    GUI::CFormLayout::SetWidgetNodeProperty( widget, property, CUnityUiNumbers::FormatFloat( value ) );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::SetBindings( CORE::CDataNode& widget, const CORE::CString::StringVector& bindings ) const
{GUCEF_TRACE;

    if ( bindings.empty() )
        return;
    CORE::CString lines;
    for ( size_t b=0; b<bindings.size(); ++b )
        lines += ( b > 0 ? "\n" : "" ) + bindings[ b ];
    GUI::CFormLayout::SetWidgetNodeProperty( widget, GUI::EWidgetProperty_Bindings, lines );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::AddFact( CORE::CDataNode& widget, const CORE::CString& name, const CORE::CString& value ) const
{GUCEF_TRACE;

    CORE::CDataNode* facts = widget.FindChild( "UnityFacts" );
    if ( GUCEF_NULL == facts )
    {
        facts = widget.AddChild( "UnityFacts", GUCEF_DATATYPE_OBJECT );
        facts->SetAttribute( "engine", "unity" );
    }
    facts->SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::Info( UInt32 node, const CORE::CString& message )
{GUCEF_TRACE;

    m_project.Info( m_tree.GetPath( node ), message );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::Approximate( UInt32 node, const CORE::CString& message )
{GUCEF_TRACE;

    m_project.Approximate( m_tree.GetPath( node ), message );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::Skip( UInt32 node, const CORE::CString& message )
{GUCEF_TRACE;

    m_project.Skip( m_tree.GetPath( node ), message );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::Warn( UInt32 node, const CORE::CString& message )
{GUCEF_TRACE;

    m_project.Warn( m_tree.GetPath( node ), message );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::ApproximateLayout( const CORE::CString& message )
{GUCEF_TRACE;

    m_project.Approximate( m_project.Describe( m_project.GetAssetPath() ), message );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiBuildContext::ResolvePackPath( const CORE::CString& guid, CORE::CString& vfsPath )
{GUCEF_TRACE;

    vfsPath = CORE::CString::Empty;
    if ( guid.IsNULLOrEmpty() || !m_project.ResolveGuid( guid, vfsPath ) )
        return CORE::CString::Empty;
    return m_project.Describe( vfsPath );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiBuildContext::NoteRounded( void )
{GUCEF_TRACE;

    m_rounded = true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiBuildContext::HasRounded( void ) const
{GUCEF_TRACE;

    return m_rounded;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
