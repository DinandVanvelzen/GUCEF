/*
 *  assetpluginUNITY: the render pipeline of a Unity project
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#include "assetpluginUNITY_CUnityRenderPipeline.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const UrpPackage = "com.unity.render-pipelines.universal";
const char* const HdrpPackage = "com.unity.render-pipelines.high-definition";
const Int32 GraphicsSettingsClassId = 30;
const Int32 QualitySettingsClassId = 47;

/** The VFS path of the file with the name that is in a folder named 'folder' (case ignored); false when the pack has none */
bool
FindInFolder( CUnityProject& project, const CORE::CString& fileName, const CORE::CString& folder, CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CString::StringVector candidates;
    project.GetContext().FindFilesByName( fileName, candidates );
    const CORE::CString needle = ( folder + "/" ).Lowercase();
    for ( size_t c=0; c<candidates.size(); ++c )
        if ( candidates[ c ].Lowercase().HasSubstr( needle ) >= 0 )
        {
            vfsPath = candidates[ c ];
            return true;
        }
    return false;
}

/** The kind of the pipeline asset a reference names; KIND_BUILTIN for no reference, KIND_UNKNOWN for an asset that is not in the pack or not a pipeline asset */
CUnityRenderPipeline::EKind
KindOfReference( CUnityProject& project, const CUnityReference& reference, CORE::CString& assetPath )
{GUCEF_TRACE;

    if ( reference.IsNull() )
        return CUnityRenderPipeline::KIND_BUILTIN;
    CORE::CString path;
    if ( reference.guid.IsNULLOrEmpty() || !project.ResolveGuid( reference.guid, path ) )
        return CUnityRenderPipeline::KIND_UNKNOWN;
    const CUnityYamlFile* file = project.GetYaml( path );
    const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( 114 );
    if ( GUCEF_NULL == document )
        return CUnityRenderPipeline::KIND_UNKNOWN;
    assetPath = path;
    return CUnityRenderPipeline::ClassifyPipelineAsset( document->body );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityRenderPipeline::CUnityRenderPipeline( void )
    : kind( KIND_UNKNOWN )
    , source()
    , pipelineAssetPath()
    , hasUrpPackage( false )
    , hasHdrpPackage( false )
    , qualityLevelsDiffer( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CUnityRenderPipeline::GetKindName( EKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case KIND_BUILTIN: return "builtin";
        case KIND_URP: return "urp";
        case KIND_HDRP: return "hdrp";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityRenderPipeline::IsTargetOf( EKind kind, const CORE::CString& targetType )
{GUCEF_TRACE;

    switch ( kind )
    {
        case KIND_URP: return targetType.HasSubstr( "Universal" ) >= 0;
        case KIND_HDRP: return "HDTarget" == targetType;
        case KIND_BUILTIN: return targetType.HasSubstr( "BuiltIn" ) >= 0;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityRenderPipeline::ManifestHasPackage( const CORE::CString& manifestText, const CORE::CString& packageName )
{GUCEF_TRACE;

    // a JSON member name: "<package>" followed by a colon
    const CORE::CString key = CORE::CString( "\"" ) + packageName + "\"";
    Int32 from = 0;
    while ( from >= 0 && (UInt32) from < manifestText.Length() )
    {
        const Int32 at = manifestText.HasSubstr( key, from, true );
        if ( at < 0 )
            return false;
        UInt32 next = (UInt32) at + key.Length();
        while ( next < manifestText.Length() && ( ' ' == manifestText[ next ] || '\t' == manifestText[ next ] || '\r' == manifestText[ next ] || '\n' == manifestText[ next ] ) )
            ++next;
        if ( next < manifestText.Length() && ':' == manifestText[ next ] )
            return true;
        from = at + 1;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CUnityRenderPipeline::EKind
CUnityRenderPipeline::ClassifyPipelineAsset( const CORE::CDataNode& body )
{GUCEF_TRACE;

    const CORE::CString identifier = CUnityYamlReader::GetString( body, "m_EditorClassIdentifier" );
    if ( identifier.HasSubstr( "HighDefinition" ) >= 0 || identifier.HasSubstr( "HDRenderPipelineAsset" ) >= 0 )
        return KIND_HDRP;
    if ( identifier.HasSubstr( "Universal" ) >= 0 )
        return KIND_URP;
    // the members of the asset: HDRP keeps its settings in 'm_RenderPipelineSettings', URP its renderers in 'm_RendererDataList'
    if ( GUCEF_NULL != body.FindChild( "m_RenderPipelineSettings" ) )
        return KIND_HDRP;
    if ( GUCEF_NULL != body.FindChild( "m_RendererDataList" ) )
        return KIND_URP;
    return KIND_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

CUnityRenderPipeline
CUnityRenderPipeline::Detect( CUnityProject& project )
{GUCEF_TRACE;

    CUnityRenderPipeline result;

    CORE::CString manifestPath;
    if ( FindInFolder( project, "manifest.json", "Packages", manifestPath ) )
    {
        CORE::CString text;
        if ( CUnityProject::LoadText( manifestPath, text ) )
        {
            result.hasUrpPackage = ManifestHasPackage( text, UrpPackage );
            result.hasHdrpPackage = ManifestHasPackage( text, HdrpPackage );
            project.AddDependency( manifestPath );
        }
    }

    // the pipeline asset of the settings
    CORE::CString graphicsPath;
    if ( FindInFolder( project, "GraphicsSettings.asset", "ProjectSettings", graphicsPath ) )
    {
        const CUnityYamlFile* graphics = project.GetYaml( graphicsPath );
        const CUnityYamlDocument* document = GUCEF_NULL == graphics ? GUCEF_NULL : graphics->FindFirstOfClass( GraphicsSettingsClassId );
        if ( GUCEF_NULL != document )
        {
            project.AddDependency( graphicsPath );
            CORE::CString assetPath;
            EKind kind = KindOfReference( project, CUnityReference::Get( document->body, "m_CustomRenderPipeline" ), assetPath );
            CORE::CString origin = KIND_BUILTIN == kind ? "m_CustomRenderPipeline of ProjectSettings/GraphicsSettings.asset is empty" : "m_CustomRenderPipeline of ProjectSettings/GraphicsSettings.asset";

            // the quality level that is current overrides it
            CORE::CString qualityPath;
            if ( FindInFolder( project, "QualitySettings.asset", "ProjectSettings", qualityPath ) )
            {
                const CUnityYamlFile* quality = project.GetYaml( qualityPath );
                const CUnityYamlDocument* settings = GUCEF_NULL == quality ? GUCEF_NULL : quality->FindFirstOfClass( QualitySettingsClassId );
                if ( GUCEF_NULL != settings )
                {
                    project.AddDependency( qualityPath );
                    CUnityYamlReader::TNodeList levels;
                    CUnityYamlReader::GetItems( settings->body.FindChild( "m_QualitySettings" ), levels );
                    const Int32 current = CUnityYamlReader::GetInt32( settings->body, "m_CurrentQuality", 0 );
                    const EKind defaultKind = kind;
                    for ( size_t l=0; l<levels.size(); ++l )
                    {
                        const CUnityReference override = CUnityReference::Get( *levels[ l ], "customRenderPipeline" );
                        CORE::CString levelPath;
                        const EKind levelKind = override.IsNull() ? defaultKind : KindOfReference( project, override, levelPath );
                        if ( KIND_UNKNOWN != levelKind && KIND_UNKNOWN != defaultKind && levelKind != defaultKind )
                            result.qualityLevelsDiffer = true;
                        if ( (Int32) l == current && !override.IsNull() )
                        {
                            kind = levelKind;
                            assetPath = levelPath;
                            origin = "customRenderPipeline of the quality level " + CORE::Int32ToString( current ) + " of ProjectSettings/QualitySettings.asset";
                        }
                    }
                }
            }
            if ( KIND_UNKNOWN != kind )
            {
                result.kind = kind;
                result.source = origin;
                result.pipelineAssetPath = assetPath;
                return result;
            }
        }
    }

    // no pipeline asset in the settings: the packages and the Global Settings assets of the pack
    CORE::CString::StringVector found;
    const bool hasHdrpGlobal = project.GetContext().FindFilesByName( "HDRenderPipelineGlobalSettings.asset", found ) && !found.empty();
    found.clear();
    const bool hasUrpGlobal = project.GetContext().FindFilesByName( "UniversalRenderPipelineGlobalSettings.asset", found ) && !found.empty();
    const bool hdrp = result.hasHdrpPackage || hasHdrpGlobal;
    const bool urp = result.hasUrpPackage || hasUrpGlobal;
    if ( hdrp && !urp )
    {
        result.kind = KIND_HDRP;
        result.source = result.hasHdrpPackage ? "the package com.unity.render-pipelines.high-definition in Packages/manifest.json" : "the HDRenderPipelineGlobalSettings.asset of the pack";
    }
    else
    if ( urp && !hdrp )
    {
        result.kind = KIND_URP;
        result.source = result.hasUrpPackage ? "the package com.unity.render-pipelines.universal in Packages/manifest.json" : "the UniversalRenderPipelineGlobalSettings.asset of the pack";
    }
    return result;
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
