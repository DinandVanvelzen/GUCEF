/*
 *  assetpluginUNITY: finds the behavior trees in the files of a Unity project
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

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#include "assetpluginUNITY_CUnityScriptTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityBehaviorReader.h"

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

CUnityBehaviorReader::CScriptType::CScriptType( void )
    : isFound( false )
    , type()
    , baseClass()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityBehaviorReader::CUnityBehaviorReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result )
    : BEHAVETREE::CBehaveSourceConverter( result )
    , m_project( project )
    , m_references()
    , m_scriptTypes()
    , m_typeHints()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityBehaviorReader::~CUnityBehaviorReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityProject&
CUnityBehaviorReader::GetProject( void )
{GUCEF_TRACE;

    return m_project;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityBehaviorReader::GetTypeArgument( const CORE::CString& typeName )
{GUCEF_TRACE;

    const Int32 begin = typeName.HasSubstr( "[[", true );
    if ( begin < 0 )
        return typeName;
    // the outermost brackets
    const Int32 end = typeName.HasSubstr( "]]", false );
    return typeName.SubstrFromRange( (UInt32) begin + 2, end > begin ? (UInt32) end : typeName.Length() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityBehaviorReader::GetShortTypeName( const CORE::CString& typeName )
{GUCEF_TRACE;

    const Int32 arguments = typeName.HasSubstr( "[[", true );
    CORE::CString name = arguments >= 0 ? typeName.SubstrFromRange( 0, (UInt32) arguments ) : typeName;
    const Int32 assembly = name.HasChar( ',', true );
    if ( assembly >= 0 )
        name = name.SubstrFromRange( 0, (UInt32) assembly );
    const Int32 generic = name.HasChar( '`', true );
    if ( generic >= 0 )
        name = name.SubstrFromRange( 0, (UInt32) generic );
    name = name.ReplaceChar( '+', '.' ).ReplaceChar( '/', '.' );
    const CORE::CString::StringVector parts = name.ParseElements( '.', false );
    if ( !parts.empty() )
        name = parts.back();
    return arguments >= 0 ? name + "<" + GetShortTypeName( GetTypeArgument( typeName ) ) + ">" : name;
}

/*-------------------------------------------------------------------------*/

CORE::CVariant
CUnityBehaviorReader::MakeValue( const CORE::CString& typeName, const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString valueType = CUnityScriptTypeReader::GetValueType( GetShortTypeName( typeName ) );
    if ( "bool" == valueType )
        return CORE::CVariant( "1" == text || "true" == text.Lowercase() );
    Float64 number = 0.0;
    if ( "float" == valueType && CUnityYamlReader::ParseFloat( text, number ) )
        return CORE::CVariant( (Float32) number );
    Int64 integer = 0;
    if ( "int" == valueType && CUnityYamlReader::ParseInt64( text, integer ) )
        return CORE::CVariant( integer );
    return CORE::CVariant( text );
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBlackboardKeyDefinition
CUnityBehaviorReader::MakeKey( const CORE::CString& name, const CORE::CString& typeName, const CORE::CVariant& initialValue )
{GUCEF_TRACE;

    const CORE::CString shortName = GetShortTypeName( typeName );
    const CORE::CString valueType = CUnityScriptTypeReader::GetValueType( shortName );
    BEHAVETREE::CBlackboardKeyDefinition key( name, BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT );
    CORE::CString text = initialValue.AsString();
    if ( "float" == valueType )
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT );
    else if ( "int" == valueType )
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_INT );
    else if ( "bool" == valueType )
    {
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_BOOL );
        if ( !initialValue.IsNULLOrEmpty() )
            text = CORE::BoolToString( initialValue.AsBool( false, true ) );
    }
    else if ( "text" == valueType )
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_STRING );
    else if ( "vector" == valueType )
    {
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR );
        // a key holds three components
        if ( !text.IsNULLOrEmpty() && 1 == text.GetCharacterCount( ',' ) )
            text += ",0";
    }
    else
    {
        // an object has no text form; a number is the value of an enumeration
        Int64 number = 0;
        if ( CUnityYamlReader::ParseInt64( text, number ) && shortName.HasChar( '<', true ) < 0 )
        {
            key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_ENUM );
            key.SetEnumName( shortName );
        }
        else
        {
            key.SetBaseClass( shortName );
            text.Clear();
        }
    }
    BEHAVETREE::CBlackboardValue test( key.GetKeyType() );
    if ( !text.IsNULLOrEmpty() && test.SetFromText( text ) )
        key.SetInitialValue( text );
    return key;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorReader::GetComparison( const CORE::CString& value, const char* const* names, const UInt32 nameCount, BEHAVETREE::TBlackboardOperation& operation )
{GUCEF_TRACE;

    CORE::CString name = value.Lowercase();
    Int64 number = 0;
    if ( CUnityYamlReader::ParseInt64( name, number ) )
    {
        if ( number < 0 || number >= (Int64) nameCount )
            return false;
        name = CORE::CString( names[ number ] ).Lowercase();
    }
    const bool hasEqual = name.HasSubstr( "equal" ) >= 0;
    if ( name.HasSubstr( "not" ) >= 0 )
        operation = BEHAVETREE::BLACKBOARDOPERATION_NOT_EQUAL;
    else if ( name.HasSubstr( "greater" ) >= 0 )
        operation = hasEqual ? BEHAVETREE::BLACKBOARDOPERATION_GREATER_OR_EQUAL : BEHAVETREE::BLACKBOARDOPERATION_GREATER;
    else if ( name.HasSubstr( "less" ) >= 0 || name.HasSubstr( "lower" ) >= 0 )
        operation = hasEqual ? BEHAVETREE::BLACKBOARDOPERATION_LESS_OR_EQUAL : BEHAVETREE::BLACKBOARDOPERATION_LESS;
    else if ( hasEqual )
        operation = BEHAVETREE::BLACKBOARDOPERATION_EQUAL;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorReader::IsClassInNamespace( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& prefix )
{GUCEF_TRACE;

    return source.GetClassName().StartsWith( prefix + "." );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityBehaviorReader::DescribeObject( const CUnityReference& reference )
{GUCEF_TRACE;

    if ( reference.IsNull() )
        return CORE::CString::Empty;
    CORE::CString path;
    if ( reference.IsLocal() || !m_project.ResolveGuid( reference.guid, path ) )
    {
        if ( !reference.IsLocal() && !reference.IsBuiltin() )
            m_project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, reference.guid, true );
        return reference.ToString();
    }
    m_project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, path, reference.guid, true );
    m_references.push_back( ASSETCONVERTER::CAssetReference( ASSETCONVERTER::CAssetReference::KindDependsOn, path, CUnityProject::GuidVia( reference.guid ), true ) );
    return m_project.Describe( path );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityBehaviorReader::GetTreeName( const CUnityReference& reference )
{GUCEF_TRACE;

    CORE::CString path;
    if ( reference.IsNull() || reference.IsLocal() )
        return CORE::CString::Empty;
    DescribeObject( reference );
    return m_project.ResolveGuid( reference.guid, path ) ? ASSETCONVERTER::CVfsPaths::StemOf( path ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityBehaviorReader::GetVectorText( const CORE::CDataNode& mapping )
{GUCEF_TRACE;

    static const char* const components[] = { "x", "y", "z", "w" };
    CORE::CString text;
    UInt32 count = 0;
    for ( UInt32 c=0; c<4; ++c )
    {
        if ( !mapping.IsAttribute( components[ c ] ) )
            continue;
        ++count;
        text += ( text.IsNULLOrEmpty() ? "" : "," ) + mapping.GetAttributeValue( components[ c ] ).AsString();
    }
    return count > 1 && count == mapping.GetAttCount() && !mapping.HasChildren() ? text : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaveSourceField
CUnityBehaviorReader::MakeField( const CORE::CString& name, const CORE::CString& typeName, const CORE::CDataNode& mapping, const CORE::CString& member )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveSourceField field( name, typeName, CORE::CVariant() );
    if ( CUnityYamlReader::HasScalar( mapping, member ) )
    {
        const CORE::CString text = CUnityYamlReader::GetString( mapping, member );
        if ( !text.IsNULLOrEmpty() || "text" == CUnityScriptTypeReader::GetValueType( GetShortTypeName( typeName ) ) )
            field.SetValue( MakeValue( typeName, text ) );
        return field;
    }
    const CORE::CDataNode* node = mapping.FindChild( member );
    if ( GUCEF_NULL == node )
        return field;
    if ( node->IsAttribute( "fileID" ) )
    {
        CUnityReference reference;
        reference.Read( node );
        const CORE::CString object = DescribeObject( reference );
        if ( !object.IsNULLOrEmpty() )
            field.SetValue( CORE::CVariant( object ) );
        return field;
    }
    const CORE::CString vector = GetVectorText( *node );
    if ( !vector.IsNULLOrEmpty() )
        field.SetValue( CORE::CVariant( vector ) );
    else if ( node->HasChildren() || node->GetAttCount() > 0 )
        field.SetData( *node );
    return field;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorReader::FindScriptType( const CORE::CString& className, BEHAVETREE::CBehaveTypeDescriptor& type, CORE::CString& baseClass )
{GUCEF_TRACE;

    TScriptTypeMap::const_iterator known = m_scriptTypes.find( className );
    if ( known == m_scriptTypes.end() )
    {
        // a script has the name of its class, that is what the editor asks for
        CScriptType script;
        const CORE::CString shortName = GetShortTypeName( className );
        CORE::CString::StringVector paths;
        if ( m_project.GetContext().FindFilesByName( shortName + ".cs", paths ) )
            for ( size_t p=0; p<paths.size() && !script.isFound; ++p )
            {
                CORE::CString text;
                if ( !CUnityProject::LoadText( paths[ p ], text ) || !CUnityScriptTypeReader::Read( text, shortName, script.type, script.baseClass ) )
                    continue;
                script.isFound = true;
                script.type.SetClassName( className );
                script.type.SetOrigin( m_project.Describe( paths[ p ] ) );
                m_project.AddDependency( paths[ p ] );
            }
        known = m_scriptTypes.insert( std::make_pair( className, script ) ).first;
    }
    if ( !(*known).second.isFound )
        return false;
    type = (*known).second.type;
    baseClass = (*known).second.baseClass;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorReader::AddTypeHint( const BEHAVETREE::CBehaveTypeDescriptor& type )
{GUCEF_TRACE;

    m_typeHints[ type.GetClassName() ] = type;
}

/*-------------------------------------------------------------------------*/

void
CUnityBehaviorReader::AddTypes( void )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    const BEHAVETREE::CBehaveTreeImport::TClassRoleMap& roles = result.GetExternalClassRoles();
    for ( BEHAVETREE::CBehaveTreeImport::TClassRoleMap::const_iterator i = roles.begin(); i != roles.end(); ++i )
    {
        BEHAVETREE::CBehaveTypeDescriptor type;
        CORE::CString baseClass;
        const bool hasScript = FindScriptType( (*i).first, type, baseClass );
        const TTypeMap::const_iterator hint = m_typeHints.find( (*i).first );
        if ( !hasScript && hint == m_typeHints.end() )
            continue;
        if ( !hasScript )
            type = (*hint).second;
        else if ( hint != m_typeHints.end() )
        {
            if ( type.GetTitle().IsNULLOrEmpty() )
                type.SetTitle( (*hint).second.GetTitle() );
            if ( type.GetHelp().IsNULLOrEmpty() )
                type.SetHelp( (*hint).second.GetHelp() );
            const BEHAVETREE::CBehaveTypeDescriptor::TPropertyVector& properties = (*hint).second.GetProperties();
            for ( size_t p=0; p<properties.size(); ++p )
                if ( GUCEF_NULL == type.FindProperty( properties[ p ].GetName() ) )
                    type.SetProperty( properties[ p ] );
        }
        if ( type.GetTitle().IsNULLOrEmpty() )
            type.SetTitle( GetShortTypeName( (*i).first ) );
        type.SetRole( (*i).second );
        type.SetTypeName( "composite" == (*i).second ? "externalComposite" : "external" );
        result.GetTypes().SetType( type );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityBehaviorReader::ConvertToScene( const BEHAVETREE::CBehaveSourceNode& root, const TNodeVector& parkedNodes, const CORE::CString& className )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    ASSETCONVERTER::CConversionReport& report = m_project.GetReport();
    const CORE::CString name = result.GetTree().GetName();
    const CORE::CString source = CUnityProject::SourceName;

    CORE::CString problem = "the tree is empty, too deep or too large";
    bool ok = ConvertTree( root );
    if ( ok )
    {
        for ( size_t p=0; p<parkedNodes.size(); ++p )
            ConvertParkedNode( *parkedNodes[ p ] );
        AddTypes();
        ok = result.Finish( problem );
    }
    if ( !ok )
    {
        report.AddError( source, name, "The behavior tree cannot be converted: " + problem );
        return false;
    }

    for ( size_t n=0; n<result.GetNotes().size(); ++n )
        report.AddInfo( source, name, result.GetNotes()[ n ] );
    const BEHAVETREE::CBehaveTreeImport::TClassCountMap& counts = result.GetExternalClassCounts();
    for ( BEHAVETREE::CBehaveTreeImport::TClassCountMap::const_iterator i = counts.begin(); i != counts.end(); ++i )
        report.AddWarning( source, name, "Class " + (*i).first + ": " + CORE::UInt32ToString( (*i).second ) + " objects are kept as external nodes or decorators: the product provides their handlers" );

    ASSETCONVERTER::CAssetScene& scene = m_project.GetScene();
    ASSETCONVERTER::CAssetDataObject tree( name, ASSETCONVERTER::CAssetDataObject::KindBehaviorTree );
    tree.m_className = className;
    tree.m_sourcePath = m_project.Describe( m_project.GetAssetPath() );
    ASSETCONVERTER::CAssetReference::Normalise( m_references );
    tree.m_references = m_references;
    if ( !result.GetTree().SaveConfig( tree.m_payload ) )
    {
        report.AddError( source, name, "The behavior tree cannot be written" );
        return false;
    }
    scene.m_dataObjects.push_back( tree );

    const CORE::CIConfigurable* const documents[] = { &result.GetBlackboard(), &result.GetViewData(), &result.GetTypes() };
    const CORE::CString kinds[] = { ASSETCONVERTER::CAssetDataObject::KindBlackboard, ASSETCONVERTER::CAssetDataObject::KindBehaviorTreeView, ASSETCONVERTER::CAssetDataObject::KindBehaviorTypes };
    const bool isPresent[] = { !result.GetBlackboard().GetKeys().empty(), !result.GetViewData().IsEmpty(), !result.GetTypes().GetTypes().empty() };
    result.GetTypes().SetName( name );
    for ( UInt32 d=0; d<3; ++d )
    {
        if ( !isPresent[ d ] )
            continue;
        ASSETCONVERTER::CAssetDataObject object( name, kinds[ d ] );
        object.m_sourcePath = tree.m_sourcePath;
        if ( documents[ d ]->SaveConfig( object.m_payload ) )
            scene.m_dataObjects.push_back( object );
        else
            report.AddWarning( source, name, "The " + kinds[ d ] + " of the behavior tree cannot be written" );
    }
    report.AddInfo( source, name, "Behavior tree with " + CORE::UInt32ToString( result.GetNodeCount() ) + " nodes and " + CORE::UInt32ToString( (UInt32) result.GetBlackboard().GetKeys().size() ) + " blackboard keys" );
    return true;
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
