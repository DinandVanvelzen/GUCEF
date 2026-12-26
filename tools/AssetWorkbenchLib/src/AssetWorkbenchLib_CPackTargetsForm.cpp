/*
 *  AssetWorkbenchLib: the page with the targets, their variants and their profiles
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#include "AssetConverterLib_CPackProjectVariantSelector.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#include "AssetConverterLib_CPlatformProfileValue.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#include "AssetWorkbenchLib_CIPackPageHost.h"
#define ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#endif /* ASSETWORKBENCHLIB_CIPACKPAGEHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#include "AssetWorkbenchLib_CPackValueTableModel.h"
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#include "AssetWorkbenchLib_CWorkbenchWidgets.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#include "AssetWorkbenchLib_CPackWorkspace.h"
#define ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPACKWORKSPACE_H ? */

#include "AssetWorkbenchLib_CPackTargetsForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

namespace {

const char* const DefaultsPrefix = "defaults.";
const UInt32 DefaultsPrefixLength = 9;

CORE::CDataNode*
AddSetVariant( CORE::CDataNode& operations, const CORE::CString& target, const CORE::CString& variant )
{GUCEF_TRACE;

    CORE::CDataNode* operation = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    operation->SetAttribute( "set", CORE::CString( "variant" ) );
    operation->SetAttribute( "id", variant );
    operation->SetAttribute( "parent", target );
    return operation->AddChild( "value", GUCEF_DATATYPE_OBJECT );
}

} /* anonymous namespace */
/*-------------------------------------------------------------------------*/


CPackTargetsForm::CPackTargetsForm( GUI::CIGUIContext* context, CPackProjectSession& session )
    : CPackPageForm( context, session )
    , CIPackValueEditor()
    , m_grid( GUCEF_NULL )
    , m_variants( GUCEF_NULL )
    , m_profileBox( GUCEF_NULL )
    , m_compareBox( GUCEF_NULL )
    , m_newProfileBox( GUCEF_NULL )
    , m_newTarget( GUCEF_NULL )
    , m_newVariant( GUCEF_NULL )
    , m_newer( GUCEF_NULL )
    , m_reset( GUCEF_NULL )
    , m_resetAll( GUCEF_NULL )
    , m_add( GUCEF_NULL )
    , m_remove( GUCEF_NULL )
    , m_note( GUCEF_NULL )
    , m_variant()
    , m_compareWith()
    , m_variantNames()
    , m_profileIds()
    , m_isShowing( false )
    , m_model( GUCEF_NULL )
    , m_modelPtr()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackTargetsForm::~CPackTargetsForm()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_model )
        m_model->SetEditor( GUCEF_NULL );
}
/*-------------------------------------------------------------------------*/

CPackValueTableModel*
CPackTargetsForm::GetModel( void ) const
{GUCEF_TRACE;

    return m_model;
}
/*-------------------------------------------------------------------------*/


bool
CPackTargetsForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( !Begin( placeholder ) )
        return false;
    GUI::CWidget* back = MakeActionButton( "pack.Targets.Back", placeholder, "0,8 0,4", "0,120 0,28", "Back to items", "The items of the project", CPackWorkspace::ActionViewItems );
    GUI::CWidget* title = CWorkbenchWidgets::MakeTitle( *m_gui, "pack.Targets.Title", placeholder, "0,140 0,4", "1,-150 0,28", "Targets and profiles" );
    m_variants = CWorkbenchWidgets::MakeListbox( *m_gui, "pack.Targets.List", placeholder, "0,8 0,38", "0,250 1,-184", "The variants of the project: a pack is built for each" );
    GUI::CWidget* newTitle = CWorkbenchWidgets::MakeLabel( *m_gui, "pack.Targets.NewTitle", placeholder, "0,8 1,-142", "0,250 0,22", "New variant: target, name, profile" );
    m_newTarget = CWorkbenchWidgets::MakeEditbox( *m_gui, "pack.Targets.NewTarget", placeholder, "0,8 1,-118", "0,122 0,26", "The target, such as desktop or phone; one that is there gets another variant" );
    m_newVariant = CWorkbenchWidgets::MakeEditbox( *m_gui, "pack.Targets.NewVariant", placeholder, "0,136 1,-118", "0,122 0,26", "The variant, such as high or low" );
    m_newProfileBox = CWorkbenchWidgets::MakeCombobox( *m_gui, "pack.Targets.NewProfile", placeholder, "0,8 1,-88", "0,250 0,26", "The profile that has the values of the new variant" );
    m_add = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Targets.Add", placeholder, "0,8 1,-56", "0,122 0,28", "Add", "Adds the variant with the values of the profile" );
    m_remove = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Targets.Remove", placeholder, "0,136 1,-56", "0,122 0,28", "Remove", "Removes the selected variant from the project" );
    GUI::CWidget* profileTitle = CWorkbenchWidgets::MakeLabel( *m_gui, "pack.Targets.ProfileTitle", placeholder, "0,270 0,38", "0,60 0,26", "Profile" );
    m_profileBox = CWorkbenchWidgets::MakeCombobox( *m_gui, "pack.Targets.Profile", placeholder, "0,332 0,38", "0,210 0,26", "The profile of the selected variant" );
    m_newer = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Targets.Newer", placeholder, "0,548 0,37", "0,90 0,28", "Newer...", "Takes the profile of a newer device of the same kind" );
    GUI::CWidget* compareTitle = CWorkbenchWidgets::MakeLabel( *m_gui, "pack.Targets.CompareTitle", placeholder, "0,652 0,38", "0,66 0,26", "Compare" );
    m_compareBox = CWorkbenchWidgets::MakeCombobox( *m_gui, "pack.Targets.Compare", placeholder, "0,720 0,38", "0,210 0,26", "Shows the values of another profile beside those of the variant" );
    m_model = GUCEF_NEW CPackValueTableModel( this, "Value", "Set to", "From", "Note" );
    m_modelPtr = GUI::TTableViewModelPtr( m_model );
    m_grid = CWorkbenchWidgets::MakeGrid( *m_gui, "pack.Targets.Values", placeholder, "0,266 0,70", "1,-274 1,-110", "The values of the variant with the layer each comes from. An edited value belongs to this variant; an emptied one is again that of the profile" );
    m_reset = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Targets.Reset", placeholder, "0,266 1,-34", "0,170 0,28", "Reset to inherited", "The selected value is again that of the profile" );
    m_resetAll = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Targets.ResetAll", placeholder, "0,442 1,-34", "0,110 0,28", "Reset all", "Every value is again that of the profile" );
    m_note = CWorkbenchWidgets::MakeLabel( *m_gui, "pack.Targets.Note", placeholder, "0,562 1,-34", "1,-570 0,28", CORE::CString::Empty );
    GUI::CWidget* const made[] = { back, title, m_variants, newTitle, m_newTarget, m_newVariant, m_newProfileBox, m_add, m_remove, profileTitle, m_profileBox, m_newer, compareTitle, m_compareBox, m_grid, m_reset, m_resetAll, m_note };
    for ( size_t w=0; w<sizeof( made ) / sizeof( made[ 0 ] ); ++w )
        if ( GUCEF_NULL == made[ w ] )
            return false;
    m_grid->SetModel( m_modelPtr );
    TEventCallback buttonCallback( this, &CPackTargetsForm::OnButton );
    GUI::CWidget* const buttons[] = { m_add, m_remove, m_newer, m_reset, m_resetAll };
    for ( size_t b=0; b<sizeof( buttons ) / sizeof( buttons[ 0 ] ); ++b )
        SubscribeTo( buttons[ b ], GUI::CWidget::ActivatedEvent, buttonCallback );
    TEventCallback listCallback( this, &CPackTargetsForm::OnVariantClicked );
    SubscribeTo( m_variants, GUI::CListbox::ItemClickedEvent, listCallback );
    TEventCallback choiceCallback( this, &CPackTargetsForm::OnChoiceChanged );
    SubscribeTo( m_profileBox, GUI::CCombobox::TextChangedEvent, choiceCallback );
    SubscribeTo( m_compareBox, GUI::CCombobox::TextChangedEvent, choiceCallback );
    Refresh();
    return true;
}
/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CPackProjectVariant*
CPackTargetsForm::FindVariant( CORE::CString& target ) const
{GUCEF_TRACE;

    CORE::CString variantId;
    return ASSETCONVERTER::CPackProjectVariantSelector::SplitVariantName( m_variant, target, variantId ) ? m_session->GetProject().FindVariant( target, variantId ) : GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackTargetsForm::GetVariant( void ) const
{GUCEF_TRACE;

    return m_variant;
}
/*-------------------------------------------------------------------------*/

void
CPackTargetsForm::SelectVariant( const CORE::CString& variant )
{GUCEF_TRACE;

    if ( variant == m_variant )
        return;
    m_variant = variant;
    Refresh();
}
/*-------------------------------------------------------------------------*/

void
CPackTargetsForm::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model )
        return;
    m_isShowing = true;
    const ASSETCONVERTER::CPackProject& project = m_session->GetProject();
    CORE::CString::StringVector names;
    project.GetVariantNames( names );
    CORE::CString target;
    if ( GUCEF_NULL == FindVariant( target ) )
        m_variant = names.empty() ? CORE::CString() : names[ 0 ];
    GUI::CListbox::TStringVector lines;
    Int32 selected = -1;
    for ( size_t n=0; n<names.size(); ++n )
    {
        CORE::CString variantId;
        ASSETCONVERTER::CPackProjectVariantSelector::SplitVariantName( names[ n ], target, variantId );
        const ASSETCONVERTER::CPackProjectVariant* variant = project.FindVariant( target, variantId );
        lines.push_back( names[ n ] + "  (" + ( GUCEF_NULL != variant ? variant->GetProfileId() : CORE::CString() ) + ")" );
        if ( names[ n ] == m_variant )
            selected = (Int32) n;
    }
    m_variantNames = names;
    const GUI::CListbox::TStringVector present = m_variants->GetItems();
    if ( present != lines )
        m_variants->SetItems( lines );
    if ( m_variants->GetSelectedIndex() != selected )
        m_variants->SetSelectedIndex( selected );

    CORE::CString::StringVector ids;
    m_session->GetProfiles().GetIds( ids, false );
    if ( ids != m_profileIds )
    {
        m_profileIds = ids;
        GUI::CCombobox::TStringVector entries( ids.begin(), ids.end() );
        m_profileBox->SetListItems( entries );
        m_newProfileBox->SetListItems( entries );
        entries.insert( entries.begin(), CORE::CString( "nothing" ) );
        m_compareBox->SetListItems( entries );
        m_compareBox->SetSelectedIndex( 0 );
        if ( !ids.empty() )
            m_newProfileBox->SetSelectedIndex( 0 );
    }
    const ASSETCONVERTER::CPackProjectVariant* variant = FindVariant( target );
    Int32 profile = -1;
    for ( size_t i=0; i<ids.size() && GUCEF_NULL != variant; ++i )
        if ( ids[ i ] == variant->GetProfileId() )
            profile = (Int32) i;
    if ( m_profileBox->GetSelectedIndex() != profile )
        m_profileBox->SetSelectedIndex( profile );
    m_isShowing = false;
    ShowValues();
    const CORE::CString newer = GetNewerProfile();
    m_newer->SetEnabled( !newer.IsNULLOrEmpty() );
    m_newer->SetProperty( GUI::EWidgetProperty_Tooltip, newer.IsNULLOrEmpty() ? CORE::CString( "There is no profile of a newer device of this kind" ) : "Takes " + newer );
    m_remove->SetEnabled( GUCEF_NULL != variant );
    m_resetAll->SetEnabled( GUCEF_NULL != variant && ASSETCONVERTER::CPackProject::HasMembers( variant->GetOverrides() ) );
    m_reset->SetEnabled( m_resetAll->IsEnabled() );
    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

void
CPackTargetsForm::ShowValues( void )
{GUCEF_TRACE;

    CORE::CString target;
    const ASSETCONVERTER::CPackProjectVariant* variant = FindVariant( target );
    ASSETCONVERTER::TPlatformProfileValueVector values;
    ASSETCONVERTER::TPlatformProfileValueVector others;
    ASSETCONVERTER::TPackProjectProblemVector problems;
    const ASSETCONVERTER::CPlatformProfileResolver resolver( m_session->GetProfiles() );
    if ( GUCEF_NULL != variant )
        resolver.GetEffectiveValues( *variant, GUCEF_NULL, GUCEF_NULL, values, problems );
    const CORE::CString note = problems.empty() ? CORE::CString() : problems[ 0 ].GetText();
    if ( !m_compareWith.IsNULLOrEmpty() )
    {
        ASSETCONVERTER::CPackProjectVariant other;
        other.SetId( m_compareWith );
        other.SetProfileId( m_compareWith );
        resolver.GetEffectiveValues( other, GUCEF_NULL, GUCEF_NULL, others, problems );
    }
    const GUCEF::vector< CORE::CString > free;
    GUCEF::vector< CORE::CString > answers;
    answers.push_back( "true" );
    answers.push_back( "false" );
    m_model->Begin();
    CORE::CString group;
    for ( size_t v=0; v<values.size(); ++v )
    {
        const ASSETCONVERTER::CPlatformProfileValue& value = values[ v ];
        const CORE::CString::StringVector parts = value.GetPath().ParseElements( '.', false );
        const bool isDefault = 0 == value.GetPath().HasSubstr( DefaultsPrefix, true );
        // "Settings: image", "Settings: audio effect", "Device: gpu"
        CORE::CString title = isDefault ? "Settings" : ( "ratios" == parts[ 0 ] ? "Quality for size" : "Device" );
        for ( size_t n=1; n+1<parts.size(); ++n )
            title += ( 1 == n ? ": " : " " ) + parts[ n ];
        if ( title != group )
        {
            group = title;
            m_model->AddGroup( title );
        }
        const bool isOwn = ASSETCONVERTER::PACKVALUELAYER_VARIANT == value.GetLayer();
        CORE::CString remark;
        bool differs = false;
        if ( !m_compareWith.IsNULLOrEmpty() )
        {
            remark = "not set";
            for ( size_t o=0; o<others.size(); ++o )
                if ( others[ o ].GetPath() == value.GetPath() )
                    remark = CPackValueTableModel::GetValueText( others[ o ].GetValue() );
            differs = remark != CPackValueTableModel::GetValueText( value.GetValue() );
        }
        else
        if ( !isOwn )
            remark = value.GetReference().IsNULLOrEmpty() ? CORE::CString( ASSETCONVERTER::PlatformValueSourceToString( value.GetSource() ) ) : value.GetReference();
        m_model->AddRow( value.GetPath(), parts.back(), CPackValueTableModel::GetValueText( value.GetValue() ), isOwn ? CORE::CString( "OVERRIDDEN HERE" ) : value.GetOrigin(), remark );
        if ( isDefault )
            m_model->SetEditable( "true" == value.GetValue().AsString() || "false" == value.GetValue().AsString() ? answers : free );
        if ( isOwn || differs )
            m_model->SetStatus( GUI::SCellContent::STATUS_ATTENTION );
    }
    m_model->End();
    CWorkbenchWidgets::SetText( m_note, note );
}
/*-------------------------------------------------------------------------*/

bool
CPackTargetsForm::SetVariantValue( const CORE::CDataNode& value, CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString target;
    const ASSETCONVERTER::CPackProjectVariant* variant = FindVariant( target );
    if ( GUCEF_NULL == variant )
        return false;
    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* change = AddSetVariant( operations, target, variant->GetId() );
    *change = value;
    change->SetName( "value" );
    return m_session->EditProject( operations, message );
}
/*-------------------------------------------------------------------------*/

bool
CPackTargetsForm::OnValueEdited( CPackValueTableModel& model, const CORE::CString& key, const CORE::CString& value, CORE::CString& message )
{GUCEF_TRACE;

    if ( 0 != key.HasSubstr( DefaultsPrefix, true ) )
        return false;
    CORE::CDataNode change( "value", GUCEF_DATATYPE_OBJECT );
    CPackValueTableModel::SetPatchValue( *change.AddChild( "overrides", GUCEF_DATATYPE_OBJECT ), key.SubstrFromRange( DefaultsPrefixLength, key.Length() ), value, false );
    return SetVariantValue( change, message );
}
/*-------------------------------------------------------------------------*/

bool
CPackTargetsForm::SetProfile( const CORE::CString& profileId )
{GUCEF_TRACE;

    CORE::CDataNode change( "value", GUCEF_DATATYPE_OBJECT );
    change.SetAttribute( "profile", profileId );
    CORE::CString message;
    if ( SetVariantValue( change, message ) )
        return true;
    m_session->Tell( message );
    Refresh();
    return false;
}
/*-------------------------------------------------------------------------*/

void
CPackTargetsForm::CompareWith( const CORE::CString& profileId )
{GUCEF_TRACE;

    m_compareWith = profileId;
    ShowValues();
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackTargetsForm::GetNewerProfile( void ) const
{GUCEF_TRACE;

    CORE::CString target;
    const ASSETCONVERTER::CPackProjectVariant* variant = FindVariant( target );
    ASSETCONVERTER::CPlatformProfile present;
    ASSETCONVERTER::TPackProjectProblemVector problems;
    CORE::CString digest;
    const ASSETCONVERTER::CPlatformProfileResolver resolver( m_session->GetProfiles() );
    if ( GUCEF_NULL == variant || !resolver.Resolve( variant->GetProfileId(), present, digest, problems ) || 0 == present.GetYear() || present.GetDeviceClass().IsNULLOrEmpty() )
        return CORE::CString();
    CORE::CString newest;
    UInt32 year = present.GetYear();
    for ( size_t i=0; i<m_profileIds.size(); ++i )
    {
        ASSETCONVERTER::CPlatformProfile other;
        if ( resolver.Resolve( m_profileIds[ i ], other, digest, problems ) && other.GetYear() > year && other.GetDeviceClass() == present.GetDeviceClass() && other.GetTier() == present.GetTier() && other.GetPlatforms() == present.GetPlatforms() )
        {
            newest = m_profileIds[ i ];
            year = other.GetYear();
        }
    }
    return newest;
}
/*-------------------------------------------------------------------------*/

bool
CPackTargetsForm::ResetOverrides( bool all )
{GUCEF_TRACE;

    CORE::CString message;
    CORE::CDataNode change( "value", GUCEF_DATATYPE_OBJECT );
    if ( all )
        change.AddChild( "overrides", GUCEF_DATATYPE_NULL );
    else
    {
        const Int32 row = m_grid->GetCursorRow();
        const CORE::CString key = row >= 0 ? m_model->GetKey( (UInt32) row ) : CORE::CString();
        if ( 0 != key.HasSubstr( DefaultsPrefix, true ) )
            return false;
        CPackValueTableModel::SetPatchValue( *change.AddChild( "overrides", GUCEF_DATATYPE_OBJECT ), key.SubstrFromRange( DefaultsPrefixLength, key.Length() ), CORE::CString::Empty, false );
    }
    if ( SetVariantValue( change, message ) )
        return true;
    m_session->Tell( message );
    return false;
}
/*-------------------------------------------------------------------------*/

bool
CPackTargetsForm::AddVariant( const CORE::CString& target, const CORE::CString& variant, const CORE::CString& profileId )
{GUCEF_TRACE;

    if ( target.IsNULLOrEmpty() || variant.IsNULLOrEmpty() || profileId.IsNULLOrEmpty() )
    {
        m_session->Tell( "A new variant needs a target, a name and a profile" );
        return false;
    }
    if ( GUCEF_NULL != m_session->GetProject().FindVariant( target, variant ) )
    {
        m_session->Tell( "The variant " + target + "/" + variant + " is there already" );
        return false;
    }
    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    bool hasTarget = false;
    for ( size_t t=0; t<m_session->GetProject().GetTargets().size(); ++t )
        hasTarget = hasTarget || m_session->GetProject().GetTargets()[ t ].GetId() == target;
    if ( !hasTarget )
    {
        CORE::CDataNode* operation = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        operation->SetAttribute( "set", CORE::CString( "target" ) );
        operation->SetAttribute( "id", target );
        operation->AddChild( "value", GUCEF_DATATYPE_OBJECT );
    }
    AddSetVariant( operations, target, variant )->SetAttribute( "profile", profileId );
    CORE::CString message;
    if ( !m_session->EditProject( operations, message ) )
    {
        m_session->Tell( message );
        return false;
    }
    m_variant = target + "/" + variant;
    Refresh();
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackTargetsForm::RemoveVariant( void )
{GUCEF_TRACE;

    CORE::CString target;
    const ASSETCONVERTER::CPackProjectVariant* variant = FindVariant( target );
    if ( GUCEF_NULL == variant )
        return false;
    // a target without variants has no use
    size_t others = 0;
    for ( size_t t=0; t<m_session->GetProject().GetTargets().size(); ++t )
        if ( m_session->GetProject().GetTargets()[ t ].GetId() == target )
            others = m_session->GetProject().GetTargets()[ t ].GetVariants().size() - 1;
    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* operation = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    operation->SetAttribute( "remove", CORE::CString( others > 0 ? "variant" : "target" ) );
    operation->SetAttribute( "id", others > 0 ? variant->GetId() : target );
    if ( others > 0 )
        operation->SetAttribute( "parent", target );
    CORE::CString message;
    if ( m_session->EditProject( operations, message ) )
        return true;
    m_session->Tell( message );
    return false;
}
/*-------------------------------------------------------------------------*/

void
CPackTargetsForm::OnButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == m_add )
    {
        if ( AddVariant( m_newTarget->GetProperty( GUI::EWidgetProperty_Text ), m_newVariant->GetProperty( GUI::EWidgetProperty_Text ), m_newProfileBox->GetText() ) )
            m_newVariant->SetProperty( GUI::EWidgetProperty_Text, CORE::CString::Empty );
    }
    else
    if ( notifier == m_remove )
        RemoveVariant();
    else
    if ( notifier == m_newer )
        SetProfile( GetNewerProfile() );
    else
        ResetOverrides( notifier == m_resetAll );
}
/*-------------------------------------------------------------------------*/

void
CPackTargetsForm::OnVariantClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Int32 index = m_variants->GetSelectedIndex();
    if ( !m_isShowing && index >= 0 && index < (Int32) m_variantNames.size() )
        SelectVariant( m_variantNames[ (size_t) index ] );
}
/*-------------------------------------------------------------------------*/

void
CPackTargetsForm::OnChoiceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_isShowing )
        return;
    if ( notifier == m_compareBox )
    {
        const Int32 index = m_compareBox->GetSelectedIndex();
        CompareWith( index > 0 && index <= (Int32) m_profileIds.size() ? m_profileIds[ (size_t) index - 1 ] : CORE::CString() );
        return;
    }
    const Int32 index = m_profileBox->GetSelectedIndex();
    CORE::CString target;
    const ASSETCONVERTER::CPackProjectVariant* variant = FindVariant( target );
    if ( index >= 0 && index < (Int32) m_profileIds.size() && GUCEF_NULL != variant && variant->GetProfileId() != m_profileIds[ (size_t) index ] )
        SetProfile( m_profileIds[ (size_t) index ] );
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackTargetsForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackTargetsForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
