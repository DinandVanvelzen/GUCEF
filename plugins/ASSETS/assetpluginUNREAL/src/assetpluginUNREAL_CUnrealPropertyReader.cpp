/*
 *  assetpluginUNREAL: Reads the tagged properties of an export into a data node tree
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

#include <math.h>
#include <string.h>
#include <vector>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#include "assetpluginUNREAL_CUnrealMovieSceneChannel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealPropertyReader::CUnrealPropertyReader( const CUnrealPackage& package )
    : m_package( &package )
    , m_names( &package.GetNames() )
    , m_versions( &package.GetVersions() )
    , m_softPaths( package.GetSummary().softObjectPathsCount > 0 ? &package.GetSoftObjectPaths() : GUCEF_NULL )
    , m_limits( package.GetLimits() )
    , m_className()
    , m_mismatches()
    , m_unknown()
    , m_reported()
    , m_elements( 0 )
    , m_forceTaggedStruct( false )
    , m_propertyCount( 0 )
    , m_materialInputBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealPropertyReader::CUnrealPropertyReader( const CUnrealNameTable& names, const CUnrealVersionContext& versions, const CUnrealSoftObjectPath::TSoftObjectPathVector* softPaths, const CUnrealReaderLimits& limits )
    : m_package( GUCEF_NULL )
    , m_names( &names )
    , m_versions( &versions )
    , m_softPaths( softPaths )
    , m_limits( limits )
    , m_className()
    , m_mismatches()
    , m_unknown()
    , m_reported()
    , m_elements( 0 )
    , m_forceTaggedStruct( false )
    , m_propertyCount( 0 )
    , m_materialInputBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealPropertyReader::~CUnrealPropertyReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector& CUnrealPropertyReader::GetMismatches( void ) const { return m_mismatches; }
const CORE::CString::StringVector& CUnrealPropertyReader::GetUnknownProperties( void ) const { return m_unknown; }
UInt32 CUnrealPropertyReader::GetPropertyCount( void ) const { return m_propertyCount; }

/*-------------------------------------------------------------------------*/

CUnrealPropertyReader::EKind
CUnrealPropertyReader::GetKind( const CORE::CString& typeName )
{GUCEF_TRACE;

    struct SKindName { const char* name; EKind kind; };
    static const SKindName kinds[] =
    {
        { "BoolProperty", K_BOOL }, { "ByteProperty", K_BYTE }, { "Int8Property", K_INT8 }, { "Int16Property", K_INT16 },
        { "IntProperty", K_INT32 }, { "Int64Property", K_INT64 }, { "UInt16Property", K_UINT16 }, { "UInt32Property", K_UINT32 },
        { "UInt64Property", K_UINT64 }, { "FloatProperty", K_FLOAT }, { "DoubleProperty", K_DOUBLE }, { "StrProperty", K_STR },
        { "NameProperty", K_NAME }, { "TextProperty", K_TEXT }, { "ObjectProperty", K_OBJECT }, { "ClassProperty", K_OBJECT },
        { "WeakObjectProperty", K_OBJECT }, { "InterfaceProperty", K_OBJECT }, { "LazyObjectProperty", K_LAZY },
        { "SoftObjectProperty", K_SOFTOBJECT }, { "SoftClassProperty", K_SOFTOBJECT }, { "AssetObjectProperty", K_SOFTOBJECT },
        { "AssetClassProperty", K_SOFTOBJECT }, { "EnumProperty", K_ENUM }, { "StructProperty", K_STRUCT },
        { "ArrayProperty", K_ARRAY }, { "SetProperty", K_SET }, { "MapProperty", K_MAP }, { "OptionalProperty", K_OPTIONAL },
        { "FieldPathProperty", K_FIELDPATH }, { "DelegateProperty", K_DELEGATE }, { "MulticastDelegateProperty", K_MULTICAST },
        { "MulticastInlineDelegateProperty", K_MULTICAST }, { "MulticastSparseDelegateProperty", K_MULTICAST },
        { GUCEF_NULL, K_UNKNOWN }
    };
    for ( const SKindName* entry = kinds; GUCEF_NULL != entry->name; ++entry )
        if ( typeName == entry->name )
            return entry->kind;
    return K_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealPropertyReader::MinElementBytes( EKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case K_BOOL: case K_BYTE: case K_INT8: return 1;
        case K_INT16: case K_UINT16: return 2;
        case K_ARRAY: case K_SET: case K_MAP: case K_OPTIONAL: case K_TEXT: case K_STR: case K_INT32: case K_UINT32: case K_FLOAT: case K_OBJECT: case K_SOFTOBJECT: case K_STRUCT: case K_MULTICAST: case K_FIELDPATH: return 4;
        case K_LAZY: return 16;
        default: return 8;
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealPropertyReader::AddMismatch( const CORE::CString& property, const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString key = m_className + "|" + property;
    if ( m_reported.find( key ) != m_reported.end() )
        return;
    m_reported.insert( key );
    m_mismatches.push_back( "Property " + property + " of class " + m_className + ": " + text );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::CountElements( CUnrealArchiveReader& reader, UInt64 count )
{GUCEF_TRACE;

    m_elements += count;
    if ( m_elements > m_limits.maxElements )
        return reader.SetError( "The containers of the properties hold more elements than the limit of " + CORE::UInt64ToString( m_limits.maxElements ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadExport( CUnrealArchiveReader& reader, CORE::CDataNode& out, const CORE::CString& className )
{GUCEF_TRACE;

    m_className = className;
    m_elements = 0;
    if ( m_versions->IsAtLeast( UE5_PROPERTY_TAG_EXTENSION_AND_OVERRIDABLE_SERIALIZATION ) )
    {
        const UInt8 control = reader.ReadUInt8();
        if ( control & UE_TAGEXT_OVERRIDABLE_INFORMATION )
            reader.ReadUInt8();
    }
    if ( reader.HasError() )
        return false;
    return ReadTags( reader, out, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadTagList( CUnrealArchiveReader& reader, CORE::CDataNode& parent )
{GUCEF_TRACE;

    m_elements = 0;
    return ReadTags( reader, parent, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadTags( CUnrealArchiveReader& reader, CORE::CDataNode& parent, UInt32 depth )
{GUCEF_TRACE;

    if ( depth > m_limits.maxDepth )
        return reader.SetError( "The nesting of the properties exceeds the limit of " + CORE::UInt32ToString( m_limits.maxDepth ) );

    CUnrealPropertyTag tag;
    while ( reader.GetRemaining() > 0 )
    {
        bool isNone = false;
        if ( !tag.Read( reader, *m_names, *m_versions, m_limits, isNone ) )
            return false;
        if ( isNone )
            return true;
        ++m_propertyCount;
        if ( (UInt64) tag.size > reader.GetRemaining() )
            return reader.SetError( "Property " + tag.name + " declares " + CORE::Int32ToString( tag.size ) + " bytes but only " + CORE::UInt64ToString( reader.GetRemaining() ) + " remain" );

        CORE::CDataNode* node = parent.AddChild( tag.name );
        node->SetAttribute( CORE::CString( "type" ), CORE::CVariant( tag.type.ToString() ) );
        if ( 0 != tag.arrayIndex )
            node->SetAttribute( CORE::CString( "index" ), CORE::CVariant( tag.arrayIndex ) );

        const UInt64 dataStart = reader.GetPosition();
        const UInt64 dataEnd = dataStart + (UInt64) tag.size;
        const UInt64 previousEnd = reader.NarrowEnd( dataEnd );
        const EKind kind = GetKind( tag.type.GetName() );
        const bool isStruct = K_STRUCT == kind;
        const bool unknownBinaryStruct = isStruct && tag.hasBinaryOrNativeSerialize && !tag.isClassic && !IsInstancedStruct( tag.structName ) && !CUnrealNativeStructs::IsNative( tag.structName ) && !CUnrealNativeStructs::IsBinaryMaterialInput( tag.structName, (Int64) tag.size ) && !CUnrealMovieSceneChannel::IsChannelStruct( tag.structName );
        if ( K_UNKNOWN == kind || tag.skippedSerialize || unknownBinaryStruct )
        {
            // a struct flagged as having a native serialiser can still store its properties as tags
            if ( unknownBinaryStruct && !tag.skippedSerialize && TryTaggedStruct( reader, tag, dataStart, dataEnd, *node, depth ) )
            {
                // read as tagged properties
            }
            else
            if ( K_UNKNOWN == kind || unknownBinaryStruct )
            {
                m_unknown.push_back( m_className + "." + tag.name + ": " + tag.type.ToString() );
                node->SetAttribute( CORE::CString( "skipped" ), CORE::CVariant( true ) );
            }
        }
        else
        {
            bool ok = ReadValue( reader, &tag, tag.type, kind, false, tag.hasBinaryOrNativeSerialize, *node, depth );
            bool unread = !ok || reader.HasError();
            bool mismatch = !unread && reader.GetPosition() != dataEnd;
            const CORE::CString readError = unread ? reader.GetError() : CORE::CString::Empty;
            const UInt64 readBytes = reader.GetPosition() - dataStart;
            if ( ( unread || mismatch ) && isStruct && !IsInstancedStruct( tag.structName ) && CUnrealNativeStructs::IsNative( tag.structName ) )
            {
                // the binary form of a struct is not the only one: the same struct can be stored as tagged properties
                reader.ClearError();
                if ( TryTaggedStruct( reader, tag, dataStart, dataEnd, *node, depth ) )
                {
                    unread = false;
                    mismatch = false;
                }
            }
            if ( unread )
            {
                AddMismatch( tag.name, "the value could not be read (" + readError + ") and is skipped" );
                node->SetAttribute( CORE::CString( "unread" ), CORE::CVariant( true ) );
                reader.ClearError();
            }
            else
            if ( mismatch )
            {
                AddMismatch( tag.name, "value read " + CORE::UInt64ToString( readBytes ) + " bytes, tag size " + CORE::Int32ToString( tag.size ) + " (skipped)" );
                node->SetAttribute( CORE::CString( "mismatch" ), CORE::CVariant( true ) );
            }
        }
        reader.RestoreEnd( previousEnd );
        reader.Seek( dataEnd );
        if ( reader.HasError() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::IsKnownBinaryStruct( const CORE::CString& structName )
{GUCEF_TRACE;

    return IsInstancedStruct( structName ) || CUnrealNativeStructs::IsNative( structName ) || CUnrealMovieSceneChannel::IsChannelStruct( structName );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::IsInstancedStruct( const CORE::CString& structName )
{GUCEF_TRACE;

    return structName == "InstancedStruct";
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::TryTaggedStruct( CUnrealArchiveReader& reader, const CUnrealPropertyTag& tag, UInt64 dataStart, UInt64 dataEnd, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    // what the failed attempt leaves behind is dropped when the tagged form does not fit either
    const CORE::CString::StringVector mismatches = m_mismatches;
    const CORE::CString::StringVector unknown = m_unknown;
    const CORE::CString::StringSet reported = m_reported;
    const UInt32 propertyCount = m_propertyCount;
    const UInt64 elements = m_elements;

    CORE::CDataNode attempt( tag.name );
    attempt.SetAttribute( CORE::CString( "type" ), CORE::CVariant( tag.type.ToString() ) );
    if ( 0 != tag.arrayIndex )
        attempt.SetAttribute( CORE::CString( "index" ), CORE::CVariant( tag.arrayIndex ) );

    reader.ClearError();
    reader.Seek( dataStart );
    m_forceTaggedStruct = true;
    const bool ok = ReadValue( reader, &tag, tag.type, K_STRUCT, false, tag.hasBinaryOrNativeSerialize, attempt, depth );
    m_forceTaggedStruct = false;
    if ( ok && !reader.HasError() && reader.GetPosition() == dataEnd )
    {
        node = attempt;
        return true;
    }
    reader.ClearError();
    reader.Seek( dataStart );
    m_mismatches = mismatches;
    m_unknown = unknown;
    m_reported = reported;
    m_propertyCount = propertyCount;
    m_elements = elements;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadInstancedStructLayout( CUnrealArchiveReader& reader, bool hasVersionByte, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    if ( hasVersionByte )
        reader.ReadUInt8();
    const Int32 index = reader.ReadInt32();
    if ( reader.HasError() )
        return false;
    CORE::CString structName;
    if ( 0 != index && GUCEF_NULL != m_package )
    {
        const CUnrealPackageIndex packageIndex( index );
        if ( index < 0 ? packageIndex.ToImportIndex() >= m_package->GetImports().size() : packageIndex.ToExportIndex() >= m_package->GetExports().size() )
            return reader.SetError( "Instanced struct with a script struct index that is not in the package" );
        structName = m_package->GetObjectName( packageIndex );
    }
    node.SetAttribute( CORE::CString( "struct" ), CORE::CVariant( structName ) );
    node.SetAttribute( CORE::CString( "structIndex" ), CORE::CVariant( index ) );
    if ( 0 == index )
        return true;

    const Int32 size = reader.ReadInt32();
    if ( reader.HasError() )
        return false;
    if ( size < 0 || (UInt64) size > reader.GetRemaining() )
        return reader.SetError( "Instanced struct with a data size of " + CORE::Int32ToString( size ) + " bytes, more than the data holds" );
    const UInt64 end = reader.GetPosition() + (UInt64) size;
    const UInt64 previousEnd = reader.NarrowEnd( end );
    const bool ok = ReadTags( reader, node, depth + 1 );
    reader.RestoreEnd( previousEnd );
    if ( !ok || reader.HasError() )
        return false;
    if ( reader.GetPosition() != end )
        return reader.SetError( "Instanced struct data of " + CORE::Int32ToString( size ) + " bytes was read as " + CORE::UInt64ToString( reader.GetPosition() - ( end - (UInt64) size ) ) + " bytes" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadInstancedStruct( CUnrealArchiveReader& reader, CORE::CDataNode& node, UInt32 depth, bool endsAtEnd )
{GUCEF_TRACE;

    if ( depth > m_limits.maxDepth )
        return reader.SetError( "The nesting of the properties exceeds the limit of " + CORE::UInt32ToString( m_limits.maxDepth ) );

    // packages that know the custom version write no version byte, older ones have it in front of every value
    const bool hasVersionByte = !m_versions->HasCustomVersion( CUnrealCustomVersionIds::InstancedStructCustomVersion() ) ||
                                m_versions->GetCustomVersion( CUnrealCustomVersionIds::InstancedStructCustomVersion() ) < 1;
    const UInt64 start = reader.GetPosition();
    const UInt32 propertyCount = m_propertyCount;
    const UInt64 elements = m_elements;
    CORE::CString firstError;
    for ( UInt32 attempt=0; attempt<2; ++attempt )
    {
        reader.Seek( start );
        node.DelSubTree();
        node.DelAttribute( "struct" );
        node.DelAttribute( "structIndex" );
        m_propertyCount = propertyCount;
        m_elements = elements;
        if ( ReadInstancedStructLayout( reader, 0 == attempt ? hasVersionByte : !hasVersionByte, node, depth ) )
        {
            // a single value fills its tag: the layout that stops short of the end is not the one of the data
            if ( !endsAtEnd || reader.GetPosition() == reader.GetEnd() )
                return true;
            reader.SetError( "Instanced struct data ends before the end of the value" );
        }
        if ( 0 == attempt )
            firstError = reader.GetError();
        reader.ClearError();
    }
    node.DelSubTree();
    reader.Seek( start );
    return reader.SetError( "Instanced struct that could not be read: " + firstError );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadObjectIndex( CUnrealArchiveReader& reader, CORE::CDataNode& node )
{GUCEF_TRACE;

    const Int32 index = reader.ReadInt32();
    if ( reader.HasError() )
        return false;
    node.SetValue( CORE::CVariant( index ) );
    if ( GUCEF_NULL != m_package )
    {
        CORE::CString path;
        if ( index < 0 && CUnrealPackageIndex( index ).ToImportIndex() < m_package->GetImports().size() )
            path = m_package->GetImportPath( CUnrealPackageIndex( index ).ToImportIndex() );
        else
        if ( index > 0 && CUnrealPackageIndex( index ).ToExportIndex() < m_package->GetExports().size() )
            path = m_package->GetExportPath( CUnrealPackageIndex( index ).ToExportIndex() );
        if ( !path.IsNULLOrEmpty() )
            node.SetAttribute( CORE::CString( "path" ), CORE::CVariant( path ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadText( CUnrealArchiveReader& reader, CORE::CDataNode& node )
{GUCEF_TRACE;

    const UInt32 flags = reader.ReadUInt32();
    const Int8 history = reader.ReadInt8();
    node.SetAttribute( CORE::CString( "flags" ), CORE::CVariant( flags ) );
    if ( reader.HasError() )
        return false;
    CORE::CString text;
    if ( history == -1 )
    {
        // no history: an optional culture invariant string
        if ( reader.ReadBool32() )
            reader.ReadString( text );
    }
    else
    if ( 0 == history )
    {
        CORE::CString ns;
        CORE::CString key;
        reader.ReadString( ns );
        reader.ReadString( key );
        reader.ReadString( text );
        node.SetAttribute( CORE::CString( "namespace" ), CORE::CVariant( ns ) );
        node.SetAttribute( CORE::CString( "key" ), CORE::CVariant( key ) );
    }
    else
    if ( 11 == history )
    {
        CORE::CString table;
        CORE::CString key;
        m_names->ReadName( reader, table );
        reader.ReadString( key );
        node.SetAttribute( CORE::CString( "table" ), CORE::CVariant( table ) );
        node.SetAttribute( CORE::CString( "key" ), CORE::CVariant( key ) );
    }
    else
    if ( 1 == history || 2 == history || 3 == history )
    {
        // a format text: the format itself, then the arguments (named, ordered or by argument name); the value is the format
        CORE::CDataNode source( "source" );
        if ( !ReadText( reader, source ) )
            return false;
        text = source.GetValue().AsString( CORE::CString::Empty, true );
        const Int32 count = reader.ReadInt32();
        if ( reader.HasError() || count < 0 || count > 1024 || !reader.CheckCount( (UInt64) count, 2, "text format arguments" ) )
            return reader.SetError( "A format text with " + CORE::Int32ToString( count ) + " arguments" );
        for ( Int32 a=0; a<count; ++a )
        {
            if ( 2 != history )
            {
                CORE::CString argumentName;
                reader.ReadString( argumentName );
            }
            // the value of an argument: its type, then an integer, a float, a text or a gender
            const Int8 valueType = reader.ReadInt8();
            switch ( valueType )
            {
                case 0: case 1: reader.ReadUInt64(); break;
                case 2: reader.ReadFloat32(); break;
                case 3: reader.ReadFloat64(); break;
                case 4:
                {
                    CORE::CDataNode argument( "argument" );
                    if ( !ReadText( reader, argument ) )
                        return false;
                    break;
                }
                case 5: reader.ReadUInt8(); break;
                default: return reader.SetError( "A text format argument of the type " + CORE::Int32ToString( valueType ) );
            }
            if ( reader.HasError() )
                return false;
        }
    }
    else
        return reader.SetError( "Text history type " + CORE::Int32ToString( history ) + " is not supported" );
    node.SetValue( CORE::CVariant( text ) );
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadStruct( CUnrealArchiveReader& reader, const CORE::CString& structName, bool native, Int64 declaredSize, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    node.SetAttribute( CORE::CString( "struct" ), CORE::CVariant( structName ) );
    // the variables of Niagara serialise themselves in every tag layout: the name, the type definition as a tag list,
    // then the offset into a parameter store or the bytes of the value
    if ( structName == "NiagaraVariableBase" || structName == "NiagaraVariableWithOffset" || structName == "NiagaraVariable" )
        return ReadNiagaraVariable( reader, structName, node, depth );
    if ( native )
    {
        if ( !CUnrealNativeStructs::IsNative( structName ) && !CUnrealNativeStructs::IsBinaryMaterialInput( structName, declaredSize ) && !CUnrealMovieSceneChannel::IsChannelStruct( structName ) )
            return reader.SetError( "Struct " + structName + " has a binary form that is not known" );
        return CUnrealNativeStructs::Read( reader, structName, *m_names, *m_versions, m_softPaths, declaredSize, node );
    }
    return ReadTags( reader, node, depth + 1 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadNiagaraVariable( CUnrealArchiveReader& reader, const CORE::CString& structName, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    if ( depth > m_limits.maxDepth )
        return reader.SetError( "The properties are nested deeper than " + CORE::UInt32ToString( m_limits.maxDepth ) );
    CORE::CString name;
    if ( !m_names->ReadName( reader, name ) )
        return false;
    node.SetAttribute( CORE::CString( "name" ), CORE::CVariant( name ) );
    CORE::CDataNode* typeDef = node.AddChild( "TypeDef" );
    if ( !ReadTags( reader, *typeDef, depth + 1 ) )
        return false;
    // the type: the name of the struct, class or enum the definition refers to
    const CORE::CDataNode* type = typeDef->FindChild( "ClassStructOrEnum" );
    if ( GUCEF_NULL != type )
    {
        CORE::CString path = type->GetAttributeValue( "path" ).AsString( CORE::CString::Empty, true );
        const Int32 dot = path.HasChar( '.', false );
        node.SetAttribute( CORE::CString( "typeName" ), CORE::CVariant( dot >= 0 ? path.SubstrToIndex( (UInt32) dot + 1, false ) : path ) );
    }
    if ( structName == "NiagaraVariableWithOffset" )
        node.SetAttribute( CORE::CString( "offset" ), CORE::CVariant( reader.ReadInt32() ) );
    else
    if ( structName == "NiagaraVariable" )
    {
        const Int32 count = reader.ReadInt32();
        if ( count < 0 || (UInt64) count > reader.GetRemaining() )
            return reader.SetError( "The value of Niagara variable " + name + " has " + CORE::Int32ToString( count ) + " bytes, more than the data holds" );
        node.SetAttribute( CORE::CString( "bytes" ), CORE::CVariant( (UInt32) count ) );
        if ( count > 0 )
        {
            std::vector< UInt8 > bytes( (size_t) count );
            if ( !reader.Read( &bytes[ 0 ], (UInt64) count ) )
                return false;
            node.SetValue( CORE::CVariant( &bytes[ 0 ], (UInt32) count, GUCEF_DATATYPE_BINARY_BLOB ) );
        }
    }
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadValue( CUnrealArchiveReader& reader, const CUnrealPropertyTag* tag, const CUnrealPropertyTypeName& type, EKind kind, bool byteIsName, bool nativeHint, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    if ( depth > m_limits.maxDepth )
        return reader.SetError( "The nesting of the properties exceeds the limit of " + CORE::UInt32ToString( m_limits.maxDepth ) );

    switch ( kind )
    {
        case K_BOOL:
            node.SetValue( CORE::CVariant( GUCEF_NULL != tag ? tag->boolValue : 0 != reader.ReadUInt8() ) );
            return !reader.HasError();
        case K_BYTE:
        {
            const bool asName = GUCEF_NULL != tag ? 8 == tag->size : ( byteIsName || type.GetParameterCount() > 0 );
            if ( asName )
            {
                CORE::CString name;
                m_names->ReadName( reader, name );
                node.SetValue( CORE::CVariant( name ) );
            }
            else
                node.SetValue( CORE::CVariant( reader.ReadUInt8() ) );
            return !reader.HasError();
        }
        case K_ENUM:
        {
            CORE::CString name;
            m_names->ReadName( reader, name );
            node.SetValue( CORE::CVariant( name ) );
            return !reader.HasError();
        }
        case K_INT8: node.SetValue( CORE::CVariant( reader.ReadInt8() ) ); return !reader.HasError();
        case K_INT16: node.SetValue( CORE::CVariant( reader.ReadInt16() ) ); return !reader.HasError();
        case K_INT32: node.SetValue( CORE::CVariant( reader.ReadInt32() ) ); return !reader.HasError();
        case K_INT64: node.SetValue( CORE::CVariant( reader.ReadInt64() ) ); return !reader.HasError();
        case K_UINT16: node.SetValue( CORE::CVariant( reader.ReadUInt16() ) ); return !reader.HasError();
        case K_UINT32: node.SetValue( CORE::CVariant( reader.ReadUInt32() ) ); return !reader.HasError();
        case K_UINT64: node.SetValue( CORE::CVariant( reader.ReadUInt64() ) ); return !reader.HasError();
        case K_FLOAT: node.SetValue( CORE::CVariant( reader.ReadFloat32() ) ); return !reader.HasError();
        case K_DOUBLE: node.SetValue( CORE::CVariant( reader.ReadFloat64() ) ); return !reader.HasError();
        case K_STR:
        {
            CORE::CString text;
            reader.ReadString( text, m_limits.maxNameLength );
            node.SetValue( CORE::CVariant( text ) );
            return !reader.HasError();
        }
        case K_NAME:
        {
            CORE::CString name;
            m_names->ReadName( reader, name );
            node.SetValue( CORE::CVariant( name ) );
            return !reader.HasError();
        }
        case K_TEXT: return ReadText( reader, node );
        case K_OBJECT: return ReadObjectIndex( reader, node );
        case K_LAZY:
        {
            CUnrealGuid guid;
            reader.ReadGuid( guid );
            node.SetValue( CORE::CVariant( guid.ToString() ) );
            return !reader.HasError();
        }
        case K_SOFTOBJECT:
        {
            CUnrealSoftObjectPath path;
            if ( !path.Read( reader, *m_names, *m_versions, m_softPaths ) )
                return false;
            node.SetValue( CORE::CVariant( path.ToString() ) );
            return true;
        }
        case K_FIELDPATH:
        {
            const Int32 count = reader.ReadInt32();
            if ( count < 0 || !reader.CheckCount( (UInt64) count, 8, "field path names" ) )
                return reader.SetError( "Field path with a count that is not valid" );
            CORE::CString text;
            for ( Int32 i=0; i<count; ++i )
            {
                CORE::CString part;
                m_names->ReadName( reader, part );
                text += ( i > 0 ? "." : "" ) + part;
            }
            reader.ReadInt32(); // the owner
            node.SetValue( CORE::CVariant( text ) );
            return !reader.HasError();
        }
        case K_DELEGATE:
        {
            CORE::CString function;
            ReadObjectIndex( reader, node );
            m_names->ReadName( reader, function );
            node.SetAttribute( CORE::CString( "function" ), CORE::CVariant( function ) );
            return !reader.HasError();
        }
        case K_MULTICAST:
        {
            const Int32 count = reader.ReadInt32();
            if ( count < 0 || !reader.CheckCount( (UInt64) count, 12, "delegates" ) || !CountElements( reader, (UInt64) count ) )
                return reader.SetError( "Multicast delegate with a count that is not valid" );
            node.SetNodeType( GUCEF_DATATYPE_ARRAY );
            for ( Int32 i=0; i<count; ++i )
            {
                CORE::CDataNode* entry = node.AddChild( CORE::Int32ToString( i ) );
                CORE::CString function;
                ReadObjectIndex( reader, *entry );
                m_names->ReadName( reader, function );
                entry->SetAttribute( CORE::CString( "function" ), CORE::CVariant( function ) );
            }
            return !reader.HasError();
        }
        case K_STRUCT:
        {
            const CORE::CString structName = GUCEF_NULL != tag ? tag->structName : type.GetParameterName( 0 );
            const Int64 elementBytes = m_materialInputBytes;
            m_materialInputBytes = 0;
            if ( IsInstancedStruct( structName ) )
            {
                m_forceTaggedStruct = false;
                return ReadInstancedStruct( reader, node, depth, GUCEF_NULL != tag );
            }
            const bool classicLayout = !m_versions->IsAtLeast( UE5_PROPERTY_TAG_COMPLETE_TYPE_NAME );
            const Int64 declared = GUCEF_NULL != tag ? (Int64) tag->size : ( elementBytes > 0 ? elementBytes : -1 );
            const bool nativeChannel = CUnrealMovieSceneChannel::IsChannelStruct( structName ) && CUnrealMovieSceneChannel::IsNativeSerialized( *m_versions );
            const bool forceTagged = m_forceTaggedStruct;
            m_forceTaggedStruct = false;
            const bool native = !forceTagged && ( CUnrealNativeStructs::IsBinaryMaterialInput( structName, declared ) || ( classicLayout ? ( CUnrealNativeStructs::IsNative( structName ) || nativeChannel ) : nativeHint ) );
            return ReadStruct( reader, structName, native, declared, node, depth );
        }
        case K_ARRAY: case K_SET: case K_MAP: case K_OPTIONAL:
            return ReadContainer( reader, tag, type, kind, nativeHint, node, depth );
        default:
            return reader.SetError( "Property kind " + type.GetName() + " is not supported" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::InferArrayElementType( CUnrealArchiveReader& reader, const CUnrealPropertyTag& tag, CUnrealPropertyTypeName& type )
{GUCEF_TRACE;

    const UInt64 start = reader.GetPosition();
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || count < 0 || tag.size < 4 )
    {
        reader.ClearError();
        reader.Seek( start );
        return false;
    }
    const UInt64 payload = (UInt64) tag.size - 4;
    const UInt64 end = start + (UInt64) tag.size;
    CORE::CString element;
    CORE::CString structName;

    if ( 0 == count )
        element = "IntProperty";        // no elements: any type reads them

    // structs: the tag in front of the elements carries the property name and the struct
    if ( element.IsNULLOrEmpty() )
    {
        CUnrealPropertyTag inner;
        bool isNone = false;
        if ( inner.Read( reader, *m_names, *m_versions, m_limits, isNone ) && !isNone && inner.name == tag.name &&
             "StructProperty" == inner.type.GetName() && !inner.structName.IsNULLOrEmpty() )
        {
            element = "StructProperty";
            structName = inner.structName;
        }
        reader.ClearError();
        reader.Seek( start + 4 );
    }

    // fixed size elements: object references, names, numbers, bytes
    if ( element.IsNULLOrEmpty() && payload == (UInt64) count * 4 )
    {
        const Int64 imports = GUCEF_NULL != m_package ? (Int64) m_package->GetImports().size() : 0;
        const Int64 exports = GUCEF_NULL != m_package ? (Int64) m_package->GetExports().size() : 0;
        bool references = GUCEF_NULL != m_package;
        bool numbers = true;
        for ( Int32 i=0; i<count && ( references || numbers ); ++i )
        {
            const UInt32 bits = reader.ReadUInt32();
            const Int32 index = (Int32) bits;
            if ( index < -imports || index > exports )
                references = false;
            Float32 value = 0.0f;
            memcpy( &value, &bits, 4 );
            const Float32 magnitude = fabsf( value );
            if ( !( magnitude == 0.0f || ( magnitude > 1.0e-7f && magnitude < 1.0e9f ) ) )
                numbers = false;
        }
        element = references ? "ObjectProperty" : ( numbers ? "FloatProperty" : "IntProperty" );
    }
    else
    if ( element.IsNULLOrEmpty() && payload == (UInt64) count * 8 )
    {
        bool names = true;
        for ( Int32 i=0; i<count && names; ++i )
        {
            const UInt32 index = reader.ReadUInt32();
            const UInt32 number = reader.ReadUInt32();
            names = index < m_names->GetCount() && number < 0x10000;
        }
        element = names ? "NameProperty" : "Int64Property";
    }
    else
    if ( element.IsNULLOrEmpty() && payload == (UInt64) count )
        element = "ByteProperty";
    else
    if ( element.IsNULLOrEmpty() )
    {
        // strings: the elements read as strings fill the data exactly
        bool strings = true;
        for ( Int32 i=0; i<count && strings; ++i )
        {
            CORE::CString text;
            strings = reader.ReadString( text, m_limits.maxNameLength ) && reader.GetPosition() <= end;
        }
        if ( strings && reader.GetPosition() == end )
            element = "StrProperty";
    }
    reader.ClearError();
    reader.Seek( start );
    if ( element.IsNULLOrEmpty() )
        return false;
    type = CUnrealPropertyTypeName();
    type.AddNode( "ArrayProperty", 1 );
    if ( "StructProperty" == element )
    {
        type.AddNode( element, 1 );
        type.AddNode( structName, 0 );
    }
    else
        type.AddNode( element, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealPropertyReader::ReadContainer( CUnrealArchiveReader& reader, const CUnrealPropertyTag* tag, const CUnrealPropertyTypeName& type, EKind kind, bool nativeHint, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    if ( K_OPTIONAL == kind )
    {
        const CUnrealPropertyTypeName inner = type.GetParameter( 0 );
        const EKind innerKind = GetKind( inner.GetName() );
        const UInt64 start = reader.GetPosition();
        const UInt64 end = reader.GetEnd();
        for ( UInt32 attempt=0; attempt<2; ++attempt )
        {
            // the width of the "is set" flag is not stated by the tag: try a byte, then a 32 bit boolean
            reader.Seek( start );
            const bool isSet = 0 == attempt ? 0 != reader.ReadUInt8() : reader.ReadBool32();
            bool ok = !reader.HasError();
            CORE::CDataNode value( "value" );
            if ( ok && isSet )
            {
                if ( K_UNKNOWN == innerKind )
                    ok = false;
                else
                    ok = ReadValue( reader, GUCEF_NULL, inner, innerKind, false, nativeHint, value, depth + 1 );
            }
            if ( ok && reader.GetPosition() == end )
            {
                node.SetAttribute( CORE::CString( "set" ), CORE::CVariant( isSet ) );
                if ( isSet )
                    node.AddChild( value );
                return true;
            }
            reader.ClearError();
        }
        return reader.SetError( "Optional property value could not be read" );
    }

    if ( K_ARRAY == kind && 0 == type.GetParameterCount() && GUCEF_NULL != tag )
    {
        // an array of the layout before the element type was in the tag
        CUnrealPropertyTypeName inferred;
        if ( InferArrayElementType( reader, *tag, inferred ) )
            return ReadContainer( reader, tag, inferred, kind, nativeHint, node, depth );
        if ( tag->size < 4 || !reader.CheckCount( (UInt64) tag->size, 1, "array bytes" ) )
            return reader.SetError( "Array " + tag->name + " of a size that is not valid" );
        const Int32 count = reader.ReadInt32();
        const UInt32 payload = (UInt32) tag->size - 4;
        GUCEF::vector< UInt8 > block( payload > 0 ? (size_t) payload : 1 );
        if ( payload > 0 && !reader.Read( &block[ 0 ], payload ) )
            return false;
        node.SetValue( CORE::CVariant( &block[ 0 ], payload ) );
        node.SetAttribute( CORE::CString( "packed" ), CORE::CVariant( true ) );
        node.SetAttribute( CORE::CString( "count" ), CORE::CVariant( count ) );
        node.SetAttribute( CORE::CString( "elementType" ), CORE::CVariant( CORE::CString( "unknown" ) ) );
        if ( count > 0 && 0 == payload % (UInt32) count )
            node.SetAttribute( CORE::CString( "elementBytes" ), CORE::CVariant( payload / (UInt32) count ) );
        return true;
    }

    const UInt64 containerStart = reader.GetPosition();
    const bool isMap = K_MAP == kind;
    CUnrealPropertyTypeName keyType = type.GetParameter( 0 );
    const CUnrealPropertyTypeName valueType = isMap ? type.GetParameter( 1 ) : CUnrealPropertyTypeName();
    const EKind keyKind = GetKind( keyType.GetName() );
    const EKind valueKind = isMap ? GetKind( valueType.GetName() ) : K_UNKNOWN;
    if ( K_UNKNOWN == keyKind || ( isMap && K_UNKNOWN == valueKind ) )
        return reader.SetError( "Container of a property type that is not known: " + type.ToString() );

    node.SetNodeType( GUCEF_DATATYPE_ARRAY );
    const bool tagIsClassic = GUCEF_NULL != tag && tag->isClassic;

    // elements that were removed from the default come first for sets and maps; they are read and dropped
    if ( K_SET == kind || isMap )
    {
        const Int32 removed = reader.ReadInt32();
        if ( reader.HasError() || removed < 0 || !reader.CheckCount( (UInt64) removed, MinElementBytes( keyKind ), "removed elements" ) || !CountElements( reader, (UInt64) removed ) )
            return reader.SetError( "Container with a removed element count that is not valid" );
        for ( Int32 i=0; i<removed; ++i )
        {
            CORE::CDataNode scratch( "removed" );
            if ( !ReadValue( reader, GUCEF_NULL, keyType, keyKind, false, nativeHint, scratch, depth + 1 ) )
                return false;
        }
    }
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() )
        return false;
    const UInt32 minBytes = MinElementBytes( keyKind ) + ( isMap ? MinElementBytes( valueKind ) : 0 );
    if ( count < 0 || !reader.CheckCount( (UInt64) count, minBytes, "container elements" ) || !CountElements( reader, (UInt64) count ) )
        return reader.SetError( "Container with an element count that is not valid" );

    // the classic layout of an array of structs puts one tag in front of the elements that names the struct
    CUnrealPropertyTypeName elementType = keyType;
    bool bytesAreNames = false;
    bool taggedElements = false;
    if ( tagIsClassic && K_ARRAY == kind && K_STRUCT == keyKind )
    {
        // the tag in front of the elements names the struct; older packages have none and start with the tagged properties of the first element
        const UInt64 beforeInnerTag = reader.GetPosition();
        CUnrealPropertyTag innerTag;
        bool isNone = false;
        const bool innerTagRead = innerTag.Read( reader, *m_names, *m_versions, m_limits, isNone ) && !isNone;
        if ( !innerTagRead || ( GUCEF_NULL != tag && ( innerTag.name != tag->name || "StructProperty" != innerTag.type.GetName() ) ) )
        {
            reader.ClearError();
            reader.Seek( beforeInnerTag );
            innerTag = CUnrealPropertyTag();
        }
        elementType = CUnrealPropertyTypeName();
        elementType.AddNode( "StructProperty", 1 );
        elementType.AddNode( innerTag.structName, 0 );

        // a struct that has a binary form can be stored as tagged properties: the size of the array tells which one the elements are
        if ( GUCEF_NULL != tag && CUnrealNativeStructs::IsNative( innerTag.structName ) )
        {
            const UInt32 fixedSize = CUnrealNativeStructs::GetFixedSize( innerTag.structName, *m_versions );
            const Int64 elementsBytes = (Int64) tag->size - (Int64) ( reader.GetPosition() - containerStart );
            taggedElements = fixedSize > 0 && elementsBytes != (Int64) count * (Int64) fixedSize;
        }
    }
    if ( GUCEF_NULL != tag && K_BYTE == keyKind && count > 0 && !isMap )
    {
        const Int64 payload = (Int64) tag->size - ( K_SET == kind ? 8 : 4 );
        bytesAreNames = payload == (Int64) count * 8;
    }

    // long arrays of plain numbers are kept as one block of bytes, as they are in the file, instead of a node for every element
    if ( K_ARRAY == kind && count > (Int32) PackedArrayThreshold && !taggedElements )
    {
        UInt32 elementBytes = 0;
        switch ( keyKind )
        {
            case K_BOOL: case K_INT8: elementBytes = 1; break;
            case K_BYTE: elementBytes = bytesAreNames ? 0 : 1; break;
            case K_INT16: case K_UINT16: elementBytes = 2; break;
            case K_INT32: case K_UINT32: case K_FLOAT: elementBytes = 4; break;
            case K_INT64: case K_UINT64: case K_DOUBLE: elementBytes = 8; break;
            case K_STRUCT:
            {
                // binary structs of a fixed size: the vectors, colours and such
                const CORE::CString structName = elementType.GetParameterName( 0 );
                const bool classicLayout = !m_versions->IsAtLeast( UE5_PROPERTY_TAG_COMPLETE_TYPE_NAME );
                if ( classicLayout ? CUnrealNativeStructs::IsNative( structName ) : nativeHint )
                    elementBytes = CUnrealNativeStructs::GetFixedSize( structName, *m_versions );
                break;
            }
            default: break;
        }
        if ( elementBytes > 0 )
        {
            const UInt64 total = (UInt64) count * elementBytes;
            if ( !reader.CheckCount( total, 1, "packed array bytes" ) || total > 0x7FFFFFFF )
                return reader.SetError( "Packed array of a size that is not valid" );
            GUCEF::vector< UInt8 > block( (size_t) total );
            if ( !reader.Read( &block[ 0 ], total ) )
                return false;
            node.SetValue( CORE::CVariant( &block[ 0 ], (UInt32) total ) );
            node.SetAttribute( CORE::CString( "packed" ), CORE::CVariant( true ) );
            node.SetAttribute( CORE::CString( "count" ), CORE::CVariant( count ) );
            node.SetAttribute( CORE::CString( "elementType" ), CORE::CVariant( keyType.GetName() ) );
            if ( K_STRUCT == keyKind )
                node.SetAttribute( CORE::CString( "struct" ), CORE::CVariant( elementType.GetParameterName( 0 ) ) );
            node.SetAttribute( CORE::CString( "elementBytes" ), CORE::CVariant( elementBytes ) );
            return true;
        }
    }

    // the classic tag of a map does not name the struct of its values: values that are all the size of a quaternion and the first of
    // which has unit length are quaternions, which a tagged struct does not look like
    CUnrealPropertyTypeName mapValueType = valueType;
    if ( isMap && K_STRUCT == valueKind && tagIsClassic && count > 0 && K_NAME == keyKind && valueType.GetParameterName( 0 ).IsNULLOrEmpty() )
    {
        const UInt64 valuesStart = reader.GetPosition();
        const UInt64 containerEnd = containerStart + (UInt64) tag->size;
        const UInt64 payload = containerEnd > valuesStart ? containerEnd - valuesStart : 0;
        if ( 0 == payload % (UInt64) count )
        {
            const UInt64 stride = payload / (UInt64) count;
            const UInt64 nameBytes = 8;
            if ( stride == nameBytes + 16 || stride == nameBytes + 32 )
            {
                const UInt32 width = (UInt32) ( stride - nameBytes ) / 4;
                reader.Seek( valuesStart + nameBytes );
                Float64 lengthSquared = 0.0;
                for ( UInt32 c=0; c<4; ++c )
                {
                    Float64 component = 0.0;
                    if ( 4 == width )
                        component = reader.ReadFloat32();
                    else
                        component = reader.ReadFloat64();
                    lengthSquared += component * component;
                }
                const bool plausible = !reader.HasError() && fabs( lengthSquared - 1.0 ) < 0.01;
                reader.ClearError();
                reader.Seek( valuesStart );
                if ( plausible )
                {
                    mapValueType = CUnrealPropertyTypeName();
                    mapValueType.AddNode( "StructProperty", 1 );
                    mapValueType.AddNode( "Quat", 0 );
                }
            }
        }
    }

    // the classic tag of a map does not name the struct of its keys either: the object bindings of a level sequence are keyed by Guid
    if ( isMap && K_STRUCT == keyKind && tagIsClassic && keyType.GetParameterName( 0 ).IsNULLOrEmpty() && "BindingIdToReferences" == tag->name )
    {
        keyType = CUnrealPropertyTypeName();
        keyType.AddNode( "StructProperty", 1 );
        keyType.AddNode( "Guid", 0 );
    }

    // material expression inputs serialise themselves: an array of them holds their binary forms, of a size per struct
    Int64 materialInputBytes = 0;
    if ( K_ARRAY == kind && K_STRUCT == keyKind && GUCEF_NULL != tag && count > 0 && !taggedElements )
    {
        const Int64 inputBytes = CUnrealNativeStructs::GetMaterialInputSize( elementType.GetParameterName( 0 ) );
        const Int64 elementsBytes = (Int64) tag->size - (Int64) ( reader.GetPosition() - containerStart );
        if ( inputBytes > 0 && elementsBytes == (Int64) count * inputBytes )
            materialInputBytes = inputBytes;
    }

    for ( Int32 i=0; i<count; ++i )
    {
        CORE::CDataNode* element = node.AddChild( CORE::Int32ToString( i ) );
        if ( isMap )
        {
            if ( !ReadValue( reader, GUCEF_NULL, keyType, keyKind, false, nativeHint, *element->AddChild( "key" ), depth + 1 ) )
                return false;
            if ( !ReadValue( reader, GUCEF_NULL, mapValueType, valueKind, false, nativeHint, *element->AddChild( "value" ), depth + 1 ) )
                return false;
        }
        else
        {
            m_forceTaggedStruct = 0 == materialInputBytes && ( taggedElements || ( K_STRUCT == keyKind && nativeHint && !tagIsClassic && !IsKnownBinaryStruct( elementType.GetParameterName( 0 ) ) ) );
            m_materialInputBytes = materialInputBytes;
            const bool ok = ReadValue( reader, GUCEF_NULL, elementType, keyKind, bytesAreNames, nativeHint, *element, depth + 1 );
            m_forceTaggedStruct = false;
            m_materialInputBytes = 0;
            if ( !ok )
                return false;
        }
    }
    return !reader.HasError();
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
