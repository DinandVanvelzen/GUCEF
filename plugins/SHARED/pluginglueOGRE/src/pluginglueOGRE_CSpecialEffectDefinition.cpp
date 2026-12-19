/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "pluginglueOGRE_CSpecialEffectDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CSpecialEffectDefinition::FormatName = "gupsfx";
const UInt32 CSpecialEffectDefinition::FormatVersion;
const char* const CSpecialEffectDefinition::FileExtension = "gupsfx";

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

/** true when every key time of the curve is finite and not negative */
bool
TimeCurveIsValid( const AUDIO::TAudioFxCurve& curve )
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < curve.GetKeyCount(); ++i )
    {
        const Float32 time = curve.GetKey( i ).time;
        if ( !IsFiniteNumber( time ) || time < 0.0f )
            return false;
    }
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
    return value.IsNULLOrEmpty() ? defaultValue : value.AsFloat32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
ReadBool( const CORE::CDataNode& node, const char* name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsBool( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt32
ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsUInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

/** Reads exactly three finite numbers from the children of an array node; 'values' is unchanged on failure */
bool
ReadFloat3( const CORE::CDataNode& arrayNode, Float32* values )
{GUCEF_TRACE;

    Float32 parsed[ 3 ];
    UInt32 n = 0;
    CORE::CDataNode::const_iterator i = arrayNode.ConstBegin();
    while ( i != arrayNode.ConstEnd() )
    {
        if ( n >= 3 )
            return false;
        const CORE::CVariant& value = (*i)->GetValue();
        if ( value.IsNULLOrEmpty() )
            return false;
        const Float64 number = value.AsFloat64( 1.0e300, true );
        if ( !( number >= -3.0e38 && number <= 3.0e38 ) )
            return false;
        parsed[ n ] = (Float32) number;
        ++n;
        ++i;
    }
    if ( 3 != n )
        return false;
    values[ 0 ] = parsed[ 0 ];
    values[ 1 ] = parsed[ 1 ];
    values[ 2 ] = parsed[ 2 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CheckFormat( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CString actual = ReadString( node, "format" );
    const UInt32 version = ReadUInt32( node, "version", 0 );
    if ( actual == CORE::CString( CSpecialEffectDefinition::FormatName ) && version >= 1 && version <= CSpecialEffectDefinition::FormatVersion )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: Not a document of format \"" << CSpecialEffectDefinition::FormatName << "\" up to version "
                                            << CSpecialEffectDefinition::FormatVersion << ": format \"" << actual << "\" version " << version );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
PartWhere( const CSpecialEffectDefinition& definition, size_t index )
{GUCEF_TRACE;

    return CORE::CString( "special effect \"" ) + definition.id + "\" part " + CORE::UInt32ToString( (UInt32) index );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SSpecialEffectPart::SSpecialEffectPart( void )
    : name()
    , kind( SPECIALEFFECTPART_VFX )
    , effect()
    , startTime( 0.0f )
    , attach( EFFECTATTACH_SOCKET )
    , socket()
    , offset( 0.0f, 0.0f, 0.0f )
    , volume( 1.0f )
    , pitch( 1.0f )
    , follow( true )
    , vfxPart()
    , layer()
    , trigger( SPECIALEFFECTTRIGGER_START )
    , maxPlaysPerUpdate( 0 )
    , clipStart( 0.0f )
    , volumeOverAge()
    , pitchOverAge()
    , volumeOverTime()
    , pitchOverTime()
    , volumeAfterStop()
    , overrideAttenuation( false )
    , attenuation()
    , overrideConcurrency( false )
    , maxInstances( 0 )
    , resolution( AUDIO::AUDIOFXRESOLUTION_STOP_FARTHEST_THEN_OLDEST )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectDefinition::CSpecialEffectDefinition( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , duration( 0.0f )
    , looping( false )
    , loopCount( 0 )
    , parts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectDefinition::CSpecialEffectDefinition( const CSpecialEffectDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , duration( src.duration )
    , looping( src.looping )
    , loopCount( src.loopCount )
    , parts( src.parts )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectDefinition::~CSpecialEffectDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectDefinition&
CSpecialEffectDefinition::operator=( const CSpecialEffectDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        duration = src.duration;
        looping = src.looping;
        loopCount = src.loopCount;
        parts = src.parts;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const SSpecialEffectPart*
CSpecialEffectDefinition::FindPart( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<parts.size(); ++i )
        if ( parts[ i ].name == name )
            return &parts[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( id.IsNULLOrEmpty() )
    {
        problem = "a special effect without an id";
        return false;
    }
    if ( !IsFiniteNumber( duration ) )
    {
        problem = CORE::CString( "special effect \"" ) + id + "\": the duration is not a finite number";
        return false;
    }
    if ( looping && duration <= 0.0f )
    {
        problem = CORE::CString( "special effect \"" ) + id + "\": looping needs a duration";
        return false;
    }
    if ( parts.empty() )
    {
        problem = CORE::CString( "special effect \"" ) + id + "\": no parts";
        return false;
    }

    for ( size_t i=0; i<parts.size(); ++i )
    {
        const SSpecialEffectPart& part = parts[ i ];
        const CORE::CString where = PartWhere( *this, i );

        if ( (UInt32) part.kind >= (UInt32) SPECIALEFFECTPART_COUNT )
        {
            problem = where + ": an unknown part kind";
            return false;
        }
        if ( (UInt32) part.attach >= (UInt32) EFFECTATTACH_COUNT )
        {
            problem = where + ": an unknown attach";
            return false;
        }
        if ( !part.name.IsNULLOrEmpty() )
        {
            for ( size_t n=0; n<i; ++n )
                if ( parts[ n ].name == part.name )
                {
                    problem = CORE::CString( "special effect \"" ) + id + "\": the part name \"" + part.name + "\" is used twice";
                    return false;
                }
        }
        if ( part.effect.IsNULLOrEmpty() )
        {
            problem = where + ": no effect id";
            return false;
        }
        if ( !IsFiniteNumber( part.startTime ) || part.startTime < 0.0f )
        {
            problem = where + ": the start time is negative or not a finite number";
            return false;
        }
        if ( !IsFiniteNumber( part.volume ) || part.volume < 0.0f || !IsFiniteNumber( part.pitch ) || part.pitch <= 0.0f )
        {
            problem = where + ": the volume is negative or the pitch is not positive";
            return false;
        }
        if ( !IsFiniteNumber( part.offset.x ) || !IsFiniteNumber( part.offset.y ) || !IsFiniteNumber( part.offset.z ) )
        {
            problem = where + ": the offset is not finite";
            return false;
        }
        if ( (UInt32) part.trigger >= (UInt32) SPECIALEFFECTTRIGGER_COUNT )
        {
            problem = where + ": an unknown trigger";
            return false;
        }
        if ( !IsFiniteNumber( part.clipStart ) || part.clipStart < 0.0f )
        {
            problem = where + ": the clip start is negative or not a finite number";
            return false;
        }
        if ( SPECIALEFFECTPART_AFX == part.kind )
        {
            if ( SPECIALEFFECTTRIGGER_START != part.trigger && part.layer.IsNULLOrEmpty() )
            {
                problem = where + ": a particle trigger without a layer";
                return false;
            }
            if ( !part.layer.IsNULLOrEmpty() && GUCEF_NULL == FindLayerPart( part ) )
            {
                problem = where + ": the layer \"" + part.layer + "\" belongs to no VFX part" +
                          ( part.vfxPart.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( " \"" ) + part.vfxPart + "\"" );
                return false;
            }
            if ( part.overrideAttenuation )
            {
                CORE::CString attenuationProblem;
                if ( !part.attenuation.Validate( attenuationProblem ) )
                {
                    problem = where + ": " + attenuationProblem;
                    return false;
                }
            }
            if ( !TimeCurveIsValid( part.volumeOverTime ) || !TimeCurveIsValid( part.pitchOverTime ) || !TimeCurveIsValid( part.volumeAfterStop ) )
            {
                problem = where + ": a curve over the time of the effect has a negative or non-finite time";
                return false;
            }
            if ( part.overrideConcurrency && (UInt32) part.resolution >= (UInt32) AUDIO::AUDIOFXRESOLUTION_COUNT )
            {
                problem = where + ": an unknown resolution";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const SSpecialEffectPart*
CSpecialEffectDefinition::FindLayerPart( const SSpecialEffectPart& part ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( SPECIALEFFECTPART_VFX != parts[ i ].kind )
            continue;
        if ( part.vfxPart.IsNULLOrEmpty() || parts[ i ].name == part.vfxPart )
            return &parts[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectDefinition::Serialize( CORE::CDataNode& domRootNode                          ,
                                     const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: Cannot write an invalid " << problem );
        return false;
    }

    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )              ||
         !domRootNode.SetAttribute( "id", id )                              ||
         !domRootNode.SetAttribute( "duration", duration )                  ||
         !domRootNode.SetAttribute( "looping", looping )                    )
        return false;
    if ( looping && 0 != loopCount && !domRootNode.SetAttribute( "loopCount", loopCount ) )
        return false;

    CORE::CDataNode* partsNode = domRootNode.AddChild( "parts", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == partsNode )
        return false;

    const SSpecialEffectPart defaults;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        const SSpecialEffectPart& part = parts[ i ];
        CORE::CDataNode* node = partsNode->AddChild( "part", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            return false;

        if ( !node->SetAttribute( "name", part.name )                                                   ||
             !node->SetAttribute( "kind", CORE::CString( PartKindToString( part.kind ) ) )              ||
             !node->SetAttribute( "effect", part.effect )                                               ||
             !node->SetAttribute( "startTime", part.startTime )                                         ||
             !node->SetAttribute( "attach", CORE::CString( CEffectDefinition::AttachToString( part.attach ) ) ) )
            return false;
        if ( !part.socket.IsNULLOrEmpty() && !node->SetAttribute( "socket", part.socket ) )
            return false;
        if ( part.offset.x != 0.0f || part.offset.y != 0.0f || part.offset.z != 0.0f )
        {
            CORE::CDataNode* offsetNode = node->AddChild( "offset", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == offsetNode )
                return false;
            const Float32 values[ 3 ] = { part.offset.x, part.offset.y, part.offset.z };
            for ( UInt32 v=0; v<3; ++v )
            {
                CORE::CDataNode* element = offsetNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
                if ( GUCEF_NULL == element )
                    return false;
                element->SetValue( CORE::CVariant( values[ v ] ) );
            }
        }
        if ( part.volume != defaults.volume && !node->SetAttribute( "volume", part.volume ) )
            return false;
        if ( part.pitch != defaults.pitch && !node->SetAttribute( "pitch", part.pitch ) )
            return false;
        if ( part.follow != defaults.follow && !node->SetAttribute( "follow", part.follow ) )
            return false;
        if ( SPECIALEFFECTPART_AFX != part.kind )
            continue;
        if ( !part.vfxPart.IsNULLOrEmpty() && !node->SetAttribute( "vfxPart", part.vfxPart ) )
            return false;
        if ( !part.layer.IsNULLOrEmpty() && !node->SetAttribute( "layer", part.layer ) )
            return false;
        if ( part.trigger != defaults.trigger && !node->SetAttribute( "trigger", CORE::CString( TriggerToString( part.trigger ) ) ) )
            return false;
        if ( 0 != part.maxPlaysPerUpdate && !node->SetAttribute( "maxPlaysPerUpdate", part.maxPlaysPerUpdate ) )
            return false;
        if ( 0.0f != part.clipStart && !node->SetAttribute( "clipStart", part.clipStart ) )
            return false;
        if ( !AUDIO::CAudioFxDefinition::WriteCurveNode( *node, "volumeOverAge", part.volumeOverAge ) ||
             !AUDIO::CAudioFxDefinition::WriteCurveNode( *node, "pitchOverAge", part.pitchOverAge ) ||
             !AUDIO::CAudioFxDefinition::WriteCurveNode( *node, "volumeOverTime", part.volumeOverTime ) ||
             !AUDIO::CAudioFxDefinition::WriteCurveNode( *node, "pitchOverTime", part.pitchOverTime ) ||
             !AUDIO::CAudioFxDefinition::WriteCurveNode( *node, "volumeAfterStop", part.volumeAfterStop ) )
            return false;
        if ( part.overrideAttenuation )
        {
            CORE::CDataNode* attenuationNode = node->AddChild( "attenuation", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == attenuationNode || !part.attenuation.Serialize( *attenuationNode ) )
                return false;
        }
        if ( part.overrideConcurrency )
        {
            if ( !node->SetAttribute( "maxInstances", part.maxInstances ) ||
                 !node->SetAttribute( "resolution", CORE::CString( AUDIO::CAudioFxDefinition::ResolutionToString( part.resolution ) ) ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectDefinition::Deserialize( const CORE::CDataNode& domRootNode                    ,
                                       const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckFormat( domRootNode ) )
        return false;

    CSpecialEffectDefinition parsed;
    parsed.id = ReadString( domRootNode, "id" );
    parsed.duration = ReadFloat( domRootNode, "duration", parsed.duration );
    parsed.looping = ReadBool( domRootNode, "looping", parsed.looping );
    parsed.loopCount = ReadUInt32( domRootNode, "loopCount", parsed.loopCount );

    const CORE::CDataNode* partsNode = domRootNode.FindChild( "parts" );
    if ( GUCEF_NULL != partsNode )
    {
        CORE::CDataNode::const_iterator i = partsNode->ConstBegin();
        while ( i != partsNode->ConstEnd() )
        {
            const CORE::CDataNode& node = *(*i);
            const CORE::CString where = PartWhere( parsed, parsed.parts.size() );
            SSpecialEffectPart part;

            part.name = ReadString( node, "name" );
            const CORE::CString kind = ReadString( node, "kind" );
            if ( !kind.IsNULLOrEmpty() && !StringToPartKind( kind, part.kind ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": the part kind \"" << kind << "\" is not known" );
                return false;
            }
            part.effect = ReadString( node, "effect" );
            part.startTime = ReadFloat( node, "startTime", part.startTime );
            const CORE::CString attach = ReadString( node, "attach" );
            if ( !attach.IsNULLOrEmpty() && !CEffectDefinition::StringToAttach( attach, part.attach ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": the attach \"" << attach << "\" is not known" );
                return false;
            }
            part.socket = ReadString( node, "socket" );
            const CORE::CDataNode* offsetNode = node.FindChild( "offset" );
            if ( GUCEF_NULL != offsetNode )
            {
                Float32 offset[ 3 ];
                if ( !ReadFloat3( *offsetNode, offset ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": the offset is not three numbers" );
                    return false;
                }
                part.offset = MATH::TFloat32Vector3D( offset[ 0 ], offset[ 1 ], offset[ 2 ] );
            }
            part.volume = ReadFloat( node, "volume", part.volume );
            part.pitch = ReadFloat( node, "pitch", part.pitch );
            part.follow = ReadBool( node, "follow", part.follow );
            part.vfxPart = ReadString( node, "vfxPart" );
            part.layer = ReadString( node, "layer" );
            const CORE::CString trigger = ReadString( node, "trigger" );
            if ( !trigger.IsNULLOrEmpty() && !StringToTrigger( trigger, part.trigger ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": the trigger \"" << trigger << "\" is not known" );
                return false;
            }
            part.maxPlaysPerUpdate = ReadUInt32( node, "maxPlaysPerUpdate", part.maxPlaysPerUpdate );
            part.clipStart = ReadFloat( node, "clipStart", part.clipStart );
            if ( !AUDIO::CAudioFxDefinition::ReadCurveNode( node, "volumeOverAge", part.volumeOverAge ) ||
                 !AUDIO::CAudioFxDefinition::ReadCurveNode( node, "pitchOverAge", part.pitchOverAge ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": a curve over the particle age is not valid" );
                return false;
            }
            if ( !AUDIO::CAudioFxDefinition::ReadCurveNode( node, "volumeOverTime", part.volumeOverTime ) ||
                 !AUDIO::CAudioFxDefinition::ReadCurveNode( node, "pitchOverTime", part.pitchOverTime ) ||
                 !AUDIO::CAudioFxDefinition::ReadCurveNode( node, "volumeAfterStop", part.volumeAfterStop ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": a curve over the time of the effect is not valid" );
                return false;
            }
            const CORE::CDataNode* attenuationNode = node.FindChild( "attenuation" );
            if ( GUCEF_NULL != attenuationNode )
            {
                part.overrideAttenuation = true;
                if ( !part.attenuation.Deserialize( *attenuationNode ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": the attenuation is not valid" );
                    return false;
                }
            }
            const CORE::CString resolution = ReadString( node, "resolution" );
            if ( !resolution.IsNULLOrEmpty() )
            {
                part.overrideConcurrency = true;
                part.maxInstances = ReadUInt32( node, "maxInstances", 0 );
                if ( !AUDIO::CAudioFxDefinition::StringToResolution( resolution, part.resolution ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: " << where << ": the resolution \"" << resolution << "\" is not known" );
                    return false;
                }
            }
            parsed.parts.push_back( part );
            ++i;
        }
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectDefinition: Invalid " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CSpecialEffectDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CSpecialEffectDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSpecialEffectDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRE::CSpecialEffectDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CSpecialEffectDefinition::PartKindToString( TSpecialEffectPartKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case SPECIALEFFECTPART_VFX:     return "vfx";
        case SPECIALEFFECTPART_AFX:     return "afx";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectDefinition::StringToPartKind( const CORE::CString& str, TSpecialEffectPartKind& kind )
{GUCEF_TRACE;

    const CORE::CString lower = str.Lowercase();
    for ( UInt32 k=0; k<(UInt32) SPECIALEFFECTPART_COUNT; ++k )
    {
        if ( lower == CORE::CString( PartKindToString( (TSpecialEffectPartKind) k ) ) )
        {
            kind = (TSpecialEffectPartKind) k;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CSpecialEffectDefinition::TriggerToString( TSpecialEffectTrigger trigger )
{GUCEF_TRACE;

    switch ( trigger )
    {
        case SPECIALEFFECTTRIGGER_START:           return "start";
        case SPECIALEFFECTTRIGGER_PER_PARTICLE:    return "perParticle";
        case SPECIALEFFECTTRIGGER_PERSISTENT:      return "persistent";
        default:                                   return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectDefinition::StringToTrigger( const CORE::CString& str, TSpecialEffectTrigger& trigger )
{GUCEF_TRACE;

    const CORE::CString lower = str.Lowercase();
    for ( UInt32 t=0; t<(UInt32) SPECIALEFFECTTRIGGER_COUNT; ++t )
    {
        if ( lower == CORE::CString( TriggerToString( (TSpecialEffectTrigger) t ) ).Lowercase() )
        {
            trigger = (TSpecialEffectTrigger) t;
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

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
