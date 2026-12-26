/*
 *  assetpluginUNREAL: Enumerations and structures that a designer defined in the editor, as data objects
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#include "assetpluginUNREAL_CUnrealUserTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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

/** The text of a child property; "None" (the empty name) is the empty text */
CORE::CString
GetText( const CORE::CDataNode& parent, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* child = parent.FindChild( name );
    if ( GUCEF_NULL == child )
        return CORE::CString::Empty;
    const CORE::CString text = child->GetValue().AsString();
    return "None" == text ? CORE::CString::Empty : text;
}

/*-------------------------------------------------------------------------*/

/** The name of the object that a child property refers to, as an object reference (the attribute path), a package index (the binary form) or a soft path (the value) */
CORE::CString
GetObjectNameOf( const CUnrealPackage& package, const CORE::CDataNode& parent, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* child = parent.FindChild( name );
    if ( GUCEF_NULL == child )
        return CORE::CString::Empty;
    CORE::CString path = child->GetAttributeValue( "path" ).AsString();
    if ( path.IsNULLOrEmpty() && !child->GetValue().IsNumber() )
        path = child->GetValue().AsString();
    // the binary form of a pin type holds the package index of the object
    if ( path.IsNULLOrEmpty() && child->GetValue().IsNumber() && 0 != child->GetValue().AsInt32() )
        return package.GetObjectName( CUnrealPackageIndex( child->GetValue().AsInt32() ) );
    if ( path.IsNULLOrEmpty() || "None" == path )
        return CORE::CString::Empty;
    return CUnrealDataExporter::GetObjectName( path );
}

/*-------------------------------------------------------------------------*/

/** The container of a pin type: the enum text "EPinContainerType::Array" of a tagged struct or the byte of the binary form; 0 none, 1 array, 2 set, 3 map */
UInt32
GetContainer( const CORE::CDataNode& parent )
{GUCEF_TRACE;

    const CORE::CDataNode* child = parent.FindChild( "ContainerType" );
    if ( GUCEF_NULL == child )
        return 0;
    if ( child->GetValue().IsNumber() )
        return child->GetValue().AsUInt32( 0 );
    CORE::CString enumName;
    CORE::CString entry;
    CUnrealDataExporter::SplitEnumText( child->GetValue().AsString(), enumName, entry );
    if ( "Array" == entry ) return 1;
    if ( "Set" == entry ) return 2;
    if ( "Map" == entry ) return 3;
    return 0;
}

/*-------------------------------------------------------------------------*/

/** The data type of a pin type, with the attributes that describe it ("struct", "enum", "baseClass", "class") set on 'attributes' */
CORE::CString
GetBaseType( const CORE::CString& category, const CORE::CString& subCategory, const CORE::CString& objectName, CORE::CDataNode& attributes )
{GUCEF_TRACE;

    const CORE::CString c = category.Lowercase();
    if ( "bool" == c ) return "bool";
    if ( "int" == c ) return "int";
    if ( "int64" == c ) return "int64";
    if ( "real" == c ) return "double" == subCategory.Lowercase() ? "double" : "float";
    if ( "float" == c ) return "float";
    if ( "double" == c ) return "double";
    if ( "name" == c ) return "name";
    if ( "string" == c ) return "string";
    if ( "text" == c ) return "text";
    if ( "byte" == c && objectName.IsNULLOrEmpty() ) return "int";
    if ( "byte" == c || "enum" == c )
    {
        if ( !objectName.IsNULLOrEmpty() )
            attributes.SetAttribute( "enum", objectName );
        return "enum";
    }
    if ( "struct" == c )
    {
        const CORE::CString dataType = CUnrealDataExporter::GetDataTypeOfStruct( objectName );
        if ( !objectName.IsNULLOrEmpty() )
            attributes.SetAttribute( "struct", objectName );
        return dataType.IsNULLOrEmpty() ? CORE::CString( "struct" ) : dataType;
    }
    if ( "object" == c || "interface" == c || "class" == c || "softobject" == c || "softclass" == c )
    {
        if ( !objectName.IsNULLOrEmpty() )
            attributes.SetAttribute( "baseClass", objectName );
        if ( "class" == c || "softclass" == c )
            attributes.SetAttribute( "class", true );
        return c.StartsWith( "soft" ) ? CORE::CString( "softRef" ) : CORE::CString( "ref" );
    }
    return c.IsNULLOrEmpty() ? CORE::CString( "unsupported" ) : c;
}

/*-------------------------------------------------------------------------*/

/** Copies the attributes of 'from' to 'to'; the names get 'prefix' in front with the first letter in upper case when a prefix is given */
void
CopyAttributes( const CORE::CDataNode& from, const char* prefix, CORE::CDataNode& to )
{GUCEF_TRACE;

    for ( CORE::CDataNode::TAttributeMap::const_iterator a = from.AttributeBegin(); a != from.AttributeEnd(); ++a )
    {
        if ( 0 == prefix[ 0 ] )
            to.SetAttribute( a->first, a->second );
        else
        {
            CORE::CString name = a->first;
            const CORE::CString first = name.SubstrToIndex( 1, true ).Uppercase();
            name = CORE::CString( prefix ) + first + name.SubstrFromRange( 1, name.Length() );
            to.SetAttribute( name, a->second );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealUserTypeReader::CUnrealUserTypeReader( CUnrealPackage& package, CUnrealDataExporter& exporter )
    : m_package( &package )
    , m_exporter( &exporter )
    , m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealUserTypeReader::~CUnrealUserTypeReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealUserTypeReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealUserTypeReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

void
CUnrealUserTypeReader::AddNote( const CORE::CString& note )
{GUCEF_TRACE;

    m_notes.push_back( note );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealUserTypeReader::ReadEnumTail( CUnrealArchiveReader& reader, const CORE::CString& enumName, GUCEF::vector< CORE::CString >& names, GUCEF::vector< Int64 >& values )
{GUCEF_TRACE;

    const UInt64 start = reader.GetPosition();
    // the layouts: with or without a value per entry, with or without the byte of the form of the enumeration
    for ( UInt32 layout=0; layout<4; ++layout )
    {
        const bool withValues = layout < 2;
        const bool withForm = 0 == layout % 2;
        reader.ClearError();
        reader.Seek( start );
        names.clear();
        values.clear();
        const Int32 hasGuid = reader.ReadInt32();
        if ( 0 != hasGuid )
        {
            CUnrealGuid guid;
            reader.ReadGuid( guid );
        }
        const Int32 count = reader.ReadInt32();
        if ( reader.HasError() || count < 0 || (UInt64) count * ( withValues ? 12 : 8 ) > reader.GetRemaining() )
            continue;
        bool ok = true;
        for ( Int32 i=0; i<count && ok; ++i )
        {
            CORE::CString name;
            ok = m_package->GetNames().ReadName( reader, name ) && !reader.HasError();
            const Int64 value = withValues ? reader.ReadInt64() : (Int64) i;
            ok = ok && !reader.HasError();
            names.push_back( name );
            values.push_back( value );
        }
        if ( !ok )
            continue;
        if ( withForm )
            reader.ReadUInt8();
        if ( !reader.HasError() && 0 == reader.GetRemaining() )
        {
            // the entries must name the enumeration they belong to
            bool named = !names.empty();
            for ( size_t n=0; n<names.size() && named; ++n )
                named = names[ n ].HasSubstr( "::" ) >= 0;
            if ( named || names.empty() )
                return true;
        }
    }
    reader.ClearError();
    names.clear();
    values.clear();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealUserTypeReader::ReadEnum( UInt32 exportIndex, ASSETCONVERTER::CAssetDataObject& out )
{GUCEF_TRACE;

    m_error = CORE::CString::Empty;
    if ( exportIndex >= m_package->GetExports().size() )
    {
        m_error = "The export is not in the package";
        return false;
    }
    const CUnrealObjectExport& object = m_package->GetExports()[ exportIndex ];
    CUnrealArchiveReader reader;
    if ( !m_package->OpenExportRange( exportIndex, reader ) )
    {
        m_error = "The data of the enumeration " + object.objectName + " cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( *m_package );
    if ( !properties.ReadExport( reader, root, "UserDefinedEnum" ) )
    {
        m_error = "The properties of the enumeration " + object.objectName + " cannot be read: " + reader.GetError();
        return false;
    }

    // the display names, by the name of the entry
    GUCEF::map< CORE::CString, CORE::CString > displays;
    GUCEF::vector< CORE::CString > mapOrder;
    const CORE::CDataNode* displayMap = root.FindChild( "DisplayNameMap" );
    if ( GUCEF_NULL != displayMap )
        for ( const CORE::CDataNode* entry = displayMap->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            const CORE::CDataNode* key = entry->FindChild( "key" );
            const CORE::CDataNode* value = entry->FindChild( "value" );
            if ( GUCEF_NULL == key || GUCEF_NULL == value )
                continue;
            CORE::CString enumName;
            CORE::CString entryName;
            CUnrealDataExporter::SplitEnumText( key->GetValue().AsString(), enumName, entryName );
            displays[ entryName ] = value->GetValue().AsString();
            mapOrder.push_back( entryName );
        }

    GUCEF::vector< CORE::CString > names;
    GUCEF::vector< Int64 > values;
    bool fromTail = ReadEnumTail( reader, object.objectName, names, values );
    if ( !fromTail )
    {
        for ( size_t i=0; i<mapOrder.size(); ++i )
        {
            names.push_back( mapOrder[ i ] );
            values.push_back( (Int64) i );
        }
        AddNote( "The entries of the enumeration " + object.objectName + " are those of its display names: the list of entries in the package could not be read" );
    }

    out.m_name = object.objectName;
    out.m_kind = ASSETCONVERTER::CAssetDataObject::KindEnum;
    out.m_className = "UserDefinedEnum";
    CORE::CDataNode* entries = out.m_payload.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    const CORE::CString sentinel = object.objectName + "_MAX";
    for ( size_t i=0; i<names.size(); ++i )
    {
        CORE::CString enumName;
        CORE::CString entryName;
        if ( fromTail )
            CUnrealDataExporter::SplitEnumText( names[ i ], enumName, entryName );
        else
            entryName = names[ i ];
        if ( entryName == sentinel )
            continue;
        CORE::CDataNode* entry = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", entryName );
        GUCEF::map< CORE::CString, CORE::CString >::const_iterator display = displays.find( entryName );
        entry->SetAttribute( "display", display != displays.end() && !display->second.IsNULLOrEmpty() ? display->second : entryName );
        entry->SetAttribute( "value", values[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealUserTypeReader::ReadVariables( const CORE::CDataNode& descriptions, bool isBlueprintForm, CORE::CDataNode& out )
{GUCEF_TRACE;

    for ( const CORE::CDataNode* description = descriptions.GetFirstChild(); GUCEF_NULL != description; description = description->GetNext() )
    {
        CORE::CString name = GetText( *description, "FriendlyName" );
        if ( name.IsNULLOrEmpty() )
            name = CUnrealDataExporter::GetFriendlyName( GetText( *description, "VarName" ) );
        const CORE::CDataNode* pin = isBlueprintForm ? description->FindChild( "VarType" ) : description;
        if ( GUCEF_NULL == pin || ( isBlueprintForm && ( pin->GetAttributeValue( "unread" ).AsBool( false, true ) || GUCEF_NULL == pin->GetFirstChild() ) ) )
        {
            CORE::CDataNode* property = CUnrealDataExporter::AddPropertyNode( out, name, "unsupported" );
            AddNote( "The type of the variable " + name + " cannot be read from the package" );
            property->SetAttribute( "sourceType", CORE::CString( "unread" ) );
            continue;
        }

        const char* categoryName = isBlueprintForm ? "PinCategory" : "Category";
        const char* subCategoryName = isBlueprintForm ? "PinSubCategory" : "SubCategory";
        const char* objectName = isBlueprintForm ? "PinSubCategoryObject" : "SubCategoryObject";
        const UInt32 container = GetContainer( *pin );
        const CORE::CDataNode* terminal = pin->FindChild( "PinValueType" );

        CORE::CDataNode attributes( "attributes" );
        const CORE::CString baseType = GetBaseType( GetText( *pin, categoryName ), GetText( *pin, subCategoryName ), GetObjectNameOf( *m_package, *pin, objectName ), attributes );
        CORE::CDataNode* property = CUnrealDataExporter::AddPropertyNode( out, name, baseType );
        if ( 0 == container )
            CopyAttributes( attributes, "", *property );
        else
        {
            property->SetAttribute( "type", CORE::CString( 1 == container ? "array" : ( 2 == container ? "set" : "map" ) ) );
            if ( 3 != container )
            {
                property->SetAttribute( "elementType", baseType );
                CopyAttributes( attributes, "", *property );
            }
            else
            {
                property->SetAttribute( "keyType", baseType );
                CopyAttributes( attributes, "key", *property );
                CORE::CDataNode valueAttributes( "attributes" );
                const CORE::CString valueType = GUCEF_NULL != terminal ?
                    GetBaseType( GetText( *terminal, "TerminalCategory" ), GetText( *terminal, "TerminalSubCategory" ), GetObjectNameOf( *m_package, *terminal, "TerminalSubCategoryObject" ), valueAttributes ) : CORE::CString( "unsupported" );
                property->SetAttribute( "valueType", valueType );
                CopyAttributes( valueAttributes, "value", *property );
            }
        }

        const CORE::CString defaultText = GetText( *description, "DefaultValue" );
        if ( !defaultText.IsNULLOrEmpty() )
            m_exporter->ExportDefaultText( defaultText, *property );
        const CORE::CString toolTip = GetText( *description, "ToolTip" );
        if ( !toolTip.IsNULLOrEmpty() )
            property->SetAttribute( "description", toolTip );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealUserTypeReader::ReadStruct( UInt32 exportIndex, ASSETCONVERTER::CAssetDataObject& out )
{GUCEF_TRACE;

    m_error = CORE::CString::Empty;
    if ( exportIndex >= m_package->GetExports().size() )
    {
        m_error = "The export is not in the package";
        return false;
    }
    const CUnrealObjectExport& object = m_package->GetExports()[ exportIndex ];

    // the editor data is a sub object of the structure: the property EditorData names it, else it is found by its class and outer
    Int32 editorData = -1;
    {
        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader properties( *m_package );
        if ( m_package->OpenExportRange( exportIndex, reader ) && properties.ReadExport( reader, root, "UserDefinedStruct" ) )
        {
            const CORE::CDataNode* reference = root.FindChild( "EditorData" );
            if ( GUCEF_NULL != reference && reference->GetValue().AsInt32( 0 ) > 0 )
                editorData = reference->GetValue().AsInt32( 0 ) - 1;
        }
    }
    for ( size_t e=0; e<m_package->GetExports().size() && editorData < 0; ++e )
        if ( m_package->GetExports()[ e ].outerIndex.IsExport() && m_package->GetExports()[ e ].outerIndex.ToExportIndex() == exportIndex && "UserDefinedStructEditorData" == m_package->GetClassName( m_package->GetExports()[ e ] ) )
            editorData = (Int32) e;
    if ( editorData < 0 )
    {
        m_error = "The structure " + object.objectName + " has no editor data: the members of a structure are not in a package without it";
        return false;
    }

    CUnrealArchiveReader editorReader;
    CORE::CDataNode editorRoot( "root" );
    CUnrealPropertyReader editorProperties( *m_package );
    if ( !m_package->OpenExportRange( (UInt32) editorData, editorReader ) || !editorProperties.ReadExport( editorReader, editorRoot, "UserDefinedStructEditorData" ) )
    {
        m_error = "The editor data of the structure " + object.objectName + " cannot be read: " + editorReader.GetError();
        return false;
    }
    const CORE::CDataNode* variables = editorRoot.FindChild( "VariablesDescriptions" );

    out.m_name = object.objectName;
    out.m_kind = ASSETCONVERTER::CAssetDataObject::KindStruct;
    out.m_className = "UserDefinedStruct";
    CORE::CDataNode* fields = out.m_payload.AddChild( "fields", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL != variables )
        ReadVariables( *variables, false, *fields );
    return true;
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
