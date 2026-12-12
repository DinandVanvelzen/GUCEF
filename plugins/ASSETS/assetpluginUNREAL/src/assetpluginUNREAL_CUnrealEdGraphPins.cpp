/*
 *  assetpluginUNREAL: Reads the pins of an editor graph node (UEdGraphNode) that follow its tagged properties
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#include "assetpluginUNREAL_CUnrealEdGraphPins.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Int32 BLUEPRINTS_EDGRAPHPIN_OPTIMIZED = 4;                         /**< BlueprintsObjectVersion: pins stored by their node */
static const Int32 UE5MAIN_EDGRAPHPIN_SOURCEINDEX = 50;                         /**< Ue5MainStreamObjectVersion: a pin has a source index */
static const Int32 UE5RELEASE_SERIALIZE_FLOAT_PIN_DEFAULTS_SINGLE = 36;         /**< Ue5ReleaseStreamObjectVersion: the single precision flag */
static const UInt32 PKG_FILTER_EDITOR_ONLY = 0x80000000;
static const UInt32 MAX_PINS = 4096;
static const UInt32 MAX_LINKS = 65536;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SPinContext
{
    const CUnrealPackage* package;
    CUnrealPropertyReader* properties;
    bool hasSourceIndex;
    bool hasSinglePrecisionFlag;
};

/*-------------------------------------------------------------------------*/

CORE::CString
ObjectPath( const CUnrealPackage& package, Int32 index )
{
    const CUnrealPackageIndex packageIndex( index );
    if ( packageIndex.IsImport() )
        return package.GetImportPath( packageIndex.ToImportIndex() );
    if ( packageIndex.IsExport() )
        return package.GetExportPath( packageIndex.ToExportIndex() );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
ReadPinRef( CUnrealArchiveReader& reader, bool& isNull, CUnrealEdGraphPinRef& ref )
{
    isNull = reader.ReadBool32();
    if ( !isNull )
    {
        ref.owningNode = reader.ReadInt32();
        reader.ReadGuid( ref.pinId );
    }
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

bool
ReadPinRefArray( CUnrealArchiveReader& reader, CUnrealEdGraphPin::TPinRefVector& refs )
{
    const Int32 count = reader.ReadInt32();
    if ( count < 0 || (UInt32) count > MAX_LINKS || !reader.CheckCount( (UInt64) count, 4, "pin references" ) )
        return reader.SetError( "A pin has " + CORE::Int32ToString( count ) + " references" );
    for ( Int32 i=0; i<count; ++i )
    {
        bool isNull = true;
        CUnrealEdGraphPinRef ref;
        if ( !ReadPinRef( reader, isNull, ref ) )
            return false;
        if ( !isNull )
            refs.push_back( ref );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadText( CUnrealArchiveReader& reader, CUnrealPropertyReader& properties, CORE::CString& text )
{
    CORE::CDataNode node( "text" );
    if ( !properties.ReadText( reader, node ) )
        return false;
    text = node.GetValue().AsString( CORE::CString::Empty, true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadPinBody( CUnrealArchiveReader& reader, const SPinContext& context, CUnrealEdGraphPin& pin )
{
    const CUnrealNameTable& names = context.package->GetNames();

    reader.ReadInt32();                                 // the owning node, as in the reference before the pin
    reader.ReadGuid( pin.id );
    names.ReadName( reader, pin.name );
    if ( !ReadText( reader, *context.properties, pin.friendlyName ) )
        return false;
    if ( context.hasSourceIndex )
        reader.ReadInt32();
    CORE::CString toolTip;
    reader.ReadString( toolTip );
    pin.direction = reader.ReadUInt8();

    // the type
    names.ReadName( reader, pin.category );
    names.ReadName( reader, pin.subCategory );
    pin.subCategoryObject = ObjectPath( *context.package, reader.ReadInt32() );
    pin.container = reader.ReadUInt8();
    if ( CUnrealEdGraphPin::CONTAINER_MAP == pin.container )
    {
        // the value type of a map: category, sub category, object, const, weak pointer, object wrapper
        CORE::CString ignored;
        names.ReadName( reader, ignored );
        names.ReadName( reader, ignored );
        reader.ReadInt32();
        reader.ReadBool32();
        reader.ReadBool32();
        reader.ReadBool32();
    }
    reader.ReadBool32();                                // reference
    reader.ReadBool32();                                // weak pointer
    {
        // the member reference: parent, name, guid
        CORE::CString memberName;
        CUnrealGuid memberGuid;
        reader.ReadInt32();
        names.ReadName( reader, memberName );
        reader.ReadGuid( memberGuid );
    }
    reader.ReadBool32();                                // const
    reader.ReadBool32();                                // object wrapper
    if ( context.hasSinglePrecisionFlag )
        reader.ReadBool32();
    if ( reader.HasError() )
        return false;

    reader.ReadString( pin.defaultValue );
    reader.ReadString( pin.autogeneratedDefaultValue );
    pin.defaultObject = ObjectPath( *context.package, reader.ReadInt32() );
    if ( !ReadText( reader, *context.properties, pin.defaultText ) )
        return false;

    if ( !ReadPinRefArray( reader, pin.linkedTo ) || !ReadPinRefArray( reader, pin.subPins ) )
        return false;
    bool isNull = true;
    if ( !ReadPinRef( reader, isNull, pin.parentPin ) )
        return false;
    CUnrealEdGraphPinRef passThrough;
    if ( !ReadPinRef( reader, isNull, passThrough ) )
        return false;
    CUnrealGuid persistentId;
    reader.ReadGuid( persistentId );
    pin.bitField = reader.ReadUInt32();
    return !reader.HasError();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealEdGraphPinRef::CUnrealEdGraphPinRef( void )
    : owningNode( 0 )
    , pinId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealEdGraphPin::CUnrealEdGraphPin( void )
    : id()
    , name()
    , friendlyName()
    , direction( DIRECTION_INPUT )
    , category()
    , subCategory()
    , subCategoryObject()
    , container( CONTAINER_NONE )
    , defaultValue()
    , autogeneratedDefaultValue()
    , defaultObject()
    , defaultText()
    , linkedTo()
    , subPins()
    , parentPin()
    , bitField( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealEdGraphPins::CUnrealEdGraphPins( void )
    : m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealEdGraphPins::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEdGraphPins::Read( CUnrealPackage& package, UInt32 exportIndex, TPinVector& pins, CORE::CDataNode* properties )
{GUCEF_TRACE;

    m_error = CORE::CString::Empty;
    pins.clear();

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        m_error = "The data of the export " + CORE::UInt32ToString( exportIndex ) + " cannot be opened";
        return false;
    }
    CORE::CDataNode scratch( "properties" );
    CORE::CDataNode& root = GUCEF_NULL != properties ? *properties : scratch;
    CUnrealPropertyReader propertyReader( package );
    if ( !propertyReader.ReadExport( reader, root, package.GetClassName( package.GetExports()[ exportIndex ] ) ) )
    {
        m_error = "The properties of the node cannot be read: " + reader.GetError();
        return false;
    }
    if ( reader.GetPosition() >= reader.GetEnd() )
        return true;

    // the object guid flag of UObject
    if ( reader.ReadBool32() )
    {
        CUnrealGuid objectGuid;
        reader.ReadGuid( objectGuid );
    }

    const CUnrealVersionContext& versions = package.GetVersions();
    const bool editorData = 0 == ( package.GetSummary().packageFlags & PKG_FILTER_EDITOR_ONLY );
    if ( !editorData || versions.GetCustomVersion( CUnrealCustomVersionIds::BlueprintsObjectVersion() ) < BLUEPRINTS_EDGRAPHPIN_OPTIMIZED )
        return !reader.HasError();

    SPinContext context;
    context.package = &package;
    context.properties = &propertyReader;
    context.hasSourceIndex = versions.GetCustomVersion( CUnrealCustomVersionIds::Ue5MainStreamObjectVersion() ) >= UE5MAIN_EDGRAPHPIN_SOURCEINDEX;
    context.hasSinglePrecisionFlag = versions.GetCustomVersion( CUnrealCustomVersionIds::Ue5ReleaseStreamObjectVersion() ) >= UE5RELEASE_SERIALIZE_FLOAT_PIN_DEFAULTS_SINGLE;

    const Int32 count = reader.ReadInt32();
    if ( count < 0 || (UInt32) count > MAX_PINS )
    {
        m_error = "The node has " + CORE::Int32ToString( count ) + " pins";
        return false;
    }
    for ( Int32 i=0; i<count; ++i )
    {
        bool isNull = true;
        CUnrealEdGraphPinRef ref;
        if ( !ReadPinRef( reader, isNull, ref ) )
            break;
        if ( isNull )
            continue;
        CUnrealEdGraphPin pin;
        if ( !ReadPinBody( reader, context, pin ) )
            break;
        pins.push_back( pin );
    }
    if ( reader.HasError() )
    {
        m_error = "The pins of the node cannot be read: " + reader.GetError();
        pins.clear();
        return false;
    }
    if ( reader.GetPosition() != reader.GetEnd() )
    {
        m_error = "The pins of the node end " + CORE::Int64ToString( (Int64) reader.GetEnd() - (Int64) reader.GetPosition() ) +
                  " bytes before the end of the export: the layout is not the one read here";
        pins.clear();
        return false;
    }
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
