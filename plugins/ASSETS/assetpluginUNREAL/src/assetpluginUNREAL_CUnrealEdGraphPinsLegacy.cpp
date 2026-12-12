/*
 *  assetpluginUNREAL: Reads the pins of editor graph nodes of packages that store them as exports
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINSLEGACY_H
#include "assetpluginUNREAL_CUnrealEdGraphPinsLegacy.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINSLEGACY_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINSLEGACY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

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

CUnrealEdGraphPinsLegacy::CUnrealEdGraphPinsLegacy( void )
    : m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

namespace {

static const UInt32 MAX_LEGACY_PINS = 4096;

/** Flags of the bit field of a pin, in the order of the engine */
enum EPinFlag
{
    PINFLAG_HIDDEN = 1, PINFLAG_NOTCONNECTABLE = 2, PINFLAG_DEFAULTREADONLY = 4, PINFLAG_DEFAULTIGNORED = 8,
    PINFLAG_ADVANCEDVIEW = 16, PINFLAG_ORPHANED = 32
};

/** The path of the object a package index refers to, empty for none */
static CORE::CString
ObjectPathOf( const CUnrealPackage& package, Int32 index )
{GUCEF_TRACE;

    const CUnrealPackageIndex packageIndex( index );
    if ( packageIndex.IsImport() && packageIndex.ToImportIndex() < package.GetImports().size() )
        return package.GetImportPath( packageIndex.ToImportIndex() );
    if ( packageIndex.IsExport() && packageIndex.ToExportIndex() < package.GetExports().size() )
        return package.GetExportPath( packageIndex.ToExportIndex() );
    return CORE::CString::Empty;
}

/** The path of an object reference property: the resolved path, else the path of the package index */
static CORE::CString
ReferencePath( const CUnrealPackage& package, const CUnrealObjectProperties& values, const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CDataNode* node = values.Find( path );
    if ( GUCEF_NULL == node )
        return CORE::CString::Empty;
    const CORE::CString text = values.GetString( path );
    const Int32 index = node->GetValue().AsInt32( 0 );
    // a package index that was not resolved to a path is a number
    if ( text.IsNULLOrEmpty() || text == CORE::Int32ToString( index ) )
        return ObjectPathOf( package, index );
    return text;
}

/** The export index a reference property points to, -1 for a null reference or an import */
static Int32
ExportOfReference( const CORE::CDataNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return -1;
    const CUnrealPackageIndex packageIndex( node->GetValue().AsInt32( 0 ) );
    return packageIndex.IsExport() ? (Int32) packageIndex.ToExportIndex() : -1;
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealEdGraphPinsLegacy::HasLegacyPins( const CORE::CDataNode& nodeProperties )
{GUCEF_TRACE;

    const CORE::CDataNode* list = nodeProperties.FindChild( "Pins" );
    return GUCEF_NULL != list && list->GetNrOfDirectChildNodes() > 0;
}

/*-------------------------------------------------------------------------*/

CUnrealGuid
CUnrealEdGraphPinsLegacy::MakePinId( Int32 pinPackageIndex )
{GUCEF_TRACE;

    return CUnrealGuid( (UInt32) pinPackageIndex, 0, 0, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEdGraphPinsLegacy::Read( CUnrealPackage& package, UInt32 nodeExport, CUnrealEdGraphPins::TPinVector& pins )
{GUCEF_TRACE;

    m_error = CORE::CString::Empty;
    pins.clear();

    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* node = cache.Get( package, (Int32) nodeExport );
    if ( GUCEF_NULL == node )
    {
        m_error = "The properties of the node " + CORE::UInt32ToString( nodeExport ) + " cannot be read: " + cache.GetError();
        return false;
    }
    const CORE::CDataNode* list = node->FindChild( "Pins" );
    if ( GUCEF_NULL == list )
        return true;
    if ( list->GetNrOfDirectChildNodes() > MAX_LEGACY_PINS )
    {
        m_error = "The node has " + CORE::UInt32ToString( list->GetNrOfDirectChildNodes() ) + " pins";
        return false;
    }

    UInt32 failed = 0;
    for ( const CORE::CDataNode* child = list->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
    {
        const Int32 pinExport = ExportOfReference( child );
        const CORE::CDataNode* properties = pinExport < 0 ? GUCEF_NULL : cache.Get( package, pinExport );
        if ( GUCEF_NULL == properties )
        {
            ++failed;
            continue;
        }
        const CUnrealObjectProperties values( *properties );
        CUnrealEdGraphPin pin;
        pin.id = MakePinId( pinExport + 1 );
        pin.name = values.GetString( "PinName" );
        pin.friendlyName = values.GetString( "PinFriendlyName" );
        const CORE::CString direction = values.GetString( "Direction" );
        pin.direction = ( direction.HasSubstr( "Output" ) >= 0 || "1" == direction ) ? CUnrealEdGraphPin::DIRECTION_OUTPUT : CUnrealEdGraphPin::DIRECTION_INPUT;
        pin.category = values.GetString( "PinType/PinCategory" );
        pin.subCategory = values.GetString( "PinType/PinSubCategory" );
        pin.subCategoryObject = ReferencePath( package, values, "PinType/PinSubCategoryObject" );
        if ( values.GetBool( "PinType/bIsMap", false ) )
            pin.container = CUnrealEdGraphPin::CONTAINER_MAP;
        else
        if ( values.GetBool( "PinType/bIsSet", false ) )
            pin.container = CUnrealEdGraphPin::CONTAINER_SET;
        else
        if ( values.GetBool( "PinType/bIsArray", false ) )
            pin.container = CUnrealEdGraphPin::CONTAINER_ARRAY;
        pin.defaultValue = values.GetString( "DefaultValue" );
        pin.autogeneratedDefaultValue = values.GetString( "AutogeneratedDefaultValue" );
        pin.defaultObject = ReferencePath( package, values, "DefaultObject" );
        pin.defaultText = values.GetString( "DefaultTextValue" );
        if ( values.GetBool( "bHidden", false ) ) pin.bitField |= PINFLAG_HIDDEN;
        if ( values.GetBool( "bNotConnectable", false ) ) pin.bitField |= PINFLAG_NOTCONNECTABLE;
        if ( values.GetBool( "bDefaultValueIsReadOnly", false ) ) pin.bitField |= PINFLAG_DEFAULTREADONLY;
        if ( values.GetBool( "bDefaultValueIsIgnored", false ) ) pin.bitField |= PINFLAG_DEFAULTIGNORED;
        if ( values.GetBool( "bAdvancedView", false ) ) pin.bitField |= PINFLAG_ADVANCEDVIEW;
        if ( values.GetBool( "bOrphanedPin", false ) ) pin.bitField |= PINFLAG_ORPHANED;

        const CORE::CDataNode* links = properties->FindChild( "LinkedTo" );
        if ( GUCEF_NULL != links )
        {
            for ( const CORE::CDataNode* link = links->GetFirstChild(); GUCEF_NULL != link; link = link->GetNext() )
            {
                const Int32 target = ExportOfReference( link );
                if ( target < 0 || (UInt32) target >= package.GetExports().size() )
                    continue;
                CUnrealEdGraphPinRef ref;
                ref.owningNode = package.GetExports()[ target ].outerIndex.index;
                ref.pinId = MakePinId( target + 1 );
                pin.linkedTo.push_back( ref );
            }
        }
        pins.push_back( pin );
    }
    if ( failed > 0 )
    {
        m_error = CORE::UInt32ToString( failed ) + " pins of the node " + CORE::UInt32ToString( nodeExport ) + " cannot be read";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealEdGraphPinsLegacy::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
