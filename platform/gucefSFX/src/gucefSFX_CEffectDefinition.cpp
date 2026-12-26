/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefSFX_CEffectDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CEffectDefinition::FormatName = "gupvfx";
const UInt32 CEffectDefinition::FormatVersion;
const char* const CEffectDefinition::FileExtension = "gupvfx";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsFiniteNumber( Float32 value )
{GUCEF_TRACE;

    return value == value && ( value - value ) == 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CurveIsFinite( const TEffectCurve& curve )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<curve.GetPointCount(); ++i )
        if ( !IsFiniteNumber( curve.GetPointX( i ) ) || !IsFiniteNumber( curve.GetPointY( i ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( CORE::CString( name ) ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

Float32
ReadFloat( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsFloat32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
ReadBool( const CORE::CDataNode& node, const char* name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsBool( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt32
ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsUInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

Int32
ReadInt32( const CORE::CDataNode& node, const char* name, Int32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULL() ? defaultValue : value.AsInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

/** Writes an array member of numbers, replacing the member of the same name */
bool
WriteFloatArray( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* arrayNode = node.AddChild( CORE::CString( name ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CDataNode* element = arrayNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
        if ( GUCEF_NULL == element )
            return false;
        element->SetValue( CORE::CVariant( values[ i ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads exactly 'count' finite numbers from the children of an array node; 'values' is unchanged on failure */
bool
ReadFloatArray( const CORE::CDataNode& arrayNode, Float32* values, UInt32 count )
{GUCEF_TRACE;

    Float32 parsed[ 4 ];
    if ( count > 4 )
        return false;
    UInt32 n = 0;
    CORE::CDataNode::const_iterator i = arrayNode.ConstBegin();
    while ( i != arrayNode.ConstEnd() )
    {
        if ( n >= count )
            return false;
        const CORE::CVariant& value = (*i)->GetValue();
        if ( value.IsNULL() )
            return false;
        const Float64 number = value.AsFloat64( 1.0e300, true );
        if ( !( number >= -3.0e38 && number <= 3.0e38 ) )
            return false;
        parsed[ n ] = (Float32) number;
        ++n;
        ++i;
    }
    if ( n != count )
        return false;
    for ( UInt32 k=0; k<count; ++k )
        values[ k ] = parsed[ k ];
    return true;
}

/*-------------------------------------------------------------------------*/

/** A curve as an array of [ t, value ] pairs; nothing is written for an empty curve */
bool
WriteCurve( CORE::CDataNode& node, const char* name, const TEffectCurve& curve )
{GUCEF_TRACE;

    if ( 0 == curve.GetPointCount() )
        return true;
    CORE::CDataNode* arrayNode = node.AddChild( CORE::CString( name ), GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    for ( UInt32 i=0; i<curve.GetPointCount(); ++i )
    {
        CORE::CDataNode* pair = arrayNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == pair )
            return false;
        for ( UInt32 c=0; c<2; ++c )
        {
            CORE::CDataNode* element = pair->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
            if ( GUCEF_NULL == element )
                return false;
            element->SetValue( CORE::CVariant( 0 == c ? curve.GetPointX( i ) : curve.GetPointY( i ) ) );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** False when the member is there but is no list of pairs, has more points than the curve holds, or two points of one t */
bool
ReadCurve( const CORE::CDataNode& node, const char* name, TEffectCurve& curve, const CORE::CString& where )
{GUCEF_TRACE;

    TEffectCurve parsed;
    const CORE::CDataNode* arrayNode = node.FindChild( CORE::CString( name ) );
    if ( GUCEF_NULL != arrayNode )
    {
        CORE::CDataNode::const_iterator i = arrayNode->ConstBegin();
        while ( i != arrayNode->ConstEnd() )
        {
            Float32 pair[ 2 ];
            if ( !ReadFloatArray( *(*i), pair, 2 ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the curve \"" << name << "\" has an entry that is not a [ t, value ] pair" );
                return false;
            }
            const UInt32 before = parsed.GetPointCount();
            if ( !parsed.AddPoint( pair[ 0 ], pair[ 1 ] ) || parsed.GetPointCount() != before + 1 )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the curve \"" << name << "\" has more than " << (UInt32) TEffectCurve::Capacity
                                                        << " points or two points at one t" );
                return false;
            }
            ++i;
        }
    }
    curve = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CheckFormat( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CString actual = ReadString( node, "format" );
    const UInt32 version = ReadUInt32( node, "version", 0 );
    if ( actual == CORE::CString( CEffectDefinition::FormatName ) && version >= 1 && version <= CEffectDefinition::FormatVersion )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: Not a document of format \"" << CEffectDefinition::FormatName << "\" up to version "
                                            << CEffectDefinition::FormatVersion << ": format \"" << actual << "\" version " << version );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
LayerWhere( const CEffectDefinition& definition, size_t index )
{GUCEF_TRACE;

    return CORE::CString( "effect \"" ) + definition.m_id + "\" layer " + CORE::UInt32ToString( (UInt32) index );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SEffectLayer                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

SEffectLayer::SEffectLayer( void )
    : name()
    , kind( EFFECTLAYERKIND_PARTICLE )
    , attach( EFFECTATTACH_SOCKET )
    , socket()
    , orient( EFFECTORIENT_ATTACH )
    , offset( 0.0f, 0.0f, 0.0f )
    , rotation( 0.0f, 0.0f, 0.0f )
    , worldSpace( false )
    , startTime( 0.0f )
    , duration( 0.0f )
    , material()
    , colour( 1.0f, 1.0f, 1.0f, 1.0f )
    , size( 1.0f )
    , scaleWithTarget( false )
    , scaleCurve()
    , alphaCurve()
    , particleTemplate()
    , particlePrewarm( 0.0f )
    , beamSegments( 12 )
    , beamJitter( 0.1f )
    , beamJitterRate( 6.0f )
    , beamMaxHops( 1 )
    , trailLength( 2.0f )
    , trailElements( 20 )
    , decalUsePlayRadius( false )
    , fillMaterial()
    , fillCurve()
    , iconCell( 0 )
    , iconColumns( 1 )
    , iconRows( 1 )
    , iconShowStacks( false )
    , iconDigitCell( 0 )
    , tintStrength( 0.5f )
    , tintFlashRate( 0.0f )
    , tintPriority( 0 )
    , tintDissolveCurve()
    , mesh()
    , lightRange( 3.0f )
    , lightFlicker( 0.0f )
    , lightFlickerRate( 8.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
SEffectLayer::GetSizeAt( Float32 normalizedTime ) const
{GUCEF_TRACE;

    return 0 == scaleCurve.GetPointCount() ? size : size * scaleCurve.Evaluate( normalizedTime );
}

/*-------------------------------------------------------------------------*/

Float32
SEffectLayer::GetAlphaAt( Float32 normalizedTime ) const
{GUCEF_TRACE;

    return 0 == alphaCurve.GetPointCount() ? 1.0f : alphaCurve.Evaluate( normalizedTime );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectDefinition                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectDefinition::CEffectDefinition( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_duration( 0.0f )
    , m_looping( false )
    , m_fadeOutTime( 0.25f )
    , m_priority( 0 )
    , m_neverEvict( false )
    , m_category( "default" )
    , m_lodDistance( 0.0f )
    , m_cullDistance( 0.0f )
    , m_layers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectDefinition::CEffectDefinition( const CEffectDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , m_id( src.m_id )
    , m_duration( src.m_duration )
    , m_looping( src.m_looping )
    , m_fadeOutTime( src.m_fadeOutTime )
    , m_priority( src.m_priority )
    , m_neverEvict( src.m_neverEvict )
    , m_category( src.m_category )
    , m_lodDistance( src.m_lodDistance )
    , m_cullDistance( src.m_cullDistance )
    , m_layers( src.m_layers )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectDefinition::~CEffectDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectDefinition&
CEffectDefinition::operator=( const CEffectDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_id = src.m_id;
        m_duration = src.m_duration;
        m_looping = src.m_looping;
        m_fadeOutTime = src.m_fadeOutTime;
        m_priority = src.m_priority;
        m_neverEvict = src.m_neverEvict;
        m_category = src.m_category;
        m_lodDistance = src.m_lodDistance;
        m_cullDistance = src.m_cullDistance;
        m_layers = src.m_layers;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const SEffectLayer*
CEffectDefinition::FindLayer( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_layers.size(); ++i )
        if ( m_layers[ i ].name == name )
            return &m_layers[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CEffectDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( m_id.IsNULLOrEmpty() )
    {
        problem = "an effect without an id";
        return false;
    }
    if ( !IsFiniteNumber( m_duration ) || !IsFiniteNumber( m_fadeOutTime ) || !IsFiniteNumber( m_lodDistance ) || !IsFiniteNumber( m_cullDistance ) )
    {
        problem = CORE::CString( "effect \"" ) + m_id + "\": a time or distance is not a finite number";
        return false;
    }

    for ( size_t i=0; i<m_layers.size(); ++i )
    {
        const SEffectLayer& layer = m_layers[ i ];
        const CORE::CString where = LayerWhere( *this, i );

        if ( (UInt32) layer.kind >= (UInt32) EFFECTLAYERKIND_COUNT )
        {
            problem = where + ": an unknown layer kind";
            return false;
        }
        if ( (UInt32) layer.attach >= (UInt32) EFFECTATTACH_COUNT )
        {
            problem = where + ": an unknown attach";
            return false;
        }
        if ( (UInt32) layer.orient >= (UInt32) EFFECTORIENT_COUNT )
        {
            problem = where + ": an unknown orient";
            return false;
        }
        if ( !layer.name.IsNULLOrEmpty() )
        {
            for ( size_t n=0; n<i; ++n )
                if ( m_layers[ n ].name == layer.name )
                {
                    problem = CORE::CString( "effect \"" ) + m_id + "\": the layer name \"" + layer.name + "\" is used twice";
                    return false;
                }
        }
        if ( !IsFiniteNumber( layer.offset.x ) || !IsFiniteNumber( layer.offset.y ) || !IsFiniteNumber( layer.offset.z ) ||
             !IsFiniteNumber( layer.rotation.x ) || !IsFiniteNumber( layer.rotation.y ) || !IsFiniteNumber( layer.rotation.z ) ||
             !IsFiniteNumber( layer.particlePrewarm ) ||
             !IsFiniteNumber( layer.startTime ) || !IsFiniteNumber( layer.duration ) || !IsFiniteNumber( layer.size )                 ||
             !IsFiniteNumber( layer.colour.r ) || !IsFiniteNumber( layer.colour.g ) || !IsFiniteNumber( layer.colour.b ) || !IsFiniteNumber( layer.colour.a ) ||
             !IsFiniteNumber( layer.beamJitter ) || !IsFiniteNumber( layer.beamJitterRate ) || !IsFiniteNumber( layer.trailLength )       ||
             !IsFiniteNumber( layer.tintStrength ) || !IsFiniteNumber( layer.tintFlashRate ) || !IsFiniteNumber( layer.lightRange )         ||
             !IsFiniteNumber( layer.lightFlicker ) || !IsFiniteNumber( layer.lightFlickerRate ) )
        {
            problem = where + ": a number is not finite";
            return false;
        }
        if ( !CurveIsFinite( layer.scaleCurve ) || !CurveIsFinite( layer.alphaCurve ) || !CurveIsFinite( layer.fillCurve ) || !CurveIsFinite( layer.tintDissolveCurve ) )
        {
            problem = where + ": a curve has a point that is not finite";
            return false;
        }

        switch ( layer.kind )
        {
            case EFFECTLAYERKIND_PARTICLE:
            {
                if ( layer.particleTemplate.IsNULLOrEmpty() )
                {
                    problem = where + ": a particle layer without a particleTemplate";
                    return false;
                }
                break;
            }
            case EFFECTLAYERKIND_MESHSHELL:
            {
                if ( layer.mesh.IsNULLOrEmpty() )
                {
                    problem = where + ": a mesh shell layer without a mesh";
                    return false;
                }
                break;
            }
            case EFFECTLAYERKIND_BEAM:
            {
                if ( layer.beamSegments < 1 )
                {
                    problem = where + ": a beam layer needs at least one segment";
                    return false;
                }
                break;
            }
            case EFFECTLAYERKIND_TRAIL:
            {
                if ( layer.trailElements < 2 )
                {
                    problem = where + ": a trail layer needs at least two elements";
                    return false;
                }
                break;
            }
            case EFFECTLAYERKIND_ICON:
            {
                if ( layer.iconColumns < 1 || layer.iconRows < 1 )
                {
                    problem = where + ": an icon layer needs at least one column and one row";
                    return false;
                }
                break;
            }
            case EFFECTLAYERKIND_GAS:
            {
                CORE::CString gasProblem;
                if ( !layer.gas.Validate( gasProblem ) )
                {
                    problem = where + ": " + gasProblem;
                    return false;
                }
                for ( size_t s=0; s<layer.gas.m_sources.size(); ++s )
                {
                    const CORE::CString& source = layer.gas.m_sources[ s ].particleLayer;
                    if ( source.IsNULLOrEmpty() )
                        continue;
                    const SEffectLayer* sourceLayer = FindLayer( source );
                    if ( GUCEF_NULL == sourceLayer || EFFECTLAYERKIND_PARTICLE != sourceLayer->kind )
                    {
                        problem = where + ": the gas source " + CORE::ToString( s ) + " names \"" + source + "\", which is not a particle layer of the effect";
                        return false;
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CEffectDefinition::GetLength( void ) const
{GUCEF_TRACE;

    if ( m_looping )
        return m_duration > 0.0f ? m_duration : 0.0f;

    Float32 length = m_duration;
    if ( length <= 0.0f )
    {
        length = 0.0f;
        for ( size_t i=0; i<m_layers.size(); ++i )
        {
            const SEffectLayer& layer = m_layers[ i ];
            if ( layer.duration > 0.0f )
            {
                const Float32 end = ( layer.startTime > 0.0f ? layer.startTime : 0.0f ) + layer.duration;
                length = end > length ? end : length;
            }
        }
    }
    return length + ( m_fadeOutTime > 0.0f ? m_fadeOutTime : 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CEffectDefinition::Serialize( CORE::CDataNode& domRootNode                          ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: Cannot write an invalid " << problem );
        return false;
    }

    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )              ||
         !domRootNode.SetAttribute( "id", m_id )                              ||
         !domRootNode.SetAttribute( "duration", m_duration )                  ||
         !domRootNode.SetAttribute( "looping", m_looping )                    ||
         !domRootNode.SetAttribute( "fadeOutTime", m_fadeOutTime )            ||
         !domRootNode.SetAttribute( "priority", m_priority )                  ||
         !domRootNode.SetAttribute( "category", m_category )                  ||
         !domRootNode.SetAttribute( "lodDistance", m_lodDistance )            ||
         !domRootNode.SetAttribute( "cullDistance", m_cullDistance )          )
        return false;
    if ( m_neverEvict && !domRootNode.SetAttribute( "neverEvict", true ) )
        return false;

    CORE::CDataNode* layersNode = domRootNode.AddChild( "layers", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == layersNode )
        return false;

    const SEffectLayer defaults;
    for ( size_t i=0; i<m_layers.size(); ++i )
    {
        const SEffectLayer& layer = m_layers[ i ];
        CORE::CDataNode* node = layersNode->AddChild( "layer", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            return false;

        // the common members
        if ( !node->SetAttribute( "name", layer.name )                                                       ||
             !node->SetAttribute( "kind", CORE::CString( LayerKindToString( layer.kind ) ) )                 ||
             !node->SetAttribute( "attach", CORE::CString( AttachToString( layer.attach ) ) )                ||
             !node->SetAttribute( "worldSpace", layer.worldSpace )                                           ||
             !node->SetAttribute( "startTime", layer.startTime )                                             ||
             !node->SetAttribute( "duration", layer.duration )                                               ||
             !node->SetAttribute( "size", layer.size )                                                       ||
             !node->SetAttribute( "scaleWithTarget", layer.scaleWithTarget )                                 )
            return false;
        if ( !layer.socket.IsNULLOrEmpty() && !node->SetAttribute( "socket", layer.socket ) )
            return false;
        if ( !layer.material.IsNULLOrEmpty() && !node->SetAttribute( "material", layer.material ) )
            return false;
        const Float32 offset[ 3 ] = { layer.offset.x, layer.offset.y, layer.offset.z };
        const Float32 colour[ 4 ] = { layer.colour.r, layer.colour.g, layer.colour.b, layer.colour.a };
        if ( !WriteFloatArray( *node, "offset", offset, 3 ) || !WriteFloatArray( *node, "colour", colour, 4 ) )
            return false;
        if ( EFFECTORIENT_ATTACH != layer.orient && !node->SetAttribute( "orient", CORE::CString( OrientToString( layer.orient ) ) ) )
            return false;
        if ( 0.0f != layer.rotation.x || 0.0f != layer.rotation.y || 0.0f != layer.rotation.z )
        {
            const Float32 rotation[ 3 ] = { layer.rotation.x, layer.rotation.y, layer.rotation.z };
            if ( !WriteFloatArray( *node, "rotation", rotation, 3 ) )
                return false;
        }
        if ( !WriteCurve( *node, "scaleCurve", layer.scaleCurve ) || !WriteCurve( *node, "alphaCurve", layer.alphaCurve ) )
            return false;

        // the members of the kinds, when they are not the defaults
        if ( !layer.particleTemplate.IsNULLOrEmpty() && !node->SetAttribute( "particleTemplate", layer.particleTemplate ) )
            return false;
        if ( !layer.meshes.empty() )
        {
            CORE::CDataNode* meshesNode = node->AddChild( "meshes", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == meshesNode )
                return false;
            for ( size_t m=0; m<layer.meshes.size(); ++m )
            {
                CORE::CDataNode* element = meshesNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING );
                if ( GUCEF_NULL == element )
                    return false;
                element->SetValue( CORE::CVariant( layer.meshes[ m ] ) );
            }
        }
        if ( EFFECTLAYERKIND_GAS == layer.kind )
        {
            CORE::CDataNode* gasNode = node->AddChild( "gas", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == gasNode || !layer.gas.Serialize( *gasNode, settings ) )
                return false;
        }
        if ( layer.particlePrewarm != defaults.particlePrewarm && !node->SetAttribute( "particlePrewarm", layer.particlePrewarm ) )
            return false;

        if ( layer.beamSegments != defaults.beamSegments && !node->SetAttribute( "beamSegments", layer.beamSegments ) )
            return false;
        if ( layer.beamJitter != defaults.beamJitter && !node->SetAttribute( "beamJitter", layer.beamJitter ) )
            return false;
        if ( layer.beamJitterRate != defaults.beamJitterRate && !node->SetAttribute( "beamJitterRate", layer.beamJitterRate ) )
            return false;
        if ( layer.beamMaxHops != defaults.beamMaxHops && !node->SetAttribute( "beamMaxHops", layer.beamMaxHops ) )
            return false;

        if ( layer.trailLength != defaults.trailLength && !node->SetAttribute( "trailLength", layer.trailLength ) )
            return false;
        if ( layer.trailElements != defaults.trailElements && !node->SetAttribute( "trailElements", layer.trailElements ) )
            return false;

        if ( layer.decalUsePlayRadius && !node->SetAttribute( "decalUsePlayRadius", true ) )
            return false;
        if ( !layer.fillMaterial.IsNULLOrEmpty() && !node->SetAttribute( "fillMaterial", layer.fillMaterial ) )
            return false;
        if ( !WriteCurve( *node, "fillCurve", layer.fillCurve ) )
            return false;

        if ( layer.iconCell != defaults.iconCell && !node->SetAttribute( "iconCell", layer.iconCell ) )
            return false;
        if ( layer.iconColumns != defaults.iconColumns && !node->SetAttribute( "iconColumns", layer.iconColumns ) )
            return false;
        if ( layer.iconRows != defaults.iconRows && !node->SetAttribute( "iconRows", layer.iconRows ) )
            return false;
        if ( layer.iconShowStacks && !node->SetAttribute( "iconShowStacks", true ) )
            return false;
        if ( layer.iconDigitCell != defaults.iconDigitCell && !node->SetAttribute( "iconDigitCell", layer.iconDigitCell ) )
            return false;

        if ( layer.tintStrength != defaults.tintStrength && !node->SetAttribute( "tintStrength", layer.tintStrength ) )
            return false;
        if ( layer.tintFlashRate != defaults.tintFlashRate && !node->SetAttribute( "tintFlashRate", layer.tintFlashRate ) )
            return false;
        if ( layer.tintPriority != defaults.tintPriority && !node->SetAttribute( "tintPriority", layer.tintPriority ) )
            return false;
        if ( !WriteCurve( *node, "tintDissolveCurve", layer.tintDissolveCurve ) )
            return false;

        if ( !layer.mesh.IsNULLOrEmpty() && !node->SetAttribute( "mesh", layer.mesh ) )
            return false;

        if ( layer.lightRange != defaults.lightRange && !node->SetAttribute( "lightRange", layer.lightRange ) )
            return false;
        if ( layer.lightFlicker != defaults.lightFlicker && !node->SetAttribute( "lightFlicker", layer.lightFlicker ) )
            return false;
        if ( layer.lightFlickerRate != defaults.lightFlickerRate && !node->SetAttribute( "lightFlickerRate", layer.lightFlickerRate ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectDefinition::Deserialize( const CORE::CDataNode& domRootNode                    ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    if ( !CheckFormat( domRootNode ) )
        return false;

    CEffectDefinition parsed;
    parsed.m_id = ReadString( domRootNode, "id" );
    parsed.m_duration = ReadFloat( domRootNode, "duration", parsed.m_duration );
    parsed.m_looping = ReadBool( domRootNode, "looping", parsed.m_looping );
    parsed.m_fadeOutTime = ReadFloat( domRootNode, "fadeOutTime", parsed.m_fadeOutTime );
    parsed.m_priority = ReadInt32( domRootNode, "priority", parsed.m_priority );
    parsed.m_neverEvict = ReadBool( domRootNode, "neverEvict", parsed.m_neverEvict );
    const CORE::CString category = ReadString( domRootNode, "category" );
    if ( !category.IsNULLOrEmpty() )
        parsed.m_category = category;
    parsed.m_lodDistance = ReadFloat( domRootNode, "lodDistance", parsed.m_lodDistance );
    parsed.m_cullDistance = ReadFloat( domRootNode, "cullDistance", parsed.m_cullDistance );

    const CORE::CDataNode* layersNode = domRootNode.FindChild( "layers" );
    if ( GUCEF_NULL != layersNode )
    {
        CORE::CDataNode::const_iterator i = layersNode->ConstBegin();
        while ( i != layersNode->ConstEnd() )
        {
            const CORE::CDataNode& node = *(*i);
            const CORE::CString where = LayerWhere( parsed, parsed.m_layers.size() );
            SEffectLayer layer;

            layer.name = ReadString( node, "name" );
            const CORE::CString kind = ReadString( node, "kind" );
            if ( !kind.IsNULLOrEmpty() && !StringToLayerKind( kind, layer.kind ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the layer kind \"" << kind << "\" is not known" );
                return false;
            }
            const CORE::CString attach = ReadString( node, "attach" );
            if ( !attach.IsNULLOrEmpty() && !StringToAttach( attach, layer.attach ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the attach \"" << attach << "\" is not known" );
                return false;
            }
            layer.socket = ReadString( node, "socket" );
            const CORE::CDataNode* offsetNode = node.FindChild( "offset" );
            if ( GUCEF_NULL != offsetNode )
            {
                Float32 offset[ 3 ];
                if ( !ReadFloatArray( *offsetNode, offset, 3 ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the offset is not three numbers" );
                    return false;
                }
                layer.offset = MATH::TFloat32Vector3D( offset[ 0 ], offset[ 1 ], offset[ 2 ] );
            }
            const CORE::CString orient = ReadString( node, "orient" );
            if ( !orient.IsNULLOrEmpty() && !StringToOrient( orient, layer.orient ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the orient \"" << orient << "\" is not known" );
                return false;
            }
            const CORE::CDataNode* rotationNode = node.FindChild( "rotation" );
            if ( GUCEF_NULL != rotationNode )
            {
                Float32 rotation[ 3 ];
                if ( !ReadFloatArray( *rotationNode, rotation, 3 ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the rotation is not three numbers" );
                    return false;
                }
                layer.rotation = MATH::TFloat32Vector3D( rotation[ 0 ], rotation[ 1 ], rotation[ 2 ] );
            }
            layer.worldSpace = ReadBool( node, "worldSpace", layer.worldSpace );
            layer.startTime = ReadFloat( node, "startTime", layer.startTime );
            layer.duration = ReadFloat( node, "duration", layer.duration );
            layer.material = ReadString( node, "material" );
            const CORE::CDataNode* colourNode = node.FindChild( "colour" );
            if ( GUCEF_NULL != colourNode )
            {
                Float32 colour[ 4 ];
                if ( !ReadFloatArray( *colourNode, colour, 4 ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the colour is not four numbers [ r, g, b, a ]" );
                    return false;
                }
                layer.colour = MATH::TFloat32LinearColour( colour[ 0 ], colour[ 1 ], colour[ 2 ], colour[ 3 ] );
            }
            layer.size = ReadFloat( node, "size", layer.size );
            layer.scaleWithTarget = ReadBool( node, "scaleWithTarget", layer.scaleWithTarget );
            if ( !ReadCurve( node, "scaleCurve", layer.scaleCurve, where ) || !ReadCurve( node, "alphaCurve", layer.alphaCurve, where ) )
                return false;

            layer.particleTemplate = ReadString( node, "particleTemplate" );
            layer.particlePrewarm = ReadFloat( node, "particlePrewarm", layer.particlePrewarm );

            layer.beamSegments = ReadUInt32( node, "beamSegments", layer.beamSegments );
            layer.beamJitter = ReadFloat( node, "beamJitter", layer.beamJitter );
            layer.beamJitterRate = ReadFloat( node, "beamJitterRate", layer.beamJitterRate );
            layer.beamMaxHops = ReadUInt32( node, "beamMaxHops", layer.beamMaxHops );

            layer.trailLength = ReadFloat( node, "trailLength", layer.trailLength );
            layer.trailElements = ReadUInt32( node, "trailElements", layer.trailElements );

            layer.decalUsePlayRadius = ReadBool( node, "decalUsePlayRadius", layer.decalUsePlayRadius );
            layer.fillMaterial = ReadString( node, "fillMaterial" );
            if ( !ReadCurve( node, "fillCurve", layer.fillCurve, where ) )
                return false;

            layer.iconCell = ReadUInt32( node, "iconCell", layer.iconCell );
            layer.iconColumns = ReadUInt32( node, "iconColumns", layer.iconColumns );
            layer.iconRows = ReadUInt32( node, "iconRows", layer.iconRows );
            layer.iconShowStacks = ReadBool( node, "iconShowStacks", layer.iconShowStacks );
            layer.iconDigitCell = ReadUInt32( node, "iconDigitCell", layer.iconDigitCell );

            layer.tintStrength = ReadFloat( node, "tintStrength", layer.tintStrength );
            layer.tintFlashRate = ReadFloat( node, "tintFlashRate", layer.tintFlashRate );
            layer.tintPriority = ReadInt32( node, "tintPriority", layer.tintPriority );
            if ( !ReadCurve( node, "tintDissolveCurve", layer.tintDissolveCurve, where ) )
                return false;

            layer.mesh = ReadString( node, "mesh" );

            layer.lightRange = ReadFloat( node, "lightRange", layer.lightRange );
            layer.lightFlicker = ReadFloat( node, "lightFlicker", layer.lightFlicker );
            layer.lightFlickerRate = ReadFloat( node, "lightFlickerRate", layer.lightFlickerRate );

            const CORE::CDataNode* meshesNode = node.FindChild( "meshes" );
            if ( GUCEF_NULL != meshesNode )
            {
                CORE::CDataNode::const_iterator m = meshesNode->ConstBegin();
                while ( m != meshesNode->ConstEnd() )
                {
                    layer.meshes.push_back( (*m)->GetValue().AsString( CORE::CString::Empty, true ) );
                    ++m;
                }
            }
            const CORE::CDataNode* gasNode = node.FindChild( "gas" );
            if ( GUCEF_NULL != gasNode )
            {
                if ( !layer.gas.Deserialize( *gasNode, settings ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": the gas cannot be read" );
                    return false;
                }
            }
            else if ( EFFECTLAYERKIND_GAS == layer.kind )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: " << where << ": a gas layer without a gas" );
                return false;
            }

            parsed.m_layers.push_back( layer );
            ++i;
        }
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectDefinition: Invalid " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CEffectDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CEffectDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CEffectDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::SFX::CEffectDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CEffectDefinition::LayerKindToString( TEffectLayerKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case EFFECTLAYERKIND_PARTICLE:      return "particle";
        case EFFECTLAYERKIND_BEAM:          return "beam";
        case EFFECTLAYERKIND_TRAIL:         return "trail";
        case EFFECTLAYERKIND_GROUNDDECAL:   return "grounddecal";
        case EFFECTLAYERKIND_ICON:          return "icon";
        case EFFECTLAYERKIND_TINT:          return "tint";
        case EFFECTLAYERKIND_MESHSHELL:     return "meshshell";
        case EFFECTLAYERKIND_LIGHT:         return "light";
        case EFFECTLAYERKIND_GAS:           return "gas";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CEffectDefinition::StringToLayerKind( const CORE::CString& str, TEffectLayerKind& kind )
{GUCEF_TRACE;

    const CORE::CString lower = str.Lowercase();
    for ( UInt32 k=0; k<(UInt32) EFFECTLAYERKIND_COUNT; ++k )
    {
        if ( lower == CORE::CString( LayerKindToString( (TEffectLayerKind) k ) ) )
        {
            kind = (TEffectLayerKind) k;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CEffectDefinition::AttachToString( TEffectAttach attach )
{GUCEF_TRACE;

    switch ( attach )
    {
        case EFFECTATTACH_SOCKET:   return "socket";
        case EFFECTATTACH_GROUND:   return "ground";
        case EFFECTATTACH_WORLD:    return "world";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CEffectDefinition::StringToAttach( const CORE::CString& str, TEffectAttach& attach )
{GUCEF_TRACE;

    const CORE::CString lower = str.Lowercase();
    for ( UInt32 a=0; a<(UInt32) EFFECTATTACH_COUNT; ++a )
    {
        if ( lower == CORE::CString( AttachToString( (TEffectAttach) a ) ) )
        {
            attach = (TEffectAttach) a;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CEffectDefinition::OrientToString( TEffectOrient orient )
{GUCEF_TRACE;

    switch ( orient )
    {
        case EFFECTORIENT_ATTACH:   return "attach";
        case EFFECTORIENT_WORLD:    return "world";
        case EFFECTORIENT_FACING:   return "facing";
        case EFFECTORIENT_AIM:      return "aim";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CEffectDefinition::StringToOrient( const CORE::CString& str, TEffectOrient& orient )
{GUCEF_TRACE;

    const CORE::CString lower = str.Lowercase();
    for ( UInt32 o=0; o<(UInt32) EFFECTORIENT_COUNT; ++o )
    {
        if ( lower == CORE::CString( OrientToString( (TEffectOrient) o ) ) )
        {
            orient = (TEffectOrient) o;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
