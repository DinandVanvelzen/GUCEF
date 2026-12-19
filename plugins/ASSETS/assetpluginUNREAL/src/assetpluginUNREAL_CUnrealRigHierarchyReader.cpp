/*
 *  assetpluginUNREAL: Reads the hierarchy (RigHierarchy export) of a Control Rig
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H
#include "assetpluginUNREAL_CUnrealRigHierarchyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H ? */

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

/** FControlRigObjectVersion values that change the layout */
enum
{
    CRVERSION_MULTIPARENTCONSTRAINTS        = 8 ,
    CRVERSION_CONTROLSPACEFAVORITES         = 9 ,
    CRVERSION_MINMAXASFLOATSTORAGE          = 10,
    CRVERSION_PERCHANNELLIMITS              = 13,
    CRVERSION_REMOVEDMULTIPARENTCACHE       = 14,
    CRVERSION_CURVEVALUESTATEFLAG           = 16,
    CRVERSION_CONTROLANIMATIONTYPE          = 17,
    CRVERSION_PREFERREDEULERANGLES          = 19,
    CRVERSION_ELEMENTMETADATA               = 20,
    CRVERSION_RESTRICTSPACESWITCHING        = 22,
    CRVERSION_TRANSFORMCHANNELFILTERING     = 23,
    CRVERSION_STORINGPREVIOUSNAMES          = 25,
    CRVERSION_PREFERREDROTATIONORDER        = 26,
    CRVERSION_PREFERREDROTATIONORDERFLAG    = 27,
    CRVERSION_STORESELEMENTMETADATA         = 28,
    CRVERSION_CONNECTORSWITHTYPE            = 29,
    CRVERSION_INDIRECTELEMENTSTORAGE        = 32,
    CRVERSION_COMPRESSELEMENTS              = 33,
    CRVERSION_STORESCOMPONENTS              = 34,
    CRVERSION_COMPACTTRANSFORMS             = 35,
    CRVERSION_ARRAYCONNECTORS               = 36,
    CRVERSION_PARENTCONSTRAINTWITHLABEL     = 37,
    CRVERSION_MAPSUSINGHIERARCHYKEY         = 38,
    CRVERSION_POSTCONSTRUCTIONCONNECTORS    = 39,
    CRVERSION_SOCKETSETTINGS                = 44
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
FormatTransform( const Float64* rotation, const Float64* translation, const Float64* scale )
{GUCEF_TRACE;

    return "(Rotation=(X=" + CORE::ToString( rotation[ 0 ] ) + ",Y=" + CORE::ToString( rotation[ 1 ] ) + ",Z=" + CORE::ToString( rotation[ 2 ] ) +
           ",W=" + CORE::ToString( rotation[ 3 ] ) + "),Translation=(X=" + CORE::ToString( translation[ 0 ] ) + ",Y=" + CORE::ToString( translation[ 1 ] ) +
           ",Z=" + CORE::ToString( translation[ 2 ] ) + "),Scale3D=(X=" + CORE::ToString( scale[ 0 ] ) + ",Y=" + CORE::ToString( scale[ 1 ] ) +
           ",Z=" + CORE::ToString( scale[ 2 ] ) + "))";
}

/*-------------------------------------------------------------------------*/

/** The part after "Prefix::" of an enumerator name */
CORE::CString
EnumValueName( const CORE::CString& text )
{GUCEF_TRACE;

    const Int32 at = text.HasSubstr( "::", true );
    return at >= 0 ? text.CutChars( static_cast< UInt32 >( at ) + 2, true ) : text;
}

/*-------------------------------------------------------------------------*/

/** False, with the reason in the reader, for a count that is negative or does not fit in the bytes that remain */
bool
IsCountValid( CUnrealArchiveReader& reader, Int32 count, UInt32 minElementBytes, const char* what )
{GUCEF_TRACE;

    if ( count < 0 )
        return reader.SetError( CORE::CString( "a negative count of " ) + what );
    return reader.CheckCount( static_cast< UInt64 >( count ), minElementBytes, what );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealRigHierarchyReader::CUnrealRigHierarchyReader( void )
    : m_oodle( GUCEF_NULL )
    , m_package( GUCEF_NULL )
    , m_version( -1 )
    , m_isCompact( false )
    , m_hasLocal( true )
    , m_hasGlobal( true )
    , m_hasInitial( true )
    , m_hasCurrent( true )
    , m_isCompressedNames( false )
    , m_uniqueNames()
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealRigHierarchyReader::~CUnrealRigHierarchyReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealRigHierarchyReader::SetOodleProvider( CIUnrealOodleProvider* provider )
{GUCEF_TRACE;

    m_oodle = provider;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealRigHierarchyReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealRigHierarchyReader::GetVersion( void ) const
{GUCEF_TRACE;

    return m_version;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealRigHierarchyReader::FindHierarchyExport( const CUnrealPackage& package, UInt32 ownerExport )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    Int32 any = -1;
    for ( UInt32 i=0; i<exports.size(); ++i )
    {
        if ( "RigHierarchy" != package.GetClassName( exports[ i ] ) )
            continue;
        if ( exports[ i ].outerIndex.IsExport() && exports[ i ].outerIndex.ToExportIndex() == ownerExport )
            return static_cast< Int32 >( i );
        if ( any < 0 )
            any = static_cast< Int32 >( i );
    }
    return any;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadName( CUnrealArchiveReader& reader, CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_isCompressedNames )
        return m_package->GetNames().ReadName( reader, name ) && !reader.HasError();
    const Int32 index = reader.ReadInt32();
    if ( reader.HasError() || index < 0 || static_cast< UInt32 >( index ) >= m_uniqueNames.size() )
        return reader.SetError( "a name index outside the names of the compressed hierarchy" );
    name = m_uniqueNames[ static_cast< UInt32 >( index ) ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadKey( CUnrealArchiveReader& reader, CORE::CString& type, CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString typeText;
    if ( !ReadName( reader, typeText ) || !ReadName( reader, name ) )
        return false;
    type = EnumValueName( typeText );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadFullTransform( CUnrealArchiveReader& reader, CORE::CString& text )
{GUCEF_TRACE;

    Float64 values[ 10 ];
    for ( UInt32 i=0; i<10; ++i )
        values[ i ] = reader.ReadFloat64();
    if ( reader.HasError() )
        return false;
    text = FormatTransform( values, values + 4, values + 7 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadComputedTransform( CUnrealArchiveReader& reader, CORE::CString& text )
{GUCEF_TRACE;

    text = CORE::CString::Empty;
    if ( !m_isCompact )
    {
        // FTransform then the dirty flag
        CORE::CString value;
        if ( !ReadFullTransform( reader, value ) )
            return false;
        const bool isDirty = reader.ReadBool32();
        if ( !isDirty )
            text = value;
        return !reader.HasError();
    }

    // the dirty flag, then a compact transform when it is clean: FRigCompactTransform::ERepresentation 0 to 11 are floats
    // (position when 6 or above; rotation for 3 to 5 and 9 to 11; scale one, uniform or non uniform by the rest of 3), 12 doubles
    const bool isDirty = reader.ReadBool32();
    if ( reader.HasError() )
        return false;
    if ( isDirty )
        return true;
    const UInt8 representation = reader.ReadUInt8();
    if ( 12 == representation )
        return ReadFullTransform( reader, text );
    if ( representation > 12 )
        return reader.SetError( "a compact transform of an unknown representation " + CORE::ToString( representation ) );

    Float64 rotation[ 4 ] = { 0.0, 0.0, 0.0, 1.0 };
    Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 scale[ 3 ] = { 1.0, 1.0, 1.0 };
    const bool hasPosition = representation >= 6;
    const UInt32 rest = representation % 6;          // 0..2 identity rotation, 3..5 quaternion; one, uniform, non uniform scale
    if ( hasPosition )
        for ( UInt32 i=0; i<3; ++i )
            translation[ i ] = reader.ReadFloat32();
    if ( rest >= 3 )
        for ( UInt32 i=0; i<4; ++i )
            rotation[ i ] = reader.ReadFloat32();
    if ( 1 == rest % 3 )
    {
        const Float64 uniform = reader.ReadFloat32();
        scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = uniform;
    }
    else
    if ( 2 == rest % 3 )
    {
        for ( UInt32 i=0; i<3; ++i )
            scale[ i ] = reader.ReadFloat32();
    }
    if ( reader.HasError() )
        return false;
    text = FormatTransform( rotation, translation, scale );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadTransformSet( CUnrealArchiveReader& reader, CORE::CString& initial, bool& isInitialGlobal )
{GUCEF_TRACE;

    // FRigCurrentAndInitialTransform: current (local, global), then initial (local, global), as the settings store them
    CORE::CString local;
    CORE::CString global;
    CORE::CString ignored;
    if ( m_hasCurrent )
    {
        if ( m_hasLocal && !ReadComputedTransform( reader, ignored ) )
            return false;
        if ( m_hasGlobal && !ReadComputedTransform( reader, ignored ) )
            return false;
    }
    if ( m_hasInitial )
    {
        if ( m_hasLocal && !ReadComputedTransform( reader, local ) )
            return false;
        if ( m_hasGlobal && !ReadComputedTransform( reader, global ) )
            return false;
    }
    isInitialGlobal = local.IsNULLOrEmpty() && !global.IsNULLOrEmpty();
    initial = isInitialGlobal ? global : local;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::SkipMetadataValue( CUnrealArchiveReader& reader, const CORE::CString& typeName )
{GUCEF_TRACE;

    const CORE::CString type = EnumValueName( typeName );
    const bool isArray = type.HasSubstr( "Array", true ) > 0;
    const CORE::CString single = isArray ? type.CutChars( 5, false ) : type;
    UInt32 bytes = 0;
    if ( "Bool" == single || "Float" == single || "Int32" == single ) bytes = 4;
    else if ( "Vector" == single || "Rotator" == single ) bytes = 24;
    else if ( "Quat" == single ) bytes = 32;
    else if ( "Transform" == single ) bytes = 80;
    else if ( "LinearColor" == single ) bytes = 16;
    else if ( "Name" != single && "RigElementKey" != single )
        return reader.SetError( "metadata of an unknown type \"" + typeName + "\"" );

    const Int32 count = isArray ? reader.ReadInt32() : 1;
    if ( reader.HasError() || !IsCountValid( reader, count, bytes > 0 ? bytes : 4, "metadata values" ) )
        return false;
    for ( Int32 i=0; i<count; ++i )
    {
        CORE::CString name;
        if ( "Name" == single )
        {
            if ( !ReadName( reader, name ) )
                return false;
        }
        else
        if ( "RigElementKey" == single )
        {
            CORE::CString type2;
            if ( !ReadKey( reader, type2, name ) )
                return false;
        }
        else
        if ( !reader.Skip( bytes ) )
            return false;
    }
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadControlSettings( CUnrealArchiveReader& reader, CUnrealRigVMModel::SHierarchyElement& element )
{GUCEF_TRACE;

    // FRigControlSettings::Load
    CORE::CString text;
    if ( m_version >= CRVERSION_CONTROLANIMATIONTYPE )
    {
        if ( !ReadName( reader, text ) )
            return false;
        element.animationType = EnumValueName( text );
    }
    if ( !ReadName( reader, text ) )
        return false;
    element.controlType = EnumValueName( text );
    CORE::CString displayName;
    if ( !ReadName( reader, displayName ) || !ReadName( reader, text ) )
        return false;
    element.primaryAxis = EnumValueName( text );
    reader.ReadBool32();                                            // bIsCurve
    if ( m_version < CRVERSION_CONTROLANIMATIONTYPE )
        reader.ReadBool32();                                        // bAnimatable
    if ( m_version < CRVERSION_PERCHANNELLIMITS )
    {
        reader.ReadBool32(); reader.ReadBool32(); reader.ReadBool32();
    }
    else
    {
        const Int32 limits = reader.ReadInt32();
        if ( reader.HasError() || !IsCountValid( reader, limits, 8, "control limits" ) )
            return false;
        for ( Int32 i=0; i<limits; ++i )
        {
            reader.ReadBool32(); reader.ReadBool32();
        }
    }
    reader.ReadBool32();                                            // bDrawLimits
    reader.Skip( m_version >= CRVERSION_MINMAXASFLOATSTORAGE ? 2 * 128 : 2 * 80 );   // minimum, maximum
    bool isShapeEnabled = true;
    if ( m_version < CRVERSION_CONTROLANIMATIONTYPE )
        isShapeEnabled = reader.ReadBool32();
    element.isShapeVisible = reader.ReadBool32() && isShapeEnabled;
    if ( m_version >= CRVERSION_CONTROLANIMATIONTYPE && !ReadName( reader, text ) )   // shape visibility mode
        return false;
    if ( !ReadName( reader, text ) )                                // shape name
        return false;
    reader.Skip( 16 );                                              // shape colour
    reader.ReadBool32();                                            // bIsTransientControl
    if ( !reader.ReadString( text ) )                               // control enum path
        return false;
    if ( m_version >= CRVERSION_CONTROLSPACEFAVORITES )
    {
        const Int32 spaces = reader.ReadInt32();
        if ( reader.HasError() || !IsCountValid( reader, spaces, 8, "available spaces" ) )
            return false;
        for ( Int32 i=0; i<spaces; ++i )
        {
            CORE::CString type;
            CORE::CString name;
            if ( !ReadKey( reader, type, name ) )
                return false;
            if ( m_version >= CRVERSION_PARENTCONSTRAINTWITHLABEL && !ReadName( reader, text ) )
                return false;
        }
    }
    if ( m_version >= CRVERSION_CONTROLANIMATIONTYPE )
    {
        const Int32 driven = reader.ReadInt32();
        if ( reader.HasError() || !IsCountValid( reader, driven, 8, "driven controls" ) )
            return false;
        for ( Int32 i=0; i<driven; ++i )
        {
            CORE::CString type;
            CORE::CString name;
            if ( !ReadKey( reader, type, name ) )
                return false;
        }
        reader.ReadBool32();                                        // bGroupWithParentControl
    }
    if ( m_version >= CRVERSION_RESTRICTSPACESWITCHING )
        reader.ReadBool32();
    if ( m_version >= CRVERSION_TRANSFORMCHANNELFILTERING )
    {
        const Int32 channels = reader.ReadInt32();
        if ( reader.HasError() || channels < 0 || !reader.Skip( static_cast< UInt64 >( channels ) ) )
            return reader.SetError( "filtered channels outside the export" );
    }
    if ( m_version >= CRVERSION_PREFERREDROTATIONORDER )
        reader.ReadUInt8();
    if ( m_version >= CRVERSION_PREFERREDROTATIONORDERFLAG )
        reader.ReadBool32();
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadStatic( CUnrealArchiveReader& reader, CUnrealRigVMModel::SHierarchyElement& element, UInt32& parentCount )
{GUCEF_TRACE;

    parentCount = 0;
    CORE::CString type;
    CORE::CString name;
    if ( !ReadKey( reader, type, name ) )
        return false;
    if ( type != element.type || name != element.name )
        return reader.SetError( "the element \"" + element.name + "\" is followed by the data of \"" + name + "\"" );

    if ( m_version >= CRVERSION_ELEMENTMETADATA && m_version < CRVERSION_STORESELEMENTMETADATA )
    {
        const Int32 count = reader.ReadInt32();
        if ( reader.HasError() || !IsCountValid( reader, count, 16, "element metadata" ) )
            return false;
        for ( Int32 i=0; i<count; ++i )
        {
            CORE::CString text;
            CORE::CString typeName;
            if ( !ReadName( reader, text ) || !ReadName( reader, text ) || !ReadName( reader, text ) || !ReadName( reader, typeName ) )
                return false;
            if ( !SkipMetadataValue( reader, typeName ) )
                return false;
        }
    }

    if ( "Curve" == type )
    {
        if ( m_version >= CRVERSION_CURVEVALUESTATEFLAG )
            reader.ReadBool32();
        element.curveValue = reader.ReadFloat32();
        return !reader.HasError();
    }
    if ( "Connector" == type )
    {
        CORE::CString text;
        if ( !reader.ReadString( text ) )
            return false;
        if ( m_version >= CRVERSION_CONNECTORSWITHTYPE )
        {
            reader.ReadUInt8();
            reader.ReadBool32();
        }
        if ( m_version >= CRVERSION_ARRAYCONNECTORS )
            reader.ReadBool32();
        if ( m_version >= CRVERSION_POSTCONSTRUCTIONCONNECTORS )
            reader.ReadBool32();
        const Int32 rules = reader.ReadInt32();
        if ( reader.HasError() || !IsCountValid( reader, rules, 8, "connector rules" ) )
            return false;
        for ( Int32 i=0; i<rules; ++i )
        {
            if ( !reader.ReadString( text ) || !reader.ReadString( text ) )
                return false;
        }
        return true;
    }

    if ( !ReadTransformSet( reader, element.initial, element.isInitialGlobal ) )
        return false;
    if ( "Bone" == type )
    {
        CORE::CString boneType;
        if ( !ReadName( reader, boneType ) )
            return false;
        parentCount = 1;
        return true;
    }
    if ( "Reference" == type )
    {
        parentCount = 1;
        return true;
    }
    if ( "RigidBody" == type )
    {
        reader.ReadFloat32();
        parentCount = 1;
        return !reader.HasError();
    }
    if ( "Socket" == type )
    {
        if ( m_version >= CRVERSION_SOCKETSETTINGS )
        {
            CORE::CString text;
            CORE::CString parentType;
            if ( !ReadName( reader, text ) || !reader.Skip( 16 ) || !ReadKey( reader, parentType, text ) )
                return false;
        }
        parentCount = 1;
        return true;
    }
    if ( "Null" != type && "Control" != type )
        return reader.SetError( "an element of the unknown type \"" + type + "\"" );

    // multi parent element: the parent cache of old versions, the parent count
    if ( m_version < CRVERSION_REMOVEDMULTIPARENTCACHE )
    {
        CORE::CString ignored;
        bool ignoredFlag = false;
        if ( !ReadTransformSet( reader, ignored, ignoredFlag ) )
            return false;
    }
    const Int32 parents = reader.ReadInt32();
    if ( reader.HasError() || !IsCountValid( reader, parents, 16, "parents" ) )
        return reader.SetError( "a parent count outside the export" );
    parentCount = static_cast< UInt32 >( parents );
    if ( "Null" == type )
        return true;

    if ( !ReadControlSettings( reader, element ) )
        return false;
    bool isOffsetGlobal = false;
    CORE::CString shape;
    bool ignoredFlag = false;
    if ( !ReadTransformSet( reader, element.offset, isOffsetGlobal ) || !ReadTransformSet( reader, shape, ignoredFlag ) )
        return false;
    if ( isOffsetGlobal )
        return reader.SetError( "the control \"" + element.name + "\" has no local offset transform" );
    if ( m_version >= CRVERSION_PREFERREDEULERANGLES )
    {
        CORE::CString order;
        if ( !ReadName( reader, order ) || !reader.Skip( 2 * 24 ) )
            return false;
    }
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadParents( CUnrealArchiveReader& reader, CUnrealRigVMModel::SHierarchyElement& element, UInt32 parentCount )
{GUCEF_TRACE;

    const bool isMultiParent = "Null" == element.type || "Control" == element.type;
    if ( !isMultiParent )
    {
        if ( 0 == parentCount )
            return true;
        CORE::CString type;
        CORE::CString name;
        if ( !ReadKey( reader, type, name ) )
            return false;
        if ( "None" != type && "None" != name )
        {
            element.parentType = type;
            element.parentName = name;
        }
        return true;
    }

    // per parent: the key, the initial and current weights (location, rotation, scale; one float each before 8), a label from 37
    // the parent that drives the element is the first of a weight above zero, else the first
    Int32 driving = -1;
    CORE::CString::StringVector types;
    CORE::CString::StringVector names;
    GUCEF::vector< Float32 > weights;
    for ( UInt32 p=0; p<parentCount; ++p )
    {
        CORE::CString type;
        CORE::CString name;
        if ( !ReadKey( reader, type, name ) )
            return false;
        Float32 weight = 0.0f;
        if ( m_version >= CRVERSION_MULTIPARENTCONSTRAINTS )
        {
            for ( UInt32 w=0; w<6; ++w )
            {
                const Float32 value = reader.ReadFloat32();
                if ( w < 3 && value > weight )
                    weight = value;
            }
        }
        else
        {
            weight = reader.ReadFloat32();
            reader.ReadFloat32();
        }
        CORE::CString label;
        if ( m_version >= CRVERSION_PARENTCONSTRAINTWITHLABEL && !ReadName( reader, label ) )
            return false;
        if ( reader.HasError() )
            return false;
        types.push_back( type );
        names.push_back( name );
        weights.push_back( weight );
        if ( driving < 0 && weight > 0.0f )
            driving = static_cast< Int32 >( p );
    }
    if ( parentCount > 0 && driving < 0 )
        driving = 0;
    for ( UInt32 p=0; p<parentCount; ++p )
    {
        if ( static_cast< Int32 >( p ) == driving )
        {
            element.parentType = types[ p ];
            element.parentName = names[ p ];
        }
        else
            element.otherParents.push_back( types[ p ] + ":" + names[ p ] + ":" + CORE::ToString( weights[ p ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadTail( CUnrealArchiveReader& reader )
{GUCEF_TRACE;

    CORE::CString type;
    CORE::CString name;
    if ( m_version >= CRVERSION_STORINGPREVIOUSNAMES )
    {
        // the previous name map and the previous parent map
        for ( UInt32 m=0; m<2; ++m )
        {
            const Int32 count = reader.ReadInt32();
            if ( reader.HasError() || !IsCountValid( reader, count, 16, "previous names" ) )
                return false;
            for ( Int32 i=0; i<2*count; ++i )
            {
                if ( m_version >= CRVERSION_MAPSUSINGHIERARCHYKEY )
                {
                    // FRigHierarchyKey: an element key and a component key, each behind a flag
                    if ( reader.ReadBool32() && !ReadKey( reader, type, name ) )
                        return false;
                    if ( reader.ReadBool32() && ( !ReadName( reader, name ) || !ReadKey( reader, type, name ) ) )
                        return false;
                }
                else
                if ( !ReadKey( reader, type, name ) )
                    return false;
            }
        }
    }
    if ( m_version >= CRVERSION_STORESELEMENTMETADATA )
    {
        const Int32 elements = reader.ReadInt32();
        if ( reader.HasError() || !IsCountValid( reader, elements, 12, "metadata" ) )
            return false;
        for ( Int32 e=0; e<elements; ++e )
        {
            if ( !ReadKey( reader, type, name ) )
                return false;
            const Int32 count = reader.ReadInt32();
            if ( reader.HasError() || !IsCountValid( reader, count, 16, "metadata" ) )
                return false;
            for ( Int32 i=0; i<count; ++i )
            {
                // the name and type name of the map, then the metadata: name, type (one byte), value
                if ( !ReadName( reader, name ) || !ReadName( reader, name ) || !ReadName( reader, name ) )
                    return false;
                static const char* const typeNames[] = { "Bool", "BoolArray", "Float", "FloatArray", "Int32", "Int32Array", "Name", "NameArray",
                                                         "Vector", "VectorArray", "Rotator", "RotatorArray", "Quat", "QuatArray", "Transform",
                                                         "TransformArray", "LinearColor", "LinearColorArray", "RigElementKey", "RigElementKeyArray" };
                const UInt8 metadataType = reader.ReadUInt8();
                if ( reader.HasError() || metadataType >= 20 )
                    return reader.SetError( "metadata of an unknown type " + CORE::ToString( metadataType ) );
                if ( !SkipMetadataValue( reader, typeNames[ metadataType ] ) )
                    return false;
            }
        }
    }
    if ( m_version >= CRVERSION_STORESCOMPONENTS )
    {
        const Int32 components = reader.ReadInt32();
        if ( reader.HasError() || components < 0 )
            return reader.SetError( "a negative count of components" );
        if ( components > 0 )
        {
            // the struct names, then per component the struct index and the position after it
            const Int32 structs = reader.ReadInt32();
            if ( reader.HasError() || !IsCountValid( reader, structs, 4, "component structs" ) )
                return false;
            for ( Int32 s=0; s<structs; ++s )
                if ( !reader.ReadString( name ) )
                    return false;
            for ( Int32 c=0; c<components; ++c )
            {
                reader.ReadInt32();
                const Int64 after = reader.ReadInt64();
                if ( reader.HasError() || after < 0 || !reader.Seek( static_cast< UInt64 >( after ) ) )
                    return reader.SetError( "a component that ends outside the hierarchy" );
            }
        }
    }
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::ReadElements( CUnrealArchiveReader& reader, CUnrealRigVMModel::THierarchyElementVector& out )
{GUCEF_TRACE;

    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || !IsCountValid( reader, count, 16, "hierarchy elements" ) )
        return reader.SetError( "an element count outside the export" );
    out.resize( static_cast< UInt32 >( count ) );
    GUCEF::vector< UInt32 > parentCounts( static_cast< UInt32 >( count ), 0 );
    const bool isStoredPerElement = m_version < CRVERSION_INDIRECTELEMENTSTORAGE;
    for ( UInt32 i=0; i<out.size(); ++i )
    {
        if ( !ReadKey( reader, out[ i ].type, out[ i ].name ) )
            return false;
        if ( isStoredPerElement && !ReadStatic( reader, out[ i ], parentCounts[ i ] ) )
            return false;
    }
    if ( !isStoredPerElement )
    {
        for ( UInt32 i=0; i<out.size(); ++i )
            if ( !ReadStatic( reader, out[ i ], parentCounts[ i ] ) )
                return false;
    }
    for ( UInt32 i=0; i<out.size(); ++i )
        if ( !ReadParents( reader, out[ i ], parentCounts[ i ] ) )
            return false;
    if ( !ReadTail( reader ) )
        return false;
    if ( reader.GetPosition() != reader.GetEnd() )
        return reader.SetError( CORE::ToString( reader.GetEnd() - reader.GetPosition() ) + " bytes after the hierarchy" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRigHierarchyReader::Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealRigVMModel::THierarchyElementVector& out )
{GUCEF_TRACE;

    out.clear();
    m_error = CORE::CString::Empty;
    m_package = &package;
    m_isCompact = false;
    m_hasLocal = m_hasGlobal = m_hasInitial = m_hasCurrent = true;
    m_isCompressedNames = false;
    m_uniqueNames.clear();
    m_version = package.GetVersions().GetCustomVersion( CUnrealCustomVersionIds::ControlRigObjectVersion() );
    if ( m_version < OldestVersion || m_version > NewestVersion )
    {
        m_error = "the ControlRig version " + CORE::ToString( m_version ) + " of the hierarchy is not supported (" +
                  CORE::ToString( OldestVersion ) + " to " + CORE::ToString( NewestVersion ) + " are)";
        return false;
    }

    CUnrealArchiveReader reader;
    if ( exportIndex >= package.GetExports().size() || !package.OpenExportRange( exportIndex, reader ) )
    {
        m_error = "the hierarchy export cannot be opened";
        return false;
    }

    bool isCompressed = false;
    if ( m_version >= CRVERSION_COMPACTTRANSFORMS )
    {
        // FRigHierarchySerializationSettings
        const Int32 settingsVersion = reader.ReadInt32();
        reader.ReadBool32();                                        // bIsSerializingToPackage
        isCompressed = reader.ReadBool32();
        m_isCompact = reader.ReadBool32();
        m_hasLocal = reader.ReadBool32();
        m_hasGlobal = reader.ReadBool32();
        m_hasInitial = reader.ReadBool32();
        m_hasCurrent = reader.ReadBool32();
        reader.ReadInt32();                                         // the serialisation phase
        if ( !reader.HasError() && settingsVersion != m_version )
        {
            m_error = "the hierarchy states the version " + CORE::ToString( settingsVersion ) + ", the package " + CORE::ToString( m_version );
            return false;
        }
    }
    else
    if ( m_version >= CRVERSION_COMPRESSELEMENTS )
        isCompressed = reader.ReadBool32();
    if ( reader.HasError() )
    {
        m_error = reader.GetError();
        return false;
    }

    if ( !isCompressed )
    {
        if ( !ReadElements( reader, out ) )
        {
            m_error = reader.GetError();
            out.clear();
            return false;
        }
        return true;
    }

    // the names, the size of the elements, whether the bytes are compressed, the bytes
    const Int32 nameCount = reader.ReadInt32();
    if ( reader.HasError() || !IsCountValid( reader, nameCount, 8, "hierarchy names" ) )
    {
        m_error = "a name count outside the export";
        return false;
    }
    for ( Int32 n=0; n<nameCount; ++n )
    {
        CORE::CString name;
        if ( !package.GetNames().ReadName( reader, name ) )
        {
            m_error = "a name of the hierarchy that is not in the name table";
            return false;
        }
        m_uniqueNames.push_back( name );
    }
    const UInt32 size = reader.ReadUInt32();
    const bool isStoredCompressed = reader.ReadBool32();
    const Int32 storedSize = reader.ReadInt32();
    if ( reader.HasError() || storedSize < 0 || static_cast< UInt64 >( storedSize ) != reader.GetRemaining() )
    {
        m_error = "the compressed hierarchy does not fill the export";
        return false;
    }
    CORE::CDynamicBuffer stored( static_cast< UInt32 >( storedSize ), true );
    CORE::CDynamicBuffer elements( size, true );
    if ( !reader.Read( stored.GetBufferPtr(), static_cast< UInt64 >( storedSize ) ) )
    {
        m_error = reader.GetError();
        return false;
    }
    stored.SetDataSize( static_cast< UInt32 >( storedSize ) );
    if ( isStoredCompressed )
    {
        if ( GUCEF_NULL == m_oodle || !m_oodle->IsAvailable() )
        {
            m_error = "the hierarchy is Oodle compressed and no Oodle provider is available" +
                      ( GUCEF_NULL != m_oodle ? ": " + m_oodle->GetUnavailableReason() : CORE::CString::Empty );
            return false;
        }
        CORE::CString error;
        Int32 toolCode = 0;
        if ( !m_oodle->DecodeBlock( stored.GetConstBufferPtr(), static_cast< UInt32 >( storedSize ), size, elements.GetBufferPtr(), error, toolCode ) )
        {
            m_error = "the Oodle decompression of the hierarchy failed: " + error;
            return false;
        }
        elements.SetDataSize( size );
    }
    else
    {
        if ( static_cast< UInt32 >( storedSize ) != size )
        {
            m_error = "the stored hierarchy has another size than it states";
            return false;
        }
        elements = stored;
    }

    CUnrealArchiveReader inner;
    CORE::IOAccessPtr access( GUCEF_NEW CORE::CDynamicBufferAccess( &elements, false ) );
    if ( !inner.Open( access, 0, size ) )
    {
        m_error = "the decompressed hierarchy cannot be read";
        return false;
    }
    m_isCompressedNames = true;
    if ( !ReadElements( inner, out ) )
    {
        m_error = inner.GetError();
        out.clear();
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
