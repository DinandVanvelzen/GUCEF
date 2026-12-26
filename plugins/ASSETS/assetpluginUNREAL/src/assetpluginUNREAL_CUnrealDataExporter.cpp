/*
 *  assetpluginUNREAL: Tagged properties of an export as data of the GUCEF data form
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

#include <string.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H
#include "assetpluginUNREAL_CUnrealExportText.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A type name tree as text, "MapProperty(NameProperty,StructProperty(Foo(/Script/Bar)))", split in its name and the texts of its parameters */
struct STypeText
{
    CORE::CString name;
    CORE::CString::StringVector params;
};

/*-------------------------------------------------------------------------*/

void
ParseTypeText( const CORE::CString& text, STypeText& type )
{GUCEF_TRACE;

    type.name = CORE::CString::Empty;
    type.params.clear();
    const char* chars = text.C_String();
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    UInt32 open = size;
    for ( UInt32 i=0; i<size; ++i )
        if ( '(' == chars[ i ] )
        {
            open = i;
            break;
        }
    type.name = CORE::CString( chars, open );
    if ( open >= size )
        return;
    UInt32 depth = 0;
    UInt32 start = open + 1;
    for ( UInt32 i=open+1; i<size; ++i )
    {
        const char c = chars[ i ];
        if ( '(' == c )
            ++depth;
        else
        if ( ')' == c )
        {
            if ( 0 == depth )
            {
                if ( i > start )
                    type.params.push_back( CORE::CString( chars + start, i - start ) );
                return;
            }
            --depth;
        }
        else
        if ( ',' == c && 0 == depth )
        {
            type.params.push_back( CORE::CString( chars + start, i - start ) );
            start = i + 1;
        }
    }
    if ( size > start )
        type.params.push_back( CORE::CString( chars + start, size - start ) );
}

/*-------------------------------------------------------------------------*/

/** The name of the first node of a parameter text: "LinearColor(/Script/CoreUObject)" gives "LinearColor" */
CORE::CString
NameOfParameter( const STypeText& type, UInt32 index )
{GUCEF_TRACE;

    if ( index >= type.params.size() )
        return CORE::CString::Empty;
    STypeText inner;
    ParseTypeText( type.params[ index ], inner );
    return inner.name;
}

/*-------------------------------------------------------------------------*/

bool
IsHexDigit( char c )
{
    return ( c >= '0' && c <= '9' ) || ( c >= 'A' && c <= 'F' ) || ( c >= 'a' && c <= 'f' );
}

/*-------------------------------------------------------------------------*/

/** The numbers of a variant as the number type of the data form: single precision stays single, anything else is double */
CORE::CVariant
CopyNumber( const CORE::CVariant& value )
{GUCEF_TRACE;

    if ( GUCEF_DATATYPE_FLOAT32 == value.GetTypeId() )
        return CORE::CVariant( value.AsFloat32( 0.0f ) );
    return CORE::CVariant( value.AsFloat64( 0.0 ) );
}

/*-------------------------------------------------------------------------*/

/** One component of a vector like struct: the attribute of the binary form, else the child of the tagged form */
CORE::CVariant
GetComponent( const CORE::CDataNode& source, const char* lowerName, const char* upperName )
{GUCEF_TRACE;

    if ( source.IsAttribute( lowerName ) )
        return CopyNumber( source.GetAttributeValue( lowerName ) );
    const CORE::CDataNode* child = source.FindChild( upperName );
    if ( GUCEF_NULL != child )
        return CopyNumber( child->GetValue() );
    return CORE::CVariant( 0.0f );
}

/*-------------------------------------------------------------------------*/

/** The sub struct of a transform: the child of the binary form, else the child of the tagged form */
const CORE::CDataNode*
GetPart( const CORE::CDataNode& source, const char* lowerName, const char* upperName )
{GUCEF_TRACE;

    const CORE::CDataNode* part = source.FindChild( lowerName );
    return GUCEF_NULL != part ? part : source.FindChild( upperName );
}

/*-------------------------------------------------------------------------*/

void
AddNumbers( CORE::CDataNode& parent, const char* slot, const CORE::CVariant* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* list = parent.AddChild( slot, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( values[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
IsNumeric( const CORE::CString& text )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 0 == size )
        return false;
    UInt32 digits = 0;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = chars[ i ];
        if ( c >= '0' && c <= '9' )
            ++digits;
        else
        if ( !( ( '-' == c || '+' == c ) && 0 == i ) && '.' != c && 'e' != c && 'E' != c )
            return false;
    }
    return digits > 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealDataExporter::CUnrealDataExporter( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver )
    : m_package( &package )
    , m_resolver( &resolver )
    , m_notes()
    , m_references()
    , m_unresolved()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealDataExporter::~CUnrealDataExporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealDataExporter::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetReference::TReferenceVector&
CUnrealDataExporter::GetReferences( void ) const
{GUCEF_TRACE;

    return m_references;
}

/*-------------------------------------------------------------------------*/

void
CUnrealDataExporter::AddNote( const CORE::CString& note )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_notes.size(); ++i )
        if ( m_notes[ i ] == note )
            return;
    m_notes.push_back( note );
}

/*-------------------------------------------------------------------------*/

void
CUnrealDataExporter::AddReference( const CORE::CString& relation, const CORE::CString& vfsPath, const CORE::CString& original )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_references.size(); ++i )
        if ( m_references[ i ].target == vfsPath && m_references[ i ].kind == relation )
            return;
    m_references.push_back( ASSETCONVERTER::CAssetReference( relation, vfsPath, original, true ) );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CUnrealDataExporter::AddPropertyNode( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& type )
{GUCEF_TRACE;

    CORE::CDataNode* property = parent.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == property )
        return GUCEF_NULL;
    if ( !name.IsNULLOrEmpty() )
        property->SetAttribute( "name", name );
    property->SetAttribute( "type", type );
    return property;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealDataExporter::GetFriendlyName( const CORE::CString& name )
{GUCEF_TRACE;

    // <Name>_<number>_<32 hexadecimal digits>
    const char* chars = name.C_String();
    const UInt32 size = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( size < 36 || '_' != chars[ size - 33 ] )
        return name;
    for ( UInt32 i=size-32; i<size; ++i )
        if ( !IsHexDigit( chars[ i ] ) )
            return name;
    UInt32 numberStart = size - 33;
    while ( numberStart > 0 && chars[ numberStart - 1 ] >= '0' && chars[ numberStart - 1 ] <= '9' )
        --numberStart;
    if ( numberStart == size - 33 || 0 == numberStart || '_' != chars[ numberStart - 1 ] || numberStart < 2 )
        return name;
    return CORE::CString( chars, numberStart - 1 );
}

/*-------------------------------------------------------------------------*/

void
CUnrealDataExporter::SplitEnumText( const CORE::CString& text, CORE::CString& enumName, CORE::CString& entry )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i+1<size; ++i )
        if ( ':' == chars[ i ] && ':' == chars[ i + 1 ] )
        {
            enumName = CORE::CString( chars, i );
            entry = CORE::CString( chars + i + 2, size - i - 2 );
            return;
        }
    enumName = CORE::CString::Empty;
    entry = text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealDataExporter::GetObjectName( const CORE::CString& path )
{GUCEF_TRACE;

    const char* chars = path.C_String();
    const UInt32 size = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    UInt32 start = 0;
    for ( UInt32 i=0; i<size; ++i )
        if ( '.' == chars[ i ] || ':' == chars[ i ] )
            start = i + 1;
    return CORE::CString( chars + start, size - start );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealDataExporter::GetDataTypeOfStruct( const CORE::CString& structName )
{GUCEF_TRACE;

    struct SStructType { const char* name; const char* type; };
    static const SStructType types[] =
    {
        { "Vector2D", "vector2" }, { "Vector2f", "vector2" }, { "Vector2d", "vector2" },
        { "Vector", "vector3" }, { "Vector3f", "vector3" }, { "Vector3d", "vector3" },
        { "Vector4", "vector4" }, { "Vector4f", "vector4" }, { "Vector4d", "vector4" },
        { "Rotator", "rotator" }, { "Rotator3f", "rotator" }, { "Rotator3d", "rotator" },
        { "Quat", "quat" }, { "Quat4f", "quat" }, { "Quat4d", "quat" },
        { "LinearColor", "colour" }, { "Color", "colour" },
        { "Transform", "transform" }, { "Transform3f", "transform" }, { "Transform3d", "transform" },
        { "Guid", "guid" },
        { GUCEF_NULL, GUCEF_NULL }
    };
    for ( const SStructType* entry = types; GUCEF_NULL != entry->name; ++entry )
        if ( structName == entry->name )
            return entry->type;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDataExporter::GetKindOfClass( const CORE::CString& className, CORE::CString& kindId, CORE::CString& dataKind, CORE::CString& relation )
{GUCEF_TRACE;

    using ASSETCONVERTER::CAssetReference;
    using ASSETCONVERTER::CAssetDataObject;
    struct SClassKind { const char* className; ASSETCONVERTER::EAssetKind kind; const char* dataKind; const CORE::CString* relation; };
    static const SClassKind classes[] =
    {
        { "StaticMesh", ASSETCONVERTER::ASSETKIND_MODEL, "", &CAssetReference::KindUsesMesh },
        { "SkeletalMesh", ASSETCONVERTER::ASSETKIND_MODEL, "", &CAssetReference::KindUsesMesh },
        { "Texture2D", ASSETCONVERTER::ASSETKIND_TEXTURE, "", &CAssetReference::KindUsesTexture },
        { "TextureCube", ASSETCONVERTER::ASSETKIND_TEXTURE, "", &CAssetReference::KindUsesTexture },
        { "VolumeTexture", ASSETCONVERTER::ASSETKIND_TEXTURE, "", &CAssetReference::KindUsesTexture },
        { "Material", ASSETCONVERTER::ASSETKIND_MATERIAL, "", &CAssetReference::KindUsesMaterial },
        { "MaterialInstanceConstant", ASSETCONVERTER::ASSETKIND_MATERIAL, "", &CAssetReference::KindUsesMaterial },
        { "MaterialInterface", ASSETCONVERTER::ASSETKIND_MATERIAL, "", &CAssetReference::KindUsesMaterial },
        { "Skeleton", ASSETCONVERTER::ASSETKIND_SKELETON, "", &CAssetReference::KindUsesSkeleton },
        { "AnimSequence", ASSETCONVERTER::ASSETKIND_ANIMATION, "", &CAssetReference::KindUsesAnimation },
        { "AnimMontage", ASSETCONVERTER::ASSETKIND_ANIMATION, "", &CAssetReference::KindUsesAnimation },
        { "AnimBlueprint", ASSETCONVERTER::ASSETKIND_ANIMATION, "", &CAssetReference::KindUsesAnimation },
        { "BlendSpace", ASSETCONVERTER::ASSETKIND_ANIMATION, "", &CAssetReference::KindUsesAnimation },
        { "BlendSpace1D", ASSETCONVERTER::ASSETKIND_ANIMATION, "", &CAssetReference::KindUsesAnimation },
        { "PoseAsset", ASSETCONVERTER::ASSETKIND_ANIMATION, "", &CAssetReference::KindUsesAnimation },
        { "SoundWave", ASSETCONVERTER::ASSETKIND_AUDIO_EFFECT, "", &CAssetReference::KindUsesSound },
        { "SoundCue", ASSETCONVERTER::ASSETKIND_AUDIO_EFFECT, "", &CAssetReference::KindUsesSound },
        { "MetaSoundSource", ASSETCONVERTER::ASSETKIND_AUDIO_EFFECT, "", &CAssetReference::KindUsesSound },
        { "NiagaraSystem", ASSETCONVERTER::ASSETKIND_PARTICLE, "", &CAssetReference::KindDependsOn },
        { "ParticleSystem", ASSETCONVERTER::ASSETKIND_PARTICLE, "", &CAssetReference::KindDependsOn },
        { "Blueprint", ASSETCONVERTER::ASSETKIND_PREFAB, "", &CAssetReference::KindInstancesPrefab },
        { "BlueprintGeneratedClass", ASSETCONVERTER::ASSETKIND_PREFAB, "", &CAssetReference::KindInstancesPrefab },
        { "World", ASSETCONVERTER::ASSETKIND_SCENE, "", &CAssetReference::KindInstancesPrefab },
        { "Font", ASSETCONVERTER::ASSETKIND_FONT, "", &CAssetReference::KindDependsOn },
        { "FontFace", ASSETCONVERTER::ASSETKIND_FONT, "", &CAssetReference::KindDependsOn },
        { "UserDefinedEnum", ASSETCONVERTER::ASSETKIND_DATA_OBJECT, "enum", &CAssetReference::KindDependsOn },
        { "UserDefinedStruct", ASSETCONVERTER::ASSETKIND_DATA_OBJECT, "struct", &CAssetReference::KindDependsOn },
        { "DataTable", ASSETCONVERTER::ASSETKIND_DATA_OBJECT, "table", &CAssetReference::KindDependsOn },
        { "PhysicalMaterial", ASSETCONVERTER::ASSETKIND_DATA_OBJECT, "physicalMaterial", &CAssetReference::KindDependsOn },
        { "SoundConcurrency", ASSETCONVERTER::ASSETKIND_DATA_OBJECT, "soundConcurrency", &CAssetReference::KindDependsOn },
        { "InputAction", ASSETCONVERTER::ASSETKIND_INPUT_BINDINGS, "inputActions", &CAssetReference::KindDependsOn },
        { "InputMappingContext", ASSETCONVERTER::ASSETKIND_INPUT_BINDINGS, "inputActions", &CAssetReference::KindDependsOn },
        { "BehaviorTree", ASSETCONVERTER::ASSETKIND_BEHAVIOR_TREE, "behaviorTree", &CAssetReference::KindDependsOn },
        { "BlackboardData", ASSETCONVERTER::ASSETKIND_BEHAVIOR_TREE, "blackboard", &CAssetReference::KindDependsOn },
        { "EnvQuery", ASSETCONVERTER::ASSETKIND_BEHAVIOR_TREE, "envQuery", &CAssetReference::KindDependsOn },
        { GUCEF_NULL, ASSETCONVERTER::ASSETKIND_OTHER, "", GUCEF_NULL }
    };
    for ( const SClassKind* entry = classes; GUCEF_NULL != entry->className; ++entry )
        if ( className == entry->className )
        {
            kindId = ASSETCONVERTER::CAssetKindRegistry::GetKindId( entry->kind );
            dataKind = entry->dataKind;
            relation = *entry->relation;
            return true;
        }

    // an instance of a Blueprint class (the class is named after the Blueprint with the suffix _C) is a data asset
    const UInt32 size = className.ByteSize() > 0 ? className.ByteSize() - 1 : 0;
    if ( size > 2 && '_' == className.C_String()[ size - 2 ] && 'C' == className.C_String()[ size - 1 ] )
    {
        kindId = ASSETCONVERTER::CAssetKindRegistry::GetKindId( ASSETCONVERTER::ASSETKIND_DATA_OBJECT );
        dataKind = ASSETCONVERTER::CAssetDataObject::KindObject;
        relation = CAssetReference::KindDependsOn;
        return true;
    }
    kindId = ASSETCONVERTER::CAssetKindRegistry::GetKindId( ASSETCONVERTER::ASSETKIND_OTHER );
    dataKind = CORE::CString::Empty;
    relation = CAssetReference::KindDependsOn;
    return false;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The enumeration entries of the enum data objects: enumeration name -> entry name -> display text */
typedef GUCEF::map< CORE::CString, GUCEF::map< CORE::CString, CORE::CString > > TEnumTable;

/*-------------------------------------------------------------------------*/

UInt32
CompleteEnumValues( CORE::CDataNode& node, const TEnumTable& table )
{GUCEF_TRACE;

    UInt32 completed = 0;
    if ( node.IsAttribute( "enum" ) && node.IsAttribute( "value" ) && !node.IsAttribute( "display" ) )
    {
        TEnumTable::const_iterator e = table.find( node.GetAttributeValue( "enum" ).AsString() );
        if ( e != table.end() )
        {
            GUCEF::map< CORE::CString, CORE::CString >::const_iterator entry = e->second.find( node.GetAttributeValue( "value" ).AsString() );
            if ( entry != e->second.end() && !entry->second.IsNULLOrEmpty() )
            {
                node.SetAttribute( "display", entry->second );
                ++completed;
            }
        }
    }
    for ( CORE::CDataNode* child = node.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        completed += CompleteEnumValues( *child, table );
    return completed;
}

}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealDataExporter::ResolveEnumDisplays( ASSETCONVERTER::CAssetDataObject::TDataObjectVector& objects )
{GUCEF_TRACE;

    TEnumTable table;
    for ( size_t o=0; o<objects.size(); ++o )
    {
        if ( ASSETCONVERTER::CAssetDataObject::KindEnum != objects[ o ].m_kind )
            continue;
        const CORE::CDataNode* entries = objects[ o ].m_payload.FindChild( "entries" );
        if ( GUCEF_NULL == entries )
            continue;
        for ( const CORE::CDataNode* entry = entries->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            table[ objects[ o ].m_name ][ entry->GetAttributeValue( "name" ).AsString() ] = entry->GetAttributeValue( "display" ).AsString();
    }
    if ( table.empty() )
        return 0;
    UInt32 completed = 0;
    for ( size_t o=0; o<objects.size(); ++o )
        completed += CompleteEnumValues( objects[ o ].m_payload, table );
    return completed;
}

/*-------------------------------------------------------------------------*/

void
CUnrealDataExporter::ExportEnum( const CORE::CString& declaredEnum, const CORE::CString& text, CORE::CDataNode& property )
{GUCEF_TRACE;

    property.SetAttribute( "type", CORE::CString( "enum" ) );
    CORE::CString enumName;
    CORE::CString entry;
    SplitEnumText( text, enumName, entry );
    if ( !declaredEnum.IsNULLOrEmpty() )
        enumName = declaredEnum;
    if ( !enumName.IsNULLOrEmpty() )
        property.SetAttribute( "enum", enumName );
    CORE::CDataNode* value = property.AddChild( "value", GUCEF_DATATYPE_OBJECT );
    if ( !enumName.IsNULLOrEmpty() )
        value->SetAttribute( "enum", enumName );
    value->SetAttribute( "value", entry );
}

/*-------------------------------------------------------------------------*/

void
CUnrealDataExporter::ExportPath( const CORE::CString& path, const CORE::CString& className, CORE::CDataNode& reference )
{GUCEF_TRACE;

    if ( path.StartsWith( "/Script/" ) )
    {
        reference.SetAttribute( "engine", path );
        return;
    }
    CORE::CString kindId;
    CORE::CString dataKind;
    CORE::CString relation;
    GetKindOfClass( className, kindId, dataKind, relation );
    CORE::CString vfsPath;
    if ( !m_resolver->ResolveReference( path, relation, vfsPath, true ) )
    {
        reference.SetAttribute( "unresolved", path );
        if ( m_unresolved.insert( path ).second )
            AddNote( "The reference " + path + " is not in the pack" );
        return;
    }
    reference.SetAttribute( "kind", kindId );
    reference.SetAttribute( "path", vfsPath );
    ASSETCONVERTER::EAssetKind kind = ASSETCONVERTER::ASSETKIND_OTHER;
    if ( ASSETCONVERTER::CAssetKindRegistry::TryParseKindId( kindId, kind ) &&
         ( ASSETCONVERTER::ASSETKIND_DATA_OBJECT == kind || ASSETCONVERTER::ASSETKIND_INPUT_BINDINGS == kind || ASSETCONVERTER::ASSETKIND_BEHAVIOR_TREE == kind ) )
    {
        reference.SetAttribute( "object", CUnrealObjectPathResolver::ObjectNameOf( path ) );
        if ( !dataKind.IsNULLOrEmpty() )
            reference.SetAttribute( "dataKind", dataKind );
    }
    if ( !className.IsNULLOrEmpty() )
        reference.SetAttribute( "class", className );
    AddReference( relation, vfsPath, path );
}

/*-------------------------------------------------------------------------*/

void
CUnrealDataExporter::ExportReference( const CORE::CDataNode& source, bool isSoft, CORE::CDataNode& property )
{GUCEF_TRACE;

    property.SetAttribute( "type", CORE::CString( isSoft ? "softRef" : "ref" ) );
    CORE::CString path;
    CORE::CString className;
    if ( isSoft )
    {
        path = source.GetValue().AsString();
        if ( "None" == path )
            path = CORE::CString::Empty;
    }
    else
    {
        const Int32 index = source.GetValue().AsInt32( 0 );
        if ( 0 == index )
            return;
        path = source.GetAttributeValue( "path" ).AsString();
        const CUnrealPackageIndex packageIndex( index );
        if ( index < 0 && packageIndex.ToImportIndex() < m_package->GetImports().size() )
            className = m_package->GetImports()[ packageIndex.ToImportIndex() ].className;
        else
        if ( index > 0 && packageIndex.ToExportIndex() < m_package->GetExports().size() )
            className = m_package->GetClassName( m_package->GetExports()[ packageIndex.ToExportIndex() ] );
    }
    if ( path.IsNULLOrEmpty() )
        return;
    ExportPath( path, className, *property.AddChild( "value", GUCEF_DATATYPE_OBJECT ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDataExporter::ExportPackedArray( const CORE::CDataNode& source, const CORE::CString& elementKind, CORE::CDataNode& property )
{GUCEF_TRACE;

    const UInt32 count = source.GetAttributeValue( "count" ).AsUInt32( 0, true );
    const UInt32 elementBytes = source.GetAttributeValue( "elementBytes" ).AsUInt32( 0, true );
    const CORE::CVariant& block = source.GetValue();
    const UInt8* data = static_cast< const UInt8* >( block.AsVoidPtr() );
    const UInt32 size = block.ByteSize( false );
    CORE::CString dataType;
    if ( "FloatProperty" == elementKind ) dataType = "float";
    else if ( "DoubleProperty" == elementKind ) dataType = "double";
    else if ( "Int64Property" == elementKind || "UInt64Property" == elementKind ) dataType = "int64";
    else if ( "BoolProperty" == elementKind ) dataType = "bool";
    else if ( "IntProperty" == elementKind || "UInt32Property" == elementKind || "Int8Property" == elementKind || "Int16Property" == elementKind || "UInt16Property" == elementKind || "ByteProperty" == elementKind ) dataType = "int";
    if ( dataType.IsNULLOrEmpty() || GUCEF_NULL == data || 0 == elementBytes || (UInt64) count * elementBytes > size || elementBytes > 8 )
        return false;

    property.SetAttribute( "elementType", dataType );
    CORE::CDataNode* list = property.AddChild( "value", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt8* at = data + (size_t) i * elementBytes;
        CORE::CDataNode* element = AddPropertyNode( *list, CORE::CString::Empty, dataType );
        if ( "float" == dataType && 4 == elementBytes )
        {
            Float32 v = 0.0f;
            memcpy( &v, at, 4 );
            element->SetAttribute( "value", CORE::CVariant( v ) );
        }
        else
        if ( "double" == dataType && 8 == elementBytes )
        {
            Float64 v = 0.0;
            memcpy( &v, at, 8 );
            element->SetAttribute( "value", CORE::CVariant( v ) );
        }
        else
        {
            Int64 v = 0;
            switch ( elementBytes )
            {
                case 1: v = (Int64) at[ 0 ]; break;
                case 2: { UInt16 w = 0; memcpy( &w, at, 2 ); v = (Int64) w; break; }
                case 4: { Int32 w = 0; memcpy( &w, at, 4 ); v = (Int64) w; break; }
                default: memcpy( &v, at, 8 ); break;
            }
            if ( "bool" == dataType )
                element->SetAttribute( "value", 0 != v );
            else
            if ( "int64" == dataType )
                element->SetAttribute( "value", v );
            else
                element->SetAttribute( "value", (Int32) v );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDataExporter::ExportStruct( const CORE::CDataNode& source, const CORE::CString& structName, CORE::CDataNode& property )
{GUCEF_TRACE;

    const CORE::CString dataType = GetDataTypeOfStruct( structName );
    if ( !dataType.IsNULLOrEmpty() )
    {
        property.SetAttribute( "type", dataType );
        property.SetAttribute( "struct", structName );
        if ( "guid" == dataType )
        {
            property.SetAttribute( "value", source.GetValue().AsString() );
            return true;
        }
        property.SetAttribute( "space", CORE::CString( "source" ) );
        if ( "vector2" == dataType )
        {
            const CORE::CVariant v[ 2 ] = { GetComponent( source, "x", "X" ), GetComponent( source, "y", "Y" ) };
            AddNumbers( property, "value", v, 2 );
        }
        else
        if ( "vector3" == dataType )
        {
            const CORE::CVariant v[ 3 ] = { GetComponent( source, "x", "X" ), GetComponent( source, "y", "Y" ), GetComponent( source, "z", "Z" ) };
            AddNumbers( property, "value", v, 3 );
        }
        else
        if ( "vector4" == dataType || "quat" == dataType )
        {
            const CORE::CVariant v[ 4 ] = { GetComponent( source, "x", "X" ), GetComponent( source, "y", "Y" ), GetComponent( source, "z", "Z" ), GetComponent( source, "w", "W" ) };
            AddNumbers( property, "value", v, 4 );
        }
        else
        if ( "rotator" == dataType )
        {
            const CORE::CVariant v[ 3 ] = { GetComponent( source, "pitch", "Pitch" ), GetComponent( source, "yaw", "Yaw" ), GetComponent( source, "roll", "Roll" ) };
            AddNumbers( property, "value", v, 3 );
        }
        else
        if ( "colour" == dataType )
        {
            CORE::CVariant v[ 4 ] = { GetComponent( source, "r", "R" ), GetComponent( source, "g", "G" ), GetComponent( source, "b", "B" ), GetComponent( source, "a", "A" ) };
            if ( "Color" == structName )
            {
                // the bytes of a Color are 0..255
                for ( UInt32 c=0; c<4; ++c )
                    v[ c ] = CORE::CVariant( (Float32) ( v[ c ].AsFloat64( 0.0 ) / 255.0 ) );
            }
            else
            if ( !source.IsAttribute( "r" ) && !source.FindChild( "A" ) )
                v[ 3 ] = CORE::CVariant( 1.0f );
            AddNumbers( property, "value", v, 4 );
        }
        else
        if ( "transform" == dataType )
        {
            CORE::CDataNode* parts = property.AddChild( "value", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNode* rotation = GetPart( source, "rotation", "Rotation" );
            const CORE::CDataNode* translation = GetPart( source, "translation", "Translation" );
            const CORE::CDataNode* scale = GetPart( source, "scale3D", "Scale3D" );
            const CORE::CVariant q[ 4 ] = { GUCEF_NULL != rotation ? GetComponent( *rotation, "x", "X" ) : CORE::CVariant( 0.0f ), GUCEF_NULL != rotation ? GetComponent( *rotation, "y", "Y" ) : CORE::CVariant( 0.0f ),
                                            GUCEF_NULL != rotation ? GetComponent( *rotation, "z", "Z" ) : CORE::CVariant( 0.0f ), GUCEF_NULL != rotation ? GetComponent( *rotation, "w", "W" ) : CORE::CVariant( 1.0f ) };
            const CORE::CVariant t[ 3 ] = { GUCEF_NULL != translation ? GetComponent( *translation, "x", "X" ) : CORE::CVariant( 0.0f ), GUCEF_NULL != translation ? GetComponent( *translation, "y", "Y" ) : CORE::CVariant( 0.0f ),
                                            GUCEF_NULL != translation ? GetComponent( *translation, "z", "Z" ) : CORE::CVariant( 0.0f ) };
            const CORE::CVariant s[ 3 ] = { GUCEF_NULL != scale ? GetComponent( *scale, "x", "X" ) : CORE::CVariant( 1.0f ), GUCEF_NULL != scale ? GetComponent( *scale, "y", "Y" ) : CORE::CVariant( 1.0f ),
                                            GUCEF_NULL != scale ? GetComponent( *scale, "z", "Z" ) : CORE::CVariant( 1.0f ) };
            AddNumbers( *parts, "rotation", q, 4 );
            AddNumbers( *parts, "translation", t, 3 );
            AddNumbers( *parts, "scale3D", s, 3 );
        }
        return true;
    }

    property.SetAttribute( "type", CORE::CString( "struct" ) );
    if ( !structName.IsNULLOrEmpty() )
        property.SetAttribute( "struct", structName );
    if ( "SoftObjectPath" == structName || "SoftClassPath" == structName )
    {
        // held as one path: a soft reference
        property.SetAttribute( "type", CORE::CString( "softRef" ) );
        property.DelAttribute( "struct" );
        const CORE::CString path = source.GetValue().AsString();
        if ( !path.IsNULLOrEmpty() && "None" != path )
            ExportPath( path, CORE::CString::Empty, *property.AddChild( "value", GUCEF_DATATYPE_OBJECT ) );
        return true;
    }
    CORE::CDataNode* members = property.AddChild( "value", GUCEF_DATATYPE_ARRAY );

    // a struct of tagged properties: its members are properties, else the components of a binary form
    bool tagged = false;
    for ( const CORE::CDataNode* child = source.GetFirstChild(); GUCEF_NULL != child && !tagged; child = child->GetNext() )
        tagged = child->IsAttribute( "type" );
    if ( tagged )
        return ExportProperties( source, *members );

    for ( CORE::CDataNode::TAttributeMap::const_iterator a = source.AttributeBegin(); a != source.AttributeEnd(); ++a )
    {
        if ( "struct" == a->first || "structIndex" == a->first || "type" == a->first )
            continue;
        CORE::CDataNode* member = AddPropertyNode( *members, a->first, CORE::CString( a->second.IsInteger() ? "int64" : ( a->second.IsNumber() ? "double" : "string" ) ) );
        member->SetAttribute( "value", a->second );
    }
    for ( const CORE::CDataNode* child = source.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
    {
        CORE::CDataNode* member = AddPropertyNode( *members, child->GetName(), "struct" );
        ExportStruct( *child, CORE::CString::Empty, *member );
    }
    if ( !source.GetValue().IsNULLOrEmpty() )
    {
        CORE::CDataNode* member = AddPropertyNode( *members, "value", "string" );
        member->SetAttribute( "value", source.GetValue().AsString() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDataExporter::ExportContainer( const CORE::CDataNode& source, const CORE::CString& kind, const CORE::CString& typeText, CORE::CDataNode& property )
{GUCEF_TRACE;

    STypeText type;
    ParseTypeText( typeText, type );
    const bool isMap = "MapProperty" == kind;
    if ( type.params.size() < ( isMap ? 2U : 1U ) )
    {
        // the element type is not stated: only an empty container has nothing that needs it
        property.SetAttribute( "type", CORE::CString( "SetProperty" == kind ? "set" : ( isMap ? "map" : "array" ) ) );
        property.AddChild( "value", GUCEF_DATATYPE_ARRAY );
        if ( source.GetFirstChild() == GUCEF_NULL && !source.GetAttributeValue( "packed" ).AsBool( false, true ) )
            return true;
        AddNote( "The elements of the container " + property.GetAttributeValue( "name" ).AsString() + " are not exported: the type of its elements is not stated" );
        return false;
    }

    if ( isMap )
    {
        property.SetAttribute( "type", CORE::CString( "map" ) );
        CORE::CDataNode scratch( "scratch" );
        STypeText keyType;
        STypeText valueType;
        ParseTypeText( type.params[ 0 ], keyType );
        ParseTypeText( type.params[ 1 ], valueType );
        CORE::CDataNode* entries = property.AddChild( "value", GUCEF_DATATYPE_ARRAY );
        bool first = true;
        bool ok = true;
        for ( const CORE::CDataNode* entry = source.GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            const CORE::CDataNode* key = entry->FindChild( "key" );
            const CORE::CDataNode* value = entry->FindChild( "value" );
            if ( GUCEF_NULL == key || GUCEF_NULL == value )
                continue;
            CORE::CDataNode* object = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* keyProperty = AddPropertyNode( *object, "key", keyType.name );
            CORE::CDataNode* valueProperty = AddPropertyNode( *object, "value", valueType.name );
            ok = ExportValue( *key, type.params[ 0 ], *keyProperty ) && ok;
            ok = ExportValue( *value, type.params[ 1 ], *valueProperty ) && ok;
            if ( first )
            {
                property.SetAttribute( "keyType", keyProperty->GetAttributeValue( "type" ).AsString() );
                property.SetAttribute( "valueType", valueProperty->GetAttributeValue( "type" ).AsString() );
                first = false;
            }
        }
        if ( first )
        {
            // an empty map still states its types
            CORE::CDataNode probe( "probe" );
            CORE::CDataNode keyProbe( "probe", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode valueProbe( "probe", GUCEF_DATATYPE_OBJECT );
            ExportValue( probe, type.params[ 0 ], keyProbe );
            ExportValue( probe, type.params[ 1 ], valueProbe );
            property.SetAttribute( "keyType", keyProbe.GetAttributeValue( "type" ).AsString() );
            property.SetAttribute( "valueType", valueProbe.GetAttributeValue( "type" ).AsString() );
        }
        return ok;
    }

    property.SetAttribute( "type", CORE::CString( "SetProperty" == kind ? "set" : "array" ) );
    STypeText elementType;
    ParseTypeText( type.params[ 0 ], elementType );
    if ( source.GetAttributeValue( "packed" ).AsBool( false, true ) )
    {
        if ( ExportPackedArray( source, elementType.name, property ) )
            return true;
        AddNote( "The packed elements (" + elementType.name + ") of the container " + property.GetAttributeValue( "name" ).AsString() + " are not exported" );
        return false;
    }
    CORE::CDataNode* list = property.AddChild( "value", GUCEF_DATATYPE_ARRAY );
    bool ok = true;
    bool first = true;
    for ( const CORE::CDataNode* element = source.GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
    {
        CORE::CDataNode* item = AddPropertyNode( *list, CORE::CString::Empty, elementType.name );
        ok = ExportValue( *element, type.params[ 0 ], *item ) && ok;
        if ( first )
        {
            property.SetAttribute( "elementType", item->GetAttributeValue( "type" ).AsString() );
            if ( item->IsAttribute( "struct" ) )
                property.SetAttribute( "struct", item->GetAttributeValue( "struct" ).AsString() );
            if ( item->IsAttribute( "enum" ) )
                property.SetAttribute( "enum", item->GetAttributeValue( "enum" ).AsString() );
            first = false;
        }
    }
    if ( first )
    {
        CORE::CDataNode probe( "probe" );
        CORE::CDataNode probeProperty( "probe", GUCEF_DATATYPE_OBJECT );
        ExportValue( probe, type.params[ 0 ], probeProperty );
        property.SetAttribute( "elementType", probeProperty.GetAttributeValue( "type" ).AsString() );
        if ( probeProperty.IsAttribute( "struct" ) )
            property.SetAttribute( "struct", probeProperty.GetAttributeValue( "struct" ).AsString() );
        if ( probeProperty.IsAttribute( "enum" ) )
            property.SetAttribute( "enum", probeProperty.GetAttributeValue( "enum" ).AsString() );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDataExporter::ExportValue( const CORE::CDataNode& source, const CORE::CString& typeText, CORE::CDataNode& property )
{GUCEF_TRACE;

    STypeText type;
    ParseTypeText( typeText, type );
    const CORE::CString& kind = type.name;
    const CORE::CVariant& value = source.GetValue();

    if ( "BoolProperty" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "bool" ) );
        property.SetAttribute( "value", value.AsBool( false ) );
        return true;
    }
    if ( "ByteProperty" == kind || "EnumProperty" == kind )
    {
        const CORE::CString declared = NameOfParameter( type, 0 );
        if ( "EnumProperty" == kind || !declared.IsNULLOrEmpty() || ( !value.IsNumber() && !value.AsString().IsNULLOrEmpty() ) )
        {
            if ( value.IsNumber() && !value.AsString().IsNULLOrEmpty() && IsNumeric( value.AsString() ) )
            {
                property.SetAttribute( "type", CORE::CString( "int" ) );
                property.SetAttribute( "value", value.AsInt32( 0 ) );
                return true;
            }
            ExportEnum( declared, value.AsString(), property );
            return true;
        }
        property.SetAttribute( "type", CORE::CString( "int" ) );
        property.SetAttribute( "value", value.AsInt32( 0 ) );
        return true;
    }
    if ( "IntProperty" == kind || "Int8Property" == kind || "Int16Property" == kind || "UInt16Property" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "int" ) );
        property.SetAttribute( "value", value.AsInt32( 0 ) );
        return true;
    }
    if ( "UInt32Property" == kind )
    {
        const Int64 wide = value.AsInt64( 0 );
        if ( wide > 2147483647LL )
        {
            property.SetAttribute( "type", CORE::CString( "int64" ) );
            property.SetAttribute( "value", wide );
        }
        else
        {
            property.SetAttribute( "type", CORE::CString( "int" ) );
            property.SetAttribute( "value", (Int32) wide );
        }
        return true;
    }
    if ( "Int64Property" == kind || "UInt64Property" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "int64" ) );
        property.SetAttribute( "value", value.AsInt64( 0 ) );
        return true;
    }
    if ( "FloatProperty" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "float" ) );
        property.SetAttribute( "value", CORE::CVariant( value.AsFloat32( 0.0f ) ) );
        return true;
    }
    if ( "DoubleProperty" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "double" ) );
        property.SetAttribute( "value", CORE::CVariant( value.AsFloat64( 0.0 ) ) );
        return true;
    }
    if ( "StrProperty" == kind || "FieldPathProperty" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "string" ) );
        property.SetAttribute( "value", value.AsString() );
        return true;
    }
    if ( "NameProperty" == kind )
    {
        const CORE::CString name = value.AsString();
        property.SetAttribute( "type", CORE::CString( "name" ) );
        property.SetAttribute( "value", "None" == name ? CORE::CString::Empty : name );
        return true;
    }
    if ( "TextProperty" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "text" ) );
        property.SetAttribute( "value", value.AsString() );
        return true;
    }
    if ( "ObjectProperty" == kind || "ClassProperty" == kind || "WeakObjectProperty" == kind || "InterfaceProperty" == kind || "ObjectPtrProperty" == kind || "ClassPtrProperty" == kind )
    {
        ExportReference( source, false, property );
        if ( "ClassProperty" == kind || "ClassPtrProperty" == kind )
            property.SetAttribute( "class", true );
        return true;
    }
    if ( "SoftObjectProperty" == kind || "SoftClassProperty" == kind || "AssetObjectProperty" == kind || "AssetClassProperty" == kind )
    {
        ExportReference( source, true, property );
        if ( "SoftClassProperty" == kind || "AssetClassProperty" == kind )
            property.SetAttribute( "class", true );
        return true;
    }
    if ( "LazyObjectProperty" == kind )
    {
        property.SetAttribute( "type", CORE::CString( "guid" ) );
        property.SetAttribute( "value", value.AsString() );
        return true;
    }
    if ( "StructProperty" == kind )
    {
        CORE::CString structName = NameOfParameter( type, 0 );
        if ( structName.IsNULLOrEmpty() )
            structName = source.GetAttributeValue( "struct" ).AsString();
        return ExportStruct( source, structName, property );
    }
    if ( "ArrayProperty" == kind || "SetProperty" == kind || "MapProperty" == kind )
        return ExportContainer( source, kind, typeText, property );
    if ( "OptionalProperty" == kind )
    {
        if ( type.params.empty() )
            return false;
        const CORE::CDataNode* inner = source.FindChild( "value" );
        if ( GUCEF_NULL == inner )
        {
            CORE::CDataNode probe( "probe" );
            return ExportValue( probe, type.params[ 0 ], property ) && ( property.DelChild( "value" ), true );
        }
        return ExportValue( *inner, type.params[ 0 ], property );
    }

    AddNote( "The value of type " + kind + " of " + property.GetAttributeValue( "name" ).AsString() + " is not exported" );
    property.SetAttribute( "type", CORE::CString( "unsupported" ) );
    property.SetAttribute( "sourceType", kind );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDataExporter::ExportProperties( const CORE::CDataNode& properties, CORE::CDataNode& out )
{GUCEF_TRACE;

    bool ok = true;
    for ( const CORE::CDataNode* source = properties.GetFirstChild(); GUCEF_NULL != source; source = source->GetNext() )
    {
        const CORE::CString name = GetFriendlyName( source->GetName() );
        if ( source->GetAttributeValue( "unread" ).AsBool( false, true ) || source->GetAttributeValue( "skipped" ).AsBool( false, true ) )
        {
            AddNote( "The property " + name + " could not be read from the package and is not exported" );
            ok = false;
            continue;
        }
        if ( source->GetAttributeValue( "mismatch" ).AsBool( false, true ) )
            AddNote( "The property " + name + " was read with another size than the package declares" );
        CORE::CString typeText = source->GetAttributeValue( "type" ).AsString();
        if ( typeText.IsNULLOrEmpty() )
        {
            AddNote( "The property " + name + " has no type and is not exported" );
            ok = false;
            continue;
        }
        CORE::CDataNode* property = AddPropertyNode( out, name, "unsupported" );
        if ( source->IsAttribute( "index" ) )
            property->SetAttribute( "index", source->GetAttributeValue( "index" ).AsUInt32( 0, true ) );
        if ( !ExportValue( *source, typeText, *property ) )
            ok = false;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDataExporter::ExportObject( UInt32 exportIndex, ASSETCONVERTER::CAssetDataObject& out )
{GUCEF_TRACE;

    if ( exportIndex >= m_package->GetExports().size() )
        return false;
    const CUnrealObjectExport& object = m_package->GetExports()[ exportIndex ];
    CUnrealArchiveReader reader;
    if ( !m_package->OpenExportRange( exportIndex, reader ) )
    {
        AddNote( "The data of the export " + object.objectName + " cannot be opened" );
        return false;
    }
    const CORE::CString className = m_package->GetClassName( object );
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( *m_package );
    if ( !properties.ReadExport( reader, root, className ) )
    {
        AddNote( "The properties of " + object.objectName + " cannot be read: " + reader.GetError() );
        return false;
    }
    for ( size_t m=0; m<properties.GetMismatches().size(); ++m )
        AddNote( properties.GetMismatches()[ m ] );
    for ( size_t u=0; u<properties.GetUnknownProperties().size(); ++u )
        AddNote( "The property " + properties.GetUnknownProperties()[ u ] + " has a type that is not known and is not exported" );

    out.m_name = object.objectName;
    out.m_kind = ASSETCONVERTER::CAssetDataObject::KindObject;
    out.m_className = className;
    if ( object.classIndex.IsImport() && object.classIndex.ToImportIndex() < m_package->GetImports().size() )
        out.m_classPath = m_package->GetImportPath( object.classIndex.ToImportIndex() );
    CORE::CDataNode* list = out.m_payload.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
    const bool ok = ExportProperties( root, *list );
    out.m_references = m_references;
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CUnrealDataExporter::ExportDefaultText( const CORE::CString& text, CORE::CDataNode& property )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || "None" == text )
        return;
    const CORE::CString type = property.GetAttributeValue( "type" ).AsString();
    const bool isContainer = "array" == type || "set" == type || "map" == type;
    const CORE::CString baseType = isContainer ? property.GetAttributeValue( "elementType" ).AsString() : type;
    const CORE::CString structName = property.GetAttributeValue( "struct" ).AsString();
    const CORE::CString enumName = property.GetAttributeValue( "enum" ).AsString();

    CORE::CDataNode parsed( "value" );
    const bool parsedOk = CUnrealExportText::Parse( text, parsed );

    // a scalar default is the attribute "default" of the property, the others are the child "default"
    struct SScalar
    {
        static bool Set( const CORE::CString& scalarType, const CORE::CString& scalarText, CORE::CDataNode* target, const char* slot )
        {
            if ( "bool" == scalarType )
            {
                const CORE::CString lower = scalarText.Lowercase();
                target->SetAttribute( slot, "true" == lower || "1" == lower );
                return true;
            }
            if ( "int" == scalarType ) { target->SetAttribute( slot, CORE::StringToInt32( scalarText, 0 ) ); return true; }
            if ( "int64" == scalarType ) { target->SetAttribute( slot, CORE::StringToInt64( scalarText, 0 ) ); return true; }
            if ( "float" == scalarType ) { target->SetAttribute( slot, CORE::CVariant( CORE::StringToFloat( scalarText, 0.0f ) ) ); return true; }
            if ( "double" == scalarType ) { target->SetAttribute( slot, CORE::CVariant( CORE::StringToDouble( scalarText, 0.0 ) ) ); return true; }
            if ( "string" == scalarType || "name" == scalarType || "text" == scalarType || "guid" == scalarType ) { target->SetAttribute( slot, scalarText ); return true; }
            return false;
        }
    };

    if ( !isContainer )
    {
        if ( SScalar::Set( baseType, parsed.GetValue().AsString(), &property, "default" ) && parsedOk && !parsed.IsAttribute( "list" ) )
            return;
        if ( "enum" == baseType && parsedOk && !parsed.IsAttribute( "list" ) )
        {
            CORE::CString name;
            CORE::CString entry;
            SplitEnumText( parsed.GetValue().AsString(), name, entry );
            CORE::CDataNode* value = property.AddChild( "default", GUCEF_DATATYPE_OBJECT );
            const CORE::CString use = name.IsNULLOrEmpty() ? enumName : name;
            if ( !use.IsNULLOrEmpty() )
                value->SetAttribute( "enum", use );
            value->SetAttribute( "value", entry );
            return;
        }
        if ( ( "ref" == baseType || "softRef" == baseType ) && parsedOk && !parsed.IsAttribute( "list" ) )
        {
            const CORE::CString path = CUnrealExportText::StripObjectPrefix( parsed.GetValue().AsString() );
            if ( !path.IsNULLOrEmpty() && "None" != path )
                ExportPath( path, CORE::CString::Empty, *property.AddChild( "default", GUCEF_DATATYPE_OBJECT ) );
            return;
        }
        if ( parsedOk && parsed.IsAttribute( "list" ) )
        {
            const CORE::CString dataType = GetDataTypeOfStruct( structName );
            static const char* const vectorNames[] = { "X", "Y", "Z", "W" };
            static const char* const rotatorNames[] = { "Pitch", "Yaw", "Roll", "" };
            static const char* const colourNames[] = { "R", "G", "B", "A" };
            const char* const* names = GUCEF_NULL;
            UInt32 count = 0;
            if ( "vector2" == dataType ) { names = vectorNames; count = 2; }
            else if ( "vector3" == dataType ) { names = vectorNames; count = 3; }
            else if ( "vector4" == dataType || "quat" == dataType ) { names = vectorNames; count = 4; }
            else if ( "rotator" == dataType ) { names = rotatorNames; count = 3; }
            else if ( "colour" == dataType ) { names = colourNames; count = 4; }
            if ( 0 != count )
            {
                CORE::CVariant values[ 4 ];
                for ( UInt32 c=0; c<count; ++c )
                {
                    const CORE::CDataNode* member = parsed.FindChild( names[ c ] );
                    values[ c ] = CORE::CVariant( GUCEF_NULL != member ? CORE::StringToFloat( member->GetValue().AsString(), 0.0f ) : ( "quat" == dataType && 3 == c ? 1.0f : ( "colour" == dataType && 3 == c ? 1.0f : 0.0f ) ) );
                }
                AddNumbers( property, "default", values, count );
                return;
            }
            if ( "struct" == baseType )
            {
                CORE::CDataNode* members = property.AddChild( "default", GUCEF_DATATYPE_ARRAY );
                for ( const CORE::CDataNode* member = parsed.GetFirstChild(); GUCEF_NULL != member; member = member->GetNext() )
                {
                    const CORE::CString memberText = member->GetValue().AsString();
                    CORE::CString memberType = "string";
                    if ( member->IsAttribute( "list" ) ) memberType = "struct";
                    else if ( !member->GetAttributeValue( "quoted" ).AsBool( false, true ) )
                    {
                        const CORE::CString lower = memberText.Lowercase();
                        if ( "true" == lower || "false" == lower ) memberType = "bool";
                        else if ( IsNumeric( memberText ) ) memberType = memberText.HasChar( '.', true ) >= 0 || memberText.HasChar( 'e', true ) >= 0 ? "float" : "int";
                    }
                    CORE::CDataNode* item = AddPropertyNode( *members, GetFriendlyName( member->GetName() ), memberType );
                    if ( "struct" == memberType )
                        item->SetAttribute( "valueText", memberText );
                    else
                        SScalar::Set( memberType, memberText, item, "value" );
                }
                return;
            }
        }
        property.SetAttribute( "defaultText", text );
        AddNote( "The default value " + text + " of " + property.GetAttributeValue( "name" ).AsString() + " is kept as text" );
        return;
    }

    // containers: a list of the default values of the elements
    if ( "map" != type && parsedOk && parsed.IsAttribute( "list" ) )
    {
        CORE::CDataNode* list = property.AddChild( "default", GUCEF_DATATYPE_ARRAY );
        bool typed = true;
        for ( const CORE::CDataNode* member = parsed.GetFirstChild(); GUCEF_NULL != member && typed; member = member->GetNext() )
        {
            CORE::CDataNode* item = AddPropertyNode( *list, CORE::CString::Empty, baseType );
            typed = !member->IsAttribute( "list" ) && SScalar::Set( baseType, member->GetValue().AsString(), item, "value" );
            if ( !typed && "enum" == baseType && !member->IsAttribute( "list" ) )
            {
                typed = true;
                ExportEnum( enumName, member->GetValue().AsString(), *item );
            }
        }
        if ( typed )
            return;
        property.DelChild( "default" );
    }
    property.SetAttribute( "defaultText", text );
    AddNote( "The default value " + text + " of " + property.GetAttributeValue( "name" ).AsString() + " is kept as text" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
