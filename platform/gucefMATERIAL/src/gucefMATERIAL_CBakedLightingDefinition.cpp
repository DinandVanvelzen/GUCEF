/*
 *  gucefMATERIAL: The baked lighting of a scene: lightmap pages, the placed meshes that sample them, reflection probes,
 *  light probe fields and the bake modes of lights, the data of a ".gupbake.<codec>" file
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefMATERIAL_CBakedLightingDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CBakedLightingDefinition::FormatName = "gupbake";
const UInt32 CBakedLightingDefinition::FormatVersion;
const char* const CBakedLightingDefinition::FileExtension = "gupbake";
const char* const CBakedLightingDefinition::DefaultCodec = "json";

namespace {

const char* const g_encodingNames[ CBakedLightingDefinition::LIGHTMAPENCODING_COUNT ] =
    { "unreal_hq", "unreal_lq", "linear", "linear_directional", "shadow_distance_field", "shadowmask" };
const char* const g_shapeNames[ CBakedLightingDefinition::REFLECTIONSHAPE_COUNT ] = { "sphere", "box" };
const char* const g_mipNames[ CBakedLightingDefinition::MIPCONVENTION_COUNT ] = { "unreal", "unity", "filament" };
const char* const g_bakeModeNames[ CBakedLightingDefinition::BAKEMODE_COUNT ] = { "realtime", "mixed", "baked" };
const char* const g_kindNames[ CBakedLightingDefinition::PROBEFIELDKIND_COUNT ] = { "tetrahedra", "bricks", "samples", "grid" };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
IsFinite( Float32 value )
{
    return value == value && value - value == 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
AreFinite( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( !IsFinite( values[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
FindName( const char* const* names, UInt32 count, const CORE::CString& text, UInt32& index )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( text.Equals( names[ i ], false ) )
        {
            index = i;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString();
}

/*-------------------------------------------------------------------------*/

bool
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( GUCEF_NULL == array->AddValueAsChild( CORE::CVariant( values[ i ] ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads 'count' values of an array node; false when the node is there with another number of values, values not there keep what they hold */
bool
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL == array )
        return true;
    UInt32 index = 0;
    for ( const CORE::CDataNode* child = array->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext(), ++index )
    {
        if ( index >= count )
            return false;
        values[ index ] = child->GetValue().AsFloat32( values[ index ] );
    }
    return index == count;
}

/*-------------------------------------------------------------------------*/

bool
WriteStrings( CORE::CDataNode& node, const char* name, const CORE::CString* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( GUCEF_NULL == array->AddValueAsChild( CORE::CVariant( values[ i ] ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadStrings( const CORE::CDataNode& node, const char* name, CORE::CString* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL == array )
        return true;
    UInt32 index = 0;
    for ( const CORE::CDataNode* child = array->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext(), ++index )
    {
        if ( index >= count )
            return false;
        values[ index ] = child->GetValue().AsString();
    }
    return index == count;
}

/*-------------------------------------------------------------------------*/

/** An enumeration by name; false for a name that is none of 'names' */
template< typename TEnum >
bool
ReadEnum( const CORE::CDataNode& node, const char* name, const char* const* names, UInt32 count, TEnum& value )
{GUCEF_TRACE;

    const CORE::CString text = ReadString( node, name );
    if ( text.IsNULLOrEmpty() )
        return true;
    UInt32 index = 0;
    if ( !FindName( names, count, text, index ) )
        return false;
    value = (TEnum) index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsOrthonormal( const Float32 m[ 9 ] )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
        for ( UInt32 b=0; b<3; ++b )
        {
            const Float32 dot = m[ a * 3 ] * m[ b * 3 ] + m[ a * 3 + 1 ] * m[ b * 3 + 1 ] + m[ a * 3 + 2 ] * m[ b * 3 + 2 ];
            if ( fabsf( dot - ( a == b ? 1.0f : 0.0f ) ) > 1e-3f )
                return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsPageIndex( Int32 index, size_t pageCount )
{
    return index >= -1 && index < (Int32) pageCount;
}

}  /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakedLightingDefinition::CPage::CPage( void )
    : encoding( LIGHTMAPENCODING_LINEAR )
    , texture()
    , direction()
    , directionScale( 1.0f )
    , skyOcclusion()
    , aoMask()
    , width( 0 )
    , height( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition::CBinding::CBinding( void )
    : node()
    , batch()
    , lod( 0 )
    , uvSet( 1 )
    , page( -1 )
    , shadowPage( -1 )
    , instanceBiasesOffset( 0 )
    , instanceBiasesLength( 0 )
    , usesProbes( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
    {
        scaleBias[ i ] = i < 2 ? 1.0f : 0.0f;
        shadowScaleBias[ i ] = i < 2 ? 1.0f : 0.0f;
        invPenumbra[ i ] = 1.0f;
        for ( UInt32 j=0; j<4; ++j )
        {
            coefficientScale[ i ][ j ] = 1.0f;
            coefficientAdd[ i ][ j ] = 0.0f;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::CBinding::HasIdentityCoefficients( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        for ( UInt32 j=0; j<4; ++j )
            if ( 1.0f != coefficientScale[ i ][ j ] || 0.0f != coefficientAdd[ i ][ j ] )
                return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition::CReflectionProbe::CReflectionProbe( void )
    : node()
    , shape( REFLECTIONSHAPE_SPHERE )
    , radius( 1.0f )
    , blend( 0.0f )
    , boxProjection( false )
    , intensity( 1.0f )
    , averageBrightness( 1.0f )
    , priority( 0 )
    , cube()
    , mips( MIPCONVENTION_FILAMENT )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        box[ i ] = 1.0f;
        offset[ i ] = 0.0f;
        captureOffset[ i ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition::CProbeField::CProbeField( void )
    : kind( PROBEFIELDKIND_TETRAHEDRA )
    , offset( 0 )
    , length( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition::CLight::CLight( void )
    : node()
    , bakeMode( BAKEMODE_REALTIME )
    , shadowChannel( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition::CBakedLightingDefinition( void )
    : CORE::CIDataNodeSerializable()
    , source()
    , sourceAxes( "scene" )
    , probesFile()
    , pages()
    , bindings()
    , reflectionProbes()
    , probeFields()
    , lights()
    , reflectionIntensity( 1.0f )
    , directionalSpecular( 1.0f )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<9; ++i )
        sourceBasis[ i ] = 0 == i % 4 ? 1.0f : 0.0f;
}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition::CBakedLightingDefinition( const CBakedLightingDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , source( src.source )
    , sourceAxes( src.sourceAxes )
    , probesFile( src.probesFile )
    , pages( src.pages )
    , bindings( src.bindings )
    , reflectionProbes( src.reflectionProbes )
    , probeFields( src.probeFields )
    , lights( src.lights )
    , reflectionIntensity( src.reflectionIntensity )
    , directionalSpecular( src.directionalSpecular )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<9; ++i )
        sourceBasis[ i ] = src.sourceBasis[ i ];
}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition::~CBakedLightingDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBakedLightingDefinition&
CBakedLightingDefinition::operator=( const CBakedLightingDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        source = src.source;
        sourceAxes = src.sourceAxes;
        for ( UInt32 i=0; i<9; ++i )
            sourceBasis[ i ] = src.sourceBasis[ i ];
        probesFile = src.probesFile;
        pages = src.pages;
        bindings = src.bindings;
        reflectionProbes = src.reflectionProbes;
        probeFields = src.probeFields;
        lights = src.lights;
        reflectionIntensity = src.reflectionIntensity;
        directionalSpecular = src.directionalSpecular;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::IsEmpty( void ) const
{GUCEF_TRACE;

    return pages.empty() && bindings.empty() && reflectionProbes.empty() && probeFields.empty();
}

/*-------------------------------------------------------------------------*/

const CBakedLightingDefinition::CLight*
CBakedLightingDefinition::FindLight( const CORE::CString& node ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<lights.size(); ++i )
        if ( lights[ i ].node == node )
            return &lights[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !AreFinite( sourceBasis, 9 ) || !IsOrthonormal( sourceBasis ) )
    {
        problem = "the source basis is not orthonormal";
        return false;
    }
    if ( !IsFinite( reflectionIntensity ) || reflectionIntensity < 0.0f )
    {
        problem = "the reflection intensity is negative or not finite";
        return false;
    }
    if ( !IsFinite( directionalSpecular ) || directionalSpecular < 0.0f )
    {
        problem = "the factor of the directional specular light is negative or not finite";
        return false;
    }
    for ( size_t p=0; p<pages.size(); ++p )
    {
        const CPage& page = pages[ p ];
        if ( page.texture.IsNULLOrEmpty() || 0 == page.width || 0 == page.height )
        {
            problem = "page " + CORE::ToString( (UInt32) p ) + " has no texture or no size";
            return false;
        }
        if ( !IsFinite( page.directionScale ) || page.directionScale < 0.0f )
        {
            problem = "page " + CORE::ToString( (UInt32) p ) + " has a direction scale that is negative or not finite";
            return false;
        }
    }
    for ( size_t b=0; b<bindings.size(); ++b )
    {
        const CBinding& binding = bindings[ b ];
        const CORE::CString name = "binding " + CORE::ToString( (UInt32) b );
        if ( binding.node.IsNULLOrEmpty() == binding.batch.IsNULLOrEmpty() )
        {
            problem = name + " names not exactly one of a node and an instance batch";
            return false;
        }
        if ( !IsPageIndex( binding.page, pages.size() ) || !IsPageIndex( binding.shadowPage, pages.size() ) )
        {
            problem = name + " has a page index outside the pages";
            return false;
        }
        if ( !AreFinite( binding.scaleBias, 4 ) || !AreFinite( binding.shadowScaleBias, 4 ) || !AreFinite( binding.invPenumbra, 4 ) ||
             !AreFinite( &binding.coefficientScale[ 0 ][ 0 ], 16 ) || !AreFinite( &binding.coefficientAdd[ 0 ][ 0 ], 16 ) )
        {
            problem = name + " holds a number that is not finite";
            return false;
        }
        if ( 0 != binding.instanceBiasesLength % 16 || ( 0 != binding.instanceBiasesLength && binding.batch.IsNULLOrEmpty() ) )
        {
            problem = name + " has instance biases that are no multiple of 4 floats or belong to no batch";
            return false;
        }
    }
    for ( size_t r=0; r<reflectionProbes.size(); ++r )
    {
        const CReflectionProbe& probe = reflectionProbes[ r ];
        const CORE::CString name = "reflection probe " + CORE::ToString( (UInt32) r );
        if ( probe.node.IsNULLOrEmpty() || probe.cube.IsNULLOrEmpty() )
        {
            problem = name + " has no node or no cube";
            return false;
        }
        if ( !IsFinite( probe.radius ) || !AreFinite( probe.box, 3 ) || !AreFinite( probe.offset, 3 ) || !IsFinite( probe.blend ) ||
             !AreFinite( probe.captureOffset, 3 ) || !IsFinite( probe.intensity ) || !IsFinite( probe.averageBrightness ) )
        {
            problem = name + " holds a number that is not finite";
            return false;
        }
        if ( ( REFLECTIONSHAPE_SPHERE == probe.shape && probe.radius <= 0.0f ) ||
             ( REFLECTIONSHAPE_BOX == probe.shape && ( probe.box[ 0 ] <= 0.0f || probe.box[ 1 ] <= 0.0f || probe.box[ 2 ] <= 0.0f ) ) ||
             probe.blend < 0.0f || probe.intensity < 0.0f )
        {
            problem = name + " has a size, blend distance or intensity that is not positive";
            return false;
        }
    }
    for ( size_t f=0; f<probeFields.size(); ++f )
        if ( 0 == probeFields[ f ].length || probesFile.IsNULLOrEmpty() )
        {
            problem = "probe field " + CORE::ToString( (UInt32) f ) + " has no block or there is no probes file";
            return false;
        }
    for ( size_t l=0; l<lights.size(); ++l )
        if ( lights[ l ].node.IsNULLOrEmpty() || lights[ l ].shadowChannel < -1 || lights[ l ].shadowChannel > 3 )
        {
            problem = "light " + CORE::ToString( (UInt32) l ) + " has no node or a shadow channel outside -1 ... 3";
            return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::Serialize( CORE::CDataNode& domRootNode                          ,
                                     const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BakedLightingDefinition: Cannot write an invalid definition: " << problem );
        return false;
    }
    bool ok = domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) &&
              domRootNode.SetAttribute( "version", FormatVersion ) &&
              domRootNode.SetAttribute( "source", source ) &&
              domRootNode.SetAttribute( "sourceAxes", sourceAxes ) &&
              WriteFloats( domRootNode, "sourceBasis", sourceBasis, 9 ) &&
              domRootNode.SetAttribute( "probesFile", probesFile ) &&
              domRootNode.SetAttribute( "reflectionIntensity", reflectionIntensity ) &&
              ( 1.0f == directionalSpecular || domRootNode.SetAttribute( "directionalSpecular", directionalSpecular ) );

    CORE::CDataNode* list = domRootNode.AddChild( "pages", GUCEF_DATATYPE_ARRAY );
    ok = ok && GUCEF_NULL != list;
    for ( size_t p=0; ok && p<pages.size(); ++p )
    {
        const CPage& page = pages[ p ];
        CORE::CDataNode* node = list->AddChild( "page", GUCEF_DATATYPE_OBJECT );
        ok = GUCEF_NULL != node &&
             node->SetAttribute( "encoding", CORE::CString( g_encodingNames[ page.encoding ] ) ) &&
             node->SetAttribute( "texture", page.texture ) &&
             node->SetAttribute( "width", page.width ) &&
             node->SetAttribute( "height", page.height );
        ok = ok && ( page.direction.IsNULLOrEmpty() || node->SetAttribute( "direction", page.direction ) );
        ok = ok && ( 1.0f == page.directionScale || node->SetAttribute( "directionScale", page.directionScale ) );
        ok = ok && ( page.skyOcclusion.IsNULLOrEmpty() || node->SetAttribute( "skyOcclusion", page.skyOcclusion ) );
        ok = ok && ( page.aoMask.IsNULLOrEmpty() || node->SetAttribute( "aoMask", page.aoMask ) );
    }

    list = ok ? domRootNode.AddChild( "bindings", GUCEF_DATATYPE_ARRAY ) : GUCEF_NULL;
    ok = ok && GUCEF_NULL != list;
    for ( size_t b=0; ok && b<bindings.size(); ++b )
    {
        const CBinding& binding = bindings[ b ];
        CORE::CDataNode* node = list->AddChild( "binding", GUCEF_DATATYPE_OBJECT );
        ok = GUCEF_NULL != node;
        ok = ok && ( binding.node.IsNULLOrEmpty() || node->SetAttribute( "node", binding.node ) );
        ok = ok && ( binding.batch.IsNULLOrEmpty() || node->SetAttribute( "batch", binding.batch ) );
        ok = ok && node->SetAttribute( "lod", binding.lod ) && node->SetAttribute( "uvSet", binding.uvSet ) &&
             node->SetAttribute( "page", binding.page ) && WriteFloats( *node, "scaleBias", binding.scaleBias, 4 );
        if ( ok && !binding.HasIdentityCoefficients() )
        {
            Float32 coefficients[ 32 ];
            for ( UInt32 i=0; i<16; ++i )
            {
                coefficients[ i ] = binding.coefficientScale[ i / 4 ][ i % 4 ];
                coefficients[ 16 + i ] = binding.coefficientAdd[ i / 4 ][ i % 4 ];
            }
            ok = WriteFloats( *node, "coefficients", coefficients, 32 );
        }
        ok = ok && node->SetAttribute( "shadowPage", binding.shadowPage );
        if ( ok && binding.shadowPage >= 0 )
            ok = WriteFloats( *node, "shadowScaleBias", binding.shadowScaleBias, 4 ) &&
                 WriteStrings( *node, "channelLights", binding.channelLights, 4 ) &&
                 WriteFloats( *node, "invPenumbra", binding.invPenumbra, 4 );
        if ( ok && 0 != binding.instanceBiasesLength )
            ok = node->SetAttribute( "instanceBiasesOffset", binding.instanceBiasesOffset ) &&
                 node->SetAttribute( "instanceBiasesLength", binding.instanceBiasesLength );
        ok = ok && node->SetAttribute( "usesProbes", binding.usesProbes );
    }

    list = ok ? domRootNode.AddChild( "reflectionProbes", GUCEF_DATATYPE_ARRAY ) : GUCEF_NULL;
    ok = ok && GUCEF_NULL != list;
    for ( size_t r=0; ok && r<reflectionProbes.size(); ++r )
    {
        const CReflectionProbe& probe = reflectionProbes[ r ];
        CORE::CDataNode* node = list->AddChild( "reflectionProbe", GUCEF_DATATYPE_OBJECT );
        ok = GUCEF_NULL != node &&
             node->SetAttribute( "node", probe.node ) &&
             node->SetAttribute( "shape", CORE::CString( g_shapeNames[ probe.shape ] ) ) &&
             node->SetAttribute( "radius", probe.radius ) &&
             WriteFloats( *node, "box", probe.box, 3 ) &&
             WriteFloats( *node, "offset", probe.offset, 3 ) &&
             node->SetAttribute( "blend", probe.blend ) &&
             node->SetAttribute( "boxProjection", probe.boxProjection ) &&
             WriteFloats( *node, "captureOffset", probe.captureOffset, 3 ) &&
             node->SetAttribute( "intensity", probe.intensity ) &&
             node->SetAttribute( "averageBrightness", probe.averageBrightness ) &&
             node->SetAttribute( "priority", probe.priority ) &&
             node->SetAttribute( "cube", probe.cube ) &&
             node->SetAttribute( "mips", CORE::CString( g_mipNames[ probe.mips ] ) );
    }

    list = ok ? domRootNode.AddChild( "probeFields", GUCEF_DATATYPE_ARRAY ) : GUCEF_NULL;
    ok = ok && GUCEF_NULL != list;
    for ( size_t f=0; ok && f<probeFields.size(); ++f )
    {
        CORE::CDataNode* node = list->AddChild( "probeField", GUCEF_DATATYPE_OBJECT );
        ok = GUCEF_NULL != node &&
             node->SetAttribute( "kind", CORE::CString( g_kindNames[ probeFields[ f ].kind ] ) ) &&
             node->SetAttribute( "offset", probeFields[ f ].offset ) &&
             node->SetAttribute( "length", probeFields[ f ].length );
    }

    list = ok ? domRootNode.AddChild( "lights", GUCEF_DATATYPE_ARRAY ) : GUCEF_NULL;
    ok = ok && GUCEF_NULL != list;
    for ( size_t l=0; ok && l<lights.size(); ++l )
    {
        CORE::CDataNode* node = list->AddChild( "light", GUCEF_DATATYPE_OBJECT );
        ok = GUCEF_NULL != node &&
             node->SetAttribute( "node", lights[ l ].node ) &&
             node->SetAttribute( "bakeMode", CORE::CString( g_bakeModeNames[ lights[ l ].bakeMode ] ) ) &&
             node->SetAttribute( "shadowChannel", lights[ l ].shadowChannel );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::Deserialize( const CORE::CDataNode& domRootNode                    ,
                                       const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    const CORE::CString format = ReadString( domRootNode, "format" );
    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 );
    if ( format != CORE::CString( FormatName ) || version < 1 || version > FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BakedLightingDefinition: Not a document of format \"" << FormatName << "\" up to version "
                                                << FormatVersion << ": format \"" << format << "\" version " << version );
        return false;
    }

    CBakedLightingDefinition parsed;
    CORE::CString problem;
    parsed.source = ReadString( domRootNode, "source" );
    parsed.sourceAxes = ReadString( domRootNode, "sourceAxes" );
    if ( parsed.sourceAxes.IsNULLOrEmpty() )
        parsed.sourceAxes = "scene";
    bool ok = ReadFloats( domRootNode, "sourceBasis", parsed.sourceBasis, 9 );
    parsed.probesFile = ReadString( domRootNode, "probesFile" );
    parsed.reflectionIntensity = domRootNode.GetAttributeValueOrChildValueByName( "reflectionIntensity" ).AsFloat32( 1.0f );
    parsed.directionalSpecular = domRootNode.GetAttributeValueOrChildValueByName( "directionalSpecular" ).AsFloat32( 1.0f );

    const CORE::CDataNode* list = domRootNode.FindChild( "pages" );
    if ( ok && GUCEF_NULL != list )
        for ( const CORE::CDataNode* node = list->GetFirstChild(); ok && GUCEF_NULL != node; node = node->GetNext() )
        {
            CPage page;
            ok = ReadEnum( *node, "encoding", g_encodingNames, LIGHTMAPENCODING_COUNT, page.encoding );
            page.texture = ReadString( *node, "texture" );
            page.direction = ReadString( *node, "direction" );
            page.directionScale = node->GetAttributeValueOrChildValueByName( "directionScale" ).AsFloat32( 1.0f );
            page.skyOcclusion = ReadString( *node, "skyOcclusion" );
            page.aoMask = ReadString( *node, "aoMask" );
            page.width = node->GetAttributeValueOrChildValueByName( "width" ).AsUInt32( 0 );
            page.height = node->GetAttributeValueOrChildValueByName( "height" ).AsUInt32( 0 );
            parsed.pages.push_back( page );
            if ( !ok )
                problem = "a page has an unknown encoding";
        }

    list = domRootNode.FindChild( "bindings" );
    if ( ok && GUCEF_NULL != list )
        for ( const CORE::CDataNode* node = list->GetFirstChild(); ok && GUCEF_NULL != node; node = node->GetNext() )
        {
            CBinding binding;
            binding.node = ReadString( *node, "node" );
            binding.batch = ReadString( *node, "batch" );
            binding.lod = node->GetAttributeValueOrChildValueByName( "lod" ).AsUInt32( 0 );
            binding.uvSet = node->GetAttributeValueOrChildValueByName( "uvSet" ).AsUInt32( 1 );
            binding.page = node->GetAttributeValueOrChildValueByName( "page" ).AsInt32( -1 );
            Float32 coefficients[ 32 ];
            for ( UInt32 i=0; i<16; ++i )
            {
                coefficients[ i ] = 1.0f;
                coefficients[ 16 + i ] = 0.0f;
            }
            ok = ReadFloats( *node, "scaleBias", binding.scaleBias, 4 ) &&
                 ReadFloats( *node, "coefficients", coefficients, 32 ) &&
                 ReadFloats( *node, "shadowScaleBias", binding.shadowScaleBias, 4 ) &&
                 ReadStrings( *node, "channelLights", binding.channelLights, 4 ) &&
                 ReadFloats( *node, "invPenumbra", binding.invPenumbra, 4 );
            for ( UInt32 i=0; i<16; ++i )
            {
                binding.coefficientScale[ i / 4 ][ i % 4 ] = coefficients[ i ];
                binding.coefficientAdd[ i / 4 ][ i % 4 ] = coefficients[ 16 + i ];
            }
            binding.shadowPage = node->GetAttributeValueOrChildValueByName( "shadowPage" ).AsInt32( -1 );
            binding.instanceBiasesOffset = node->GetAttributeValueOrChildValueByName( "instanceBiasesOffset" ).AsUInt32( 0 );
            binding.instanceBiasesLength = node->GetAttributeValueOrChildValueByName( "instanceBiasesLength" ).AsUInt32( 0 );
            binding.usesProbes = node->GetAttributeValueOrChildValueByName( "usesProbes" ).AsBool( false );
            parsed.bindings.push_back( binding );
            if ( !ok )
                problem = "a binding has an array of the wrong size";
        }

    list = domRootNode.FindChild( "reflectionProbes" );
    if ( ok && GUCEF_NULL != list )
        for ( const CORE::CDataNode* node = list->GetFirstChild(); ok && GUCEF_NULL != node; node = node->GetNext() )
        {
            CReflectionProbe probe;
            probe.node = ReadString( *node, "node" );
            probe.radius = node->GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( probe.radius );
            probe.blend = node->GetAttributeValueOrChildValueByName( "blend" ).AsFloat32( 0.0f );
            probe.boxProjection = node->GetAttributeValueOrChildValueByName( "boxProjection" ).AsBool( false );
            probe.intensity = node->GetAttributeValueOrChildValueByName( "intensity" ).AsFloat32( 1.0f );
            probe.averageBrightness = node->GetAttributeValueOrChildValueByName( "averageBrightness" ).AsFloat32( 1.0f );
            probe.priority = node->GetAttributeValueOrChildValueByName( "priority" ).AsInt32( 0 );
            probe.cube = ReadString( *node, "cube" );
            ok = ReadEnum( *node, "shape", g_shapeNames, REFLECTIONSHAPE_COUNT, probe.shape ) &&
                 ReadEnum( *node, "mips", g_mipNames, MIPCONVENTION_COUNT, probe.mips ) &&
                 ReadFloats( *node, "box", probe.box, 3 ) &&
                 ReadFloats( *node, "offset", probe.offset, 3 ) &&
                 ReadFloats( *node, "captureOffset", probe.captureOffset, 3 );
            parsed.reflectionProbes.push_back( probe );
            if ( !ok )
                problem = "a reflection probe has an unknown shape or mip convention or an array of the wrong size";
        }

    list = domRootNode.FindChild( "probeFields" );
    if ( ok && GUCEF_NULL != list )
        for ( const CORE::CDataNode* node = list->GetFirstChild(); ok && GUCEF_NULL != node; node = node->GetNext() )
        {
            CProbeField field;
            ok = ReadEnum( *node, "kind", g_kindNames, PROBEFIELDKIND_COUNT, field.kind );
            field.offset = node->GetAttributeValueOrChildValueByName( "offset" ).AsUInt32( 0 );
            field.length = node->GetAttributeValueOrChildValueByName( "length" ).AsUInt32( 0 );
            parsed.probeFields.push_back( field );
            if ( !ok )
                problem = "a probe field has an unknown kind";
        }

    list = domRootNode.FindChild( "lights" );
    if ( ok && GUCEF_NULL != list )
        for ( const CORE::CDataNode* node = list->GetFirstChild(); ok && GUCEF_NULL != node; node = node->GetNext() )
        {
            CLight light;
            light.node = ReadString( *node, "node" );
            ok = ReadEnum( *node, "bakeMode", g_bakeModeNames, BAKEMODE_COUNT, light.bakeMode );
            light.shadowChannel = node->GetAttributeValueOrChildValueByName( "shadowChannel" ).AsInt32( -1 );
            parsed.lights.push_back( light );
            if ( !ok )
                problem = "a light has an unknown bake mode";
        }

    if ( ok && !parsed.Validate( problem ) )
        ok = false;
    if ( !ok )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BakedLightingDefinition: The document is no valid baked lighting definition: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CBakedLightingDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CBakedLightingDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBakedLightingDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MATERIAL::CBakedLightingDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CBakedLightingDefinition::EncodingToString( ELightmapEncoding encoding )
{GUCEF_TRACE;

    return encoding < LIGHTMAPENCODING_COUNT ? g_encodingNames[ encoding ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::StringToEncoding( const CORE::CString& text, ELightmapEncoding& encoding )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( g_encodingNames, LIGHTMAPENCODING_COUNT, text, index ) )
        return false;
    encoding = (ELightmapEncoding) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CBakedLightingDefinition::ShapeToString( EReflectionShape shape )
{GUCEF_TRACE;

    return shape < REFLECTIONSHAPE_COUNT ? g_shapeNames[ shape ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::StringToShape( const CORE::CString& text, EReflectionShape& shape )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( g_shapeNames, REFLECTIONSHAPE_COUNT, text, index ) )
        return false;
    shape = (EReflectionShape) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CBakedLightingDefinition::MipConventionToString( EMipConvention mips )
{GUCEF_TRACE;

    return mips < MIPCONVENTION_COUNT ? g_mipNames[ mips ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::StringToMipConvention( const CORE::CString& text, EMipConvention& mips )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( g_mipNames, MIPCONVENTION_COUNT, text, index ) )
        return false;
    mips = (EMipConvention) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CBakedLightingDefinition::BakeModeToString( EBakeMode mode )
{GUCEF_TRACE;

    return mode < BAKEMODE_COUNT ? g_bakeModeNames[ mode ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::StringToBakeMode( const CORE::CString& text, EBakeMode& mode )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( g_bakeModeNames, BAKEMODE_COUNT, text, index ) )
        return false;
    mode = (EBakeMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

const char*
CBakedLightingDefinition::ProbeFieldKindToString( EProbeFieldKind kind )
{GUCEF_TRACE;

    return kind < PROBEFIELDKIND_COUNT ? g_kindNames[ kind ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::StringToProbeFieldKind( const CORE::CString& text, EProbeFieldKind& kind )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindName( g_kindNames, PROBEFIELDKIND_COUNT, text, index ) )
        return false;
    kind = (EProbeFieldKind) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBakedLightingDefinition::GetCodecOfFileName( const CORE::CString& fileName )
{GUCEF_TRACE;

    const CORE::CString extension = CORE::ExtractFileExtention( fileName );
    if ( extension.IsNULLOrEmpty() || extension.Equals( FileExtension, false ) )
        return DefaultCodec;
    return extension;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::Load( const CORE::CString& vfsPath, CBakedLightingDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codec = GetCodecOfFileName( vfsPath );
    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, codec ) )
    {
        problem = "the file " + vfsPath + " cannot be read as " + codec;
        return false;
    }
    CBakedLightingDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( tree, settings ) )
    {
        problem = "the file " + vfsPath + " is no valid baked lighting definition";
        return false;
    }
    out = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::Load( CORE::CIOAccess& access, const CORE::CString& fileName, CBakedLightingDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codecType = GetCodecOfFileName( fileName );
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecType, codec, false ) || codec.IsNULL() )
    {
        problem = "there is no data store codec of type " + codecType;
        return false;
    }
    CORE::CDataNode tree;
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        problem = "the content cannot be read as " + codecType;
        return false;
    }
    CBakedLightingDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( tree, settings ) )
    {
        problem = "the content is no valid baked lighting definition";
        return false;
    }
    out = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingDefinition::Save( const CORE::CString& vfsPath, const CBakedLightingDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !definition.Validate( problem ) )
        return false;
    CORE::CDataNode tree( FormatName, GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( tree, settings ) )
    {
        problem = "the baked lighting definition cannot be serialized";
        return false;
    }
    const CORE::CString codec = GetCodecOfFileName( vfsPath );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, tree, codec, true ) )
    {
        problem = "the file " + vfsPath + " cannot be written as " + codec;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
