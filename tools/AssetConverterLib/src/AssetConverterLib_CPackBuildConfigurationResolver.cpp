/*
 *  AssetConverterLib: resolves pack configurations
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H
#include "AssetConverterLib_CPackBuildCompressionRule.h"
#define ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCOMPRESSIONRULE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#include "AssetConverterLib_CPackBuildConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#include "AssetConverterLib_CPackProjectPack.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPACK_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOUTPUT_H
#include "AssetConverterLib_CPackProjectOutput.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOUTPUT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOUTPUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#include "AssetConverterLib_CPackProjectVariant.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CPackBuildConfigurationResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The settings that the values "pack" of a profile or of the overrides of a variant change: "codec" and "level" stand beside the other members */
static bool
ApplyProfileValues( const CORE::CDataNode& values, CPackBuildConfiguration& configuration )
{GUCEF_TRACE;

    const CORE::CDataNode* node = values.FindChild( "pack" );
    if ( GUCEF_NULL == node )
        return true;
    const CORE::CString codec = CPackProject::ReadText( *node, "codec" );
    if ( !codec.IsNULLOrEmpty() )
        configuration.SetDefaultCodec( codec );
    configuration.SetDefaultLevel( node->GetAttributeValueOrChildValueByName( "level" ).AsInt32( configuration.GetDefaultLevel() ) );
    return configuration.Deserialize( *node );
}

/*-------------------------------------------------------------------------*/

static void
AddRule( CPackBuildConfiguration& configuration, const char* path, const char* codec )
{GUCEF_TRACE;

    CPackBuildCompressionRule rule;
    rule.GetPaths().push_back( path );
    rule.SetCodec( codec );
    configuration.GetCompressionRules().push_back( rule );
}

/*-------------------------------------------------------------------------*/

/** The values of a preset; false for a name that is none */
static bool
ApplyPreset( const CORE::CString& name, CPackBuildConfiguration& configuration )
{GUCEF_TRACE;

    if ( name == "open" )
        configuration.GetSecurity().SetProtection( PACKPROTECTION_OPEN );
    else
    if ( name == "signed" )
        configuration.GetSecurity().SetProtection( PACKPROTECTION_SIGNED );
    else
    if ( name == "protected-default" )
        configuration.GetSecurity().SetProtection( PACKPROTECTION_PROTECTED );
    else
    if ( name == "protected-hidden" )
        configuration.GetSecurity().SetProtection( PACKPROTECTION_PROTECTED_HIDDEN );
    else
        return false;

    // what is compressed already is stored, block compressed textures still shrink but are read block by block
    AddRule( configuration, "**/*.{ogg,opus,webm,flac,png,jpg,jpeg}", "store" );
    AddRule( configuration, "**/*.{dds,ktx,ktx2}", "zstd" );
    AddRule( configuration, "**/*.guppack", "passthrough" );
    return true;
}

/*-------------------------------------------------------------------------*/

static void
AddProblem( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& variant )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text );
    problem.SetVariant( variant );
    problems.push_back( problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPackBuildConfigurationResolver::GetPresetNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.push_back( "open" );
    names.push_back( "signed" );
    names.push_back( "protected-default" );
    names.push_back( "protected-hidden" );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildConfigurationResolver::Resolve( const CPackProject& project, const CPackProjectPack& pack, const CORE::CString& target, const CORE::CString& variant, const CPlatformProfile& profile, CPackBuildConfiguration& configuration, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    configuration = CPackBuildConfiguration();
    const CORE::CString name = target + "/" + variant;
    const size_t problemsBefore = problems.size();

    CORE::CString preset = CPackProject::ReadText( pack.GetConfiguration(), "extends" );
    if ( preset.IsNULLOrEmpty() )
        preset = "protected-default";
    if ( !ApplyPreset( preset, configuration ) )
        AddProblem( problems, CPackProjectProblem::CodeSchema, "\"" + preset + "\" is not a preset of a pack configuration", name );
    bool readable = ApplyProfileValues( profile.GetDefaults(), configuration );
    readable = configuration.Deserialize( pack.GetConfiguration() ) && readable;
    const CPackProjectVariant* projectVariant = project.FindVariant( target, variant );
    if ( GUCEF_NULL != projectVariant )
        readable = ApplyProfileValues( projectVariant->GetOverrides(), configuration ) && readable;
    if ( !readable )
        AddProblem( problems, CPackProjectProblem::CodeSchema, "The configuration of the pack \"" + pack.GetId() + "\" has a value that cannot be read", name );

    configuration.SetPackName( CORE::StripFileExtention( pack.MakeOutputName( project.GetName(), target, variant ) ) );
    configuration.SetTitleId( project.GetTitleId() );
    if ( configuration.GetCreator().IsNULLOrEmpty() )
        configuration.SetCreator( "GUCEF AssetConverter" );
    for ( size_t i=0; i<pack.GetOutputs().size(); ++i )
    {
        if ( pack.GetOutputs()[ i ].GetVariant() != name )
            continue;
        configuration.SetPackId( pack.GetOutputs()[ i ].GetPackId() );
        configuration.SetGeneration( pack.GetOutputs()[ i ].GetGeneration() );
    }
    if ( configuration.GetPackId().IsNULLOrEmpty() && configuration.GetOutputKind() == "guppack" )
        AddProblem( problems, CPackProjectProblem::CodeOutput, "The pack \"" + pack.GetId() + "\" has no id for the variant \"" + name + "\"", name );
    return problems.size() == problemsBefore;
}

/*-------------------------------------------------------------------------*/

const CPackBuildCompressionRule*
CPackBuildConfigurationResolver::FindRule( const CPackBuildConfiguration& configuration, const CORE::CString& itemType, const CORE::CString& packPath )
{GUCEF_TRACE;

    for ( size_t i=configuration.GetCompressionRules().size(); i>0; --i )
    {
        const CPackBuildCompressionRule& rule = configuration.GetCompressionRules()[ i-1 ];
        bool matches = rule.GetTypes().empty();
        for ( size_t t=0; t<rule.GetTypes().size() && !matches; ++t )
            matches = rule.GetTypes()[ t ] == itemType;
        if ( !matches )
            continue;
        matches = rule.GetPaths().empty();
        for ( size_t p=0; p<rule.GetPaths().size() && !matches; ++p )
            matches = CORE::CGlobPattern::IsMatch( rule.GetPaths()[ p ], packPath, false );
        if ( matches )
            return &rule;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
