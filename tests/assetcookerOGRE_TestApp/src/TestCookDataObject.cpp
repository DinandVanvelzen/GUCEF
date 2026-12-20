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
#include "assetcookerOGRECOMMON_CIDataObjectCookStep.h"
#include "assetcookerOGRECOMMON_CDataObjectCookContext.h"
#include "assetcookerOGRECOMMON_CDataObjectCookStepRegistry.h"
#include "assetcookerOGRECOMMON_CInputCook.h"
#include "assetcookerOGRECOMMON_CBehaveCook.h"
#include "assetcookerOGRECOMMON_CPhysicalMaterialCook.h"
#include "assetcookerOGRE.h"
#include "gucefINPUT_CInputBindingSet.h"
#include "gucefINPUT_CInputActionEvaluator.h"
#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"
#include "gucefBEHAVETREE_CBlackboardDefinition.h"
#include "gucefBEHAVETREE_CEnvQueryDefinition.h"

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
using namespace GUCEF::ASSETCOOKER::OGRECOMMON;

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

/** Takes the cook step of a kind out of the registry for the life of the object, the plugin registers its input bindings step at load */
class CStepSuspension
{
    public:

    explicit CStepSuspension( const CORE::CString& kind ) : m_step( GetDataObjectCookStepRegistry().Find( kind ) )
    {GUCEF_TRACE;
        if ( GUCEF_NULL != m_step )
            GetDataObjectCookStepRegistry().Unregister( m_step );
    }

    ~CStepSuspension()
    {GUCEF_TRACE;
        if ( GUCEF_NULL != m_step )
            GetDataObjectCookStepRegistry().Register( m_step );
    }

    private:

    CStepSuspension( const CStepSuspension& );
    CStepSuspension& operator=( const CStepSuspension& );

    CIDataObjectCookStep* m_step;
};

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
        CStepSuspension noInputStep( CAssetDataObject::KindInputActions );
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
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Register( &step ) );
        ASSERT_TRUE( &step == GetDataObjectCookStepRegistry().Find( "inputActions" ) );
        ASSERT_TRUE( GUCEF_NULL == GetDataObjectCookStepRegistry().Find( "enum" ) );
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
            GetDataObjectCookStepRegistry().Unregister( &step );
            throw;
        }
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Unregister( &step ) );
        ASSERT_FALSE( GetDataObjectCookStepRegistry().Unregister( &step ) );
        ASSERT_TRUE( GUCEF_NULL == GetDataObjectCookStepRegistry().Find( "inputActions" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: the input bindings cook step writes the binding file that the runtime loads and runs, an inconsistent set is an error and writes no file" )
    try
    {
        CInputCook step;
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Register( &step ) );
        try
        {
            MakeWorkFolder( "dataobjectsinput" );

            // movement on the keys W and S with swizzle and negate, jump on the space key
            INPUT::CInputBindingSet set;
            INPUT::CInputActionDefinition move( "IA_Move", INPUT::INPUTVALUETYPE_AXIS2D );
            set.AddAction( move );
            set.AddAction( INPUT::CInputActionDefinition( "IA_Jump" ) );
            INPUT::CInputMappingContext context( "IMC_Default" );
            INPUT::CInputMapping forward( "IA_Move", INPUT::CInputControlPath( "keyboard/w" ) );
            forward.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SWIZZLE_AXIS ) );
            context.AddMapping( forward );
            INPUT::CInputMapping backward( "IA_Move", INPUT::CInputControlPath( "keyboard/s" ) );
            backward.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SWIZZLE_AXIS ) );
            backward.modifiers.push_back( INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_NEGATE ) );
            context.AddMapping( backward );
            context.AddMapping( "IA_Jump", INPUT::CInputControlPath( "keyboard/space" ) );
            set.AddContext( context );

            CAssetScene scene;
            CAssetDataObject good( "IMC_Default", CAssetDataObject::KindInputActions );
            good.className = "InputMappingContext";
            good.sourcePath = AssetPath;
            ASSERT_TRUE( set.SaveConfig( good.payload ) );
            scene.dataObjects.push_back( good );

            // a mapping of an action that the set does not have
            CAssetDataObject broken( "IMC_Broken", CAssetDataObject::KindInputActions );
            broken.className = "InputMappingContext";
            broken.sourcePath = AssetPath;
            broken.payload.SetAttribute( "format", CORE::CString( "gupinput" ) );
            CORE::CDataNode* contexts = broken.payload.AddChild( "contexts", GUCEF_DATATYPE_ARRAY );
            INPUT::CInputMappingContext brokenContext( "IMC_Broken" );
            brokenContext.AddMapping( "IA_Nowhere", INPUT::CInputControlPath( "keyboard/q" ) );
            ASSERT_TRUE( brokenContext.Serialize( *contexts->AddChild( "context", GUCEF_DATATYPE_OBJECT ) ) );
            scene.dataObjects.push_back( broken );

            CCookSettings settings;
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsinput", AssetPath, asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            CookIntermediate( "dataobjectsinput", settings, report );

            const CORE::CString folder = GetProfileDir( "dataobjectsinput" ) + "/" + AssetFolder;
            ASSERT_TRUE( VfsFileExists( folder + "IMC_Default.gupinput.json" ) && ReportHasFile( report, folder + "IMC_Default.gupinput.json" ) );
            ASSERT_FALSE( VfsFileExists( folder + "IMC_Default.gupassetdata.json" ) );
            ASSERT_FALSE( VfsFileExists( folder + "IMC_Broken.gupinput.json" ) );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "the input bindings are not consistent" ) );

            // the file is the one the runtime reads
            CORE::CDataNode document;
            ASSERT_TRUE( CDataFileCodec::Load( folder + "IMC_Default.gupinput.json", document ) );
            INPUT::CInputBindingSet loaded;
            ASSERT_TRUE( loaded.LoadConfig( document ) );
            ASSERT_TRUE( loaded == set );
            INPUT::CInputActionEvaluator evaluator;
            evaluator.AddBindingSet( loaded, true );
            evaluator.SetControlValue( INPUT::CInputControlPath( "keyboard/s" ), INPUT::CInputValue( 1.0f ) );
            evaluator.Update( 0.016 );
            ASSERT_TRUE( 0.0f == evaluator.GetActionValue( "IA_Move" ).GetX() && -1.0f == evaluator.GetActionValue( "IA_Move" ).GetY() );
            evaluator.SetControlValue( INPUT::CInputControlPath( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
            evaluator.Update( 0.016 );
            ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_TRIGGERED == evaluator.GetActionState( "IA_Jump" ) );
        }
        catch ( ... )
        {
            GetDataObjectCookStepRegistry().Unregister( &step );
            throw;
        }
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Unregister( &step ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: the behavior tree, blackboard and environment query cook steps write the documents that the runtime loads, an invalid tree is an error and writes no file" )
    try
    {
        CBehaveCook treeStep( CAssetDataObject::KindBehaviorTree );
        CBehaveCook blackboardStep( CAssetDataObject::KindBlackboard );
        CBehaveCook queryStep( CAssetDataObject::KindEnvQuery );
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Register( &treeStep ) );
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Register( &blackboardStep ) );
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Register( &queryStep ) );
        try
        {
            MakeWorkFolder( "dataobjectsbehave" );

            BEHAVETREE::CBlackboardDefinition blackboard( "BB_Wolf" );
            blackboard.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Target", BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT ) );
            blackboard.AddKey( BEHAVETREE::CBlackboardKeyDefinition( "Alert", BEHAVETREE::BLACKBOARDKEYTYPE_BOOL ) );

            BEHAVETREE::CBehaviorTreeDefinition tree( "BT_Wolf" );
            tree.SetBlackboardName( "BB_Wolf" );
            BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr root = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SELECTOR, "Root" );
            BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wait = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "Rest" );
            wait->SetParameter( "waitTime", 2.0f );
            BEHAVETREE::CBehaviorTreeDecoratorDefinition cooldown( BEHAVETREE::BTDECORATORTYPE_COOLDOWN );
            cooldown.SetParameter( "seconds", 3.0f );
            wait->AddDecorator( cooldown );
            BEHAVETREE::CBehaviorTreeDecoratorDefinition alert;
            alert.SetDecoratorType( BEHAVETREE::BTDECORATORTYPE_BLACKBOARD );
            alert.SetCondition( BEHAVETREE::CBlackboardCondition( "Alert", BEHAVETREE::BLACKBOARDOPERATION_SET ) );
            alert.SetFlowAbortMode( BEHAVETREE::BTFLOWABORT_SELF );
            wait->AddDecorator( alert );
            root->AddChild( wait );
            BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr attack = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_EXTERNAL, "Attack" );
            attack->SetClassName( "BTT_DoAttack_C" );
            attack->SetParameter( "Range", 300.0f );
            root->AddChild( attack );
            tree.SetRoot( root );

            // a tree document whose root is missing: the definition refuses to write an invalid tree, so the payload is damaged after it was written
            BEHAVETREE::CBehaviorTreeDefinition broken( "BT_Broken" );
            BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr brokenRoot = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_SEQUENCE, "Root" );
            brokenRoot->AddChild( BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, "Go" ) );
            broken.SetRoot( brokenRoot );

            BEHAVETREE::CEnvQueryDefinition query( "EQ_Cover" );
            BEHAVETREE::CEnvQueryGeneratorDefinition donut;
            donut.SetRingCount( 2 );
            BEHAVETREE::CEnvQueryOptionDefinition option( donut );
            BEHAVETREE::CEnvQueryTestDefinition distance;
            distance.SetPurpose( BEHAVETREE::ENVQUERYPURPOSE_SCORE );
            option.AddTest( distance );
            query.AddOption( option );

            CAssetScene scene;
            CAssetDataObject blackboardObject( "BB_Wolf", CAssetDataObject::KindBlackboard );
            blackboardObject.sourcePath = AssetPath;
            ASSERT_TRUE( blackboard.SaveConfig( blackboardObject.payload ) );
            scene.dataObjects.push_back( blackboardObject );
            CAssetDataObject treeObject( "BT_Wolf", CAssetDataObject::KindBehaviorTree );
            treeObject.sourcePath = AssetPath;
            ASSERT_TRUE( tree.SaveConfig( treeObject.payload ) );
            scene.dataObjects.push_back( treeObject );
            CAssetDataObject brokenObject( "BT_Broken", CAssetDataObject::KindBehaviorTree );
            brokenObject.sourcePath = AssetPath;
            ASSERT_TRUE( broken.SaveConfig( brokenObject.payload ) );
            ASSERT_TRUE( brokenObject.payload.DelChild( "root" ) );
            scene.dataObjects.push_back( brokenObject );
            CAssetDataObject queryObject( "EQ_Cover", CAssetDataObject::KindEnvQuery );
            queryObject.sourcePath = AssetPath;
            ASSERT_TRUE( query.SaveConfig( queryObject.payload ) );
            scene.dataObjects.push_back( queryObject );
            CAssetDataObject viewObject( "BT_Wolf", CAssetDataObject::KindBehaviorTreeView );
            viewObject.payload.SetAttribute( "format", "gupbtview" );
            scene.dataObjects.push_back( viewObject );
            CAssetDataObject typesObject( "BT_Wolf", CAssetDataObject::KindBehaviorTypes );
            typesObject.payload.SetAttribute( "format", "gupbtypes" );
            scene.dataObjects.push_back( typesObject );

            CCookSettings settings;
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsbehave", AssetPath, asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            CookIntermediate( "dataobjectsbehave", settings, report );

            const CORE::CString folder = GetProfileDir( "dataobjectsbehave" ) + "/" + AssetFolder;
            ASSERT_TRUE( VfsFileExists( folder + "BB_Wolf.gupbb.json" ) && ReportHasFile( report, folder + "BB_Wolf.gupbb.json" ) );
            ASSERT_TRUE( VfsFileExists( folder + "BT_Wolf.gupbt.json" ) && ReportHasFile( report, folder + "BT_Wolf.gupbt.json" ) );
            ASSERT_TRUE( VfsFileExists( folder + "EQ_Cover.gupeqs.json" ) && ReportHasFile( report, folder + "EQ_Cover.gupeqs.json" ) );
            ASSERT_FALSE( VfsFileExists( folder + "BT_Wolf.gupassetdata.json" ) );
            ASSERT_FALSE( ReportHasFile( report, folder + "BT_Wolf.gupassetdata.json" ) );
            ASSERT_FALSE( VfsFileExists( folder + "BT_Broken.gupbt.json" ) );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "the behavior tree is not valid" ) );

            // the files are the ones the runtime reads
            CORE::CDataNode document;
            ASSERT_TRUE( CDataFileCodec::Load( folder + "BT_Wolf.gupbt.json", document ) );
            BEHAVETREE::CBehaviorTreeDefinition loadedTree;
            ASSERT_TRUE( loadedTree.LoadConfig( document ) && loadedTree == tree );
            CORE::CDataNode blackboardDocument;
            ASSERT_TRUE( CDataFileCodec::Load( folder + "BB_Wolf.gupbb.json", blackboardDocument ) );
            BEHAVETREE::CBlackboardDefinition loadedBlackboard;
            ASSERT_TRUE( loadedBlackboard.LoadConfig( blackboardDocument ) && loadedBlackboard == blackboard );
            CORE::CDataNode queryDocument;
            ASSERT_TRUE( CDataFileCodec::Load( folder + "EQ_Cover.gupeqs.json", queryDocument ) );
            BEHAVETREE::CEnvQueryDefinition loadedQuery;
            ASSERT_TRUE( loadedQuery.LoadConfig( queryDocument ) && loadedQuery == query );
        }
        catch ( ... )
        {
            GetDataObjectCookStepRegistry().Unregister( &treeStep );
            GetDataObjectCookStepRegistry().Unregister( &blackboardStep );
            GetDataObjectCookStepRegistry().Unregister( &queryStep );
            throw;
        }
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Unregister( &treeStep ) );
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Unregister( &blackboardStep ) );
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Unregister( &queryStep ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: the physical material cook step writes <name>.gupphysmat.<codec> that reads back as the material, an invalid material is an error and writes no file" )
    try
    {
        CPhysicalMaterialCook step;
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Register( &step ) );
        try
        {
            MakeWorkFolder( "dataobjectsphysmat" );
            CAssetScene scene;
            CAssetPhysicalMaterial gravel;
            gravel.name = "Gravel";
            gravel.source = "unreal";
            gravel.staticFriction = 0.9f;
            gravel.dynamicFriction = 0.75f;
            gravel.restitution = 0.05f;
            gravel.density = 1600.0f;
            gravel.frictionCombine = "multiply";
            gravel.surfaceType = "SurfaceType4";
            CAssetDataObject good( "PM_Gravel", CAssetDataObject::KindPhysicalMaterial );
            good.className = "PhysicalMaterial";
            good.sourcePath = AssetPath;
            ASSERT_TRUE( gravel.Serialize( good.payload ) );
            scene.dataObjects.push_back( good );

            CAssetPhysicalMaterial invalid;
            invalid.name = "Bad";
            invalid.restitutionCombine = "sideways";
            CAssetDataObject broken( "PM_Bad", CAssetDataObject::KindPhysicalMaterial );
            broken.className = "PhysicalMaterial";
            broken.sourcePath = AssetPath;
            ASSERT_TRUE( invalid.Serialize( broken.payload ) );
            scene.dataObjects.push_back( broken );

            CCookSettings settings;
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsphysmat", AssetPath, asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            CookIntermediate( "dataobjectsphysmat", settings, report );

            const CORE::CString folder = GetProfileDir( "dataobjectsphysmat" ) + "/" + AssetFolder;
            ASSERT_TRUE( VfsFileExists( folder + "PM_Gravel.gupphysmat.json" ) && ReportHasFile( report, folder + "PM_Gravel.gupphysmat.json" ) );
            ASSERT_FALSE( VfsFileExists( folder + "PM_Gravel.gupassetdata.json" ) );
            ASSERT_FALSE( VfsFileExists( folder + "PM_Bad.gupphysmat.json" ) );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "the physical material is not valid" ) );

            CORE::CDataNode document;
            ASSERT_TRUE( CDataFileCodec::Load( folder + "PM_Gravel.gupphysmat.json", document ) );
            ASSERT_TRUE( "gupphysmat" == document.GetAttributeValueOrChildValueByName( "format" ).AsString() );
            CAssetPhysicalMaterial loaded;
            ASSERT_TRUE( loaded.Deserialize( document ) && loaded.HasSameValues( gravel ) && "Gravel" == loaded.name );
        }
        catch ( ... )
        {
            GetDataObjectCookStepRegistry().Unregister( &step );
            throw;
        }
        ASSERT_TRUE( GetDataObjectCookStepRegistry().Unregister( &step ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObjects: a soundConcurrency data object is the generic container with the group of its sounds in the payload" )
    try
    {
        MakeWorkFolder( "dataobjectsconcurrency" );
        CAssetScene scene;
        CAssetDataObject limit( "SC_Limit", CAssetDataObject::KindSoundConcurrency );
        limit.className = "SoundConcurrency";
        limit.sourcePath = AssetPath;
        limit.payload.SetAttribute( "id", CORE::CString( "/Game/Sound/SC_Limit.SC_Limit" ) );
        limit.payload.SetAttribute( "maxInstances", (UInt32) 4 );
        limit.payload.SetAttribute( "resolution", CORE::CString( "StopQuietest" ) );
        limit.payload.SetAttribute( "volumeScale", 0.5f );
        limit.payload.SetAttribute( "retriggerTime", 0.25f );
        limit.payload.SetAttribute( "perOwner", true );
        scene.dataObjects.push_back( limit );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "dataobjectsconcurrency", AssetPath, asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "dataobjectsconcurrency", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString folder = GetProfileDir( "dataobjectsconcurrency" ) + "/" + AssetFolder;
        const CORE::CString path = folder + "SC_Limit.gupassetdata.json";
        ASSERT_TRUE( VfsFileExists( path ) && ReportHasFile( report, path ) );
        CORE::CDataNode loaded;
        ASSERT_TRUE( CDataFileCodec::Load( path, loaded ) );
        CAssetDataObject object;
        ASSERT_TRUE( object.ParseDocument( loaded ) );
        ASSERT_TRUE( CAssetDataObject::KindSoundConcurrency == object.kind && "SoundConcurrency" == object.className );
        const CORE::CDataNode& payload = object.payload;
        ASSERT_TRUE( "/Game/Sound/SC_Limit.SC_Limit" == payload.GetAttributeValueOrChildValueByName( "id" ).AsString() );
        ASSERT_TRUE( 4 == payload.GetAttributeValueOrChildValueByName( "maxInstances" ).AsUInt32( 0, true ) && payload.GetAttributeValueOrChildValueByName( "perOwner" ).AsBool( false, true ) );
        ASSERT_TRUE( 0.25f == payload.GetAttributeValueOrChildValueByName( "retriggerTime" ).AsFloat32( 0.0f, true ) );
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
