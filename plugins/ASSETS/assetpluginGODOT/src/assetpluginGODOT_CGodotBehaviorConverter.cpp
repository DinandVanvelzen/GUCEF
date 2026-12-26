/*
 *  assetpluginGODOT: the behavior trees of a project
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

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTBEEHAVEREADER_H
#include "assetpluginGODOT_CGodotBeehaveReader.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTBEEHAVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTBEEHAVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTDOCUMENT_H
#include "assetpluginGODOT_CGodotDocument.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTDOCUMENT_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTDOCUMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTLIMBOREADER_H
#include "assetpluginGODOT_CGodotLimboReader.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTLIMBOREADER_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTLIMBOREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#include "assetpluginGODOT_CGodotVariant.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H ? */

#include "assetpluginGODOT_CGodotBehaviorConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GODOT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CGodotBehaviorConverter::SettingName = "importBehaviorTrees";

/*-------------------------------------------------------------------------*/

bool
CGodotBehaviorConverter::IsTreeHeader( const CORE::CString& headerLine )
{GUCEF_TRACE;

    return headerLine.HasSubstr( "gd_resource" ) >= 0 && headerLine.HasSubstr( "type=\"BehaviorTree\"" ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
CGodotBehaviorConverter::ImportTreeResource( const CORE::CString& assetPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    scene.m_provenance.sourceEngine = "godot";
    CGodotDocument document;
    if ( !document.Load( context, assetPath ) || GUCEF_NULL == document.GetMainResource() )
    {
        report.AddError( CGodotBehaviorReader::SourceName, assetPath, document.GetProblem().IsNULLOrEmpty() ? CORE::CString( "the file has no resource" ) : document.GetProblem() );
        return false;
    }
    scene.m_provenance.sourceFormatVersion = "format " + CORE::Int32ToString( document.GetFormat() );
    if ( !document.GetUid().IsNULLOrEmpty() )
        scene.m_provenance.sourceId = document.GetUid();
    CGodotBehaviorReader::CWork work( document, context, scene, report );
    return CGodotLimboReader::Import( work, *document.GetMainResource(), ASSETCONVERTER::CVfsPaths::StemOf( assetPath ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CGodotBehaviorConverter::ImportSceneTrees( const CGodotDocument& document, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    CGodotBehaviorReader::CWork work( document, context, scene, report );
    const CORE::CString fileName = ASSETCONVERTER::CVfsPaths::StemOf( document.GetAssetPath() );
    UInt32 count = 0;

    // the player nodes, whose tree is a resource
    CORE::CString::StringSet names;
    const CGodotDocument::TSectionVector& sections = document.GetNodeSections();
    for ( size_t s=0; s<sections.size(); ++s )
    {
        const CORE::CDataNode* tree = CGodotVariant::FindProperty( *sections[ s ], "behavior_tree" );
        const CORE::CDataNode* plan = CGodotVariant::FindProperty( *sections[ s ], "blackboard_plan" );
        if ( GUCEF_NULL == tree && ( GUCEF_NULL == plan || "BTPlayer" != sections[ s ]->GetAttributeValue( "type" ).AsString() ) )
            continue;
        const CORE::CString baseName = fileName + "." + sections[ s ]->GetAttributeValue( "name" ).AsString();
        CORE::CString name = baseName;
        for ( UInt32 n=1; !names.insert( name ).second; ++n )
            name = baseName + "." + CORE::UInt32ToString( n );

        CORE::CString kind, id, type, path, uid;
        const CORE::CDataNode* section = GUCEF_NULL;
        if ( GUCEF_NULL != tree && CGodotVariant::GetReference( tree, kind, id ) )
        {
            if ( "SubResource" == kind )
                section = document.FindSubResource( id );
            else if ( document.GetExtResourceInfo( id, type, path, uid ) )
                report.AddInfo( CGodotBehaviorReader::SourceName, name, "The node runs the behavior tree " + path );
        }
        if ( GUCEF_NULL != section && CGodotLimboReader::Import( work, *section, name ) )
        {
            ++count;
            continue;
        }
        if ( GUCEF_NULL != plan && CGodotVariant::GetReference( plan, kind, id ) && "SubResource" == kind && GUCEF_NULL != document.FindSubResource( id ) && CGodotLimboReader::ImportPlan( work, *document.FindSubResource( id ), name ) )
            report.AddInfo( CGodotBehaviorReader::SourceName, name, "The node sets variables of its behavior tree: they are kept as a blackboard" );
    }

    // the trees that are nodes: a scene without a script of the addon has none
    const CORE::CDataNode* section = document.GetRoot().GetFirstChild();
    bool hasAddon = false;
    for ( ; GUCEF_NULL != section && !hasAddon; section = section->GetNext() )
        hasAddon = section->GetAttributeValue( "path" ).AsString().HasSubstr( "beehave/nodes/" ) >= 0;
    if ( hasAddon )
        count += CGodotBeehaveReader::ImportTrees( work, fileName );
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GODOT */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
