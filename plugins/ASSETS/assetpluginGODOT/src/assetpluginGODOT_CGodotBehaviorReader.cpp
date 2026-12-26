/*
 *  assetpluginGODOT: what the readers of behavior trees share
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTPATHS_H
#include "assetpluginGODOT_CGodotPaths.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTPATHS_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTSCRIPTTYPEREADER_H
#include "assetpluginGODOT_CGodotScriptTypeReader.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTSCRIPTTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTSCRIPTTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#include "assetpluginGODOT_CGodotVariant.h"
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTVARIANT_H ? */

#include "assetpluginGODOT_CGodotBehaviorReader.h"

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

namespace {

const UInt32 MaxScriptDepth = 16;
const UInt32 MaxDataDepth = 16;

/*-------------------------------------------------------------------------*/

/** "MoveToTarget" as "move_to_target", the name that the file of a class has by convention */
CORE::CString
MakeSnakeCase( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString result;
    const char* text = name.C_String();
    for ( const char* c = text; 0 != *c; ++c )
    {
        const bool isUpper = *c >= 'A' && *c <= 'Z';
        if ( isUpper && c > text && ( c[ -1 ] < 'A' || c[ -1 ] > 'Z' ) )
            result += "_";
        result += CORE::CString( c, 1 );
    }
    return result.Lowercase();
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

const char* const CGodotBehaviorReader::SourceName = "godot";

/*-------------------------------------------------------------------------*/

CGodotBehaviorReader::CWork::CWork( const CGodotDocument& sourceDocument, ASSETCONVERTER::CAssetPackContext& packContext, ASSETCONVERTER::CAssetScene& targetScene, ASSETCONVERTER::CConversionReport& targetReport )
    : document( sourceDocument )
    , context( packContext )
    , scene( targetScene )
    , report( targetReport )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGodotBehaviorReader::CScript::CScript( void )
    : path()
    , className()
    , baseClasses()
    , type()
    , isFound( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGodotBehaviorReader::CScript::IsKindOf( const char* name ) const
{GUCEF_TRACE;

    if ( className == name )
        return true;
    for ( size_t i=0; i<baseClasses.size(); ++i )
        if ( baseClasses[ i ] == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CGodotBehaviorReader::CGodotBehaviorReader( CWork& work, BEHAVETREE::CBehaveTreeImport& result )
    : BEHAVETREE::CBehaveSourceConverter( result )
    , m_work( work )
    , m_scripts()
    , m_types()
    , m_weights()
    , m_references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGodotBehaviorReader::~CGodotBehaviorReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGodotBehaviorReader::CWork&
CGodotBehaviorReader::GetWork( void )
{GUCEF_TRACE;

    return m_work;
}

/*-------------------------------------------------------------------------*/

const CGodotBehaviorReader::CScript*
CGodotBehaviorReader::GetScript( const CGodotDocument& document, const CORE::CDataNode& section )
{GUCEF_TRACE;

    CORE::CString kind, id, type, path, uid;
    if ( !CGodotVariant::GetReference( CGodotVariant::FindProperty( section, "script" ), kind, id ) || "ExtResource" != kind || !document.GetExtResourceInfo( id, type, path, uid ) )
        return GUCEF_NULL;
    return GetScript( document.GetAssetPath(), path, uid, 0 );
}

/*-------------------------------------------------------------------------*/

const CGodotBehaviorReader::CScript*
CGodotBehaviorReader::GetScript( const CORE::CString& referrer, const CORE::CString& path, const CORE::CString& uid, const UInt32 depth )
{GUCEF_TRACE;

    const CORE::CString key = path.IsNULLOrEmpty() ? uid : path;
    const TScriptMap::const_iterator known = m_scripts.find( key );
    if ( known != m_scripts.end() )
        return &(*known).second;

    CScript script;
    CORE::CString assetPath, text, baseClass;
    script.path = CGodotPaths::StripScheme( path );
    script.className = ASSETCONVERTER::CVfsPaths::StemOf( script.path );
    if ( CGodotPaths::Resolve( m_work.context, referrer, path, uid, assetPath ) )
    {
        const CORE::CString vfsPath = m_work.context.ToVfsPath( assetPath );
        script.className = ASSETCONVERTER::CVfsPaths::StemOf( assetPath );
        if ( script.path.IsNULLOrEmpty() )
            script.path = assetPath;
        CORE::CDynamicBuffer buffer;
        if ( "gd" == ASSETCONVERTER::CVfsPaths::ExtensionOf( assetPath ) && VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( buffer, vfsPath, "rb" ) && buffer.GetDataSize() > 0 )
        {
            CGodotScriptTypeReader::Read( CORE::CString( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() ), script.type, baseClass );
            script.isFound = true;
            if ( !script.type.GetClassName().IsNULLOrEmpty() )
                script.className = script.type.GetClassName();
            script.type.SetOrigin( assetPath );
            m_work.scene.AddDependency( vfsPath );
        }
    }
    else
        m_work.scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, key, true );

    // the classes above it: a path, or a name whose file is called after it
    if ( !baseClass.IsNULLOrEmpty() && depth < MaxScriptDepth )
    {
        const CScript* base = GUCEF_NULL;
        if ( baseClass.HasSubstr( ".gd" ) >= 0 )
        {
            base = GetScript( assetPath, baseClass, CORE::CString::Empty, depth + 1 );
            if ( GUCEF_NULL != base )
                script.baseClasses.push_back( base->className );
        }
        else
        {
            script.baseClasses.push_back( baseClass );
            const CORE::CString names[] = { MakeSnakeCase( baseClass ) + ".gd", baseClass + ".gd" };
            for ( UInt32 n=0; n<2 && GUCEF_NULL == base; ++n )
            {
                CORE::CString::StringVector files;
                if ( !m_work.context.FindFilesByName( names[ n ], files ) )
                    continue;
                for ( size_t f=0; f<files.size() && GUCEF_NULL == base; ++f )
                {
                    CORE::CString file;
                    if ( !m_work.context.ToAssetPath( files[ f ], file ) || file == assetPath )
                        continue;
                    const CScript* candidate = GetScript( assetPath, file, CORE::CString::Empty, depth + 1 );
                    if ( GUCEF_NULL != candidate && candidate->className == baseClass )
                        base = candidate;
                }
            }
        }
        if ( GUCEF_NULL != base )
        {
            script.baseClasses.insert( script.baseClasses.end(), base->baseClasses.begin(), base->baseClasses.end() );
            // a script has the exported variables of the scripts above it as well
            const BEHAVETREE::CBehaveTypeDescriptor::TPropertyVector& properties = base->type.GetProperties();
            for ( size_t p=0; p<properties.size(); ++p )
                if ( GUCEF_NULL == script.type.FindProperty( properties[ p ].GetName() ) )
                    script.type.SetProperty( properties[ p ] );
        }
    }
    return &(*m_scripts.insert( std::make_pair( key, script ) ).first).second;
}

/*-------------------------------------------------------------------------*/

bool
CGodotBehaviorReader::FindResource( const CGodotDocument& document, const CORE::CString& id, CORE::CString& type, CORE::CString& path, CORE::CString& assetPath )
{GUCEF_TRACE;

    CORE::CString uid;
    if ( !document.GetExtResourceInfo( id, type, path, uid ) )
        return false;
    const CORE::CString via = path.IsNULLOrEmpty() ? uid : path;
    const bool isFound = CGodotPaths::Resolve( m_work.context, document.GetAssetPath(), path, uid, assetPath );
    path = path.IsNULLOrEmpty() ? uid : CGodotPaths::StripScheme( path );
    if ( !isFound )
    {
        m_work.scene.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, via, true );
        return false;
    }
    const CORE::CString vfsPath = m_work.context.ToVfsPath( assetPath );
    m_work.scene.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, via, true );
    m_references.push_back( ASSETCONVERTER::CAssetReference( ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, via, true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBehaveSourceField
CGodotBehaviorReader::MakeField( const CGodotDocument& document, const CORE::CString& name, const CORE::CDataNode& value, const UInt32 depth )
{GUCEF_TRACE;

    const CORE::CString typeName = CGodotVariant::GetType( &value );
    BEHAVETREE::CBehaveSourceField field( name, typeName, CORE::CVariant() );
    if ( CGodotVariant::IsScalar( &value ) )
    {
        field.SetValue( value.GetValue() );
        return field;
    }
    CORE::CString kind, id;
    if ( CGodotVariant::GetReference( &value, kind, id ) )
    {
        if ( "ExtResource" == kind )
        {
            CORE::CString type, path, assetPath;
            const bool isFound = FindResource( document, id, type, path, assetPath );
            field.SetSourceType( type );
            field.SetValue( CORE::CVariant( isFound ? assetPath : path ) );
            return field;
        }
        const CORE::CDataNode* section = document.FindSubResource( id );
        const CORE::CDataNode* properties = GUCEF_NULL == section || depth >= MaxDataDepth ? GUCEF_NULL : section->FindChild( "properties" );
        CORE::CDataNode data( name, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL != section )
        {
            field.SetSourceType( section->GetAttributeValue( "type" ).AsString() );
            data.SetAttribute( "type", field.GetSourceType() );
        }
        for ( const CORE::CDataNode* property = GUCEF_NULL == properties ? GUCEF_NULL : properties->GetFirstChild(); GUCEF_NULL != property; property = property->GetNext() )
        {
            const BEHAVETREE::CBehaveSourceField member = MakeField( document, property->GetName(), *property, depth + 1 );
            if ( member.HasData() )
                data.AddChild( member.GetData() );
            else if ( member.HasValue() )
                data.SetAttribute( member.GetName(), member.GetValue() );
        }
        field.SetData( data );
        return field;
    }
    CGodotVariant::TNumberVector numbers;
    if ( ( typeName.StartsWith( "Vector" ) || "Quaternion" == typeName || "Color" == typeName ) && CGodotVariant::GetNumbers( &value, numbers ) && !numbers.empty() )
    {
        CORE::CString text;
        for ( size_t n=0; n<numbers.size(); ++n )
            text += ( 0 == n ? "" : "," ) + CORE::DoubleToString( numbers[ n ] );
        field.SetValue( CORE::CVariant( text ) );
        return field;
    }
    CORE::CDataNode holder( "holder", GUCEF_DATATYPE_OBJECT );
    CGodotVariant::AddPlain( holder, name, value );
    const CORE::CDataNode* data = holder.FindChild( name );
    if ( GUCEF_NULL != data )
        field.SetData( *data );
    return field;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::CBlackboardKeyDefinition
CGodotBehaviorReader::MakeKey( const CORE::CString& name, const CORE::CString& typeName, const CORE::CVariant& initialValue )
{GUCEF_TRACE;

    BEHAVETREE::CBlackboardKeyDefinition key( name, BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT );
    CORE::CString text = initialValue.AsString();
    if ( "bool" == typeName )
    {
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_BOOL );
        if ( !text.IsNULLOrEmpty() )
            text = CORE::BoolToString( initialValue.AsBool( false, true ) );
    }
    else if ( "int" == typeName )
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_INT );
    else if ( "float" == typeName )
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_FLOAT );
    else if ( "String" == typeName )
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_STRING );
    else if ( "StringName" == typeName )
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_NAME );
    else if ( "Vector2" == typeName || "Vector2i" == typeName || "Vector3" == typeName || "Vector3i" == typeName )
    {
        key.SetKeyType( BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR );
        // a key holds three components
        if ( 1 == text.GetCharacterCount( ',' ) )
            text += ",0";
    }
    else
    {
        key.SetBaseClass( typeName );
        text.Clear();
    }
    BEHAVETREE::CBlackboardValue test( key.GetKeyType() );
    if ( !text.IsNULLOrEmpty() && test.SetFromText( text ) )
        key.SetInitialValue( text );
    return key;
}

/*-------------------------------------------------------------------------*/

void
CGodotBehaviorReader::EnsureKey( const CORE::CString& name, const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& field )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || GUCEF_NULL != GetResult().GetBlackboard().FindKey( name ) )
        return;
    const CORE::CString otherKey = source.GetKeyName( field );
    const BEHAVETREE::CBlackboardKeyDefinition* other = otherKey.IsNULLOrEmpty() ? GUCEF_NULL : GetResult().GetBlackboard().FindKey( otherKey );
    const BEHAVETREE::CBehaveSourceField* value = source.FindField( field );
    if ( GUCEF_NULL != other )
    {
        BEHAVETREE::CBlackboardKeyDefinition key( name, other->GetKeyType() );
        key.SetBaseClass( other->GetBaseClass() );
        GetResult().AddKey( key );
    }
    else if ( GUCEF_NULL != value && value->HasValue() )
        GetResult().AddKey( MakeKey( name, value->GetSourceType(), CORE::CVariant() ) );
}

/*-------------------------------------------------------------------------*/

void
CGodotBehaviorReader::SetChildWeight( const BEHAVETREE::TBehaveSourceNodeNoLockPtr& child, const Float32 weight )
{GUCEF_TRACE;

    if ( !child.IsNULL() )
        m_weights[ child.GetPointer() ] = weight;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotBehaviorReader::MakeRandomComposite( const BEHAVETREE::TBehaviorTreeNodeType nodeType, const BEHAVETREE::CBehaveSourceNode& source, const bool isWeighted )
{GUCEF_TRACE;

    if ( source.GetChildren().empty() )
        return MakeComposite( nodeType, source );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = GetResult().MakeNode( nodeType, source );
    node->SetParameter( "childOrder", isWeighted ? "weighted" : "random" );
    for ( size_t c=0; c<source.GetChildren().size(); ++c )
    {
        BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr child = ConvertNode( *source.GetChildren()[ c ] );
        if ( child.IsNULL() )
            continue;
        const TWeightMap::const_iterator weight = m_weights.find( source.GetChildren()[ c ].GetPointer() );
        if ( isWeighted && weight != m_weights.end() )
            child->SetWeight( (*weight).second );
        node->AddChild( child );
    }
    return node;
}

/*-------------------------------------------------------------------------*/

BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr
CGodotBehaviorReader::MakeDelayed( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& field, const Float32 defaultValue )
{GUCEF_TRACE;

    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr node = GetResult().MakeNode( BEHAVETREE::BTNODETYPE_SEQUENCE, source );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr wait = BEHAVETREE::CBehaviorTreeNodeDefinition::Make( BEHAVETREE::BTNODETYPE_WAIT, source.GetName() + " wait" );
    BEHAVETREE::CBehaveTreeImport::SetNumber( wait, "waitTime", source, field, defaultValue );
    node->AddChild( wait );
    BEHAVETREE::TBehaviorTreeNodeDefinitionNoLockPtr child;
    if ( !source.GetChildren().empty() )
        child = ConvertNode( *source.GetChildren()[ 0 ] );
    node->AddChild( child.IsNULL() ? BEHAVETREE::CBehaveTreeImport::MakeFinish( source.GetName(), false ) : child );
    return node;
}

/*-------------------------------------------------------------------------*/

void
CGodotBehaviorReader::AddClassScript( const CORE::CString& className, const CScript& script )
{GUCEF_TRACE;

    if ( script.isFound )
        m_types[ className ] = script.type;
}

/*-------------------------------------------------------------------------*/

bool
CGodotBehaviorReader::ConvertToScene( const BEHAVETREE::CBehaveSourceNode& root, const CORE::CString& className )
{GUCEF_TRACE;

    BEHAVETREE::CBehaveTreeImport& result = GetResult();
    ASSETCONVERTER::CConversionReport& report = m_work.report;
    const CORE::CString name = result.GetTree().GetName();

    CORE::CString problem = "the tree is empty, too deep or too large";
    bool ok = ConvertTree( root );
    if ( ok )
    {
        const BEHAVETREE::CBehaveTreeImport::TClassRoleMap& roles = result.GetExternalClassRoles();
        for ( BEHAVETREE::CBehaveTreeImport::TClassRoleMap::const_iterator i = roles.begin(); i != roles.end(); ++i )
        {
            const TTypeMap::const_iterator found = m_types.find( (*i).first );
            if ( found == m_types.end() )
                continue;
            BEHAVETREE::CBehaveTypeDescriptor type( (*found).second );
            type.SetClassName( (*i).first );
            if ( type.GetTitle().IsNULLOrEmpty() )
                type.SetTitle( (*i).first );
            type.SetRole( (*i).second );
            type.SetTypeName( "composite" == (*i).second ? "externalComposite" : "external" );
            result.GetTypes().SetType( type );
        }
        result.GetTypes().SetName( name );
        ok = result.Finish( problem );
    }
    if ( !ok )
    {
        report.AddError( SourceName, name, "The behavior tree cannot be converted: " + problem );
        return false;
    }

    for ( size_t n=0; n<result.GetNotes().size(); ++n )
        report.AddInfo( SourceName, name, result.GetNotes()[ n ] );
    const BEHAVETREE::CBehaveTreeImport::TClassCountMap& counts = result.GetExternalClassCounts();
    for ( BEHAVETREE::CBehaveTreeImport::TClassCountMap::const_iterator i = counts.begin(); i != counts.end(); ++i )
        report.AddWarning( SourceName, name, "Class " + (*i).first + ": " + CORE::UInt32ToString( (*i).second ) + " objects are kept as external nodes or decorators: the product provides their handlers" );

    const CORE::CIConfigurable* const documents[] = { &result.GetTree(), &result.GetBlackboard(), &result.GetViewData(), &result.GetTypes() };
    const CORE::CString kinds[] = { ASSETCONVERTER::CAssetDataObject::KindBehaviorTree, ASSETCONVERTER::CAssetDataObject::KindBlackboard, ASSETCONVERTER::CAssetDataObject::KindBehaviorTreeView, ASSETCONVERTER::CAssetDataObject::KindBehaviorTypes };
    const bool isPresent[] = { true, !result.GetBlackboard().GetKeys().empty(), !result.GetViewData().IsEmpty(), !result.GetTypes().GetTypes().empty() };
    for ( UInt32 d=0; d<4; ++d )
    {
        if ( !isPresent[ d ] )
            continue;
        ASSETCONVERTER::CAssetDataObject object( name, kinds[ d ] );
        object.m_sourcePath = m_work.document.GetAssetPath();
        if ( 0 == d )
        {
            object.m_className = className;
            ASSETCONVERTER::CAssetReference::Normalise( m_references );
            object.m_references = m_references;
        }
        if ( documents[ d ]->SaveConfig( object.m_payload ) )
        {
            m_work.scene.m_dataObjects.push_back( object );
            continue;
        }
        report.AddError( SourceName, name, "The " + kinds[ d ] + " of the behavior tree cannot be written" );
        if ( 0 == d )
            return false;
    }
    report.AddInfo( SourceName, name, "Behavior tree with " + CORE::UInt32ToString( result.GetNodeCount() ) + " nodes and " + CORE::UInt32ToString( (UInt32) result.GetBlackboard().GetKeys().size() ) + " blackboard keys" );
    return true;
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
