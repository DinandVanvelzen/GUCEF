/*
 *  assetcookerOGRE_TestApp: Tests of the data object output of the Ogre 1.x cooker plugin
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


#include <string.h>

#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CDataFileCodec.h"
#include "assetcookerOGRE_CIDataObjectCookStep.h"
#include "assetcookerOGRE_CDataObjectCookContext.h"
#include "assetcookerOGRE_CDataObjectCookStepRegistry.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookDataObject.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const CORE::CString AssetPath = "Data/Pack.uasset";
const CORE::CString AssetFolder = "pack/Data/Pack/";

CORE::CDataNode*
AddProperty( CORE::CDataNode& parent, const char* name, const char* type )
{
    CORE::CDataNode* property = parent.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    property->SetAttribute( "name", CORE::CString( name ) );
    property->SetAttribute( "type", CORE::CString( type ) );
    return property;
}

CORE::CDataNode*
AddRef( CORE::CDataNode& properties, const char* name, const char* kind, const char* path, const char* object, const char* dataKind )
{
    CORE::CDataNode* property = AddProperty( properties, name, "ref" );
    CORE::CDataNode* ref = property->AddChild( "value", GUCEF_DATATYPE_OBJECT );
    ref->SetAttribute( "kind", CORE::CString( kind ) );
    ref->SetAttribute( "path", CORE::CString( path ) );
    if ( GUCEF_NULL != object )
        ref->SetAttribute( "object", CORE::CString( object ) );
    if ( GUCEF_NULL != dataKind )
        ref->SetAttribute( "dataKind", CORE::CString( dataKind ) );
    return ref;
}

/** An enum, an object that refers to a model, to the enum, to a data object of another asset, to the input bindings and to a texture, and input bindings */
void
BuildDataScene( CAssetScene& scene )
{
    CAssetDataObject state( "E_MoveState", CAssetDataObject::KindEnum );
    state.className = "UserDefinedEnum";
    state.sourcePath = AssetPath;
    CORE::CDataNode* entries = state.payload.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    const char* const names[ 3 ] = { "Idle", "Walk", "Run" };
    for ( UInt32 i=0; i<3; ++i )
    {
        CORE::CDataNode* entry = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", CORE::CString( names[ i ] ) );
        entry->SetAttribute( "value", (Int64) i );
    }
    scene.dataObjects.push_back( state );

    CAssetDataObject patrol( "DA_Patrol", CAssetDataObject::KindObject );
    patrol.className = "BP_Patrol_C";
    patrol.sourcePath = AssetPath;
    CORE::CDataNode* properties = patrol.payload.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
    AddProperty( *properties, "Speed", "float" )->SetAttribute( "value", 3.25f );
    AddRef( *properties, "Marker", "model", "Content/Meshes/SM_Marker.uasset", GUCEF_NULL, GUCEF_NULL );
    AddRef( *properties, "OwnEnum", "dataobject", "Data/Pack.uasset", "E_MoveState", GUCEF_NULL );
    AddRef( *properties, "OtherEnum", "dataobject", "Content/Data/E_Other.uasset", "E_Other", GUCEF_NULL );
    AddRef( *properties, "Controls", "dataobject", "Data/Pack.uasset", "IA_Pawn", "inputActions" );
    AddRef( *properties, "Icon", "texture", "Content/Textures/T_Icon.png", GUCEF_NULL, GUCEF_NULL );
    scene.dataObjects.push_back( patrol );

    CAssetDataObject controls( "IA_Pawn", CAssetDataObject::KindInputActions );
    controls.className = "InputAction";
    controls.sourcePath = AssetPath;
    CORE::CDataNode* actions = controls.payload.AddChild( "actions", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* jump = actions->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    jump->SetAttribute( "name", CORE::CString( "Jump" ) );
    jump->SetAttribute( "valueType", CORE::CString( "bool" ) );
    scene.dataObjects.push_back( controls );
}

/** Every node of the tree with "cooked", by the name of the property that holds it */
void
CollectCooked( const CORE::CDataNode& node, const CORE::CString& propertyName, GUCEF::map< CORE::CString, CORE::CString >& cooked )
{
    CORE::CString name = propertyName;
    if ( node.IsAttribute( "name" ) )
        name = node.GetAttributeValue( "name" ).AsString();
    if ( node.IsAttribute( "cooked" ) )
        cooked[ name ] = node.GetAttributeValue( "cooked" ).AsString();
    for ( const CORE::CDataNode* child = node.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        CollectCooked( *child, name, cooked );
}

/** A cook step for the input bindings: its own file kind, with the number of actions in the document */
class CTestInputStep : public CIDataObjectCookStep
{
    public:

    CTestInputStep( void ) : m_cooked( 0 ) {}

    virtual CORE::CString GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE { return CAssetDataObject::KindInputActions; }

    virtual CORE::CString GetFileExtension( void ) const GUCEF_VIRTUAL_OVERRIDE { return "gupinput"; }

    virtual bool Cook( const CAssetDataObject& object, const CORE::CString& fileName, const CORE::CString::StringVector& references, CDataObjectCookContext& context ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_cooked;
        CORE::CDataNode document( "document", GUCEF_DATATYPE_OBJECT );
        document.SetAttribute( "format", CORE::CString( "gupinput" ) );
        document.SetAttribute( "version", (UInt32) 1 );
        document.SetAttribute( "name", object.name );
        const CORE::CDataNode* actions = object.payload.FindChild( "actions" );
        document.SetAttribute( "actionCount", GUCEF_NULL == actions ? (UInt32) 0 : actions->GetNrOfDirectChildNodes() );
        return context.WriteDocument( fileName, document, references );
    }

    UInt32 m_cooked;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookDataObjectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.DataObjects" );

    GUCEF_TESTFW_TESTCASE( "DataObjects: a scene of data objects only is cooked into one .gupassetdata.json each, with the references rewritten to cooked names" )
    try
    {
        MakeWorkFolder( "dataobjects" );
        CAssetScene scene;
        BuildDataScene( scene );
        ASSERT_TRUE( 0 == scene.nodes.size() && 0 == scene.meshes.size() );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "dataobjects", AssetPath, asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "dataobjects", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString folder = GetProfileDir( "dataobjects" ) + "/" + AssetFolder;
        const char* const names[ 3 ] = { "E_MoveState", "DA_Patrol", "IA_Pawn" };
        const char* const kinds[ 3 ] = { "enum", "object", "inputActions" };
        for ( UInt32 i=0; i<3; ++i )
        {
            const CORE::CString path = folder + names[ i ] + ".gupassetdata.json";
            ASSERT_TRUE( VfsFileExists( path ) && ReportHasFile( report, path ) );
            CORE::CDataNode loaded;
            ASSERT_TRUE( CDataFileCodec::Load( path, loaded ) );
            CAssetDataObject object;
            ASSERT_TRUE( object.ParseDocument( loaded ) );
            ASSERT_TRUE( object.name == names[ i ] && object.kind == kinds[ i ] && object.sourcePath == AssetPath );
        }
        ASSERT_FALSE( VfsFileExists( folder + "E_MoveState.gupinput.json" ) );

        // the text is the canonical JSON of the document
        CORE::CDataNode loaded;
        ASSERT_TRUE( CDataFileCodec::Load( folder + "DA_Patrol.gupassetdata.json", loaded ) );
        ASSERT_TRUE( "gupassetdata" == loaded.GetAttributeValue( "format" ).AsString() && 1 == loaded.GetAttributeValue( "version" ).AsUInt32( 0 ) );
        ASSERT_TRUE( "BP_Patrol_C" == loaded.GetAttributeValue( "className" ).AsString() );
        ASSERT_TRUE( ReadVfsText( folder + "DA_Patrol.gupassetdata.json" ) == CCanonicalJson::ToJson( loaded ) );

        // the references: a model asset is its cooked scene, an object of this asset is its file, one of another asset is where that asset puts it
        GUCEF::map< CORE::CString, CORE::CString > cooked;
        CollectCooked( loaded, CORE::CString::Empty, cooked );
        ASSERT_TRUE( "pack/Content/Meshes/SM_Marker/SM_Marker.scene" == cooked[ "Marker" ] );
        ASSERT_TRUE( "pack/Data/Pack/E_MoveState.gupassetdata.json" == cooked[ "OwnEnum" ] );
        ASSERT_TRUE( "pack/Content/Data/E_Other/E_Other.gupassetdata.json" == cooked[ "OtherEnum" ] );
        ASSERT_TRUE( "pack/Data/Pack/IA_Pawn.gupassetdata.json" == cooked[ "Controls" ] );
        ASSERT_TRUE( cooked.end() == cooked.find( "Icon" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "texture Content/Textures/T_Icon.png" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "3 data object(s), 0 by a cook step of their kind, codec json" ) );

        // the scene of the asset is written too, empty
        ASSERT_TRUE( ReportHasFile( report, folder + "Pack.scene" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: the setting dataCodec chooses the codec: the binary data node files read back as the text files do" )
    try
    {
        MakeWorkFolder( "dataobjectsdnc" );
        CAssetScene scene;
        BuildDataScene( scene );
        CCookSettings settings;
        settings.settings.SetAttribute( "dataCodec", CORE::CString( "dnc" ) );
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsdnc", AssetPath, asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "dataobjectsdnc", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString folder = GetProfileDir( "dataobjectsdnc" ) + "/" + AssetFolder;
        const CORE::CString path = folder + "DA_Patrol.gupassetdata.dnc";
        ASSERT_TRUE( VfsFileExists( path ) && ReportHasFile( report, path ) );
        ASSERT_FALSE( VfsFileExists( folder + "DA_Patrol.gupassetdata.json" ) );

        CORE::CDataNode loaded;
        ASSERT_TRUE( CDataFileCodec::Load( path, loaded ) );
        CAssetDataObject object;
        ASSERT_TRUE( object.ParseDocument( loaded ) );
        ASSERT_TRUE( "DA_Patrol" == object.name );
        GUCEF::map< CORE::CString, CORE::CString > cooked;
        CollectCooked( object.payload, CORE::CString::Empty, cooked );
        ASSERT_TRUE( "pack/Content/Meshes/SM_Marker/SM_Marker.scene" == cooked[ "Marker" ] );
        ASSERT_TRUE( "pack/Data/Pack/E_MoveState.gupassetdata.dnc" == cooked[ "OwnEnum" ] );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "codec dnc" ) );

        // the same cook twice writes the same bytes
        CORE::CDynamicBuffer firstBytes, secondBytes;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( firstBytes, path ) );
        MakeWorkFolder( "dataobjectsdnc2" );
        CCookSettings again;
        again.settings.SetAttribute( "dataCodec", CORE::CString( "dnc" ) );
        CCookSettings::SAsset asset2;
        ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsdnc2", AssetPath, asset2 ) );
        again.assets.push_back( asset2 );
        CConversionReport report2;
        ASSERT_TRUE( CookIntermediate( "dataobjectsdnc2", again, report2 ) );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( secondBytes, GetProfileDir( "dataobjectsdnc2" ) + "/" + AssetFolder + "DA_Patrol.gupassetdata.dnc" ) );
        ASSERT_TRUE( firstBytes.GetDataSize() == secondBytes.GetDataSize() && 0 == memcmp( firstBytes.GetConstBufferPtr(), secondBytes.GetConstBufferPtr(), firstBytes.GetDataSize() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: a codec that is not registered is an error and writes no data object" )
    try
    {
        MakeWorkFolder( "dataobjectsnocodec" );
        CAssetScene scene;
        BuildDataScene( scene );
        CCookSettings settings;
        settings.settings.SetAttribute( "dataCodec", CORE::CString( "nosuchcodec" ) );
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsnocodec", AssetPath, asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        CookIntermediate( "dataobjectsnocodec", settings, report );
        ASSERT_TRUE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "\"nosuchcodec\" of the setting dataCodec is not registered" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "dataobjectsnocodec" ) + "/" + AssetFolder + "DA_Patrol.gupassetdata.nosuchcodec" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: a cook step of a kind writes the files of that kind, every other kind stays the generic container, and the references name the files of the step" )
    try
    {
        CTestInputStep step;
        ASSERT_TRUE( CDataObjectCookStepRegistry::GetGlobal().Register( &step ) );
        ASSERT_TRUE( &step == CDataObjectCookStepRegistry::GetGlobal().Find( "inputActions" ) );
        ASSERT_TRUE( GUCEF_NULL == CDataObjectCookStepRegistry::GetGlobal().Find( "enum" ) );
        try
        {
            MakeWorkFolder( "dataobjectsstep" );
            CAssetScene scene;
            BuildDataScene( scene );
            CCookSettings settings;
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsstep", AssetPath, asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            ASSERT_TRUE( CookIntermediate( "dataobjectsstep", settings, report ) );
            ASSERT_FALSE( report.HasFailures() );
            ASSERT_TRUE( 1 == step.m_cooked );

            const CORE::CString folder = GetProfileDir( "dataobjectsstep" ) + "/" + AssetFolder;
            ASSERT_TRUE( VfsFileExists( folder + "IA_Pawn.gupinput.json" ) && ReportHasFile( report, folder + "IA_Pawn.gupinput.json" ) );
            ASSERT_FALSE( VfsFileExists( folder + "IA_Pawn.gupassetdata.json" ) );
            ASSERT_TRUE( VfsFileExists( folder + "E_MoveState.gupassetdata.json" ) && VfsFileExists( folder + "DA_Patrol.gupassetdata.json" ) );

            CORE::CDataNode input;
            ASSERT_TRUE( CDataFileCodec::Load( folder + "IA_Pawn.gupinput.json", input ) );
            ASSERT_TRUE( "gupinput" == input.GetAttributeValue( "format" ).AsString() && "IA_Pawn" == input.GetAttributeValue( "name" ).AsString() && 1 == input.GetAttributeValue( "actionCount" ).AsUInt32( 0 ) );

            CORE::CDataNode patrol;
            ASSERT_TRUE( CDataFileCodec::Load( folder + "DA_Patrol.gupassetdata.json", patrol ) );
            GUCEF::map< CORE::CString, CORE::CString > cooked;
            CollectCooked( patrol, CORE::CString::Empty, cooked );
            ASSERT_TRUE( "pack/Data/Pack/IA_Pawn.gupinput.json" == cooked[ "Controls" ] );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "3 data object(s), 1 by a cook step of their kind" ) );
        }
        catch ( ... )
        {
            CDataObjectCookStepRegistry::GetGlobal().Unregister( &step );
            throw;
        }
        ASSERT_TRUE( CDataObjectCookStepRegistry::GetGlobal().Unregister( &step ) );
        ASSERT_FALSE( CDataObjectCookStepRegistry::GetGlobal().Unregister( &step ) );
        ASSERT_TRUE( GUCEF_NULL == CDataObjectCookStepRegistry::GetGlobal().Find( "inputActions" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: an asset without data objects writes no data object file and no data object report line" )
    try
    {
        MakeWorkFolder( "dataobjectsnone" );
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Empty" );
        scene.rootNodes.push_back( root );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsnone", AssetPath, asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "dataobjectsnone", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_INFO, "data object(s)" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
