/*
 *  AssetConverterLib: the picture or the sound in the converted source of a pack build step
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

#ifndef ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H
#include "AssetConverterLib_CAssetSoundEmitter.h"
#define ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H
#endif /* ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildMediaInput.h"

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

namespace {

/** The first asset of the intermediate: the source itself. NULL when the input is no intermediate */
const CORE::CDataNode*
GetAsset( const CPackBuildStepContext& context )
{GUCEF_TRACE;

    if ( context.GetInputResults().empty() )
        return GUCEF_NULL;
    const CORE::CDataNode* assets = context.GetInputResults().front().GetDetails().FindChild( "assets" );
    return GUCEF_NULL != assets ? assets->GetFirstChild() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
LoadSidecar( const CPackBuildStepContext& context, CORE::CString& folder, CORE::CString& name, CORE::CDataNode& sidecar, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNode* asset = GetAsset( context );
    if ( GUCEF_NULL == asset || context.GetInputFolders().empty() || context.GetInputFolders().front().IsNULLOrEmpty() )
    {
        problem = "The source is not converted";
        return false;
    }
    folder = context.GetInputFolders().front();
    name = CPackProject::ReadText( *asset, "path" );
    const CORE::CString path = CConversionSidecar::GetPath( folder, name );
    if ( !CCanonicalJson::Load( path, sidecar ) )
    {
        problem = "The sidecar \"" + path + "\" of the converted source cannot be read";
        return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPackBuildMediaInput::IsConverted( const CPackBuildStepContext& context )
{GUCEF_TRACE;

    return GUCEF_NULL != GetAsset( context );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMediaInput::FindPicture( const CPackBuildStepContext& context, CAssetTexture& texture, CORE::CString& path, CORE::CString& problem )
{GUCEF_TRACE;

    texture = CAssetTexture();
    path.Clear();
    CORE::CString folder;
    CORE::CString name;
    CORE::CDataNode sidecar;
    if ( !LoadSidecar( context, folder, name, sidecar, problem ) )
        return false;
    const CORE::CDataNode* textures = sidecar.FindChild( "textures" );
    const UInt32 count = GUCEF_NULL != textures ? (UInt32) textures->GetNrOfDirectChildNodes() : 0;
    if ( 1 != count )
    {
        problem = "\"" + name + "\" holds " + CORE::UInt32ToString( count ) + " pictures: a texture is made of a source with one";
        return false;
    }
    if ( !texture.Deserialize( *textures->GetFirstChild() ) || texture.IsCube() || texture.m_bakedPath.IsNULLOrEmpty() )
    {
        problem = "The picture of \"" + name + "\" is no plain picture";
        return false;
    }
    path = CConversionSidecar::LocateFile( folder, texture.m_bakedPath );
    if ( path.IsNULLOrEmpty() )
        problem = "The picture \"" + texture.m_bakedPath + "\" of \"" + name + "\" is not there";
    return !path.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMediaInput::IsLinear( const CORE::CDataNode& settings, const CAssetTexture& texture )
{GUCEF_TRACE;

    const CORE::CString named = CPackProject::ReadText( settings, "colourSpace" );
    return named.IsNULLOrEmpty() ? IMAGE::COLOURSPACE_LINEAR == texture.GetColourSpace() : "linear" == named;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMediaInput::FindFile( const CPackBuildStepContext& context, const CORE::CString& placeName, CORE::CString& path, CORE::CString& problem )
{GUCEF_TRACE;

    path.Clear();
    const CORE::CDataNode* asset = GetAsset( context );
    if ( GUCEF_NULL == asset || context.GetInputFolders().empty() || context.GetInputFolders().front().IsNULLOrEmpty() )
    {
        problem = "The source is not converted";
        return false;
    }
    CORE::CString ending = "." + CVfsPaths::ExtensionOf( placeName );
    if ( ".json" == ending )
        ending = "." + CVfsPaths::ExtensionOf( CVfsPaths::WithoutExtension( placeName ) ) + ending;
    CORE::CString::StringVector files;
    CORE::CString::StringVector found;
    CPackProject::ReadTextList( *asset, "files", files );
    if ( CRigMappingLookup::FileSuffix == ending )
    {
        // the converter writes the mapping it made itself as a proposal: the clips of the rig are in the roles it gave the bones, so it is the mapping
        bool hasMapping = false;
        for ( size_t f=0; f<files.size() && !hasMapping; ++f )
            hasMapping = files[ f ].EndsWith( ending );
        if ( !hasMapping )
            ending = CRigMappingLookup::ProposalSuffix;
    }
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !files[ f ].EndsWith( ending ) )
            continue;
        if ( CVfsPaths::NameOf( files[ f ] ) == placeName )
        {
            found.assign( 1, files[ f ] );
            break;
        }
        found.push_back( files[ f ] );
    }
    if ( 1 != found.size() )
    {
        CORE::CString names;
        for ( size_t f=0; f<found.size(); ++f )
            names += ( names.IsNULLOrEmpty() ? "" : ", " ) + CVfsPaths::NameOf( found[ f ] );
        problem = "The conversion of \"" + CPackProject::ReadText( *asset, "path" ) + "\" " +
                  ( found.empty() ? "made no \"" + ending + "\" file" : "made several \"" + ending + "\" files and none is named \"" + placeName + "\": " + names );
        return false;
    }
    path = CVfsPaths::Join( context.GetInputFolders().front(), found[ 0 ] );
    if ( CRigMappingLookup::ProposalSuffix != ending )
        return true;
    CORE::CDataNode proposal;
    const bool isRead = CCanonicalJson::Load( path, proposal );
    const CORE::CDataNode* facts = isRead ? proposal.FindChild( "proposal" ) : GUCEF_NULL;
    if ( GUCEF_NULL != facts && facts->GetAttributeValueOrChildValueByName( "accepted" ).AsBool( false, true ) )
        return true;
    problem = "The mapping the converter proposes for the rig of \"" + CPackProject::ReadText( *asset, "path" ) + "\" is " + ( isRead ? "not good enough to use: write one beside the source" : "not readable" );
    path.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMediaInput::FindSound( const CPackBuildStepContext& context, CORE::CString& path, CORE::CString& problem )
{GUCEF_TRACE;

    path.Clear();
    CORE::CString folder;
    CORE::CString name;
    CORE::CDataNode sidecar;
    if ( !LoadSidecar( context, folder, name, sidecar, problem ) )
        return false;
    CAssetAudioEffect::TAudioEffectVector effects;
    if ( !CConversionSidecar::ReadAudioEffects( sidecar, effects, folder ) )
    {
        problem = "The sounds of \"" + name + "\" cannot be read from its sidecar";
        return false;
    }
    CORE::CString::StringSet files;
    for ( size_t e=0; e<effects.size(); ++e )
    {
        GUCEF::vector< CORE::CString > clips;
        effects[ e ].definition.GetClips( clips );
        files.insert( clips.begin(), clips.end() );
    }
    if ( 1 != files.size() )
    {
        problem = "\"" + name + "\" holds " + CORE::UInt32ToString( (UInt32) files.size() ) + " sound files: a sound is made of a source with one";
        return false;
    }
    path = *files.begin();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
