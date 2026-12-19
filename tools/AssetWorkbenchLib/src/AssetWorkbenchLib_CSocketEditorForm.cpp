/*
 *  AssetWorkbenchLib: the sockets of a model (.sockets.json) as a form, with gizmos on the stage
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

#include <stdio.h>
#include <math.h>

#include <Ogre.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_MATH_CTEULERANGLES_H
#include "gucefMATH_CTEulerAngles.h"
#define GUCEF_MATH_CTEULERANGLES_H
#endif /* GUCEF_MATH_CTEULERANGLES_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#include "gucefANIMATION.h"

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#include "AssetWorkbenchLib_CSocketEditorForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CSocketEditorForm::NoneText = "(none)";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUI::CPropertyRowDescriptor TDescriptor;
typedef GUI::CPropertyInspectorForm::TDescriptorMap TDescriptorMap;

const char* const ButtonNames[] = { "Add", "Remove", "Humanoid", "Save" };
const UInt32 ButtonCount = 4;
const char* const SocketsExtension = ".sockets.json";
const Float32 RadiansToDegrees = 57.29578f;
const Float32 DegreesToRadians = 0.017453292f;

const UInt32 ColourX = 0xFF3C3CFF;
const UInt32 ColourY = 0x3CFF3CFF;
const UInt32 ColourZ = 0x3C8CFFFF;
const UInt32 ColourBall = 0xE6E6E6FF;
const UInt32 ColourSelected = 0xFFDC3CFF;
const UInt8 GizmoLayer = 1;

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const char* name, const char* text, const char* position, const char* size, const CORE::CString& tooltip )
{
    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
    return button;
}

CORE::CString
FloatText( Float32 value )
{
    char buffer[ 40 ];
    snprintf( buffer, sizeof( buffer ), "%.6g", (double) value );
    return buffer;
}

bool
ReadNumbers( const CORE::CString& text, Float32* values, UInt32 count, CORE::CString& problem )
{
    const CORE::CString::StringVector parts = text.ReplaceChar( ',', ' ' ).ParseElements( ' ', false );
    if ( parts.size() != count )
    {
        problem = "\"" + text + "\" needs " + CORE::UInt32ToString( count ) + " numbers separated by commas";
        return false;
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        Float64 number = 0.0;
        if ( !GUI::CPropertyRowDescriptor::TextToNumber( parts[ i ], number ) )
        {
            problem = "\"" + parts[ i ] + "\" is not a number";
            return false;
        }
        values[ i ] = (Float32) number;
    }
    return true;
}

CORE::CString
VectorText( Float32 x, Float32 y, Float32 z )
{
    return FloatText( x ) + ", " + FloatText( y ) + ", " + FloatText( z );
}

CORE::CString
UniqueName( const ANIMATION::CSocketSet& set, const CORE::CString& base )
{
    CORE::CString name = base;
    for ( UInt32 n=2; GUCEF_NULL != set.FindSocket( name ) && n<10000; ++n )
        name = base + CORE::UInt32ToString( n );
    return name;
}

GEOMETRY::CDebugDrawList::TPoint
ToPoint( const MATH::CTVector3D< Float32 >& v )
{
    return GEOMETRY::CDebugDrawList::TPoint( v.x, v.y, v.z );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSocketEditorForm::CSocketEditorForm( CWorkbenchShell& shell )
    : GUI::CFormEx()
    , m_shell( shell )
    , m_inspector( GUCEF_NULL )
    , m_set()
    , m_modelPath()
    , m_modelEntity( GUCEF_NULL )
    , m_problems()
    , m_list()
    , m_renderer()
    , m_signature()
    , m_selected( -1 )
    , m_modified( false )
    , m_updating( false )
    , m_gizmos( false )
{GUCEF_TRACE;

    ANIMATION::CSocketSet::CreateHumanoidDefaults( m_set );
}

/*-------------------------------------------------------------------------*/

CSocketEditorForm::~CSocketEditorForm()
{GUCEF_TRACE;

    ReleaseGizmos();
    GUCEF_DELETE m_inspector;
    m_inspector = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSocketEditorForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CSocketEditorForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Quaternion
CSocketEditorForm::EulerDegreesToQuaternion( Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    const MATH::CTEulerAngles< Float32 > euler( MATH::CTRadian< Float32 >( x * DegreesToRadians ), MATH::CTRadian< Float32 >( y * DegreesToRadians ),
                                                MATH::CTRadian< Float32 >( z * DegreesToRadians ), MATH::EULERORDER_XYZ, MATH::EULERFRAME_EXTRINSIC );
    return euler.ToQuaternion();
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::QuaternionToEulerDegrees( const MATH::TFloat32Quaternion& rotation, Float32& x, Float32& y, Float32& z )
{GUCEF_TRACE;

    const MATH::CTEulerAngles< Float32 > euler = MATH::CTEulerAngles< Float32 >::FromQuaternion( rotation.Normalized(), MATH::EULERORDER_XYZ, MATH::EULERFRAME_EXTRINSIC );
    x = euler.first.GetValue() * RadiansToDegrees;
    y = euler.second.GetValue() * RadiansToDegrees;
    z = euler.third.GetValue() * RadiansToDegrees;
    // no "-0" in the fields
    x = fabsf( x ) < 1.0e-4f ? 0.0f : x;
    y = fabsf( y ) < 1.0e-4f ? 0.0f : y;
    z = fabsf( z ) < 1.0e-4f ? 0.0f : z;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "SocketEditor", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,4", "1,-16 0,22" );
    Set( title, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* sockets = GUI::CFormLayout::AddWidgetNode( *root, "Listbox", "Sockets", "0,8 0,28", "1,-16 0,110" );
    Set( sockets, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( sockets, GUI::EWidgetProperty_Tooltip, "The sockets of the model: where effects attach. Select one to edit it; a marker shows it in the 3D view" );
    AddButton( *root, "Add", "Add", "0,8 0,144", "0.25,-8 0,28", "Adds a socket on the model origin; give it a bone or a role below" );
    AddButton( *root, "Remove", "Remove", "0.25,2 0,144", "0.25,-4 0,28", "Removes the selected socket" );
    AddButton( *root, "Humanoid", "Humanoid", "0.5,2 0,144", "0.25,-4 0,28", "Replaces the sockets with the humanoid defaults: hands, head, overhead, chest, root and feet" );
    AddButton( *root, "Save", "Save", "0.75,2 0,144", "0.25,-10 0,28", "Writes the sockets as <model>.sockets.json next to the model" );
    GUI::CFormLayout::AddWidgetNode( *root, "Panel", "Properties", "0,0 0,178", "1,0 1,-84" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,8 1,-80", "1,-16 0,76" );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    if ( !LoadLayout( layout ) )
        return false;
    Sync();
    return GUCEF_NULL != m_inspector;
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CSocketEditorForm::OnButtonActivated );
    for ( UInt32 i=0; i<ButtonCount; ++i )
    {
        GUI::CWidget* widget = GetWidget( ButtonNames[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CListbox* list = GetWidgetAs< GUI::CListbox >( "Sockets" );
    if ( GUCEF_NULL != list )
    {
        TEventCallback selectCallback( this, &CSocketEditorForm::OnSocketSelected );
        SubscribeTo( list, GUI::CListbox::SelectionChangedEvent, selectCallback );
    }
    GUI::CWidget* host = GetWidget( "Properties" );
    if ( GUCEF_NULL != host && GUCEF_NULL == m_inspector )
    {
        m_inspector = GUCEF_NEW GUI::CPropertyInspectorForm( GetContext() );
        if ( !m_inspector->Build( host ) )
        {
            GUCEF_DELETE m_inspector;
            m_inspector = GUCEF_NULL;
        }
        else
        {
            const char* const unused[] = { "Apply", "Revert" };
            for ( UInt32 u=0; u<2; ++u )
            {
                GUI::CWidget* widget = m_inspector->GetWidget( unused[ u ] );
                if ( GUCEF_NULL != widget )
                    widget->SetBoolProperty( GUI::EWidgetProperty_Visible, false );
            }
            TEventCallback changed( this, &CSocketEditorForm::OnPropertyChanged );
            SubscribeTo( m_inspector, GUI::CPropertyInspectorForm::PropertyChangedEvent, changed );
        }
    }
}

/*-------------------------------------------------------------------------*/

GUI::CPropertyInspectorForm*
CSocketEditorForm::GetInspector( void ) const
{GUCEF_TRACE;

    return m_inspector;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CSocketSet&
CSocketEditorForm::GetSocketSet( void ) const
{GUCEF_TRACE;

    return m_set;
}

/*-------------------------------------------------------------------------*/

bool CSocketEditorForm::IsModified( void ) const { return m_modified; }
UInt32 CSocketEditorForm::GetSocketCount( void ) const { return (UInt32) m_set.sockets.size(); }
Int32 CSocketEditorForm::GetSelected( void ) const { return m_selected; }
bool CSocketEditorForm::AreGizmosVisible( void ) const { return m_gizmos; }
const GEOMETRY::CDebugDrawList& CSocketEditorForm::GetGizmoList( void ) const { return m_list; }
CORE::CString CSocketEditorForm::GetProblems( void ) const { return m_problems; }

/*-------------------------------------------------------------------------*/

CORE::CString
CSocketEditorForm::GetSocketsPath( void ) const
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || m_shell.GetShownPath().IsNULLOrEmpty() )
        return CORE::CString::Empty;
    const CORE::CString path = CAssetMounter::NormalizePath( m_shell.GetShownPath() );
    const Int32 slash = path.HasChar( '/', true );
    const Int32 dot = path.HasChar( '.', true );
    const CORE::CString stem = dot > slash && dot > 0 ? path.SubstrFromRange( 0, (UInt32) dot ) : path;
    return stem + SocketsExtension;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::LoadForShownModel( void )
{GUCEF_TRACE;

    const CORE::CString path = GetSocketsPath();
    if ( path.IsNULLOrEmpty() )
        return false;
    m_modelPath = m_shell.GetShownPath();
    m_modelEntity = m_shell.GetModelView().GetEntity();

    ANIMATION::CSocketSet loaded;
    CORE::CDynamicBuffer buffer;
    bool fromFile = false;
    if ( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( buffer, path, "rb" ) )
    {
        CORE::CDynamicBufferAccess access( buffer );
        const ANIMATION::CAnimationJsonCodec codec;
        fromFile = codec.ReadSocketSet( access, loaded );
        if ( !fromFile )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSocketEditorForm: " << path << " is not a socket set" );
        }
    }
    if ( !fromFile )
        ANIMATION::CSocketSet::CreateHumanoidDefaults( loaded );
    m_set = loaded;
    m_selected = m_set.sockets.empty() ? -1 : 0;
    m_modified = false;
    m_shell.GetModelView().GetAnimator().SetSocketSet( m_set );
    Resolve();
    ShowSockets();
    ShowProperties();
    SetStatus( fromFile ? "Read " + path : CORE::CString( "The humanoid defaults: there is no " ) + path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::Sync( void )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || m_shell.GetShownPath().IsNULLOrEmpty() )
        return false;
    if ( m_modelPath == m_shell.GetShownPath() && m_modelEntity == static_cast< const void* >( m_shell.GetModelView().GetEntity() ) )
        return false;
    // the entity is not there while the model loads: wait for it
    if ( GUCEF_NULL == m_shell.GetModelView().GetEntity() )
        return false;
    return LoadForShownModel();
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSocketEditorForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CSocketEditorForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::Resolve( void )
{GUCEF_TRACE;

    CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    m_problems.Clear();
    if ( animator.GetSkeleton().IsNULL() )
        m_problems = "No model with a skeleton is shown: the sockets cannot be bound to bones";
    else
    {
        ANIMATION::CSocketSet::TResolvedSocketVector resolved;
        CORE::CString problems;
        if ( !m_set.Resolve( *animator.GetSkeleton(), animator.GetMapping().GetPointerAlways(), animator.GetSocketAttacher().GetBoundingRadius(), resolved, &problems ) )
            m_problems = problems.IsNULLOrEmpty() ? CORE::CString( "Some sockets cannot be bound to the skeleton" ) : problems;
    }
    ShowHeader();
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::ShowHeader( void )
{GUCEF_TRACE;

    GUI::CWidget* title = GetWidget( "Title" );
    if ( GUCEF_NULL != title )
    {
        const CORE::CString path = GetSocketsPath();
        title->SetProperty( GUI::EWidgetProperty_Text, path.IsNULLOrEmpty() ? CORE::CString( "No model shown" ) : "Sockets of the model" + ( m_modified ? CORE::CString( " *" ) : CORE::CString::Empty ) );
        title->SetProperty( GUI::EWidgetProperty_Tooltip, path.IsNULLOrEmpty() ? CORE::CString::Empty : "Save writes " + path );
    }
    GUI::CWidget* save = GetWidget( "Save" );
    if ( GUCEF_NULL != save )
        save->SetEnabled( !GetSocketsPath().IsNULLOrEmpty() );
    GUI::CWidget* remove = GetWidget( "Remove" );
    if ( GUCEF_NULL != remove )
        remove->SetEnabled( m_selected >= 0 );
    if ( !m_problems.IsNULLOrEmpty() )
        SetStatus( m_problems );
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::ShowSockets( void )
{GUCEF_TRACE;

    GUI::CListbox* list = GetWidgetAs< GUI::CListbox >( "Sockets" );
    if ( GUCEF_NULL == list )
        return;
    CORE::CString::StringVector lines;
    for ( size_t i=0; i<m_set.sockets.size(); ++i )
    {
        const ANIMATION::CSocketSet::SSocket& socket = m_set.sockets[ i ];
        lines.push_back( socket.name + ( !socket.bone.IsNULLOrEmpty() ? "  (bone " + socket.bone + ")" : !socket.role.IsNULLOrEmpty() ? "  (role " + socket.role + ")" : CORE::CString( "  (origin)" ) ) );
    }
    m_updating = true;
    list->SetItems( lines );
    list->SetSelectedIndex( m_selected );
    m_updating = false;
    ShowHeader();
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CSocketEditorForm::GetBoneNames( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    const ANIMATION::TSkeletonDefinitionPtr& skeleton = m_shell.GetModelView().GetAnimator().GetSkeleton();
    if ( !skeleton.IsNULL() )
        for ( UInt32 b=0; b<skeleton->GetBoneCount(); ++b )
            names.push_back( skeleton->GetBone( b ).name );
    return names;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CSocketEditorForm::GetRoleNames( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    ANIMATION::TRigProfilePtr profile;
    const ANIMATION::CRigProfileRegistry& registry = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    if ( registry.TryGetProfile( m_set.profileId.IsNULLOrEmpty() ? CORE::CString( "humanoid" ) : m_set.profileId, profile ) && !profile.IsNULL() )
        for ( UInt32 r=0; r<profile->GetRoleCount(); ++r )
            names.push_back( profile->GetRole( r ).id );
    return names;
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::ShowProperties( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_inspector )
        return;
    CORE::CDataNode data;
    TDescriptorMap descriptors;
    if ( m_selected >= 0 && m_selected < (Int32) m_set.sockets.size() )
    {
        const ANIMATION::CSocketSet::SSocket& socket = m_set.sockets[ (size_t) m_selected ];
        CORE::CString::StringVector bones = GetBoneNames();
        CORE::CString::StringVector roles = GetRoleNames();
        if ( !socket.bone.IsNULLOrEmpty() && bones.end() == std::find( bones.begin(), bones.end(), socket.bone ) )
            bones.push_back( socket.bone );
        if ( !socket.role.IsNULLOrEmpty() && roles.end() == std::find( roles.begin(), roles.end(), socket.role ) )
            roles.push_back( socket.role );
        bones.insert( bones.begin(), NoneText );
        roles.insert( roles.begin(), NoneText );
        data.SetAttribute( CORE::CString( "name" ), socket.name );
        descriptors[ "@name" ] = TDescriptor::Text().WithTooltip( "Unique within the set; effect layers attach to it by this name" );
        data.SetAttribute( CORE::CString( "bone" ), socket.bone.IsNULLOrEmpty() ? CORE::CString( NoneText ) : socket.bone );
        descriptors[ "@bone" ] = TDescriptor::Choice( bones ).WithTooltip( "The bone the socket hangs on; at most one of bone and role" );
        data.SetAttribute( CORE::CString( "role" ), socket.role.IsNULLOrEmpty() ? CORE::CString( NoneText ) : socket.role );
        descriptors[ "@role" ] = TDescriptor::Choice( roles ).WithTooltip( "The role of the rig profile the socket hangs on, so one set serves every rig mapped to the profile" );
        data.SetAttribute( CORE::CString( "position" ), VectorText( socket.offset.position.x, socket.offset.position.y, socket.offset.position.z ) );
        descriptors[ "@position" ] = TDescriptor::Vector( 3 ).WithTooltip( "The offset x, y, z in the space of the bone, or of the model for a socket on the origin" );
        Float32 x, y, z;
        QuaternionToEulerDegrees( socket.offset.rotation, x, y, z );
        data.SetAttribute( CORE::CString( "rotation" ), VectorText( x, y, z ) );
        descriptors[ "@rotation" ] = TDescriptor::Vector( 3 ).WithTooltip( "The offset rotation as euler angles x, y, z in degrees" );
        data.SetAttribute( CORE::CString( "scaleByBounds" ), socket.scaleByBounds ? CORE::CString( "true" ) : CORE::CString( "false" ) );
        descriptors[ "@scaleByBounds" ] = TDescriptor::Boolean().WithTooltip( "The offset position is in units of the bounding radius of the model" );
    }
    m_updating = true;
    m_inspector->ClearDescriptors();
    m_inspector->SetDescriptors( descriptors );
    m_inspector->SetDataCopy( data );
    m_updating = false;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::SelectSocket( Int32 index )
{GUCEF_TRACE;

    if ( index < -1 || index >= (Int32) m_set.sockets.size() )
        return false;
    if ( index == m_selected )
        return true;
    m_selected = index;
    ShowSockets();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::Commit( const ANIMATION::CSocketSet& edited, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !edited.Validate( problem ) )
        return false;
    m_set = edited;
    m_modified = true;
    m_shell.GetModelView().GetAnimator().SetSocketSet( m_set );
    Resolve();
    m_shell.GetStage().MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::AddSocket( const CORE::CString& name, const CORE::CString& bone, CORE::CString& problem )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || GUCEF_NULL != m_set.FindSocket( name ) )
    {
        problem = name.IsNULLOrEmpty() ? CORE::CString( "a socket needs a name" ) : "there is a socket \"" + name + "\" already";
        SetStatus( problem );
        return false;
    }
    if ( !bone.IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector bones = GetBoneNames();
        if ( bones.end() == std::find( bones.begin(), bones.end(), bone ) )
        {
            problem = "the skeleton has no bone \"" + bone + "\"";
            SetStatus( problem );
            return false;
        }
    }
    ANIMATION::CSocketSet edited = m_set;
    ANIMATION::CSocketSet::SSocket socket;
    socket.name = name;
    socket.bone = bone;
    edited.SetSocket( socket );
    if ( !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    m_selected = (Int32) m_set.sockets.size() - 1;
    for ( size_t i=0; i<m_set.sockets.size(); ++i )
        if ( m_set.sockets[ i ].name == name )
            m_selected = (Int32) i;
    ShowSockets();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::RemoveSocket( UInt32 index, CORE::CString& problem )
{GUCEF_TRACE;

    if ( index >= m_set.sockets.size() )
    {
        problem = "there is no such socket";
        return false;
    }
    ANIMATION::CSocketSet edited = m_set;
    edited.RemoveSocket( m_set.sockets[ index ].name );
    if ( !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    if ( m_selected >= (Int32) m_set.sockets.size() )
        m_selected = (Int32) m_set.sockets.size() - 1;
    ShowSockets();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::ApplyProperty( const CORE::CString& path, const CORE::CString& value, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_selected < 0 || m_selected >= (Int32) m_set.sockets.size() )
    {
        problem = "no socket is selected";
        return false;
    }
    ANIMATION::CSocketSet edited = m_set;
    ANIMATION::CSocketSet::SSocket& socket = edited.sockets[ (size_t) m_selected ];
    const CORE::CString text = value.Trim( true ).Trim( false );
    bool reshow = false;
    bool relist = false;
    if ( "@name" == path )
    {
        socket.name = text;
        relist = true;
    }
    else
    if ( "@bone" == path || "@role" == path )
    {
        const bool isBone = "@bone" == path;
        const CORE::CString chosen = NoneText == text ? CORE::CString::Empty : text;
        if ( isBone && !chosen.IsNULLOrEmpty() )
        {
            const CORE::CString::StringVector bones = GetBoneNames();
            if ( !bones.empty() && bones.end() == std::find( bones.begin(), bones.end(), chosen ) )
            {
                problem = "the skeleton has no bone \"" + chosen + "\"";
                SetStatus( problem );
                return false;
            }
        }
        // one of the two
        if ( isBone )
        {
            socket.bone = chosen;
            if ( !chosen.IsNULLOrEmpty() )
                socket.role.Clear();
        }
        else
        {
            socket.role = chosen;
            if ( !chosen.IsNULLOrEmpty() )
                socket.bone.Clear();
        }
        reshow = true;
        relist = true;
    }
    else
    if ( "@position" == path )
    {
        Float32 v[ 3 ];
        if ( !ReadNumbers( text, v, 3, problem ) )
        {
            SetStatus( problem );
            return false;
        }
        socket.offset.position = MATH::TFloat32Vector3D( v[ 0 ], v[ 1 ], v[ 2 ] );
    }
    else
    if ( "@rotation" == path )
    {
        Float32 v[ 3 ];
        if ( !ReadNumbers( text, v, 3, problem ) )
        {
            SetStatus( problem );
            return false;
        }
        socket.offset.rotation = EulerDegreesToQuaternion( v[ 0 ], v[ 1 ], v[ 2 ] );
    }
    else
    if ( "@scaleByBounds" == path )
    {
        const CORE::CString t = text.Lowercase();
        if ( "true" != t && "false" != t && "1" != t && "0" != t )
        {
            problem = "\"" + value + "\" is not true or false";
            SetStatus( problem );
            return false;
        }
        socket.scaleByBounds = "true" == t || "1" == t;
    }
    else
    {
        problem = "\"" + path + "\" is not a field of a socket";
        return false;
    }
    if ( !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    SetStatus( m_problems );
    if ( relist )
        ShowSockets();
    if ( reshow )
        ShowProperties();
    else
    if ( GUCEF_NULL != m_inspector && m_inspector->GetValue( path ) != value )
    {
        m_updating = true;
        m_inspector->SetValue( path, value );
        m_updating = false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::UseHumanoidDefaults( void )
{GUCEF_TRACE;

    ANIMATION::CSocketSet defaults;
    ANIMATION::CSocketSet::CreateHumanoidDefaults( defaults );
    CORE::CString problem;
    if ( !Commit( defaults, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    m_selected = m_set.sockets.empty() ? -1 : 0;
    ShowSockets();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::Save( CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString path = GetSocketsPath();
    if ( path.IsNULLOrEmpty() )
    {
        problem = "no model is shown: the sockets have no place to be written";
        SetStatus( problem );
        return false;
    }
    if ( !m_set.Validate( problem ) )
    {
        SetStatus( problem );
        return false;
    }
    CORE::CDynamicBuffer buffer( 4096, true );
    CORE::CDynamicBufferAccess access( buffer );
    const ANIMATION::CAnimationJsonCodec codec;
    if ( !codec.WriteSocketSet( m_set, access ) )
    {
        problem = "the sockets cannot be written as JSON";
        SetStatus( problem );
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFile( path, buffer, 0, true ) )
    {
        problem = "the file " + path + " cannot be written";
        SetStatus( problem );
        return false;
    }
    m_modified = false;
    ShowHeader();
    SetStatus( "Saved " + path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketEditorForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( "Add" == button )
        return AddSocket( UniqueName( m_set, "socket" ), CORE::CString::Empty, problem );
    if ( "Remove" == button )
        return m_selected >= 0 && RemoveSocket( (UInt32) m_selected, problem );
    if ( "Humanoid" == button )
        return UseHumanoidDefaults();
    if ( "Save" == button )
        return Save( problem );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ButtonCount; ++i )
        if ( notifier == GetWidget( ButtonNames[ i ] ) )
        {
            Press( ButtonNames[ i ] );
            return;
        }
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::OnSocketSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updating )
        return;
    GUI::CListbox* list = GetWidgetAs< GUI::CListbox >( "Sockets" );
    if ( GUCEF_NULL != list )
        SelectSocket( list->GetSelectedIndex() );
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updating || GUCEF_NULL == m_inspector )
        return;
    const GUI::CPropertyInspectorForm::TPropertyChangedEventData* change = static_cast< const GUI::CPropertyInspectorForm::TPropertyChangedEventData* >( eventData );
    if ( GUCEF_NULL == change )
        return;
    const GUI::CPropertyInspectorForm::TPropertyChange& data = change->GetData();
    CORE::CString problem;
    if ( ApplyProperty( data.path, data.newValue, problem ) )
        return;
    m_updating = true;
    m_inspector->SetValue( data.path, data.oldValue );
    m_updating = false;
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::SetGizmosVisible( bool visible )
{GUCEF_TRACE;

    if ( visible == m_gizmos )
        return;
    m_gizmos = visible;
    if ( visible )
        DrawGizmos();
    else
    {
        ReleaseGizmos();
        m_shell.GetStage().MarkDirty();
    }
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::ReleaseGizmos( void )
{GUCEF_TRACE;

    m_list.Clear();
    m_signature.clear();
    if ( m_renderer.IsInitialized() )
        m_renderer.Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::Update( void )
{GUCEF_TRACE;

    Sync();
    if ( m_gizmos )
        DrawGizmos();
}

/*-------------------------------------------------------------------------*/

void
CSocketEditorForm::DrawGizmos( void )
{GUCEF_TRACE;

    const ANIMPLUGINOGRE::COgreSocketAttacher& attacher = m_shell.GetModelView().GetAnimator().GetSocketAttacher();
    const ANIMATION::CSocketSet::TResolvedSocketVector& resolved = attacher.GetResolvedSockets();
    const UInt32 count = attacher.GetSocketCount();
    const Float32 radius = attacher.GetBoundingRadius() > 0.0f ? attacher.GetBoundingRadius() : 1.0f;
    const Float32 length = radius * 0.1f;

    GUCEF::vector< Float32 > signature;
    GUCEF::vector< MATH::CTVector3D< Float32 > > positions;
    GUCEF::vector< MATH::CTQuaternion< Float32 > > orientations;
    GUCEF::vector< bool > selected;
    for ( UInt32 i=0; i<count && i<(UInt32) resolved.size(); ++i )
    {
        Ogre::Vector3 ogrePosition;
        Ogre::Quaternion ogreOrientation;
        if ( !attacher.GetSocketWorldTransform( i, ogrePosition, ogreOrientation ) )
            continue;
        const MATH::CTVector3D< Float32 > position( ogrePosition.x, ogrePosition.y, ogrePosition.z );
        const MATH::CTQuaternion< Float32 > orientation = MATH::CTQuaternion< Float32 >::FromWXYZ( ogreOrientation.w, ogreOrientation.x, ogreOrientation.y, ogreOrientation.z );
        positions.push_back( position );
        orientations.push_back( orientation );
        const bool isSelected = m_selected >= 0 && m_selected < (Int32) m_set.sockets.size() && resolved[ i ].name == m_set.sockets[ (size_t) m_selected ].name;
        selected.push_back( isSelected );
        signature.push_back( position.x ); signature.push_back( position.y ); signature.push_back( position.z );
        signature.push_back( orientation.w ); signature.push_back( orientation.x ); signature.push_back( orientation.y ); signature.push_back( orientation.z );
        signature.push_back( isSelected ? 1.0f : 0.0f );
    }
    signature.push_back( length );
    if ( signature == m_signature && m_renderer.IsInitialized() )
        return;
    m_signature = signature;

    if ( !m_renderer.IsInitialized() && !m_renderer.Initialize( m_shell.GetStage().GetSceneManager() ) )
        return;
    m_renderer.SetLayerXRayAlpha( GizmoLayer, 1.0f );
    m_list.Clear();
    const UInt8 flags = (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY;
    for ( size_t i=0; i<positions.size(); ++i )
    {
        const MATH::CTVector3D< Float32 >& p = positions[ i ];
        const MATH::CTQuaternion< Float32 >& q = orientations[ i ];
        m_list.AddSegment( ToPoint( p ), ToPoint( p + q * MATH::CTVector3D< Float32 >( length, 0.0f, 0.0f ) ), ColourX, GizmoLayer, flags );
        m_list.AddSegment( ToPoint( p ), ToPoint( p + q * MATH::CTVector3D< Float32 >( 0.0f, length, 0.0f ) ), ColourY, GizmoLayer, flags );
        m_list.AddSegment( ToPoint( p ), ToPoint( p + q * MATH::CTVector3D< Float32 >( 0.0f, 0.0f, length ) ), ColourZ, GizmoLayer, flags );
        m_list.AddSphere( ToPoint( p ), selected[ i ] ? length * 0.3f : length * 0.12f, selected[ i ] ? ColourSelected : ColourBall, GizmoLayer,
                          (UInt8) ( flags | GEOMETRY::CDebugDrawList::DRAWFLAG_SOLID ) );
    }
    m_renderer.SetVisible( true );
    m_renderer.Render( m_list );
    m_shell.GetStage().MarkDirty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */
