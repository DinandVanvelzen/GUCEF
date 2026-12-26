/*
 *  AssetConverterLib: the manifest of a pack: what to convert, how, and where to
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

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CAssetPackManifest.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetPackManifest::AutoImporter = "auto";
const CORE::CString CAssetPackManifest::AnySourceFormat = "*";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetPackManifest::CAssetPackManifest( void )
    : m_id()
    , m_title()
    , m_store()
    , m_licenceRecord()
    , m_licenceFolder()
    , m_source()
    , m_importer( AutoImporter )
    , m_include()
    , m_exclude()
    , m_assets()
    , m_rules( "rules", GUCEF_DATATYPE_OBJECT )
    , m_nameHints()
    , m_presets()
    , m_overrides()
    , m_postProcessors()
    , m_hasValidators( false )
    , m_validators()
    , m_exporter( "gltf" )
    , m_intermediate( "intermediate" )
    , m_output( "out" )
    , m_outputResourcePath()
    , m_cookTargets()
    , m_cookProfiles()
    , m_targetOutputs()
    , m_manifestFolder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetPackManifest::Load( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDataNode node;
    if ( !CCanonicalJson::Load( vfsPath, node ) )
        return false;
    if ( !Deserialize( node ) )
        return false;
    m_manifestFolder = CVfsPaths::FolderOf( vfsPath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackManifest::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "id", m_id );
    node.SetAttribute( "title", m_title );
    node.SetAttribute( "store", m_store );
    node.SetAttribute( "licenceRecord", m_licenceRecord );
    if ( !m_licenceFolder.IsNULLOrEmpty() )
        node.SetAttribute( "licenceFolder", m_licenceFolder );
    node.SetAttribute( "source", m_source );
    node.SetAttribute( "importer", m_importer );
    node.SetValuesOfChildByName( "include", m_include );
    node.SetValuesOfChildByName( "exclude", m_exclude );
    node.SetValuesOfChildByName( "assets", m_assets );
    CORE::CDataNode* rulesNode = node.AddChild( m_rules );
    rulesNode->SetName( "rules" );
    if ( !m_nameHints.IsNULLOrEmpty() )
        node.SetAttribute( "nameHints", m_nameHints );
    CORE::CDataNode* presetList = node.AddChild( "presets", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_presets.size(); ++i )
        m_presets[ i ].Serialize( *presetList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    if ( !m_overrides.IsNULLOrEmpty() )
        node.SetAttribute( "overrides", m_overrides );
    CORE::CDataNode* stacks = node.AddChild( "postProcessors", GUCEF_DATATYPE_OBJECT );
    TStackMap::const_iterator s = m_postProcessors.begin();
    while ( s != m_postProcessors.end() )
    {
        CORE::CDataNode* stack = stacks->AddChild( (*s).first, GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<(*s).second.size(); ++i )
            (*s).second[ i ].Serialize( *stack->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
        ++s;
    }
    if ( m_hasValidators )
    {
        CORE::CDataNode* list = node.AddChild( "validators", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_validators.size(); ++i )
            m_validators[ i ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    node.SetAttribute( "exporter", m_exporter );
    node.SetAttribute( "intermediate", m_intermediate );
    node.SetAttribute( "output", m_output );
    if ( !m_outputResourcePath.IsNULLOrEmpty() )
        node.SetAttribute( "outputResourcePath", m_outputResourcePath );
    node.SetValuesOfChildByName( "cookTargets", m_cookTargets );
    CORE::CDataNode* profiles = node.AddChild( "cookProfiles", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_cookProfiles.size(); ++i )
        m_cookProfiles[ i ].Serialize( *profiles->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    if ( !m_targetOutputs.empty() )
    {
        CORE::CDataNode* outputs = node.AddChild( "targetOutputs", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_targetOutputs.size(); ++i )
            m_targetOutputs[ i ].Serialize( *outputs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackManifest::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetPackManifest manifest;
    manifest.m_id = node.GetAttributeValueOrChildValueByName( "id" ).AsString();
    if ( manifest.m_id.IsNULLOrEmpty() )
        return false;
    manifest.m_title = node.GetAttributeValueOrChildValueByName( "title" ).AsString();
    manifest.m_store = node.GetAttributeValueOrChildValueByName( "store" ).AsString();
    manifest.m_licenceRecord = node.GetAttributeValueOrChildValueByName( "licenceRecord" ).AsString();
    manifest.m_licenceFolder = node.GetAttributeValueOrChildValueByName( "licenceFolder" ).AsString();
    manifest.m_source = node.GetAttributeValueOrChildValueByName( "source" ).AsString();
    manifest.m_importer = node.GetAttributeValueOrChildValueByName( "importer" ).AsString( AutoImporter );
    node.GetStringListByName( "include", manifest.m_include );
    node.GetStringListByName( "exclude", manifest.m_exclude );
    node.GetStringListByName( "assets", manifest.m_assets );
    const CORE::CDataNode* rulesNode = node.FindChild( "rules" );
    if ( GUCEF_NULL != rulesNode )
        manifest.m_rules = *rulesNode;
    manifest.m_rules.SetName( "rules" );
    manifest.m_nameHints = node.GetAttributeValueOrChildValueByName( "nameHints" ).AsString();

    const CORE::CDataNode* presetList = node.FindChild( "presets" );
    if ( GUCEF_NULL != presetList )
    {
        CORE::CDataNode::const_iterator i = presetList->ConstBegin();
        while ( i != presetList->ConstEnd() )
        {
            CAssetPreset preset;
            if ( preset.Deserialize( *(*i) ) )
                manifest.m_presets.push_back( preset );
            ++i;
        }
    }
    manifest.m_overrides = node.GetAttributeValueOrChildValueByName( "overrides" ).AsString();

    const CORE::CDataNode* stacks = node.FindChild( "postProcessors" );
    if ( GUCEF_NULL != stacks )
    {
        CORE::CDataNode::const_iterator i = stacks->ConstBegin();
        while ( i != stacks->ConstEnd() )
        {
            CPluginStackEntry::TEntryVector stack;
            CPluginStackEntry::DeserializeList( *(*i), stack );
            manifest.m_postProcessors[ (*i)->GetName().Lowercase() ] = stack;
            ++i;
        }
    }
    const CORE::CDataNode* validatorList = node.FindChild( "validators" );
    if ( GUCEF_NULL != validatorList )
    {
        manifest.m_hasValidators = true;
        CPluginStackEntry::DeserializeList( *validatorList, manifest.m_validators );
    }
    manifest.m_exporter = node.GetAttributeValueOrChildValueByName( "exporter" ).AsString( "gltf" );
    manifest.m_intermediate = node.GetAttributeValueOrChildValueByName( "intermediate" ).AsString( "intermediate" );
    manifest.m_output = node.GetAttributeValueOrChildValueByName( "output" ).AsString( "out" );
    manifest.m_outputResourcePath = node.GetAttributeValueOrChildValueByName( "outputResourcePath" ).AsString( CORE::CString::Empty, true );
    node.GetStringListByName( "cookTargets", manifest.m_cookTargets );
    const CORE::CDataNode* profiles = node.FindChild( "cookProfiles" );
    if ( GUCEF_NULL != profiles )
    {
        CORE::CDataNode::const_iterator i = profiles->ConstBegin();
        while ( i != profiles->ConstEnd() )
        {
            CCookProfile profile;
            if ( profile.Deserialize( *(*i) ) )
                manifest.m_cookProfiles.push_back( profile );
            ++i;
        }
    }
    const CORE::CDataNode* outputs = node.FindChild( "targetOutputs" );
    if ( GUCEF_NULL != outputs )
    {
        CORE::CDataNode::const_iterator i = outputs->ConstBegin();
        while ( i != outputs->ConstEnd() )
        {
            CAssetPackTargetOutput targetOutput;
            if ( targetOutput.Deserialize( *(*i) ) )
                manifest.m_targetOutputs.push_back( targetOutput );
            ++i;
        }
    }
    manifest.m_manifestFolder = m_manifestFolder;
    *this = manifest;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPackManifest::ResolvePath( const CORE::CString& path ) const
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    if ( '/' == path[ 0 ] )
        return CVfsPaths::Normalize( path );
    return CVfsPaths::Join( m_manifestFolder, path );
}

/*-------------------------------------------------------------------------*/

CORE::CString CAssetPackManifest::GetSourcePath( void ) const { return ResolvePath( m_source ); }
CORE::CString CAssetPackManifest::GetIntermediatePath( void ) const { return ResolvePath( m_intermediate ); }
CORE::CString CAssetPackManifest::GetOutputPath( void ) const { return ResolvePath( m_output ); }
CORE::CString CAssetPackManifest::GetOverridesPath( void ) const { return ResolvePath( m_overrides ); }

/*-------------------------------------------------------------------------*/

const CAssetPackTargetOutput*
CAssetPackManifest::FindTargetOutput( const CORE::CString& target ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_targetOutputs.size(); ++i )
        if ( m_targetOutputs[ i ].target == target )
            return &m_targetOutputs[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPackManifest::GetTargetOutputPath( const CORE::CString& target, const CORE::CString& defaultOutputDir ) const
{GUCEF_TRACE;

    const CAssetPackTargetOutput* targetOutput = FindTargetOutput( target );
    return GUCEF_NULL == targetOutput ? defaultOutputDir : ResolvePath( targetOutput->output );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPackManifest::GetTargetOutputResourcePath( const CORE::CString& target ) const
{GUCEF_TRACE;

    const CAssetPackTargetOutput* targetOutput = FindTargetOutput( target );
    return GUCEF_NULL == targetOutput ? m_outputResourcePath : targetOutput->outputResourcePath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPackManifest::GetLicenceRecordPath( void ) const
{GUCEF_TRACE;

    if ( m_licenceRecord.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    const CORE::CString folder = m_licenceFolder.IsNULLOrEmpty() ? m_manifestFolder : ResolvePath( m_licenceFolder );
    return CVfsPaths::Join( folder, m_licenceRecord + ".licence.json" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackManifest::IsIncluded( const CORE::CString& assetPath ) const
{GUCEF_TRACE;

    bool included = m_include.empty();
    for ( size_t i=0; i<m_include.size() && !included; ++i )
        included = CORE::CGlobPattern::IsMatch( m_include[ i ], assetPath, false );
    if ( !included )
        return false;
    for ( size_t i=0; i<m_exclude.size(); ++i )
        if ( CORE::CGlobPattern::IsMatch( m_exclude[ i ], assetPath, false ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackManifest::IsAssetSelected( const CORE::CString& assetPath ) const
{GUCEF_TRACE;

    if ( m_assets.empty() )
        return true;
    for ( size_t i=0; i<m_assets.size(); ++i )
        if ( CORE::CGlobPattern::IsMatch( m_assets[ i ], assetPath, false ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackManifest::GetPostProcessorStack( const CORE::CString& sourceFormat, CPluginStackEntry::TEntryVector& stack ) const
{GUCEF_TRACE;

    TStackMap::const_iterator i = m_postProcessors.find( sourceFormat.Lowercase() );
    if ( i == m_postProcessors.end() )
        i = m_postProcessors.find( AnySourceFormat );
    if ( i == m_postProcessors.end() )
        return false;
    stack = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackManifest::GetValidators( CPluginStackEntry::TEntryVector& list ) const
{GUCEF_TRACE;

    if ( m_hasValidators )
    {
        list = m_validators;
        return;
    }
    list.clear();
    list.push_back( CPluginStackEntry( "MissingTextures" ) );
    list.push_back( CPluginStackEntry( "TextureSize" ) );
    list.push_back( CPluginStackEntry( "BoneLimit" ) );
    list.push_back( CPluginStackEntry( "LayerPenetration" ) );
}

/*-------------------------------------------------------------------------*/

void
CAssetPackManifest::GetPackSettings( CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    settings = m_rules;
    settings.SetName( "settings" );
    settings.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !m_nameHints.IsNULLOrEmpty() )
        settings.SetAttribute( "nameHints", m_nameHints );
}

/*-------------------------------------------------------------------------*/

void
CAssetPackManifest::GetCookerRules( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( "layerArrays" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackManifest::HasRule( const CORE::CDataNode& settings, const CORE::CString& ruleName )
{GUCEF_TRACE;

    if ( GUCEF_NULL != settings.FindChild( ruleName ) )
        return true;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = settings.AttributeBegin(); a != settings.AttributeEnd(); ++a )
        if ( (*a).first == ruleName )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetPackManifest::GetProcessingSettings( CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    CAssetPackManifest processing;
    processing.m_id = m_id;
    processing.m_postProcessors = m_postProcessors;
    processing.m_hasValidators = m_hasValidators;
    processing.m_validators = m_validators;
    processing.m_exporter = m_exporter;
    processing.m_cookTargets = m_cookTargets;
    processing.m_cookProfiles = m_cookProfiles;
    CORE::CDataNode full( "processing", GUCEF_DATATYPE_OBJECT );
    processing.Serialize( full );

    settings = CORE::CDataNode( "processing", GUCEF_DATATYPE_OBJECT );
    const char* members[] = { "postProcessors", "validators", "cookTargets", "cookProfiles" };
    for ( UInt32 i=0; i<sizeof( members ) / sizeof( members[ 0 ] ); ++i )
    {
        const CORE::CDataNode* child = full.FindChild( members[ i ] );
        if ( GUCEF_NULL != child )
            settings.AddChild( *child );
    }
    settings.SetAttribute( "exporter", m_exporter );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPackManifest::GetLodPolicy( void ) const
{GUCEF_TRACE;

    const CORE::CDataNode* lod = m_rules.FindChild( "lod" );
    if ( GUCEF_NULL == lod )
        return "auto";
    return lod->GetAttributeValueOrChildValueByName( "policy" ).AsString( "auto" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPackManifest::GetColliderPolicy( void ) const
{GUCEF_TRACE;

    const CORE::CDataNode* colliders = m_rules.FindChild( "colliders" );
    if ( GUCEF_NULL == colliders )
        return "source";
    return colliders->GetAttributeValueOrChildValueByName( "policy" ).AsString( "source" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
