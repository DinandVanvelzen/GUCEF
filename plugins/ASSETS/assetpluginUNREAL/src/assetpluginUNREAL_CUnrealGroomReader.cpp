/*
 *  assetpluginUNREAL: reads groom assets (GroomAsset): the hair group settings and the strands of the hair description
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDITORBULKDATA_H
#include "assetpluginUNREAL_CUnrealEditorBulkData.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDITORBULKDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDITORBULKDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFER_H
#include "assetpluginUNREAL_CUnrealCompressedBuffer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOMPRESSEDBUFFER_H ? */

#include "assetpluginUNREAL_CUnrealGroomReader.h"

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

namespace {

const UInt32 TypeVector4 = 0;
const UInt32 TypeVector3 = 1;
const UInt32 TypeVector2 = 2;
const UInt32 TypeFloat = 3;
const UInt32 TypeInt32 = 4;
const UInt32 TypeBool = 5;
const UInt32 TypeName = 6;

/** The bytes of one value of an attribute type, 0 for names and unknown types */
UInt32
ValueBytesOf( UInt32 type )
{GUCEF_TRACE;

    switch ( type )
    {
        case TypeVector4: return 16;
        case TypeVector3: return 12;
        case TypeVector2: return 8;
        case TypeFloat: return 4;
        case TypeInt32: return 4;
        case TypeBool: return 1;
        default: return 0;
    }
}

/** The name of an attribute type for the messages */
CORE::CString
TypeNameOf( UInt32 type )
{GUCEF_TRACE;

    static const char* const names[ 7 ] = { "vec4", "vec3", "vec2", "float", "int32", "bool", "name" };
    return type < 7 ? CORE::CString( names[ type ] ) : "type " + CORE::UInt32ToString( type );
}

/** The leading native bytes of every groom asset of the store */
const UInt8 NativePrefix[ 7 ] = { 0, 0, 0, 0, 0, 0, 1 };

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealGroomReader::CUnrealGroomReader( void )
    : m_name()
    , m_properties( "root" )
    , m_providerMissing( false )
    , m_vertexCount( 0 )
    , m_strandCount( 0 )
    , m_positions()
    , m_widths()
    , m_colours()
    , m_vertexCounts()
    , m_groupIds()
    , m_guides()
    , m_rootUVs()
    , m_groupNames()
    , m_basisTypes()
    , m_curveTypes()
    , m_ignored()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealGroomReader::Read( CUnrealPackage& package, UInt32 exportIndex, CIUnrealOodleProvider* provider, const ASSETCONVERTER::CConversionReport* cancellation, CORE::CString& error )
{GUCEF_TRACE;

    m_providerMissing = false;
    if ( exportIndex >= package.GetExports().size() )
    {
        error = "The export does not exist";
        return false;
    }
    m_name = package.GetExports()[ exportIndex ].objectName;
    CUnrealArchiveReader reader;
    m_properties = CORE::CDataNode( "root" );
    CUnrealPropertyReader properties( package );
    if ( !package.OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, m_properties, "GroomAsset" ) )
    {
        error = "The properties of the groom " + m_name + " cannot be read: " + reader.GetError();
        return false;
    }

    // the native data: the 7 bytes, then the editor bulk data record of the hair description
    UInt8 prefix[ 7 ];
    if ( !reader.Read( prefix, 7 ) )
    {
        error = "The groom " + m_name + " has no native data after its properties: it holds no editor data (a cooked package)";
        return false;
    }
    if ( 0 != memcmp( prefix, NativePrefix, 7 ) )
    {
        CORE::CString bytes;
        for ( UInt32 b=0; b<7; ++b )
            bytes += ( 0 == b ? "" : " " ) + CORE::UInt32ToString( prefix[ b ] );
        error = "The native data of the groom " + m_name + " starts with the bytes " + bytes + ", the layout of the store grooms (0 0 0 0 0 0 1) is the only one that is read";
        return false;
    }
    CUnrealEditorBulkData bulk;
    if ( !bulk.Read( reader, package.GetVersions() ) )
    {
        error = "The bulk data record of the hair description of " + m_name + " cannot be read: " + reader.GetError();
        return false;
    }
    CUnrealPayloadReference payload;
    bulk.ToReference( package.HasTrailer() ? &package.GetTrailer() : GUCEF_NULL, package.GetSource().GetSize(), payload );
    if ( CUnrealPayloadReference::KIND_NONE == payload.kind || CUnrealPayloadReference::KIND_EMPTY == payload.kind )
    {
        error = "The groom " + m_name + " holds no hair description in this package";
        return false;
    }
    CUnrealCompressedBuffer buffer( package, provider );
    buffer.SetCancellationSource( cancellation );
    CORE::CDynamicBuffer data;
    if ( !buffer.Open( payload ) || !buffer.ReadAll( data ) )
    {
        m_providerMissing = buffer.IsProviderMissing();
        error = "The hair description of " + m_name + " cannot be read: " + buffer.GetError();
        return false;
    }
    if ( !ReadHairDescription( data.GetConstBufferPtr(), data.GetDataSize(), error ) )
    {
        error = "The hair description of " + m_name + " cannot be read: " + error;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealGroomReader::TakeAttribute( const CORE::CString& set, UInt32 elementCount, SAttribute& attribute, CORE::CString& error )
{GUCEF_TRACE;

    struct SWanted
    {
        const char* set;
        const char* name;
        UInt32 type;
    };
    static const SWanted wanted[] =
    {
        { "vertex", "position", TypeVector3 },
        { "vertex", "groom_width", TypeFloat },
        { "vertex", "groom_color", TypeVector3 },
        { "strand", "vertexcount", TypeInt32 },
        { "strand", "groom_group_id", TypeInt32 },
        { "strand", "groom_group_name", TypeName },
        { "strand", "groom_guide", TypeInt32 },
        { "strand", "groom_root_uv", TypeVector2 },
        { "strand", "groom_basis_type", TypeName },
        { "strand", "groom_curve_type", TypeName }
    };
    Int32 match = -1;
    for ( UInt32 w=0; w<sizeof( wanted ) / sizeof( wanted[ 0 ] ); ++w )
        if ( set == wanted[ w ].set && attribute.name == wanted[ w ].name )
            match = (Int32) w;
    if ( match < 0 )
    {
        m_ignored.push_back( set + "/" + attribute.name );
        return true;
    }
    if ( attribute.type != wanted[ match ].type || 1 != attribute.valuesPerElement )
    {
        error = "The " + set + " attribute " + attribute.name + " is a " + TypeNameOf( attribute.type ) + " with " + CORE::UInt32ToString( attribute.valuesPerElement ) +
                " values per element, a " + TypeNameOf( wanted[ match ].type ) + " with 1 is read";
        return false;
    }
    if ( attribute.valueCount != elementCount )
    {
        error = "The " + set + " attribute " + attribute.name + " has " + CORE::UInt32ToString( attribute.valueCount ) + " values for " + CORE::UInt32ToString( elementCount ) + " elements";
        return false;
    }
    if ( TypeName == attribute.type )
    {
        if ( attribute.name == "groom_group_name" )
            m_groupNames = attribute.names;
        CORE::CString::StringSet* distinct = attribute.name == "groom_basis_type" ? &m_basisTypes : ( attribute.name == "groom_curve_type" ? &m_curveTypes : GUCEF_NULL );
        if ( GUCEF_NULL != distinct )
            for ( size_t n=0; n<attribute.names.size(); ++n )
                distinct->insert( attribute.names[ n ] );
        return true;
    }
    const size_t scalars = (size_t) attribute.valueCount * ( attribute.bytesPerValue / 4 );
    const Float32* floats = static_cast< const Float32* >( attribute.values.GetConstBufferPtr() );
    const Int32* ints = static_cast< const Int32* >( attribute.values.GetConstBufferPtr() );
    if ( attribute.name == "position" )
        m_positions.assign( floats, floats + scalars );
    else if ( attribute.name == "groom_width" )
        m_widths.assign( floats, floats + scalars );
    else if ( attribute.name == "groom_color" )
        m_colours.assign( floats, floats + scalars );
    else if ( attribute.name == "groom_root_uv" )
        m_rootUVs.assign( floats, floats + scalars );
    else if ( attribute.name == "vertexcount" )
        m_vertexCounts.assign( ints, ints + scalars );
    else if ( attribute.name == "groom_group_id" )
        m_groupIds.assign( ints, ints + scalars );
    else if ( attribute.name == "groom_guide" )
        m_guides.assign( ints, ints + scalars );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealGroomReader::ReadHairDescription( const void* bytes, UInt64 size, CORE::CString& error )
{GUCEF_TRACE;

    m_positions.clear();
    m_widths.clear();
    m_colours.clear();
    m_vertexCounts.clear();
    m_groupIds.clear();
    m_guides.clear();
    m_rootUVs.clear();
    m_groupNames.clear();
    m_basisTypes.clear();
    m_curveTypes.clear();
    m_ignored.clear();
    if ( size > 0xFFFFFFFFull )
    {
        error = "The payload of " + CORE::UInt64ToString( size ) + " bytes is larger than 4 GiB";
        return false;
    }
    CORE::CDynamicBuffer linked;
    linked.LinkTo( bytes, (UInt32) size );
    CORE::IOAccessPtr access( GUCEF_NEW CORE::CDynamicBufferAccess( &linked, false ) );
    CUnrealArchiveReader reader;
    if ( !reader.Open( access, 0, size ) )
    {
        error = "The payload cannot be opened";
        return false;
    }
    const Int32 vertexCount = reader.ReadInt32();
    const Int32 strandCount = reader.ReadInt32();
    if ( reader.HasError() || vertexCount < 0 || strandCount < 0 || !reader.CheckCount( (UInt64) vertexCount, 0, "vertices" ) )
    {
        error = "The vertex and strand counts are damaged";
        return false;
    }
    m_vertexCount = (UInt32) vertexCount;
    m_strandCount = (UInt32) strandCount;
    static const char* const sets[ 3 ] = { "vertex", "strand", "groom" };
    for ( UInt32 s=0; s<3; ++s )
    {
        const Int32 elementCount = reader.ReadInt32();
        const Int32 attributeCount = reader.ReadInt32();
        if ( reader.HasError() || elementCount < 0 || attributeCount < 0 || !reader.CheckCount( (UInt64) attributeCount, 24, "attributes" ) )
        {
            error = "The header of the " + CORE::CString( sets[ s ] ) + " attributes is damaged at byte " + CORE::UInt64ToString( reader.GetPosition() );
            return false;
        }
        if ( ( 0 == s && (UInt32) elementCount != m_vertexCount ) || ( 1 == s && (UInt32) elementCount != m_strandCount ) )
        {
            error = "The " + CORE::CString( sets[ s ] ) + " attributes have " + CORE::Int32ToString( elementCount ) + " elements, the description declares " +
                    CORE::UInt32ToString( 0 == s ? m_vertexCount : m_strandCount );
            return false;
        }
        for ( Int32 a=0; a<attributeCount; ++a )
        {
            SAttribute attribute;
            if ( !reader.ReadString( attribute.name ) )
            {
                error = "The name of " + CORE::CString( sets[ s ] ) + " attribute " + CORE::Int32ToString( a ) + " is damaged: " + reader.GetError();
                return false;
            }
            attribute.type = reader.ReadUInt32();
            attribute.valuesPerElement = reader.ReadUInt32();
            const UInt32 declaredElements = reader.ReadUInt32();
            const UInt32 blockCount = reader.ReadUInt32();
            if ( reader.HasError() || 1 != blockCount || declaredElements != (UInt32) elementCount )
            {
                error = "The " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " has " + CORE::UInt32ToString( blockCount ) + " blocks and " + CORE::UInt32ToString( declaredElements ) +
                        " elements: one block of " + CORE::Int32ToString( elementCount ) + " elements is the layout that is read";
                return false;
            }
            const UInt32 blockValuesPerElement = reader.ReadUInt32();
            if ( blockValuesPerElement != attribute.valuesPerElement )
            {
                error = "The " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " declares " + CORE::UInt32ToString( attribute.valuesPerElement ) + " and " +
                        CORE::UInt32ToString( blockValuesPerElement ) + " values per element";
                return false;
            }
            if ( TypeName == attribute.type )
            {
                attribute.bytesPerValue = 0;
                attribute.valueCount = reader.ReadUInt32();
                if ( reader.HasError() || !reader.CheckCount( attribute.valueCount, 4, "names" ) )
                {
                    error = "The values of the " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " are damaged";
                    return false;
                }
                attribute.names.resize( attribute.valueCount );
                for ( UInt32 v=0; v<attribute.valueCount; ++v )
                {
                    if ( !reader.ReadString( attribute.names[ v ] ) )
                    {
                        error = "Value " + CORE::UInt32ToString( v ) + " of the " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " is damaged: " + reader.GetError();
                        return false;
                    }
                }
                CORE::CString defaultValue;
                if ( !reader.ReadString( defaultValue ) )
                {
                    error = "The default value of the " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " is damaged";
                    return false;
                }
            }
            else
            {
                const UInt32 expected = ValueBytesOf( attribute.type );
                attribute.bytesPerValue = reader.ReadUInt32();
                attribute.valueCount = reader.ReadUInt32();
                if ( reader.HasError() || 0 == expected || attribute.bytesPerValue != expected )
                {
                    error = "The " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " is a " + TypeNameOf( attribute.type ) + " of " + CORE::UInt32ToString( attribute.bytesPerValue ) +
                            " bytes per value, a layout that is not known";
                    return false;
                }
                const UInt64 dataBytes = (UInt64) attribute.valueCount * attribute.bytesPerValue;
                if ( !reader.CheckCount( dataBytes, 1, "attribute values" ) )
                {
                    error = "The " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " declares " + CORE::UInt32ToString( attribute.valueCount ) + " values, more than the payload holds";
                    return false;
                }
                attribute.values.SetDataSize( (UInt32) dataBytes );
                if ( dataBytes > 0 && !reader.Read( attribute.values.GetBufferPtr(), dataBytes ) )
                {
                    error = "The values of the " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " are cut off";
                    return false;
                }
                // the default value (a bool as 32 bits)
                if ( !reader.Skip( TypeBool == attribute.type ? 4 : expected ) )
                {
                    error = "The default value of the " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " is cut off";
                    return false;
                }
            }
            reader.ReadUInt32();    // the flags
            if ( reader.HasError() )
            {
                error = "The " + CORE::CString( sets[ s ] ) + " attribute " + attribute.name + " is cut off";
                return false;
            }
            if ( !TakeAttribute( sets[ s ], (UInt32) elementCount, attribute, error ) )
                return false;
        }
    }
    if ( 0 != reader.GetRemaining() )
    {
        error = CORE::UInt64ToString( reader.GetRemaining() ) + " bytes follow the attributes";
        return false;
    }
    if ( m_positions.size() != (size_t) m_vertexCount * 3 || m_vertexCounts.size() != m_strandCount )
    {
        error = "The description has no vertex positions or no vertex count per strand";
        return false;
    }
    UInt64 total = 0;
    for ( size_t s=0; s<m_vertexCounts.size(); ++s )
    {
        if ( m_vertexCounts[ s ] < 0 )
        {
            error = "Strand " + CORE::UInt64ToString( s ) + " has a negative vertex count";
            return false;
        }
        total += (UInt64) m_vertexCounts[ s ];
    }
    if ( total != m_vertexCount )
    {
        error = "The strands have " + CORE::UInt64ToString( total ) + " vertices, the description " + CORE::UInt32ToString( m_vertexCount );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealGroomReader::IsProviderMissing( void ) const
{GUCEF_TRACE;

    return m_providerMissing;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealGroomReader::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CUnrealGroomReader::GetProperties( void ) const
{GUCEF_TRACE;

    return m_properties;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealGroomReader::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealGroomReader::GetStrandCount( void ) const
{GUCEF_TRACE;

    return m_strandCount;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomReader::TFloatVector&
CUnrealGroomReader::GetPositions( void ) const
{GUCEF_TRACE;

    return m_positions;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomReader::TFloatVector&
CUnrealGroomReader::GetWidths( void ) const
{GUCEF_TRACE;

    return m_widths;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomReader::TFloatVector&
CUnrealGroomReader::GetColours( void ) const
{GUCEF_TRACE;

    return m_colours;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomReader::TInt32Vector&
CUnrealGroomReader::GetStrandVertexCounts( void ) const
{GUCEF_TRACE;

    return m_vertexCounts;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomReader::TInt32Vector&
CUnrealGroomReader::GetStrandGroupIds( void ) const
{GUCEF_TRACE;

    return m_groupIds;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomReader::TInt32Vector&
CUnrealGroomReader::GetStrandGuides( void ) const
{GUCEF_TRACE;

    return m_guides;
}

/*-------------------------------------------------------------------------*/

const CUnrealGroomReader::TFloatVector&
CUnrealGroomReader::GetRootUVs( void ) const
{GUCEF_TRACE;

    return m_rootUVs;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealGroomReader::GetStrandGroupNames( void ) const
{GUCEF_TRACE;

    return m_groupNames;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnrealGroomReader::GetBasisTypes( void ) const
{GUCEF_TRACE;

    return m_basisTypes;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnrealGroomReader::GetCurveTypes( void ) const
{GUCEF_TRACE;

    return m_curveTypes;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealGroomReader::GetIgnoredAttributes( void ) const
{GUCEF_TRACE;

    return m_ignored;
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
