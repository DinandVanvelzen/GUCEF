/*
 *  AssetConverterLib_TestApp: Tests of the references in index files: codecs, path map and rewriting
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#include "TestPackBuildReferences.h"

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

CORE::CDynamicBuffer
MakeBuffer( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    if ( text.ByteSize() > 1 )
        buffer.Append( text.C_String(), text.ByteSize() - 1, true );
    return buffer;
}

/*-------------------------------------------------------------------------*/

CORE::CString
TextOf( const CORE::CDynamicBuffer& buffer )
{GUCEF_TRACE;

    if ( 0 == buffer.GetDataSize() )
        return CORE::CString::Empty;
    return CIPackBuildReferenceCodec::ToText( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

void
AddItem( CPackProject& project, const CORE::CString& id, const CORE::CString& assetPath, const CORE::CString& type, const CORE::CString& packPath, bool required = true )
{GUCEF_TRACE;

    CPackProjectItem item;
    item.SetId( id );
    item.SetType( type );
    item.SetIsRequired( required );
    item.GetLink().SetMount( "src" );
    item.GetLink().SetAssetPath( assetPath );
    CPackProjectPlacement placement;
    placement.SetPackId( "base" );
    placement.SetPath( packPath );
    item.GetPlacements().push_back( placement );
    project.GetItems().push_back( item );
}

/*-------------------------------------------------------------------------*/

CPackProjectIndexReference
Reference( const CORE::CString& select, const CORE::CString& form = CORE::CString::Empty )
{GUCEF_TRACE;

    CPackProjectIndexReference reference;
    reference.SetSelect( select );
    reference.SetForm( form );
    return reference;
}

/*-------------------------------------------------------------------------*/

/** the path map of the project: every item at the path of its placement, apart from those left out */
CPackBuildPathMap
MakePathMap( const CPackProject& project, const CORE::CString::StringSet& leftOut = CORE::CString::StringSet() )
{GUCEF_TRACE;

    CPackBuildPlan plan;
    CPackBuildPlanOutput output;
    output.SetPackId( "base" );
    output.SetVariant( "desktop/modern" );
    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        if ( leftOut.find( project.GetItems()[ i ].GetId() ) != leftOut.end() )
            continue;
        for ( size_t p=0; p<project.GetItems()[ i ].GetPlacements().size(); ++p )
        {
            CPackBuildPlanEntry entry;
            entry.SetItemId( project.GetItems()[ i ].GetId() );
            entry.SetPackPath( project.GetItems()[ i ].GetPlacements()[ p ].GetPath() );
            output.GetEntries().push_back( entry );
        }
    }
    plan.GetOutputs().push_back( output );

    CPackBuildPathMap map;
    TPackProjectProblemVector problems;
    map.Build( project, plan, "desktop/modern", problems );
    return map;
}

/*-------------------------------------------------------------------------*/

/** pictures and sounds whose endings change and a file that moves; "extra" is optional */
CPackProject
MakeProject( void )
{GUCEF_TRACE;

    CPackProject project;
    CPackProjectPack pack;
    pack.SetId( "base" );
    project.GetPacks().push_back( pack );
    CPackProjectMount mount;
    mount.SetName( "src" );
    mount.SetKind( PACKMOUNTKIND_FOLDER );
    project.GetMounts().push_back( mount );

    AddItem( project, "click", "art/sounds/click.wav", "audio", "sounds/click.ogg" );
    AddItem( project, "checker", "art/pictures/checker.png", "image", "gfx/checker.dds" );
    AddItem( project, "extra", "art/pictures/extra.png", "image", "pictures/extra.png", false );
    AddItem( project, "index", "art/tables/index.json", "data", "tables/index.json" );
    return project;
}

/*-------------------------------------------------------------------------*/

CPackProjectIndex
MakeIndex( const CORE::CString& codec )
{GUCEF_TRACE;

    CPackProjectIndex index;
    index.SetId( "main" );
    index.SetItemId( "index" );
    index.SetCodec( codec );
    CPackProjectIndexRoot root;
    root.SetName( "art" );
    root.SetSource( "src:/art" );
    index.GetRoots().push_back( root );
    index.GetIgnoreRoots().push_back( "legacy" );
    return index;
}

/*-------------------------------------------------------------------------*/

bool
Rewrite( const CPackProject& project, const CPackProjectIndex& index, const CORE::CString& source, const CPackBuildPathMap& map, CORE::CString& result, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CDynamicBuffer input = MakeBuffer( source );
    CORE::CDynamicBuffer output;
    problems.clear();
    const bool ok = CPackBuildReferenceRewriter().Rewrite( project, index, input, map, output, problems );
    result = TextOf( output );
    for ( size_t i=0; i<problems.size(); ++i )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Reference problem: " << problems[ i ].GetText() << " at " << problems[ i ].GetPlace() );
    return ok && TextOf( input ) == source;
}

/*-------------------------------------------------------------------------*/

bool
HasProblem( const TPackProjectProblemVector& problems, EPackProblemSeverity severity, const CORE::CString& place, const CORE::CString& textPart )
{GUCEF_TRACE;

    for ( size_t i=0; i<problems.size(); ++i )
        if ( problems[ i ].GetSeverity() == severity && problems[ i ].GetPlace() == place && problems[ i ].GetText().HasSubstr( textPart ) >= 0 &&
             problems[ i ].GetCode() == CPackProjectProblem::CodeReference )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackBuildReferenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackBuildReferences" );

    GUCEF_TESTFW_TESTCASE( "A form splits a value and joins the parts again; a selection is a path of names" )
    try
    {
        CPackBuildReferenceForm form;
        CORE::CString reason;
        ASSERT_TRUE( form.Parse( "{root}:{path}[?{rest}]", reason ) );
        CORE::CDataNode parts;
        ASSERT_TRUE( form.Split( "art:a/b.png?x=1&y=2", parts ) );
        ASSERT_TRUE( parts.GetAttributeValue( "root" ).AsString() == "art" );
        ASSERT_TRUE( parts.GetAttributeValue( "path" ).AsString() == "a/b.png" );
        ASSERT_TRUE( parts.GetAttributeValue( "rest" ).AsString() == "x=1&y=2" );
        parts.SetAttribute( "path", CORE::CVariant( CORE::CString( "c.dds" ) ) );
        CORE::CString value;
        ASSERT_TRUE( form.Join( parts, value ) );
        ASSERT_TRUE( value == "art:c.dds?x=1&y=2" );
        CORE::CDataNode plain;
        ASSERT_TRUE( form.Split( "art:a.png", plain ) );
        ASSERT_FALSE( plain.IsAttribute( "rest" ) );
        ASSERT_TRUE( form.Join( plain, value ) && value == "art:a.png" );
        ASSERT_FALSE( form.Split( "a.png", plain ) );

        ASSERT_TRUE( form.Parse( "{path}[.cached]", reason ) );
        ASSERT_TRUE( form.Split( "a.png.cached", plain ) && plain.GetAttributeValue( "path" ).AsString() == "a.png" );
        ASSERT_TRUE( form.Join( plain, value ) && value == "a.png.cached" );

        ASSERT_FALSE( form.Parse( "{root}", reason ) );
        ASSERT_FALSE( form.Parse( "{root}{path}", reason ) );
        ASSERT_FALSE( form.Parse( "[{path}]", reason ) );
        ASSERT_FALSE( form.Parse( "{path", reason ) );

        CPackBuildReferenceSelector selector;
        ASSERT_TRUE( selector.Parse( "a/*/@b", reason ) );
        ASSERT_TRUE( 3 == selector.GetSegments().size() );
        ASSERT_FALSE( selector.Parse( "a//b", reason ) );
        ASSERT_FALSE( selector.Parse( "@a/b", reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JSON: changed endings, a moved file, parameters and an ignored root kept, two fields per entry, everything else unchanged" )
    try
    {
        const CPackProject project = MakeProject();
        CPackProjectIndex index = MakeIndex( "json" );
        index.GetReferences().push_back( Reference( "entries/*/image", "{root}:{path}[?{rest}]" ) );
        index.GetReferences().push_back( Reference( "entries/*/sound", "{root}:{path}[?{rest}]" ) );

        const CORE::CString source =
            "{\n  \"zeta\": 1.50,\n  \"entries\": {\n"
            "    \"b\": { \"image\": \"art:pictures/checker.png?hotx=3&hoty=3\", \"sound\": \"art:sounds/click.wav\", \"n\": null },\n"
            "    \"a\": { \"sound\": \"legacy:SOUND/1024\", \"image\": \"art:pictures\\/extra.png\", \"flag\": true }\n"
            "  },\n  \"alpha\": [ 3, 2 ]\n}\n";
        const CORE::CString expected =
            "{\n  \"zeta\": 1.50,\n  \"entries\": {\n"
            "    \"b\": { \"image\": \"art:gfx/checker.dds?hotx=3&hoty=3\", \"sound\": \"art:sounds/click.ogg\", \"n\": null },\n"
            "    \"a\": { \"sound\": \"legacy:SOUND/1024\", \"image\": \"art:pictures\\/extra.png\", \"flag\": true }\n"
            "  },\n  \"alpha\": [ 3, 2 ]\n}\n";

        // the roots put the source folder "art" at the root of the pack
        CORE::CString result;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( Rewrite( project, index, source, MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( problems.empty() );
        ASSERT_TRUE( result == expected );

        // a root that stands for a folder of the pack
        CPackProjectIndex below( index );
        below.GetRoots()[ 0 ].SetPack( "gfx" );
        ASSERT_FALSE( Rewrite( project, below, source, MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/entries/b/sound", "outside of the folder" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Members that follow from the new file are set, a number stays a number and a missing one is added" )
    try
    {
        const CPackProject project = MakeProject();
        CPackProjectIndex index = MakeIndex( "json" );
        CPackProjectIndexReference reference = Reference( "files/*/file", "{root}:{path}" );
        reference.GetAlso().SetAttribute( "format", CORE::CVariant( CORE::CString( "{extension}" ) ) );
        reference.GetAlso().SetAttribute( "size", CORE::CVariant( CORE::CString( "{size}" ) ) );
        reference.GetAlso().SetAttribute( "sha256", CORE::CVariant( CORE::CString( "{digest}" ) ) );
        index.GetReferences().push_back( reference );

        const CORE::CString source = "{\"files\":[{\"file\":\"art:sounds/click.wav\",\"format\":\"wav\",\"size\":10}]}";
        CPackBuildPathMap map = MakePathMap( project );

        // the size and digest of a file that is not made yet are not known
        CORE::CString result;
        TPackProjectProblemVector problems;
        ASSERT_FALSE( Rewrite( project, index, source, map, result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/files/0/file", "not known" ) );

        ASSERT_TRUE( map.SetFileFacts( "base", "sounds/click.ogg", 1234, "abc" ) );
        ASSERT_TRUE( Rewrite( project, index, source, map, result, problems ) );
        ASSERT_TRUE( result.HasSubstr( "{\"files\":[{\"file\":\"art:sounds/click.ogg\",\"format\":\"ogg\",\"size\":1234" ) >= 0 );
        ASSERT_TRUE( result.HasSubstr( ",\"sha256\":\"abc\"}]}" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XML: attributes and element texts, with entities and CDATA; the rest of the file stays" )
    try
    {
        const CPackProject project = MakeProject();
        CPackProjectIndex index = MakeIndex( "xml" );
        CPackProjectIndexReference attribute = Reference( "list/entry/@image", "{root}:{path}[?{rest}]" );
        attribute.GetAlso().SetAttribute( "format", CORE::CVariant( CORE::CString( "{extension}" ) ) );
        index.GetReferences().push_back( attribute );
        index.GetReferences().push_back( Reference( "list/entry/sound", "{root}:{path}" ) );

        const CORE::CString source =
            "<?xml version=\"1.0\"?>\n<!-- kept -->\n<list z='1' a='2'>\n"
            "  <entry image='art:pictures/checker.png?a=1&amp;b=2'><sound> art:sounds/click.wav </sound></entry>\n"
            "  <entry image=\"legacy:7\" ><sound><![CDATA[art:sounds/click.wav]]></sound></entry>\n</list>\n";
        const CORE::CString expected =
            "<?xml version=\"1.0\"?>\n<!-- kept -->\n<list z='1' a='2'>\n"
            "  <entry image='art:gfx/checker.dds?a=1&amp;b=2' format=\"dds\"><sound> art:sounds/click.ogg </sound></entry>\n"
            "  <entry image=\"legacy:7\" ><sound>art:sounds/click.ogg</sound></entry>\n</list>\n";

        CORE::CString result;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( Rewrite( project, index, source, MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( result == expected );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CSV and lines: quoted cells with commas and line breaks stay, a list without roots is relative to its own folder" )
    try
    {
        const CPackProject project = MakeProject();
        CPackProjectIndex csv = MakeIndex( "csv" );
        csv.GetReferences().push_back( Reference( "file", "{root}:{path}" ) );
        const CORE::CString table = "name,file,note\r\nclick,\"art:sounds/click.wav\",\"two, lines\r\nof \"\"text\"\"\"\r\nnone,,x\r\nold,legacy:3,y\r\n";

        CORE::CString result;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( Rewrite( project, csv, table, MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( result == "name,file,note\r\nclick,art:sounds/click.ogg,\"two, lines\r\nof \"\"text\"\"\"\r\nnone,,x\r\nold,legacy:3,y\r\n" );

        // the list stands in art/tables and, in the pack, in tables: the picture moves to gfx
        CPackProjectIndex lines = MakeIndex( "lines" );
        lines.GetReferences().push_back( Reference( "*" ) );
        ASSERT_TRUE( Rewrite( project, lines, "../pictures/checker.png\r\n\r\n./../sounds/click.wav", MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( result == "../gfx/checker.dds\r\n\r\n../sounds/click.ogg" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An entry of an optional item that is left out is removed, and the file stays well formed" )
    try
    {
        const CPackProject project = MakeProject();
        CORE::CString::StringSet leftOut;
        leftOut.insert( "extra" );
        const CPackBuildPathMap map = MakePathMap( project, leftOut );
        const CORE::CString keep = "\"art:sounds/click.wav\"";
        const CORE::CString gone = "\"art:pictures/extra.png\"";
        CPackProjectIndex json = MakeIndex( "json" );
        json.GetReferences().push_back( Reference( "v/*", "{root}:{path}" ) );

        CORE::CString result;
        TPackProjectProblemVector problems;
        ASSERT_FALSE( Rewrite( project, json, "{\"v\":[" + gone + "]}", map, result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/v/0", "leaves out" ) );

        json.SetOnMissing( PACKMISSINGACTION_REMOVE_ENTRY );

        // only the entries of optional items go: a required file that is left out stays a fault
        CORE::CString::StringSet requiredLeftOut;
        requiredLeftOut.insert( "click" );
        ASSERT_FALSE( Rewrite( project, json, "{\"v\":[" + keep + "]}", MakePathMap( project, requiredLeftOut ), result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/v/0", "leaves out" ) );
        const CORE::CString kept = "\"art:sounds/click.ogg\"";
        ASSERT_TRUE( Rewrite( project, json, "{\"v\":[" + gone + ", " + keep + "]}", map, result, problems ) && result == "{\"v\":[" + kept + "]}" );
        ASSERT_TRUE( Rewrite( project, json, "{\"v\":[" + keep + ", " + gone + "]}", map, result, problems ) && result == "{\"v\":[" + kept + "]}" );
        ASSERT_TRUE( Rewrite( project, json, "{\"v\":[" + keep + ", " + gone + ", " + gone + "]}", map, result, problems ) && result == "{\"v\":[" + kept + "]}" );
        ASSERT_TRUE( Rewrite( project, json, "{\"v\":[" + gone + ", " + gone + ", " + keep + "]}", map, result, problems ) && result == "{\"v\":[" + kept + "]}" );
        ASSERT_TRUE( Rewrite( project, json, "{\"v\":{\"a\":" + keep + ",\"b\":" + gone + ",\"c\":" + keep + "}}", map, result, problems ) && result == "{\"v\":{\"a\":" + kept + ",\"c\":" + kept + "}}" );
        ASSERT_TRUE( Rewrite( project, json, "{\"v\":[" + gone + "," + gone + "]}", map, result, problems ) && result == "{\"v\":[]}" );

        CPackProjectIndex xml = MakeIndex( "xml" );
        xml.SetOnMissing( PACKMISSINGACTION_REMOVE_ENTRY );
        xml.GetReferences().push_back( Reference( "l/*/@f", "{root}:{path}" ) );
        ASSERT_TRUE( Rewrite( project, xml, "<l>\n  <e f=\"art:pictures/extra.png\"/>\n  <e f=\"art:sounds/click.wav\"/>\n</l>", map, result, problems ) );
        ASSERT_TRUE( result == "<l>\n  <e f=\"art:sounds/click.ogg\"/>\n</l>" );

        CPackProjectIndex csv = MakeIndex( "csv" );
        csv.SetOnMissing( PACKMISSINGACTION_REMOVE_ENTRY );
        csv.GetReferences().push_back( Reference( "f", "{root}:{path}" ) );
        ASSERT_TRUE( Rewrite( project, csv, "f\nart:sounds/click.wav\nart:pictures/extra.png", map, result, problems ) );
        ASSERT_TRUE( result == "f\nart:sounds/click.ogg" );

        CPackProjectIndex lines = MakeIndex( "lines" );
        lines.SetOnMissing( PACKMISSINGACTION_REMOVE_ENTRY );
        lines.GetReferences().push_back( Reference( "*" ) );
        ASSERT_TRUE( Rewrite( project, lines, "../pictures/extra.png\n../sounds/click.wav\n../pictures/extra.png\n", map, result, problems ) );
        ASSERT_TRUE( result == "../sounds/click.ogg\n" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Every fault is reported with its place, all of them together" )
    try
    {
        CPackProject project = MakeProject();
        CPackProjectIndex index = MakeIndex( "json" );
        index.GetReferences().push_back( Reference( "v/*", "{root}:{path}" ) );
        index.GetReferences().push_back( Reference( "nothing/*", "{root}:{path}" ) );
        ASSERT_TRUE( WriteWorkFile( "references/faults.json",
                                    "{\"v\":[\"art:sounds/none.wav\",\"noroot\",\"other:x.png\",\"art:../../x.png\",\"art:sounds/click.wav\"]}" ) );

        TPackBuildReferenceUseVector uses;
        TPackProjectProblemVector problems;
        ASSERT_FALSE( CPackBuildReferenceIndex().Read( project, index, "work/references/faults.json", uses, problems ) );
        ASSERT_TRUE( 5 == problems.size() );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/v/0", "no item" ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/v/1", "form" ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/v/2", "neither declared" ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/v/3", "leaves the folder" ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_WARNING, "", "finds nothing" ) );
        ASSERT_TRUE( 2 == uses.size() );
        ASSERT_TRUE( uses[ 1 ].GetItemId() == "click" && uses[ 1 ].GetSourcePath() == "src:/art/sounds/click.wav" );

        // two places of one source: one of them has to be the primary one
        CPackProjectPlacement second( project.GetItems()[ 0 ].GetPlacements()[ 0 ] );
        second.SetPath( "music/click.ogg" );
        project.GetItems()[ 0 ].GetPlacements().push_back( second );
        CORE::CString result;
        ASSERT_FALSE( Rewrite( project, index, "{\"v\":[\"art:sounds/click.wav\"]}", MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/v/0", "several places" ) );
        project.GetItems()[ 0 ].GetPlacements()[ 1 ].SetIsPrimary( true );
        ASSERT_TRUE( Rewrite( project, index, "{\"v\":[\"art:sounds/click.wav\"]}", MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( result == "{\"v\":[\"art:music/click.ogg\"]}" );

        // files that cannot be read as their format
        ASSERT_FALSE( Rewrite( project, index, "{\"v\":[", MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "", "not valid JSON" ) );
        ASSERT_FALSE( Rewrite( project, index, "{\"v\":[5]}", MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "", "not a text" ) );
        index.SetCodec( "unknown" );
        ASSERT_FALSE( Rewrite( project, index, "{}", MakePathMap( project ), result, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "", "no codec" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Import from an index proposes one item for each file that is not in the list, with source, path and type" )
    try
    {
        const CPackProject project = MakeProject();
        CPackProjectIndex index = MakeIndex( "json" );
        index.GetReferences().push_back( Reference( "v/*", "{root}:{path}" ) );
        index.GetRoots()[ 0 ].SetPack( "data" );
        CPackProject withIndex( project );
        withIndex.GetIndexes().push_back( index );
        ASSERT_TRUE( WriteWorkFile( "references/import.json",
                                    "{\"v\":[\"art:sounds/new.wav\",\"art:sounds/click.wav\",\"art:sounds/new.wav\",\"art:pictures/new.png\",\"legacy:1\"]}" ) );

        TPackBuildReferenceUseVector uses;
        TPackProjectProblemVector problems;
        CPackBuildReferenceIndex reader;
        ASSERT_FALSE( reader.Read( withIndex, index, "work/references/import.json", uses, problems ) );
        TPackProjectItemVector items;
        ASSERT_TRUE( reader.ProposeItems( withIndex, uses, "base", items ) );
        ASSERT_TRUE( 2 == items.size() );
        ASSERT_TRUE( items[ 0 ].GetLink().GetMount() == "src" && items[ 0 ].GetLink().GetAssetPath() == "art/sounds/new.wav" );
        ASSERT_TRUE( items[ 0 ].GetType() == "audio" && items[ 1 ].GetType() == "image" );
        ASSERT_TRUE( 1 == items[ 0 ].GetPlacements().size() && items[ 0 ].GetPlacements()[ 0 ].GetPath() == "data/sounds/new.wav" );
        ASSERT_TRUE( items[ 0 ].GetPlacements()[ 0 ].GetPackId() == "base" );
        ASSERT_FALSE( items[ 0 ].GetId().IsNULLOrEmpty() );
        ASSERT_TRUE( items[ 0 ].GetId() != items[ 1 ].GetId() );
        ASSERT_FALSE( reader.ProposeItems( withIndex, uses, "nopack", items ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A drawing that uses another drawing and a font follows them without a declaration" )
    try
    {
        CPackProject project = MakeProject();
        AddItem( project, "panel", "art/ui/panel.gupvgfx", "vector", "ui/panel.gupvgfx" );
        AddItem( project, "button", "art/ui/parts/button.gupvgfx", "vector", "ui/common/button.gupvgfx" );
        AddItem( project, "face", "art/fonts/face.ttf", "font", "ui/face.ttf" );

        const CORE::CString source =
            "{ \"format\": \"gupvgfx\", \"version\": 1, \"fonts\": { \"face\": \"../fonts/face.ttf\" }, \"nodes\": [\n"
            "  { \"type\": \"group\", \"nodes\": [ { \"type\": \"use\", \"rect\": \"0 0 1 1\", \"drawing\": \"parts/button.gupvgfx\" } ] },\n"
            "  { \"type\": \"shape\", \"path\": \"M0 0 H1\", \"font\": \"face\" } ] }";

        const CORE::CDynamicBuffer input = MakeBuffer( source );
        CORE::CDynamicBuffer output;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CPackBuildReferenceRewriter().RewriteDrawing( "src:/art/ui/panel.gupvgfx", input, MakePathMap( project ), output, problems ) );
        ASSERT_TRUE( TextOf( output ) == source.ReplaceSubstr( "../fonts/face.ttf", "face.ttf" ).ReplaceSubstr( "parts/button.gupvgfx", "common/button.gupvgfx" ) );
        ASSERT_TRUE( TextOf( input ) == source );

        CORE::CString::StringSet leftOut;
        leftOut.insert( "button" );
        ASSERT_FALSE( CPackBuildReferenceRewriter().RewriteDrawing( "src:/art/ui/panel.gupvgfx", input, MakePathMap( project, leftOut ), output, problems ) );
        ASSERT_TRUE( HasProblem( problems, PACKPROBLEMSEVERITY_ERROR, "/nodes/0/nodes/0/drawing", "leaves out" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The rewrite step writes the corrected copy into its output folder and leaves the source file" )
    try
    {
        CPackProject project = MakeProject();
        CPackProjectIndex index = MakeIndex( "json" );
        index.GetReferences().push_back( Reference( "v/*", "{root}:{path}" ) );
        project.GetIndexes().push_back( index );
        const CORE::CString source = "{\"v\":[\"art:sounds/click.wav\"]}";
        ASSERT_TRUE( WriteWorkFile( "references/src/index.json", source ) );
        MakeWorkFolder( "references/out" );

        const CPackBuildPathMap map = MakePathMap( project );
        CPackBuildStep step;
        step.SetOperation( CPackBuildStep::OperationRewrite );
        step.SetItemId( "index" );
        CPackBuildStepContext context;
        context.SetStep( &step );
        context.SetProject( &project );
        context.SetPathMap( &map );
        context.GetInputPaths().push_back( "work/references/src/index.json" );
        context.SetOutputVfsFolder( "work/references/out" );

        CPackBuildRewriteStepExecutor executor;
        CORE::CString reason;
        ASSERT_FALSE( executor.IsBlocked( context, reason ) );
        CPackBuildStepResult result;
        ASSERT_TRUE( executor.Execute( context, result ) );
        ASSERT_TRUE( result.IsSuccess() && result.GetMainFile() == "index.json" );
        ASSERT_TRUE( ReadVfsText( "work/references/out/index.json" ) == "{\"v\":[\"art:sounds/click.ogg\"]}" );
        ASSERT_TRUE( ReadVfsText( "work/references/src/index.json" ) == source );

        project.GetIndexes()[ 0 ].SetCodec( "unknown" );
        ASSERT_TRUE( executor.IsBlocked( context, reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Of two codecs with one name the last one registered is used; entries of the path map and uses read back" )
    try
    {
        CPackBuildReferenceCodecRegistry registry;
        registry.RegisterBuiltIns();
        const TIPackBuildReferenceCodecPtr builtIn = registry.Find( "json" );
        const TIPackBuildReferenceCodecPtr own( GUCEF_NEW CPackBuildJsonReferenceCodec() );
        registry.Register( own );
        ASSERT_TRUE( registry.Find( "json" ).GetPointerAlways() == own.GetPointerAlways() );
        ASSERT_TRUE( registry.Unregister( own ) );
        ASSERT_TRUE( registry.Find( "json" ).GetPointerAlways() == builtIn.GetPointerAlways() );
        ASSERT_TRUE( registry.Find( "none" ).IsNULL() );

        CPackBuildPathMapEntry entry;
        entry.SetSourcePath( "src:/a" );
        entry.SetPackPath( "b" );
        entry.SetSize( 7 );
        entry.SetIsPrimary( true );
        entry.SetIsRequired( false );
        CORE::CDataNode node;
        CPackBuildPathMapEntry read;
        ASSERT_TRUE( entry.Serialize( node ) && read.Deserialize( node ) );
        ASSERT_TRUE( read.GetSourcePath() == entry.GetSourcePath() && read.GetPackPath() == "b" && 7 == read.GetSize() && read.IsPrimary() && !read.IsRequired() );

        CPackBuildReferenceUse use;
        use.SetIndexId( "main" );
        use.SetValue( "v" );
        use.SetIsIgnored( true );
        CORE::CDataNode useNode;
        CPackBuildReferenceUse readUse;
        ASSERT_TRUE( use.Serialize( useNode ) && readUse.Deserialize( useNode ) );
        ASSERT_TRUE( readUse.GetIndexId() == "main" && readUse.IsIgnored() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
