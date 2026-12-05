/*
 *  AssetWorkbenchLib: the rig mapping of a skeleton: the roles of its bones with their confidence, as a form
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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#include "AssetWorkbenchLib_CRigMappingForm.h"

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

const CORE::CEvent CRigMappingForm::MappingChangedEvent = "GUCEF::ASSETWORKBENCH::CRigMappingForm::MappingChangedEvent";
const CORE::CEvent CRigMappingForm::SaveRequestedEvent = "GUCEF::ASSETWORKBENCH::CRigMappingForm::SaveRequestedEvent";
const CORE::CEvent CRigMappingForm::RevertRequestedEvent = "GUCEF::ASSETWORKBENCH::CRigMappingForm::RevertRequestedEvent";
const CORE::CEvent CRigMappingForm::CloseRequestedEvent = "GUCEF::ASSETWORKBENCH::CRigMappingForm::CloseRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const Columns = "Role\nBone\nConfidence\nWhy";
const char* const Profiles[] = { "humanoid", "quadruped", "bird", "serpent", "custom" };
const UInt32 ProfileCount = 5;
const char* const NoBone = "(no bone)";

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
Percent( Float32 confidence )
{
    return CORE::Int32ToString( (Int32) ( confidence * 100.0f + 0.5f ) ) + "%";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRigMappingForm::RegisterEvents( void )
{GUCEF_TRACE;

    MappingChangedEvent.Initialize();
    SaveRequestedEvent.Initialize();
    RevertRequestedEvent.Initialize();
    CloseRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRigMappingForm::CRigMappingForm( void )
    : GUI::CFormEx()
    , m_skeleton()
    , m_proposal()
    , m_mapping()
    , m_rows()
    , m_selected( -1 )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigMappingForm::CRigMappingForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_skeleton()
    , m_proposal()
    , m_mapping()
    , m_rows()
    , m_selected( -1 )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigMappingForm::~CRigMappingForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigMappingForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CRigMappingForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "RigMapping", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,4", "1,-16 0,26" );
    Set( title, GUI::EWidgetProperty_Text, "Rig mapping" );
    Set( title, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( title, GUI::EWidgetProperty_Tooltip, "The roles of the rig profiles the bones play: retargeted clips, masks and procedural motion find the bones by them" );
    CORE::CDataNode* summary = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Summary", "0,8 0,32", "1,-16 0,88" );
    Set( summary, GUI::EWidgetProperty_WordWrap, "true" );
    Set( summary, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( summary, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* grid = GUI::CFormLayout::AddWidgetNode( *root, "GridView", "Roles", "0,8 0,124", "1,-16 1,-270" );
    Set( grid, GUI::EWidgetProperty_FitColumns, "true" );
    Set( grid, GUI::EWidgetProperty_Tooltip, "The roles of the profiles the mapping binds (* required), the bone of each, the confidence of the auto mapper and why; select one to change its bone" );
    Set( grid, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );

    // the edits of the selected role in two rows, so the grid keeps the room
    CORE::CDataNode* boneLabel = GUI::CFormLayout::AddWidgetNode( *root, "Label", "BoneLabel", "0,8 1,-140", "0,52 0,30" );
    Set( boneLabel, GUI::EWidgetProperty_Text, "Bone" );
    Set( boneLabel, GUI::EWidgetProperty_VTextAlign, "Center" );
    CORE::CDataNode* bone = GUI::CFormLayout::AddWidgetNode( *root, "Combobox", "Bone", "0,64 1,-140", "0.55,-68 0,30" );
    Set( bone, GUI::EWidgetProperty_Tooltip, "The bone of the selected role; for a chain role its last bone (the chain runs down to it from its first bone)" );
    AddButton( *root, "Set", "Set", "0.55,4 1,-140", "0.225,-6 0,30", "Gives the selected role the bone chosen at the left" );
    AddButton( *root, "Clear", "Clear", "0.775,2 1,-140", "0.225,-10 0,30", "Takes the bone away from the selected role" );
    CORE::CDataNode* profile = GUI::CFormLayout::AddWidgetNode( *root, "Combobox", "Profile", "0,8 1,-104", "0.5,-12 0,30" );
    CORE::CString items;
    for ( UInt32 p=0; p<ProfileCount; ++p )
        items += ( 0 == p ? CORE::CString::Empty : CORE::CString( "\n" ) ) + Profiles[ p ];
    Set( profile, GUI::EWidgetProperty_Items, items );
    Set( profile, GUI::EWidgetProperty_Tooltip, "A rig profile to add a binding of: a serpent tail or a quadruped tail on a humanoid, a custom profile" );
    AddButton( *root, "AddProfile", "Add profile", "0.5,4 1,-104", "0.5,-12 0,30", "Adds a binding of the profile chosen at the left, below the selected role" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,8 1,-70", "1,-16 0,30" );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    AddButton( *root, "Save", "Save", "0,8 1,-36", "0.333,-12 0,30", "Writes the mapping as <model>.rigmap.json beside the rig edit document, where the converter reads it" );
    AddButton( *root, "Revert", "Revert", "0.333,4 1,-36", "0.333,-8 0,30", "Back to the mapping as it was read or proposed" );
    AddButton( *root, "Close", "Close", "0.667,4 1,-36", "0.333,-12 0,30", "Closes the form; the mapping stays in use until another model opens" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CRigMappingForm::OnButtonActivated );
    const char* const buttons[] = { "Set", "Clear", "AddProfile", "Save", "Revert", "Close" };
    for ( UInt32 i=0; i<6; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Roles" );
    if ( GUCEF_NULL != grid )
    {
        grid->SetProperty( GUI::EWidgetProperty_Columns, Columns );
        TEventCallback selectCallback( this, &CRigMappingForm::OnRowSelected );
        SubscribeTo( grid, GUI::CGridView::SelectionChangedEvent, selectCallback );
    }
    GUI::CWidget* profile = GetWidget( "Profile" );
    if ( GUCEF_NULL != profile )
        profile->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, 3 );
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::SetData( const ANIMATION::CSkeletonDefinition& skeleton, const ANIMATION::CRigMappingProposal& proposal, const ANIMATION::CRigMapping& mapping )
{GUCEF_TRACE;

    m_skeleton = skeleton;
    m_proposal = proposal;
    m_mapping = mapping;
    m_selected = -1;
    GUI::CWidget* bone = GetWidget( "Bone" );
    if ( GUCEF_NULL != bone )
    {
        CORE::CString items = NoBone;
        for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
            items += "\n" + skeleton.GetBone( b ).name;
        bone->SetProperty( GUI::EWidgetProperty_Items, items );
    }
    ShowRows();
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CRigMapping&
CRigMappingForm::GetMapping( void ) const
{GUCEF_TRACE;

    return m_mapping;
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::SetDocument( const CORE::CString& location )
{GUCEF_TRACE;

    GUI::CWidget* save = GetWidget( "Save" );
    if ( GUCEF_NULL != save )
    {
        save->SetEnabled( !location.IsNULLOrEmpty() );
        save->SetProperty( GUI::EWidgetProperty_Tooltip, location.IsNULLOrEmpty() ? CORE::CString( "The model has no place for a mapping document" )
                                                                                 : "Writes the mapping to " + location + ", where the converter reads it" );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigMappingForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CRigMappingForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigMappingForm::DescribeBones( const SRow& row ) const
{GUCEF_TRACE;

    const ANIMATION::CRigMapping::SBinding* binding = m_mapping.FindBinding( row.profileId );
    if ( GUCEF_NULL == binding )
        return "-";
    if ( row.chain )
    {
        ANIMATION::CRigMapping::TChainMap::const_iterator c = binding->chains.find( row.role );
        if ( c == binding->chains.end() || (*c).second.empty() )
            return "-";
        if ( 1 == (*c).second.size() )
            return (*c).second.front();
        return (*c).second.front() + " .. " + (*c).second.back() + " (" + CORE::UInt32ToString( (UInt32) (*c).second.size() ) + ")";
    }
    CORE::CString::StringMap::const_iterator r = binding->roles.find( row.role );
    return r == binding->roles.end() ? CORE::CString( "-" ) : (*r).second;
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::ShowRows( void )
{GUCEF_TRACE;

    m_rows.clear();
    const ANIMATION::CRigProfileRegistry& registry = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    GUI::CGridView::TRowVector cells;
    UInt32 required = 0;
    UInt32 requiredMapped = 0;
    for ( size_t b=0; b<m_mapping.bindings.size(); ++b )
    {
        const ANIMATION::CRigMapping::SBinding& binding = m_mapping.bindings[ b ];
        ANIMATION::TRigProfilePtr profile;
        if ( !registry.TryGetProfile( binding.profileId, profile ) || profile.IsNULL() )
            continue;
        // the roles are grouped by profile: a header row names the profile once, the rows below it name the role only, so the
        // role column stays readable in a narrow panel
        SRow header;
        header.chain = false;
        header.required = false;
        header.profileId = binding.profileId;
        GUI::CGridView::TStringVector headerLine;
        headerLine.push_back( binding.profileId + ( binding.partial ? " (partial)" : "" ) );
        headerLine.push_back( binding.attach.IsNULLOrEmpty() ? CORE::CString::Empty : "below " + binding.attach );
        headerLine.push_back( CORE::CString::Empty );
        headerLine.push_back( CORE::CString::Empty );
        cells.push_back( headerLine );
        m_rows.push_back( header );
        for ( UInt32 r=0; r<profile->GetRoleCount(); ++r )
        {
            const ANIMATION::CRigRole& role = profile->GetRole( r );
            if ( ANIMATION::ROLEKIND_DERIVED == role.kind )
                continue;
            SRow row;
            row.profileId = binding.profileId;
            row.role = role.id;
            row.chain = ANIMATION::ROLEKIND_CHAIN == role.kind;
            row.required = role.required && !binding.partial;
            const CORE::CString bones = DescribeBones( row );
            const ANIMATION::CRigMappingProposal::SRole* proposed = m_proposal.FindRole( binding.profileId, role.id );
            // a bone the user gave the role has no confidence of the mapper
            ANIMATION::CRigMapping::TStringVector mapped;
            const bool asProposed = GUCEF_NULL != proposed && m_mapping.GetBonesOfRole( binding.profileId, role.id, mapped ) && mapped == proposed->bones;
            // the roles with a bone, the required ones and what the mapper considered; a hand of fingers without bones is left out
            if ( "-" == bones && !row.required && GUCEF_NULL == proposed )
                continue;
            if ( row.required )
            {
                ++required;
                if ( "-" != bones )
                    ++requiredMapped;
            }
            CORE::CString reasons;
            if ( GUCEF_NULL != proposed )
                for ( UInt32 k=0; k<(UInt32) ANIMATION::MAPPINGREASON_COUNT; ++k )
                    if ( proposed->HasReason( (ANIMATION::TMappingConfidenceReason) k ) )
                        reasons += ( reasons.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ", " ) ) + ANIMATION::ToString( (ANIMATION::TMappingConfidenceReason) k );
            GUI::CGridView::TStringVector line;
            line.push_back( "   " + role.id + ( row.required ? " *" : "" ) );
            line.push_back( bones );
            line.push_back( asProposed ? Percent( proposed->confidence ) : CORE::CString( "-" ) );
            line.push_back( asProposed ? reasons : ( "-" != bones ? CORE::CString( "set by hand" ) : CORE::CString::Empty ) );
            cells.push_back( line );
            m_rows.push_back( row );
        }
    }
    m_showing = true;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Roles" );
    if ( GUCEF_NULL != grid )
    {
        grid->SetRows( cells );
        if ( m_selected >= 0 && m_selected < (Int32) m_rows.size() )
            grid->SetSelectedRow( m_selected );
    }
    m_showing = false;

    CORE::CString summary;
    for ( size_t b=0; b<m_mapping.bindings.size(); ++b )
        summary += ( 0 == b ? CORE::CString::Empty : CORE::CString( " + " ) ) + m_mapping.bindings[ b ].profileId +
                   ( m_mapping.bindings[ b ].partial ? " (partial)" : "" ) +
                   ( m_mapping.bindings[ b ].attach.IsNULLOrEmpty() ? CORE::CString::Empty : " below " + m_mapping.bindings[ b ].attach );
    if ( summary.IsNULLOrEmpty() )
        summary = "No profile: add one below";
    summary += ". Required roles with a bone: " + CORE::UInt32ToString( requiredMapped ) + " of " + CORE::UInt32ToString( required ) +
               "; fit of the proposal " + Percent( m_proposal.fit ) + "; bones without a role: " + CORE::UInt32ToString( (UInt32) m_proposal.unassignedBones.size() );
    if ( !m_proposal.warnings.empty() )
        summary += ". " + m_proposal.warnings.front();
    GUI::CWidget* label = GetWidget( "Summary" );
    if ( GUCEF_NULL != label )
    {
        label->SetProperty( GUI::EWidgetProperty_Text, summary );
        label->SetProperty( GUI::EWidgetProperty_Tooltip, summary );
    }
    ShowSelectedBone();
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::ShowSelectedBone( void )
{GUCEF_TRACE;

    GUI::CWidget* combo = GetWidget( "Bone" );
    if ( GUCEF_NULL == combo )
        return;
    Int32 index = 0;
    if ( m_selected >= 0 && m_selected < (Int32) m_rows.size() )
    {
        ANIMATION::CRigMapping::TStringVector bones;
        if ( m_mapping.GetBonesOfRole( m_rows[ m_selected ].profileId, m_rows[ m_selected ].role, bones ) && !bones.empty() )
            index = m_skeleton.FindBone( bones.back() ) + 1;
    }
    m_showing = true;
    combo->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, index );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingForm::FindRow( const CORE::CString& role, Int32& index ) const
{GUCEF_TRACE;

    const Int32 dot = role.HasChar( '.', true );
    const CORE::CString profileId = dot > 0 ? role.SubstrFromRange( 0, (UInt32) dot ) : CORE::CString::Empty;
    const CORE::CString roleId = dot > 0 ? role.SubstrFromRange( (UInt32) dot + 1, role.Length() ) : role;
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        if ( !m_rows[ r ].role.IsNULLOrEmpty() && m_rows[ r ].role.Equals( roleId, false ) && ( profileId.IsNULLOrEmpty() || m_rows[ r ].profileId.Equals( profileId, false ) ) )
        {
            index = (Int32) r;
            return true;
        }
    }
    index = -1;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingForm::ChainTo( const CORE::CString& first, const CORE::CString& last, CORE::CString::StringVector& chain ) const
{GUCEF_TRACE;

    chain.clear();
    Int32 bone = m_skeleton.FindBone( last );
    const Int32 start = m_skeleton.FindBone( first );
    if ( bone < 0 || start < 0 )
        return false;
    while ( bone >= 0 )
    {
        chain.insert( chain.begin(), m_skeleton.GetBone( (UInt32) bone ).name );
        if ( bone == start )
            return true;
        bone = m_skeleton.GetBone( (UInt32) bone ).parent;
    }
    chain.clear();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingForm::SetRoleBone( const CORE::CString& role, const CORE::CString& bone, CORE::CString& problem )
{GUCEF_TRACE;

    Int32 index = -1;
    if ( !FindRow( role, index ) )
    {
        // a role of a bound profile that the rows leave out (no bone, not required) is added
        const Int32 dot = role.HasChar( '.', true );
        const ANIMATION::CRigProfileRegistry& registry = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
        ANIMATION::TRigProfilePtr profile;
        if ( dot <= 0 || GUCEF_NULL == m_mapping.FindBinding( role.SubstrFromRange( 0, (UInt32) dot ) ) ||
             !registry.TryGetProfile( role.SubstrFromRange( 0, (UInt32) dot ), profile ) || profile->FindRole( role.SubstrFromRange( (UInt32) dot + 1, role.Length() ) ) < 0 )
        {
            problem = "no role " + role + " in the profiles of the mapping (name it as profile.Role)";
            return false;
        }
        const ANIMATION::CRigRole& found = profile->GetRole( (UInt32) profile->FindRole( role.SubstrFromRange( (UInt32) dot + 1, role.Length() ) ) );
        SRow row;
        row.profileId = role.SubstrFromRange( 0, (UInt32) dot );
        row.role = found.id;
        row.chain = ANIMATION::ROLEKIND_CHAIN == found.kind;
        row.required = false;
        m_rows.push_back( row );
        index = (Int32) m_rows.size() - 1;
    }
    const SRow row = m_rows[ index ];
    ANIMATION::CRigMapping::SBinding& binding = m_mapping.GetOrAddBinding( row.profileId );
    if ( bone.IsNULLOrEmpty() )
    {
        binding.roles.erase( row.role );
        binding.chains.erase( row.role );
    }
    else
    if ( row.chain )
    {
        CORE::CString first;
        CORE::CString last = bone;
        const Int32 dots = bone.HasSubstr( ".." );
        if ( dots > 0 )
        {
            first = bone.SubstrFromRange( 0, (UInt32) dots ).Trim( true ).Trim( false );
            last = bone.SubstrFromRange( (UInt32) dots + 2, bone.Length() ).Trim( true ).Trim( false );
        }
        else
        {
            ANIMATION::CRigMapping::TChainMap::const_iterator c = binding.chains.find( row.role );
            first = c != binding.chains.end() && !(*c).second.empty() ? (*c).second.front() : bone;
        }
        CORE::CString::StringVector chain;
        if ( !ChainTo( first, last, chain ) )
        {
            problem = "the chain must run down the hierarchy: " + last + " is not below " + first;
            return false;
        }
        binding.chains[ row.role ] = chain;
    }
    else
    {
        if ( m_skeleton.FindBone( bone ) < 0 )
        {
            problem = "the skeleton has no bone " + bone;
            return false;
        }
        binding.roles[ row.role ] = bone;
    }
    m_selected = index;
    ShowRows();
    NotifyObservers( MappingChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingForm::AddProfile( const CORE::CString& profileId, const CORE::CString& attach, CORE::CString& problem )
{GUCEF_TRACE;

    const ANIMATION::CRigProfileRegistry& registry = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    ANIMATION::TRigProfilePtr profile;
    if ( !registry.TryGetProfile( profileId, profile ) )
    {
        problem = "there is no rig profile " + profileId;
        return false;
    }
    if ( GUCEF_NULL != m_mapping.FindBinding( profileId ) )
    {
        problem = "the mapping binds " + profileId + " already";
        return false;
    }
    ANIMATION::CRigMapping::SBinding& binding = m_mapping.GetOrAddBinding( profileId );
    binding.partial = true;
    binding.attach = attach;
    ShowRows();
    NotifyObservers( MappingChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::GetRows( CORE::CString::StringVector& rows ) const
{GUCEF_TRACE;

    rows.clear();
    for ( size_t r=0; r<m_rows.size(); ++r )
    {
        if ( m_rows[ r ].role.IsNULLOrEmpty() )
            continue;
        const ANIMATION::CRigMappingProposal::SRole* proposed = m_proposal.FindRole( m_rows[ r ].profileId, m_rows[ r ].role );
        ANIMATION::CRigMapping::TStringVector mapped;
        const bool asProposed = GUCEF_NULL != proposed && m_mapping.GetBonesOfRole( m_rows[ r ].profileId, m_rows[ r ].role, mapped ) && mapped == proposed->bones;
        rows.push_back( m_rows[ r ].profileId + "." + m_rows[ r ].role + "\t" + DescribeBones( m_rows[ r ] ) + "\t" +
                        ( asProposed ? Percent( proposed->confidence ) : CORE::CString( "set by hand" ) ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingForm::SelectRole( const CORE::CString& role )
{GUCEF_TRACE;

    Int32 index = -1;
    if ( !FindRow( role, index ) )
        return false;
    m_selected = index;
    m_showing = true;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Roles" );
    if ( GUCEF_NULL != grid )
    {
        grid->SetSelectedRow( index );
        grid->ScrollToRow( index );
    }
    m_showing = false;
    ShowSelectedBone();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigMappingForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( button );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Roles" );
    if ( GUCEF_NULL == grid )
        return;
    m_selected = grid->GetSelectedRow();
    ShowSelectedBone();
}

/*-------------------------------------------------------------------------*/

void
CRigMappingForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CORE::CString problem;
    const bool hasRow = m_selected >= 0 && m_selected < (Int32) m_rows.size() && !m_rows[ m_selected ].role.IsNULLOrEmpty();
    const CORE::CString role = hasRow ? m_rows[ m_selected ].profileId + "." + m_rows[ m_selected ].role : CORE::CString::Empty;
    if ( notifier == GetWidget( "Set" ) || notifier == GetWidget( "Clear" ) )
    {
        if ( !hasRow )
        {
            SetStatus( "Select a role first" );
            return;
        }
        CORE::CString bone;
        GUI::CWidget* combo = GetWidget( "Bone" );
        const Int32 index = GUCEF_NULL != combo ? combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
        if ( notifier == GetWidget( "Set" ) && index > 0 && index <= (Int32) m_skeleton.GetBoneCount() )
            bone = m_skeleton.GetBone( (UInt32) index - 1 ).name;
        if ( !SetRoleBone( role, bone, problem ) )
            SetStatus( problem );
        else
            SetStatus( bone.IsNULLOrEmpty() ? role + " has no bone now" : role + ": " + DescribeBones( m_rows[ m_selected ] ) );
    }
    else
    if ( notifier == GetWidget( "AddProfile" ) )
    {
        GUI::CWidget* combo = GetWidget( "Profile" );
        const Int32 index = GUCEF_NULL != combo ? combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : -1;
        if ( index < 0 || index >= (Int32) ProfileCount )
            return;
        if ( !AddProfile( Profiles[ index ], hasRow ? m_rows[ m_selected ].role : CORE::CString::Empty, problem ) )
            SetStatus( problem );
        else
            SetStatus( CORE::CString( "Added " ) + Profiles[ index ] + ": give its roles bones" );
    }
    else
    if ( notifier == GetWidget( "Save" ) )
        NotifyObservers( SaveRequestedEvent );
    else
    if ( notifier == GetWidget( "Revert" ) )
        NotifyObservers( RevertRequestedEvent );
    else
    if ( notifier == GetWidget( "Close" ) )
        NotifyObservers( CloseRequestedEvent );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
