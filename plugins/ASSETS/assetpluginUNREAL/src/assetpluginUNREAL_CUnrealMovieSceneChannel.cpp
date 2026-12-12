/*
 *  assetpluginUNREAL: A channel of a movie scene (MovieSceneFloatChannel, MovieSceneDoubleChannel): keys over time and their evaluation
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#include "assetpluginUNREAL_CUnrealMovieSceneChannel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H ? */

#include <math.h>
#include <string.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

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

CUnrealMovieSceneChannel::SKey::SKey( void )
    : value( 0.0 )
    , arriveTangent( 0.0f )
    , leaveTangent( 0.0f )
    , arriveWeight( 0.0f )
    , leaveWeight( 0.0f )
    , weightMode( 0 )
    , interpMode( 0 )
    , tangentMode( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealMovieSceneChannel::CUnrealMovieSceneChannel( void )
    : times()
    , values()
    , defaultValue( 0.0 )
    , hasDefaultValue( false )
    , tickNumerator( 24000 )
    , tickDenominator( 1 )
    , preExtrapolation( 4 )
    , postExtrapolation( 4 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealMovieSceneChannel::IsChannelStruct( const CORE::CString& structName )
{GUCEF_TRACE;

    return "MovieSceneFloatChannel" == structName || "MovieSceneDoubleChannel" == structName;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMovieSceneChannel::IsNativeSerialized( const CUnrealVersionContext& versions )
{GUCEF_TRACE;

    // enumerators counted in the version enums of the engine (CUE4Parse FSequencerObjectVersion.cs and FFortniteMainBranchObjectVersion.cs)
    static const Int32 sequencerSerializeFloatChannelCompletely = 12;
    static const Int32 fortniteSerializeFloatChannelShowCurve = 53;
    return versions.GetCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion() ) >= sequencerSerializeFloatChannelCompletely ||
           versions.GetCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion() ) >= fortniteSerializeFloatChannelShowCurve;
}

/*-------------------------------------------------------------------------*/

/** The bytes of a key in the packed child of the node that Read() makes: time, value, four tangent floats, weight mode, interpolation mode, tangent mode */
static void
PackKey( Int32 frame, const CUnrealMovieSceneChannel::SKey& key, UInt8* dest )
{
    memcpy( dest, &frame, 4 );
    memcpy( dest + 4, &key.value, 8 );
    memcpy( dest + 12, &key.arriveTangent, 4 );
    memcpy( dest + 16, &key.leaveTangent, 4 );
    memcpy( dest + 20, &key.arriveWeight, 4 );
    memcpy( dest + 24, &key.leaveWeight, 4 );
    dest[ 28 ] = key.weightMode;
    dest[ 29 ] = key.interpMode;
    dest[ 30 ] = key.tangentMode;
}

/*-------------------------------------------------------------------------*/

static void
UnpackKey( const UInt8* source, Int32& frame, CUnrealMovieSceneChannel::SKey& key )
{
    memcpy( &frame, source, 4 );
    memcpy( &key.value, source + 4, 8 );
    memcpy( &key.arriveTangent, source + 12, 4 );
    memcpy( &key.leaveTangent, source + 16, 4 );
    memcpy( &key.arriveWeight, source + 20, 4 );
    memcpy( &key.leaveWeight, source + 24, 4 );
    key.weightMode = source[ 28 ];
    key.interpMode = source[ 29 ];
    key.tangentMode = source[ 30 ];
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMovieSceneChannel::Read( CUnrealArchiveReader& reader, const CUnrealVersionContext& versions, bool isDouble, Int64 declaredSize, CORE::CDataNode& node )
{GUCEF_TRACE;

    static const Int32 fortniteSerializeFloatChannelShowCurve = 53;
    const UInt64 start = reader.GetPosition();
    const bool completeLayout = IsNativeSerialized( versions );
    const bool showCurve = versions.GetCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion() ) >= fortniteSerializeFloatChannelShowCurve;
    const UInt32 valueBytes = isDouble ? 8 : 4;
    const UInt32 expectedElementSize = valueBytes + 24;     // value, tangent data of 20 bytes, interpolation and tangent mode with 2 bytes of padding

    const UInt8 preExtrapolation = reader.ReadUInt8();
    const UInt8 postExtrapolation = reader.ReadUInt8();

    // the key times
    const Int32 timesElementSize = reader.ReadInt32();
    const Int32 timesCount = reader.ReadInt32();
    if ( reader.HasError() )
        return false;
    if ( timesCount < 0 )
        return reader.SetError( "A movie scene channel with a key time count that is not valid" );
    if ( timesCount > 0 && 4 != timesElementSize )
        return reader.SetError( "A movie scene channel with key times of element size " + CORE::Int32ToString( timesElementSize ) + " instead of 4" );
    if ( !reader.CheckCount( (UInt64) timesCount, 4, "movie scene channel key times" ) )
        return false;
    GUCEF::vector< Int32 > frames( (size_t) timesCount );
    for ( Int32 i=0; i<timesCount; ++i )
        frames[ (size_t) i ] = reader.ReadInt32();

    // the key values
    const Int32 valuesElementSize = reader.ReadInt32();
    const Int32 valuesCount = reader.ReadInt32();
    if ( reader.HasError() )
        return false;
    if ( valuesCount < 0 )
        return reader.SetError( "A movie scene channel with a key value count that is not valid" );
    if ( completeLayout && valuesCount > 0 && (UInt32) valuesElementSize != expectedElementSize )
        return reader.SetError( "A movie scene channel with key values of element size " + CORE::Int32ToString( valuesElementSize ) + " instead of " + CORE::UInt32ToString( expectedElementSize ) );
    if ( !reader.CheckCount( (UInt64) valuesCount, valuesCount > 0 && valuesElementSize > 0 ? (UInt64) valuesElementSize : 1, "movie scene channel key values" ) )
        return false;
    if ( valuesCount != timesCount )
        return reader.SetError( "A movie scene channel with " + CORE::Int32ToString( timesCount ) + " key times and " + CORE::Int32ToString( valuesCount ) + " key values" );

    GUCEF::vector< UInt8 > packed( (size_t) valuesCount * CUnrealMovieSceneChannel::PackedKeyBytes + 1 );
    for ( Int32 i=0; i<valuesCount; ++i )
    {
        const UInt64 elementStart = reader.GetPosition();
        SKey key;
        UInt8 weightMode = 0;
        if ( completeLayout )
        {
            key.value = isDouble ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
            key.arriveTangent = reader.ReadFloat32();
            key.leaveTangent = reader.ReadFloat32();
            key.arriveWeight = reader.ReadFloat32();
            key.leaveWeight = reader.ReadFloat32();
            weightMode = reader.ReadUInt8();
            reader.Skip( 3 );
            key.interpMode = reader.ReadUInt8();
            key.tangentMode = reader.ReadUInt8();
            reader.Skip( 2 );
        }
        else
        {
            key.value = isDouble ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
            key.interpMode = reader.ReadUInt8();
            key.tangentMode = reader.ReadUInt8();
            key.arriveTangent = reader.ReadFloat32();
            key.leaveTangent = reader.ReadFloat32();
            weightMode = reader.ReadUInt8();
            key.arriveWeight = reader.ReadFloat32();
            key.leaveWeight = reader.ReadFloat32();
            if ( !reader.HasError() && reader.GetPosition() - elementStart != (UInt64) valuesElementSize )
                return reader.SetError( "A movie scene channel key of " + CORE::UInt64ToString( reader.GetPosition() - elementStart ) + " bytes where the element size is " + CORE::Int32ToString( valuesElementSize ) );
        }
        key.weightMode = weightMode;
        if ( reader.HasError() )
            return false;
        PackKey( frames[ (size_t) i ], key, &packed[ (size_t) i * CUnrealMovieSceneChannel::PackedKeyBytes ] );
    }

    const Float64 defaultValue = isDouble ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
    const bool hasDefault = reader.ReadBool32();
    const Int32 numerator = reader.ReadInt32();
    const Int32 denominator = reader.ReadInt32();
    bool shown = true;
    if ( showCurve )
        shown = reader.ReadBool32();
    if ( reader.HasError() )
        return false;

    // the declared size of the struct is the authority on where it ends
    const UInt64 consumed = reader.GetPosition() - start;
    if ( declaredSize >= 0 )
    {
        if ( consumed > (UInt64) declaredSize )
            return reader.SetError( "A movie scene channel of " + CORE::UInt64ToString( consumed ) + " bytes in a struct of " + CORE::Int64ToString( declaredSize ) );
        if ( consumed < (UInt64) declaredSize && !reader.Skip( (UInt64) declaredSize - consumed ) )
            return false;
    }

    node.SetAttribute( CORE::CString( "struct" ), CORE::CVariant( CORE::CString( isDouble ? "MovieSceneDoubleChannel" : "MovieSceneFloatChannel" ) ) );
    node.SetAttribute( CORE::CString( "count" ), CORE::CVariant( valuesCount ) );
    node.SetAttribute( CORE::CString( "defaultValue" ), CORE::CVariant( defaultValue ) );
    node.SetAttribute( CORE::CString( "hasDefault" ), CORE::CVariant( hasDefault ) );
    node.SetAttribute( CORE::CString( "tickNumerator" ), CORE::CVariant( numerator ) );
    node.SetAttribute( CORE::CString( "tickDenominator" ), CORE::CVariant( denominator ) );
    node.SetAttribute( CORE::CString( "preExtrap" ), CORE::CVariant( preExtrapolation ) );
    node.SetAttribute( CORE::CString( "postExtrap" ), CORE::CVariant( postExtrapolation ) );
    node.SetAttribute( CORE::CString( "showCurve" ), CORE::CVariant( shown ) );
    CORE::CDataNode* keys = node.AddChild( "keys" );
    keys->SetAttribute( CORE::CString( "packed" ), CORE::CVariant( true ) );
    keys->SetAttribute( CORE::CString( "count" ), CORE::CVariant( valuesCount ) );
    keys->SetAttribute( CORE::CString( "elementBytes" ), CORE::CVariant( (UInt32) CUnrealMovieSceneChannel::PackedKeyBytes ) );
    if ( valuesCount > 0 )
        keys->SetValue( CORE::CVariant( &packed[ 0 ], (UInt32) valuesCount * CUnrealMovieSceneChannel::PackedKeyBytes, GUCEF_DATATYPE_BINARY_BLOB ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The number of an enumerator given as a name (any of the names that end the same way) or as a number */
static UInt8
ParseEnumerator( const CORE::CVariant& value, const char* const* names, UInt32 nameCount, UInt8 defaultNumber )
{
    const CORE::CString text = value.AsString();
    if ( text.IsNULLOrEmpty() )
        return defaultNumber;
    for ( UInt32 i=0; i<nameCount; ++i )
    {
        const CORE::CString name( names[ i ] );
        if ( text.Length() >= name.Length() && text.SubstrFromRange( text.Length() - name.Length(), text.Length() ) == name )
            return (UInt8) i;
    }
    return (UInt8) value.AsInt32( (Int32) defaultNumber );
}

/*-------------------------------------------------------------------------*/

static const CORE::CDataNode*
Child( const CORE::CDataNode& node, const char* name )
{
    return node.FindChild( CORE::CString( name ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMovieSceneChannel::FromNode( const CORE::CDataNode& node, CUnrealMovieSceneChannel& out )
{GUCEF_TRACE;

    static const char* const extrapolations[] = { "RCCE_Cycle", "RCCE_CycleWithOffset", "RCCE_Oscillate", "RCCE_Linear", "RCCE_Constant", "RCCE_None" };
    static const char* const interpolations[] = { "RCIM_Linear", "RCIM_Constant", "RCIM_Cubic", "RCIM_None" };
    static const char* const tangentModes[] = { "RCTM_Auto", "RCTM_User", "RCTM_Break", "RCTM_None" };
    static const char* const weightModes[] = { "RCTWM_WeightedNone", "RCTWM_WeightedArrive", "RCTWM_WeightedLeave", "RCTWM_WeightedBoth" };

    CUnrealMovieSceneChannel channel;
    const CORE::CDataNode* keys = Child( node, "keys" );
    if ( ( GUCEF_NULL != node.GetAttribute( CORE::CString( "tickNumerator" ) ) ) && GUCEF_NULL != keys )
    {
        // the node that Read() makes
        channel.defaultValue = node.GetAttributeValue( CORE::CString( "defaultValue" ) ).AsFloat64();
        channel.hasDefaultValue = node.GetAttributeValue( CORE::CString( "hasDefault" ) ).AsBool();
        channel.tickNumerator = node.GetAttributeValue( CORE::CString( "tickNumerator" ) ).AsInt32( 24000 );
        channel.tickDenominator = node.GetAttributeValue( CORE::CString( "tickDenominator" ) ).AsInt32( 1 );
        channel.preExtrapolation = (UInt8) node.GetAttributeValue( CORE::CString( "preExtrap" ) ).AsInt32( 4 );
        channel.postExtrapolation = (UInt8) node.GetAttributeValue( CORE::CString( "postExtrap" ) ).AsInt32( 4 );
        const Int32 count = keys->GetAttributeValue( CORE::CString( "count" ) ).AsInt32();
        if ( count < 0 )
            return false;
        if ( count > 0 )
        {
            const CORE::CVariant& blob = keys->GetValue();
            const UInt8* bytes = static_cast< const UInt8* >( blob.AsVoidPtr() );
            if ( GUCEF_NULL == bytes || blob.ByteSize( false ) < (UInt32) count * CUnrealMovieSceneChannel::PackedKeyBytes )
                return false;
            for ( Int32 i=0; i<count; ++i )
            {
                Int32 frame = 0;
                SKey key;
                UnpackKey( bytes + (size_t) i * CUnrealMovieSceneChannel::PackedKeyBytes, frame, key );
                channel.times.push_back( frame );
                channel.values.push_back( key );
            }
        }
    }
    else
    {
        // the tagged properties of an older channel
        const CORE::CDataNode* times = Child( node, "Times" );
        const CORE::CDataNode* values = Child( node, "Values" );
        if ( GUCEF_NULL != times )
        {
            for ( CORE::CDataNode::const_iterator i = times->ConstBegin(); i != times->ConstEnd(); ++i )
                channel.times.push_back( (*i)->GetValue().AsInt32() );
        }
        if ( GUCEF_NULL != values )
        {
            for ( CORE::CDataNode::const_iterator i = values->ConstBegin(); i != values->ConstEnd(); ++i )
            {
                SKey key;
                const CORE::CDataNode& element = *(*i);
                const CORE::CDataNode* value = Child( element, "Value" );
                if ( GUCEF_NULL != value )
                    key.value = value->GetValue().AsFloat64();
                const CORE::CDataNode* tangent = Child( element, "Tangent" );
                if ( GUCEF_NULL != tangent )
                {
                    const CORE::CDataNode* part = Child( *tangent, "ArriveTangent" );
                    if ( GUCEF_NULL != part )
                        key.arriveTangent = (Float32) part->GetValue().AsFloat64();
                    part = Child( *tangent, "LeaveTangent" );
                    if ( GUCEF_NULL != part )
                        key.leaveTangent = (Float32) part->GetValue().AsFloat64();
                    part = Child( *tangent, "ArriveTangentWeight" );
                    if ( GUCEF_NULL != part )
                        key.arriveWeight = (Float32) part->GetValue().AsFloat64();
                    part = Child( *tangent, "LeaveTangentWeight" );
                    if ( GUCEF_NULL != part )
                        key.leaveWeight = (Float32) part->GetValue().AsFloat64();
                    part = Child( *tangent, "TangentWeightMode" );
                    if ( GUCEF_NULL != part )
                        key.weightMode = ParseEnumerator( part->GetValue(), weightModes, 4, 0 );
                }
                const CORE::CDataNode* mode = Child( element, "InterpMode" );
                if ( GUCEF_NULL != mode )
                    key.interpMode = ParseEnumerator( mode->GetValue(), interpolations, 4, 0 );
                mode = Child( element, "TangentMode" );
                if ( GUCEF_NULL != mode )
                    key.tangentMode = ParseEnumerator( mode->GetValue(), tangentModes, 4, 0 );
                channel.values.push_back( key );
            }
        }
        if ( channel.times.size() != channel.values.size() )
            return false;
        const CORE::CDataNode* part = Child( node, "DefaultValue" );
        if ( GUCEF_NULL != part )
            channel.defaultValue = part->GetValue().AsFloat64();
        part = Child( node, "bHasDefaultValue" );
        if ( GUCEF_NULL != part )
            channel.hasDefaultValue = part->GetValue().AsBool();
        part = Child( node, "PreInfinityExtrap" );
        if ( GUCEF_NULL != part )
            channel.preExtrapolation = ParseEnumerator( part->GetValue(), extrapolations, 6, 4 );
        part = Child( node, "PostInfinityExtrap" );
        if ( GUCEF_NULL != part )
            channel.postExtrapolation = ParseEnumerator( part->GetValue(), extrapolations, 6, 4 );
        part = Child( node, "TickResolution" );
        if ( GUCEF_NULL != part )
        {
            const CORE::CDataNode* numerator = Child( *part, "Numerator" );
            const CORE::CDataNode* denominator = Child( *part, "Denominator" );
            if ( GUCEF_NULL != numerator )
                channel.tickNumerator = numerator->GetValue().AsInt32( 24000 );
            if ( GUCEF_NULL != denominator )
                channel.tickDenominator = denominator->GetValue().AsInt32( 1 );
        }
    }
    if ( channel.tickNumerator <= 0 || channel.tickDenominator <= 0 )
        return false;
    out = channel;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CUnrealMovieSceneChannel::TickToSeconds( Int64 tick ) const
{GUCEF_TRACE;

    if ( tickNumerator <= 0 )
        return 0.0;
    return (Float64) tick * (Float64) tickDenominator / (Float64) tickNumerator;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMovieSceneChannel::HasWeightedTangents( void ) const
{GUCEF_TRACE;

    for ( TValueVector::const_iterator i = values.begin(); i != values.end(); ++i )
        if ( 0 != (*i).weightMode && 2 == (*i).interpMode )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

Float64
CUnrealMovieSceneChannel::EvaluateInside( Float64 tick ) const
{GUCEF_TRACE;

    // the last key at or before the tick
    size_t low = 0;
    size_t high = times.size() - 1;
    while ( high - low > 1 )
    {
        const size_t middle = ( low + high ) / 2;
        if ( (Float64) times[ middle ] <= tick )
            low = middle;
        else
            high = middle;
    }
    size_t index = low;
    if ( (Float64) times[ high ] <= tick )
        index = high;
    const SKey& key0 = values[ index ];
    if ( index + 1 >= times.size() )
        return key0.value;

    const SKey& key1 = values[ index + 1 ];
    const Float64 t0 = (Float64) times[ index ];
    const Float64 t1 = (Float64) times[ index + 1 ];
    const Float64 dt = t1 - t0;
    if ( dt <= 0.0 )
        return key0.value;
    switch ( key0.interpMode )
    {
        case 0:
        {
            return key0.value + ( key1.value - key0.value ) * ( ( tick - t0 ) / dt );
        }
        case 2:
        {
            // Hermite form of the cubic segment with tangents in value per tick (the Bezier form has P1 = p0 + leave * dt / 3, P2 = p1 - arrive * dt / 3)
            const Float64 u = ( tick - t0 ) / dt;
            const Float64 u2 = u * u;
            const Float64 u3 = u2 * u;
            return ( 2.0 * u3 - 3.0 * u2 + 1.0 ) * key0.value +
                   ( u3 - 2.0 * u2 + u ) * dt * (Float64) key0.leaveTangent +
                   ( -2.0 * u3 + 3.0 * u2 ) * key1.value +
                   ( u3 - u2 ) * dt * (Float64) key1.arriveTangent;
        }
        case 1:
            return key0.value;
        default:
            return defaultValue;
    }
}

/*-------------------------------------------------------------------------*/

Float64
CUnrealMovieSceneChannel::EvaluateOutside( Int64 tick, bool before ) const
{GUCEF_TRACE;

    const size_t last = times.size() - 1;
    const size_t edge = before ? 0 : last;
    const SKey& edgeKey = values[ edge ];
    const Float64 edgeTime = (Float64) times[ edge ];
    const Float64 duration = (Float64) times[ last ] - (Float64) times[ 0 ];
    const UInt8 mode = before ? preExtrapolation : postExtrapolation;
    switch ( mode )
    {
        case 3:
        {
            Float64 slope = 0.0;
            if ( 2 == edgeKey.interpMode )
                slope = before ? (Float64) edgeKey.arriveTangent : (Float64) edgeKey.leaveTangent;
            else
            if ( 0 == edgeKey.interpMode || ( !before && last > 0 && 0 == values[ last - 1 ].interpMode ) )
            {
                if ( last > 0 )
                {
                    const size_t a = before ? 0 : last - 1;
                    const Float64 span = (Float64) times[ a + 1 ] - (Float64) times[ a ];
                    if ( span > 0.0 )
                        slope = ( values[ a + 1 ].value - values[ a ].value ) / span;
                }
            }
            return edgeKey.value + slope * ( (Float64) tick - edgeTime );
        }
        case 0: case 1: case 2:
        {
            if ( times.size() < 2 || duration <= 0.0 )
                return edgeKey.value;
            const Float64 offset = (Float64) tick - (Float64) times[ 0 ];
            const Float64 cycles = floor( offset / duration );
            Float64 inside = offset - cycles * duration;
            if ( 0 == mode )
                return EvaluateInside( (Float64) times[ 0 ] + inside );
            if ( 1 == mode )
                return EvaluateInside( (Float64) times[ 0 ] + inside ) + cycles * ( values[ last ].value - values[ 0 ].value );
            // oscillate: the time runs forward and backward over the key range
            const Float64 period = 2.0 * duration;
            inside = offset - floor( offset / period ) * period;
            if ( inside > duration )
                inside = period - inside;
            return EvaluateInside( (Float64) times[ 0 ] + inside );
        }
        case 4:
            return edgeKey.value;
        default:
            return defaultValue;
    }
}

/*-------------------------------------------------------------------------*/

Float64
CUnrealMovieSceneChannel::Evaluate( Int64 tick ) const
{GUCEF_TRACE;

    if ( times.empty() || times.size() != values.size() )
        return defaultValue;
    if ( tick < (Int64) times.front() )
        return EvaluateOutside( tick, true );
    if ( tick > (Int64) times.back() )
        return EvaluateOutside( tick, false );
    return EvaluateInside( (Float64) tick );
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
