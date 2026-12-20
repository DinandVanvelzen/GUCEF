/*
 *  assetpluginUNITY: the shared part of the behavior tree readers of the Unity formats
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERREADER_H
#include "assetpluginUNITY_CUnityBehaviorDesignerReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORGRAPHREADER_H
#include "assetpluginUNITY_CUnityBehaviorGraphReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORGRAPHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORGRAPHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYNODEASSETTREEREADER_H
#include "assetpluginUNITY_CUnityNodeAssetTreeReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYNODEASSETTREEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYNODEASSETTREEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYNODECANVASREADER_H
#include "assetpluginUNITY_CUnityNodeCanvasReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYNODECANVASREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYNODECANVASREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityBehaviorConverter.h"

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

namespace {

const Int32 ClassMonoBehaviour = 114;

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorConverter::IsTreeAsset( CUnityProject& project, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    // the words that one of the forms has, before the whole file is read as documents
    static const char* const words[] = { "BehaviorGraph", "mBehaviorSource:", "_serializedGraph:", "ootNode:", "oot: {fileID:", "oot:\n" };
    CORE::CString text;
    if ( "asset" != ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ) || !CUnityProject::LoadText( vfsPath, text ) || !text.StartsWith( "%YAML" ) )
        return false;
    bool hasWord = false;
    for ( UInt32 w=0; w<6 && !hasWord; ++w )
        hasWord = GUCEF_NULL != strstr( text.C_String(), words[ w ] );
    const CUnityYamlFile* file = hasWord ? project.GetYaml( vfsPath ) : GUCEF_NULL;
    if ( GUCEF_NULL == file )
        return false;
    for ( UInt32 d=0; d<file->GetDocumentCount(); ++d )
        if ( CUnityBehaviorDesignerReader::IsTreeObject( file->GetDocument( d ).body ) || CUnityNodeCanvasReader::IsTreeObject( file->GetDocument( d ).body ) )
            return true;
    return CUnityBehaviorGraphReader::IsGraphFile( *file ) || CUnityNodeAssetTreeReader::IsTreeFile( *file );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorConverter::ImportTreeAsset( CUnityProject& project, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CUnityYamlFile* file = project.GetYaml( vfsPath );
    if ( GUCEF_NULL == file )
        return false;
    const CORE::CString name = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath );
    if ( CUnityBehaviorGraphReader::IsGraphFile( *file ) )
        return CUnityBehaviorGraphReader::Import( project, *file, name );
    bool hasTree = false;
    UInt32 count = 0;
    for ( UInt32 d=0; d<file->GetDocumentCount(); ++d )
    {
        const CORE::CDataNode& body = file->GetDocument( d ).body;
        const bool isDesigner = CUnityBehaviorDesignerReader::IsTreeObject( body );
        if ( !isDesigner && !CUnityNodeCanvasReader::IsTreeObject( body ) )
            continue;
        // the graphs inside another graph are objects of the same file
        const CORE::CString treeName = 0 == count ? name : name + "." + CORE::UInt32ToString( count );
        ++count;
        if ( isDesigner ? CUnityBehaviorDesignerReader::Import( project, body, treeName ) : CUnityNodeCanvasReader::Import( project, body, treeName ) )
            hasTree = true;
    }
    return 0 == count ? CUnityNodeAssetTreeReader::Import( project, *file, name ) : hasTree;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityBehaviorConverter::ImportComponentTrees( CUnityProject& project, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CUnityYamlFile* file = project.GetYaml( vfsPath );
    if ( GUCEF_NULL == file )
        return 0;
    CUnityYamlFile::TDocumentList components;
    file->GetDocumentsOfClass( ClassMonoBehaviour, components );
    UInt32 count = 0;
    CORE::CString::StringSet names;
    for ( size_t c=0; c<components.size() && !project.IsCancelled(); ++c )
    {
        const CORE::CDataNode& body = components[ c ]->body;
        const bool isDesigner = CUnityBehaviorDesignerReader::IsTreeObject( body );
        if ( !isDesigner && !CUnityNodeCanvasReader::IsTreeObject( body ) )
            continue;
        // a component that uses a tree asset has no tasks of its own
        if ( !CUnityReference::Get( body, "externalBehavior" ).IsNull() )
            continue;
        const CORE::CDataNode* source = body.FindChild( "mBehaviorSource" );
        const CORE::CDataNode* tasks = GUCEF_NULL == source ? GUCEF_NULL : source->FindChild( "mTaskData" );
        CUnityYamlReader::TNodeList types;
        if ( GUCEF_NULL != tasks )
            CUnityYamlReader::GetItems( tasks->FindChild( "types" ), types );
        if ( isDesigner && types.empty() && CUnityYamlReader::GetString( *tasks, "JSONSerialization" ).IsNULLOrEmpty() )
            continue;

        const CUnityYamlDocument* owner = file->FindDocument( CUnityReference::Get( body, "m_GameObject" ).fileId );
        CORE::CString name = GUCEF_NULL == owner ? CORE::CString::Empty : CUnityYamlReader::GetString( owner->body, "m_Name" );
        name = ASSETCONVERTER::CVfsPaths::StemOf( vfsPath ) + "." + ( name.IsNULLOrEmpty() ? CORE::CString( "BehaviorTree" ) : name );
        CORE::CString uniqueName = name;
        for ( UInt32 n=1; !names.insert( uniqueName ).second; ++n )
            uniqueName = name + "." + CORE::UInt32ToString( n );
        if ( isDesigner ? CUnityBehaviorDesignerReader::Import( project, body, uniqueName ) : CUnityNodeCanvasReader::Import( project, body, uniqueName ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
