/*
 *  AssetWorkbenchLib: the page with the configuration of a pack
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#include "AssetConverterLib_CPackBuildConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#include "AssetConverterLib_CPackBuildConfigurationResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#include "AssetConverterLib_CPackProjectOperations.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#include "AssetConverterLib_CPackProjectPack.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPACK_H ? */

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

#include "AssetWorkbenchLib_CPackConfigurationForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

namespace {

const char* const RulePrefix = "rule:";

/** "image, *.dds" of a rule: the kinds of items and the paths it is for */
CORE::CString
RuleSubject( const ASSETCONVERTER::CPackBuildCompressionRule& rule )
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t t=0; t<rule.GetTypes().size(); ++t )
        text += ( text.IsNULLOrEmpty() ? "" : ", " ) + rule.GetTypes()[ t ];
    for ( size_t p=0; p<rule.GetPaths().size(); ++p )
        text += ( text.IsNULLOrEmpty() ? "" : ", " ) + rule.GetPaths()[ p ];
    return text.IsNULLOrEmpty() ? CORE::CString( "everything" ) : text;
}

/*-------------------------------------------------------------------------*/

/** "zstd", "zstd:19", "zstd:stream", or "zstd:19:stream" */
bool
ParseCodec( const CORE::CString& text, ASSETCONVERTER::CPackBuildCompressionRule& rule )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = text.ParseElements( ':', true );
    if ( parts.empty() || parts.size() > 3 )
        return false;
    rule.SetCodec( parts[ 0 ].Trim( true ).Trim( false ) );
    rule.SetLevel( 0 );
    rule.SetScope( CORE::CString::Empty );
    if ( parts.size() == 2 )
    {
        const CORE::CString second = parts[ 1 ].Trim( true ).Trim( false ).Lowercase();
        if ( "block" == second || "stream" == second )
            rule.SetScope( second );
        else
        if ( !second.IsNULLOrEmpty() )
            rule.SetLevel( CORE::StringToInt32( second ) );
    }
    else
    if ( parts.size() == 3 )
    {
        const CORE::CString second = parts[ 1 ].Trim( true ).Trim( false );
        const CORE::CString third = parts[ 2 ].Trim( true ).Trim( false ).Lowercase();
        if ( !second.IsNULLOrEmpty() )
            rule.SetLevel( CORE::StringToInt32( second ) );
        if ( "block" != third && "stream" != third )
            return false;
        rule.SetScope( third );
    }
    return !rule.GetCodec().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

/** "image, *.dds = zstd:19": what has a point, a slash or a star is a path */
bool
ParseRule( const CORE::CString& text, ASSETCONVERTER::CPackBuildCompressionRule& rule )
{GUCEF_TRACE;

    const Int32 equals = text.HasChar( '=', false );
    if ( equals <= 0 || !ParseCodec( text.SubstrFromRange( (UInt32) equals + 1, text.Length() ), rule ) )
        return false;
    const CORE::CString::StringVector subjects = text.SubstrFromRange( 0, (UInt32) equals ).ParseElements( ',', false );
    for ( size_t s=0; s<subjects.size(); ++s )
    {
        const CORE::CString subject = subjects[ s ].Trim( true ).Trim( false );
        if ( subject.IsNULLOrEmpty() )
            continue;
        if ( subject.HasChar( '*' ) >= 0 || subject.HasChar( '/' ) >= 0 || subject.HasChar( '.' ) >= 0 )
            rule.GetPaths().push_back( subject );
        else
            rule.GetTypes().push_back( subject );
    }
    return !rule.GetPaths().empty() || !rule.GetTypes().empty();
}

/*-------------------------------------------------------------------------*/

bool
HasOwnValue( const CORE::CDataNode& configuration, const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CDataNode* node = &configuration;
    const CORE::CString::StringVector names = path.ParseElements( '.', false );
    for ( size_t n=0; n+1<names.size() && GUCEF_NULL != node; ++n )
        node = node->FindChild( names[ n ] );
    return GUCEF_NULL != node && !names.empty() && ( GUCEF_NULL != node->GetAttribute( names.back() ) || GUCEF_NULL != node->FindChild( names.back() ) );
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< CORE::CString >
MakeChoices( const char* text )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = CORE::CString( text ).ParseElements( ' ', false );
    return GUCEF::vector< CORE::CString >( parts.begin(), parts.end() );
}

} /* anonymous namespace */
/*-------------------------------------------------------------------------*/


CPackConfigurationForm::CPackConfigurationForm( GUI::CIGUIContext* context, CPackProjectSession& session )
    : CPackPageForm( context, session )
    , CIPackValueEditor()
    , m_grid( GUCEF_NULL )
    , m_title( GUCEF_NULL )
    , m_signingKey( GUCEF_NULL )
    , m_contentKey( GUCEF_NULL )
    , m_reset( GUCEF_NULL )
    , m_model( GUCEF_NULL )
    , m_modelPtr()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackConfigurationForm::~CPackConfigurationForm()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_model )
        m_model->SetEditor( GUCEF_NULL );
}
/*-------------------------------------------------------------------------*/

CPackValueTableModel*
CPackConfigurationForm::GetModel( void ) const
{GUCEF_TRACE;

    return m_model;
}
/*-------------------------------------------------------------------------*/


bool
CPackConfigurationForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( !Begin( placeholder ) )
        return false;
    GUI::CWidget* back = MakeActionButton( "pack.Configuration.Back", placeholder, "0,8 0,4", "0,120 0,28", "Back to items", "The items of the project", CPackWorkspace::ActionViewItems );
    m_title = CWorkbenchWidgets::MakeTitle( *m_gui, "pack.Configuration.Title", placeholder, "0,140 0,4", "1,-150 0,28", CORE::CString::Empty );
    m_model = GUCEF_NEW CPackValueTableModel( this, "Setting", "Value", "From", CORE::CString::Empty );
    m_modelPtr = GUI::TTableViewModelPtr( m_model );
    m_grid = CWorkbenchWidgets::MakeGrid( *m_gui, "pack.Configuration.Values", placeholder, "0,8 0,38", "1,-16 1,-78", "The configuration of the pack with the layer each value comes from; an emptied value is again that of the layer below" );
    m_reset = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Configuration.Reset", placeholder, "0,8 1,-34", "0,170 0,28", "Reset to inherited", "The selected value is again that of the preset or the profile" );
    m_signingKey = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Configuration.SigningKey", placeholder, "0,184 1,-34", "0,150 0,28", "New signing key", "Makes a development key in the credential store of the user; the project gets its name and its public part" );
    m_contentKey = CWorkbenchWidgets::MakeButton( *m_gui, "pack.Configuration.ContentKey", placeholder, "0,340 1,-34", "0,150 0,28", "New content key", "Makes a development key in the credential store of the user; the project gets its name" );
    GUI::CWidget* add = MakeActionButton( "pack.Configuration.AddPack", placeholder, "0,506 1,-34", "0,100 0,28", "New pack", "Adds a pack to the project", CPackWorkspace::ActionAddPack );
    GUI::CWidget* remove = MakeActionButton( "pack.Configuration.RemovePack", placeholder, "0,612 1,-34", "0,120 0,28", "Remove pack", "Removes this pack from the project; its items stay on the list", CPackWorkspace::ActionRemovePack );
    if ( GUCEF_NULL == back || GUCEF_NULL == m_title || GUCEF_NULL == m_grid || GUCEF_NULL == m_reset || GUCEF_NULL == m_signingKey || GUCEF_NULL == m_contentKey || GUCEF_NULL == add || GUCEF_NULL == remove )
        return false;
    m_grid->SetModel( m_modelPtr );
    TEventCallback callback( this, &CPackConfigurationForm::OnButton );
    SubscribeTo( m_reset, GUI::CWidget::ActivatedEvent, callback );
    SubscribeTo( m_signingKey, GUI::CWidget::ActivatedEvent, callback );
    SubscribeTo( m_contentKey, GUI::CWidget::ActivatedEvent, callback );
    Refresh();
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackConfigurationForm::AddValue( const CORE::CString& key, const CORE::CString& name, const CORE::CString& value, const GUCEF::vector< CORE::CString >* choices )
{GUCEF_TRACE;

    const ASSETCONVERTER::CPackProjectPack* pack = m_session->GetProject().FindPack( m_host->GetShownPack() );
    const bool isOwn = GUCEF_NULL != pack && HasOwnValue( pack->GetConfiguration(), key );
    m_model->AddRow( key, name, value, isOwn ? "this pack" : "preset or profile" );
    m_model->SetEditable( GUCEF_NULL != choices ? *choices : GUCEF::vector< CORE::CString >() );
    if ( isOwn )
        m_model->SetStatus( GUI::SCellContent::STATUS_ATTENTION );
}
/*-------------------------------------------------------------------------*/

void
CPackConfigurationForm::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model || GUCEF_NULL == m_host )
        return;
    const ASSETCONVERTER::CPackProject& project = m_session->GetProject();
    const ASSETCONVERTER::CPackProjectPack* pack = project.FindPack( m_host->GetShownPack() );
    CWorkbenchWidgets::SetText( m_title, GUCEF_NULL != pack ? "Configuration of the pack " + pack->GetId() : CORE::CString( "Select a pack" ) );
    m_model->Begin();
    if ( GUCEF_NULL != pack )
    {
        // the values for the shown variant, or the first one the pack is built for
        CORE::CString::StringVector names;
        project.GetVariantNames( names );
        CORE::CString shown = m_host->GetShownVariant();
        CORE::CString target;
        CORE::CString variantId;
        for ( size_t n=0; n<names.size() && shown.IsNULLOrEmpty(); ++n )
            if ( ASSETCONVERTER::CPackProjectVariantSelector::SplitVariantName( names[ n ], target, variantId ) && pack->IsBuiltFor( target, variantId ) )
                shown = names[ n ];
        target.Clear();
        variantId.Clear();
        ASSETCONVERTER::CPackProjectVariantSelector::SplitVariantName( shown, target, variantId );
        const ASSETCONVERTER::CPackProjectVariant* variant = project.FindVariant( target, variantId );
        ASSETCONVERTER::CPlatformProfile profile;
        CORE::CString digest;
        ASSETCONVERTER::TPackProjectProblemVector problems;
        if ( GUCEF_NULL != variant )
            ASSETCONVERTER::CPlatformProfileResolver( m_session->GetProfiles() ).ResolveVariant( *variant, profile, digest, problems );
        ASSETCONVERTER::CPackBuildConfiguration values;
        ASSETCONVERTER::CPackBuildConfigurationResolver::Resolve( project, *pack, target, variantId, profile, values, problems );

        const GUCEF::vector< CORE::CString > free;
        const GUCEF::vector< CORE::CString > answers = MakeChoices( "true false" );
        m_model->AddGroup( "Pack" );
        m_model->AddRow( "id", "Name", pack->GetId() );
        m_model->SetEditable( free );
        CORE::CString selectors;
        for ( size_t v=0; v<pack->GetVariants().size(); ++v )
            selectors += ( v > 0 ? ", " : "" ) + pack->GetVariants()[ v ];
        m_model->AddRow( "variants", "Built for", selectors, "desktop/*, */high or *" );
        m_model->SetEditable( free );
        m_model->AddRow( "outputName", "File name", pack->GetOutputName().IsNULLOrEmpty() ? CORE::CString() : pack->GetOutputName(), pack->MakeOutputName( project.GetName(), target, variantId ) );
        m_model->SetEditable( free );
        AddValue( "creator", "Creator", values.GetCreator(), GUCEF_NULL );
        const GUCEF::vector< CORE::CString > kinds = MakeChoices( "guppack folder" );
        AddValue( "outputKind", "Output", values.GetOutputKind(), &kinds );
        CORE::CString::StringVector presets;
        ASSETCONVERTER::CPackBuildConfigurationResolver::GetPresetNames( presets );
        const GUCEF::vector< CORE::CString > presetChoices( presets.begin(), presets.end() );
        const CORE::CString preset = ASSETCONVERTER::CPackProject::ReadText( pack->GetConfiguration(), "extends" );
        AddValue( "extends", "Preset", preset.IsNULLOrEmpty() ? CORE::CString( "protected-default" ) : preset, &presetChoices );

        m_model->AddGroup( "Protection" );
        const GUCEF::vector< CORE::CString > protections = MakeChoices( "open signed protected protectedHidden" );
        AddValue( "security.profile", "Protection", ASSETCONVERTER::PackProtectionToString( values.GetSecurity().GetProtection() ), &protections );
        AddValue( "security.signing.key", "Signing key", values.GetSecurity().GetSigningKey(), GUCEF_NULL );
        if ( !values.GetSecurity().GetSigningPublicKey().IsNULLOrEmpty() )
            m_model->AddRow( CORE::CString::Empty, "Public part", values.GetSecurity().GetSigningPublicKey() );
        AddValue( "security.content.key", "Content key", values.GetSecurity().GetContentKey(), GUCEF_NULL );
        if ( !values.GetSecurity().GetContentKeyId().IsNULLOrEmpty() )
            m_model->AddRow( CORE::CString::Empty, "Content key id", values.GetSecurity().GetContentKeyId() );
        AddValue( "security.development", "Development keys", values.GetSecurity().IsDevelopment() ? "true" : "false", &answers );

        m_model->AddGroup( "Compression" );
        const GUCEF::vector< CORE::CString > codecs = MakeChoices( "store zstd lz4 zlib" );
        const GUCEF::vector< CORE::CString > scopes = MakeChoices( "block stream" );
        AddValue( "compression.codec", "Codec", values.GetDefaultCodec(), &codecs );
        AddValue( "compression.level", "Level", CORE::Int32ToString( values.GetDefaultLevel() ), GUCEF_NULL );
        AddValue( "compression.scope", "Scope", values.GetDefaultScope().IsNULLOrEmpty() ? CORE::CString( "block" ) : values.GetDefaultScope(), &scopes );
        const bool hasRules = HasOwnValue( pack->GetConfiguration(), "compression.rules" );
        for ( size_t r=0; r<values.GetCompressionRules().size(); ++r )
        {
            const ASSETCONVERTER::CPackBuildCompressionRule& rule = values.GetCompressionRules()[ r ];
            CORE::CString spec = 0 != rule.GetLevel() ? rule.GetCodec() + ":" + CORE::Int32ToString( rule.GetLevel() ) : rule.GetCodec();
            if ( !rule.GetScope().IsNULLOrEmpty() )
                spec += ":" + rule.GetScope();
            m_model->AddRow( RulePrefix + CORE::UInt32ToString( (UInt32) r ), RuleSubject( rule ), spec, hasRules ? "this pack" : "preset or profile" );
            m_model->SetEditable( free );
            if ( hasRules )
                m_model->SetStatus( GUI::SCellContent::STATUS_ATTENTION );
        }
        m_model->AddRow( CORE::CString( RulePrefix ) + "new", "New rule", CORE::CString::Empty, "image, *.gupimg = zstd:19:stream" );
        m_model->SetEditable( free );

        m_model->AddGroup( "Layout" );
        AddValue( "maxVolumeSize", "Largest file in bytes", CORE::UInt64ToString( values.GetMaxVolumeSize() ), GUCEF_NULL );
        AddValue( "blockSizeLog2", "Block size, power of 2", CORE::UInt32ToString( values.GetBlockSizeLog2() ), GUCEF_NULL );
        AddValue( "alignment", "Alignment", CORE::UInt32ToString( values.GetAlignment() ), GUCEF_NULL );
        AddValue( "solidSmallEntries", "Small files together", values.UsesSolidSmallEntries() ? "true" : "false", &answers );
        AddValue( "contentDefinedChunks", "Chunks that suit updates", values.UsesContentDefinedChunks() ? "true" : "false", &answers );

        m_model->AddGroup( "Lies over another pack" );
        AddValue( "overlay.base", "Pack id", values.GetOverlayBase(), GUCEF_NULL );
        if ( !values.GetOverlayBase().IsNULLOrEmpty() )
            AddValue( "overlay.rootDigest", "Digest", values.GetOverlayRootDigest(), GUCEF_NULL );

        m_model->AddGroup( "Outputs" );
        for ( size_t n=0; n<names.size(); ++n )
        {
            if ( !ASSETCONVERTER::CPackProjectVariantSelector::SplitVariantName( names[ n ], target, variantId ) || !pack->IsBuiltFor( target, variantId ) )
                continue;
            CORE::CString id;
            for ( size_t o=0; o<pack->GetOutputs().size(); ++o )
                if ( pack->GetOutputs()[ o ].GetVariant() == names[ n ] )
                    id = pack->GetOutputs()[ o ].GetPackId() + ", generation " + CORE::UInt64ToString( pack->GetOutputs()[ o ].GetGeneration() );
            m_model->AddRow( CORE::CString::Empty, names[ n ], pack->MakeOutputName( project.GetName(), target, variantId ), id );
        }
        for ( size_t p=0; p<problems.size(); ++p )
        {
            m_model->AddRow( CORE::CString::Empty, "Problem", problems[ p ].GetText() );
            m_model->SetStatus( GUI::SCellContent::STATUS_NEGATIVE );
        }
    }
    m_model->End();
    m_signingKey->SetEnabled( GUCEF_NULL != pack );
    m_contentKey->SetEnabled( GUCEF_NULL != pack );
    m_reset->SetEnabled( GUCEF_NULL != pack );
    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

bool
CPackConfigurationForm::OnValueEdited( CPackValueTableModel& model, const CORE::CString& key, const CORE::CString& value, CORE::CString& message )
{GUCEF_TRACE;

    return SetValue( key, value, message );
}
/*-------------------------------------------------------------------------*/

bool
CPackConfigurationForm::SetValue( const CORE::CString& key, const CORE::CString& value, CORE::CString& message )
{GUCEF_TRACE;

    const ASSETCONVERTER::CPackProjectPack* pack = GUCEF_NULL != m_host ? m_session->GetProject().FindPack( m_host->GetShownPack() ) : GUCEF_NULL;
    if ( GUCEF_NULL == pack || key.IsNULLOrEmpty() )
        return false;
    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* operation = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    operation->SetAttribute( "set", CORE::CString( "pack" ) );
    operation->SetAttribute( "id", pack->GetId() );
    CORE::CDataNode* change = operation->AddChild( "value", GUCEF_DATATYPE_OBJECT );
    if ( "id" == key )
    {
        if ( value.IsNULLOrEmpty() || value == pack->GetId() )
            return value == pack->GetId();
        change->SetAttribute( "id", value );
        if ( !m_session->EditProject( operations, message ) )
            return false;
        m_host->SelectPack( value );
        return true;
    }
    if ( "variants" == key )
    {
        const CORE::CString::StringVector parts = value.ParseElements( ',', false );
        CORE::CString::StringVector selectors;
        for ( size_t p=0; p<parts.size(); ++p )
        {
            const CORE::CString selector = parts[ p ].Trim( true ).Trim( false );
            if ( selector.IsNULLOrEmpty() )
                continue;
            if ( !ASSETCONVERTER::CPackProjectVariantSelector::IsValid( selector ) )
            {
                message = "\"" + selector + "\" names no variants: use target/variant, target/*, */variant or */*";
                return false;
            }
            selectors.push_back( selector );
        }
        if ( selectors.empty() )
            selectors.push_back( "*/*" );
        ASSETCONVERTER::CPackProject::WriteTextList( *change, "variants", selectors );
        return m_session->EditProject( operations, message );
    }
    if ( "outputName" == key )
    {
        CPackValueTableModel::SetPatchValue( *change, key, value, true );
        return m_session->EditProject( operations, message );
    }
    CORE::CDataNode* configuration = change->AddChild( "configuration", GUCEF_DATATYPE_OBJECT );
    if ( 0 != key.HasSubstr( RulePrefix, true ) )
    {
        const bool isText = "creator" == key || 0 == key.HasSubstr( "overlay.", true ) || "security.signing.key" == key || "security.content.key" == key;
        CPackValueTableModel::SetPatchValue( *configuration, key, value, isText );
        return m_session->EditProject( operations, message );
    }
    // a list is replaced as a whole: the rules that are shown with the change
    ASSETCONVERTER::CPackBuildConfiguration values;
    ASSETCONVERTER::TPackProjectProblemVector problems;
    ASSETCONVERTER::CPackBuildConfigurationResolver::Resolve( m_session->GetProject(), *pack, CORE::CString::Empty, CORE::CString::Empty, ASSETCONVERTER::CPlatformProfile(), values, problems );
    const CORE::CString which = key.SubstrFromRange( 5, key.Length() );
    if ( "new" == which )
    {
        if ( value.IsNULLOrEmpty() )
            return true;
        ASSETCONVERTER::CPackBuildCompressionRule rule;
        if ( !ParseRule( value, rule ) )
        {
            message = "A rule is kinds of items or paths and a codec: image, texts/* = zstd:9";
            return false;
        }
        values.GetCompressionRules().push_back( rule );
    }
    else
    {
        const size_t index = CORE::StringToUInt32( which );
        if ( index >= values.GetCompressionRules().size() )
            return false;
        if ( value.IsNULLOrEmpty() )
            values.GetCompressionRules().erase( values.GetCompressionRules().begin() + index );
        else
        if ( !ParseCodec( value, values.GetCompressionRules()[ index ] ) )
        {
            message = "A codec is store, zstd, lz4 or zlib, with optional level and scope as in zstd:19:stream";
            return false;
        }
    }
    CORE::CDataNode* rules = configuration->AddChild( "compression", GUCEF_DATATYPE_OBJECT )->AddChild( "rules", GUCEF_DATATYPE_ARRAY );
    for ( size_t r=0; r<values.GetCompressionRules().size(); ++r )
        values.GetCompressionRules()[ r ].Serialize( *rules->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    return m_session->EditProject( operations, message );
}
/*-------------------------------------------------------------------------*/

bool
CPackConfigurationForm::CreateKey( bool isSigningKey )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_host || m_host->GetShownPack().IsNULLOrEmpty() )
        return false;
    CORE::CDataNode arguments( "arguments", GUCEF_DATATYPE_OBJECT );
    arguments.SetAttribute( "pack", m_host->GetShownPack() );
    arguments.SetAttribute( "purpose", CORE::CString( isSigningKey ? "signing" : "content" ) );
    arguments.SetAttribute( "development", true );
    arguments.SetAttribute( "apply", true );
    ASSETCONVERTER::CPackProjectOperationResult result;
    const bool success = m_session->RunOperation( ASSETCONVERTER::CPackProjectOperations::KeyCreate, arguments, CPackProjectSession::AuthorUser, result );
    m_session->Tell( success ? CORE::CString( isSigningKey ? "A signing key was made in the credential store" : "A content key was made in the credential store" ) : result.GetMessage() );
    return success;
}
/*-------------------------------------------------------------------------*/

void
CPackConfigurationForm::OnButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier != m_reset )
    {
        CreateKey( notifier == m_signingKey );
        return;
    }
    const Int32 row = m_grid->GetCursorRow();
    const CORE::CString key = row >= 0 ? m_model->GetKey( (UInt32) row ) : CORE::CString();
    CORE::CString message;
    if ( key.IsNULLOrEmpty() || "id" == key )
        return;
    // the rules are one value
    const bool isRule = 0 == key.HasSubstr( RulePrefix, true );
    if ( !SetValue( isRule ? CORE::CString( "compression.rules" ) : key, CORE::CString::Empty, message ) )
        m_session->Tell( message );
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackConfigurationForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackConfigurationForm";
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
