/*
 *  AssetWorkbenchLib: the layers of an effect definition (.gupvfx) as a form: a list of layers and the property inspector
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

#include <stdio.h>

#include <Ogre.h>
#include <OgreParticleSystemManager.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#include "AssetWorkbenchLib_CEffectLayerForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CEffectLayerForm::EffectListChangedEvent = "GUCEF::ASSETWORKBENCH::CEffectLayerForm::EffectListChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CEffectDefinition TDefinition;
typedef PLUGINGLUE::OGRE::SEffectLayer TLayer;
typedef GUI::CPropertyRowDescriptor TDescriptor;
typedef GUI::CPropertyInspectorForm::TDescriptorMap TDescriptorMap;

const char* const ButtonNames[] = { "Add", "Remove", "Duplicate", "Up", "Down", "New", "Save", "SaveAs" };
const UInt32 ButtonCount = 8;
const char* const NewEffectId = "new_effect";
const char* const DefaultParticleTemplate = "fx/Particle";
const char* const DefaultMesh = "fx_shell.mesh";

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const char* name, const char* text, const char* position, const char* size, const CORE::CString& tooltip )
{
    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
    return button;
}

CORE::CString
FloatText( Float32 value )
{
    char buffer[ 40 ];
    snprintf( buffer, sizeof( buffer ), "%.6g", (double) value );
    return buffer;
}

CORE::CString
BoolText( bool value )
{
    return value ? "true" : "false";
}

bool
ReadFloat( const CORE::CString& text, Float32& value, CORE::CString& problem )
{
    Float64 number = 0.0;
    if ( !GUI::CPropertyRowDescriptor::TextToNumber( text.Trim( true ).Trim( false ), number ) )
    {
        problem = "\"" + text + "\" is not a number";
        return false;
    }
    value = (Float32) number;
    return true;
}

bool
ReadUInt( const CORE::CString& text, UInt32& value, CORE::CString& problem )
{
    Float64 number = 0.0;
    if ( !GUI::CPropertyRowDescriptor::TextToNumber( text.Trim( true ).Trim( false ), number ) || number < 0.0 || number > 4294967000.0 )
    {
        problem = "\"" + text + "\" is not a whole number of at least 0";
        return false;
    }
    value = (UInt32) ( number + 0.5 );
    return true;
}

bool
ReadInt( const CORE::CString& text, Int32& value, CORE::CString& problem )
{
    Float64 number = 0.0;
    if ( !GUI::CPropertyRowDescriptor::TextToNumber( text.Trim( true ).Trim( false ), number ) || number < -2147483000.0 || number > 2147483000.0 )
    {
        problem = "\"" + text + "\" is not a whole number";
        return false;
    }
    value = (Int32) ( number < 0.0 ? number - 0.5 : number + 0.5 );
    return true;
}

bool
ReadBool( const CORE::CString& text, bool& value, CORE::CString& problem )
{
    const CORE::CString t = text.Trim( true ).Trim( false ).Lowercase();
    if ( "true" == t || "1" == t || "yes" == t )
        value = true;
    else
    if ( "false" == t || "0" == t || "no" == t )
        value = false;
    else
    {
        problem = "\"" + text + "\" is not true or false";
        return false;
    }
    return true;
}

/** "a, b, c": exactly 'count' numbers */
bool
ReadNumbers( const CORE::CString& text, Float32* values, UInt32 count, CORE::CString& problem )
{
    const CORE::CString::StringVector parts = text.ReplaceChar( ',', ' ' ).ParseElements( ' ', false );
    if ( parts.size() != count )
    {
        problem = "\"" + text + "\" needs " + CORE::UInt32ToString( count ) + " numbers separated by commas";
        return false;
    }
    for ( UInt32 i=0; i<count; ++i )
        if ( !ReadFloat( parts[ i ], values[ i ], problem ) )
            return false;
    return true;
}

CORE::CString
UniqueLayerName( const TDefinition& definition, const CORE::CString& base )
{
    CORE::CString name = base;
    for ( UInt32 n=2; GUCEF_NULL != definition.FindLayer( name ) && n<10000; ++n )
        name = base + CORE::UInt32ToString( n );
    return name;
}

/** The first particle template Ogre knows (the scripts of the mounted packs); a placeholder name when there is none */
CORE::CString
FirstParticleTemplate( void )
{
    if ( GUCEF_NULL == Ogre::ParticleSystemManager::getSingletonPtr() )
        return DefaultParticleTemplate;
    try
    {
        Ogre::ParticleSystemManager::ParticleSystemTemplateIterator templates = Ogre::ParticleSystemManager::getSingleton().getTemplateIterator();
        if ( templates.hasMoreElements() )
            return templates.peekNextKey().c_str();
    }
    catch ( const Ogre::Exception& )
    {
    }
    return DefaultParticleTemplate;
}

CORE::CString
LayerKindName( PLUGINGLUE::OGRE::TEffectLayerKind kind )
{
    return TDefinition::LayerKindToString( kind );
}

/** Adds an attribute to a node of the data of the inspector, with its descriptor under the path "<prefix>@<name>" */
void
Field( CORE::CDataNode& node, TDescriptorMap& descriptors, const CORE::CString& prefix, const char* name, const CORE::CString& value, const TDescriptor& descriptor, const char* tooltip )
{
    node.SetAttribute( CORE::CString( name ), value );
    descriptors[ prefix + "@" + name ] = descriptor.WithTooltip( tooltip );
}

TDescriptor
NumberField( void )
{
    return TDescriptor::Number( -1 );
}

TDescriptor
WholeField( void )
{
    return TDescriptor::Number( 0 );
}

CORE::CString::StringVector
Names( const char* const* names, UInt32 count )
{
    CORE::CString::StringVector result;
    for ( UInt32 i=0; i<count; ++i )
        result.push_back( names[ i ] );
    return result;
}

void
WriteEffectFields( const TDefinition& definition, CORE::CDataNode& root, TDescriptorMap& descriptors )
{
    const CORE::CString none;
    Field( root, descriptors, none, "id", definition.id, TDescriptor::Text(), "The name the effect is played by; unique in the library" );
    Field( root, descriptors, none, "duration", FloatText( definition.duration ), NumberField().WithUnit( "s" ), "Seconds the layers play; 0 or less: until stopped" );
    Field( root, descriptors, none, "looping", BoolText( definition.looping ), TDescriptor::Boolean(), "Restarts after its duration" );
    Field( root, descriptors, none, "fadeOutTime", FloatText( definition.fadeOutTime ), NumberField().WithUnit( "s" ), "Seconds a stop that is not immediate takes: emitters off, alpha to 0" );
    Field( root, descriptors, none, "priority", CORE::Int32ToString( definition.priority ), WholeField(), "Higher wins when the budget is exceeded" );
    Field( root, descriptors, none, "neverEvict", BoolText( definition.neverEvict ), TDescriptor::Boolean(), "The budget never stops it (gameplay telegraphs)" );
    Field( root, descriptors, none, "category", definition.category, TDescriptor::Text(), "The budget category: status, aoe, tower, feedback ..." );
    Field( root, descriptors, none, "lodDistance", FloatText( definition.lodDistance ), NumberField().WithUnit( "m" ), "Beyond this camera distance only icon and tint layers play; 0 or less: no LOD" );
    Field( root, descriptors, none, "cullDistance", FloatText( definition.cullDistance ), NumberField().WithUnit( "m" ), "Beyond this camera distance nothing plays; 0 or less: never" );
}

void
WriteLayerFields( const TLayer& layer, CORE::CDataNode& root, TDescriptorMap& descriptors )
{
    const CORE::CString none;
    CORE::CString::StringVector kinds;
    for ( UInt32 k=0; k<(UInt32) PLUGINGLUE::OGRE::EFFECTLAYERKIND_COUNT; ++k )
        kinds.push_back( LayerKindName( (PLUGINGLUE::OGRE::TEffectLayerKind) k ) );
    CORE::CString::StringVector attaches;
    for ( UInt32 a=0; a<(UInt32) PLUGINGLUE::OGRE::EFFECTATTACH_COUNT; ++a )
        attaches.push_back( TDefinition::AttachToString( (PLUGINGLUE::OGRE::TEffectAttach) a ) );
    CORE::CString::StringVector orients;
    for ( UInt32 o=0; o<(UInt32) PLUGINGLUE::OGRE::EFFECTORIENT_COUNT; ++o )
        orients.push_back( TDefinition::OrientToString( (PLUGINGLUE::OGRE::TEffectOrient) o ) );

    Field( root, descriptors, none, "name", layer.name, TDescriptor::Text(), "Unique within the effect" );
    Field( root, descriptors, none, "kind", LayerKindName( layer.kind ), TDescriptor::Choice( kinds ), "What the layer draws; the fields below the common ones are those of the kind" );
    Field( root, descriptors, none, "attach", TDefinition::AttachToString( layer.attach ), TDescriptor::Choice( attaches ), "socket: on a socket of the target; ground: on its ground point; world: where it was when the effect started" );
    Field( root, descriptors, none, "socket", layer.socket, TDescriptor::Text(), "The socket of the target (attach socket); empty: its base node" );
    Field( root, descriptors, none, "orient", TDefinition::OrientToString( layer.orient ), TDescriptor::Choice( orients ), "Which way the layer points. attach: the socket's (bone) way; world: the world axes, up stays up; facing: the target's heading; aim: -Z toward the aim point of the play or the first beam target" );
    Field( root, descriptors, none, "offset", FloatText( layer.offset.x ) + ", " + FloatText( layer.offset.y ) + ", " + FloatText( layer.offset.z ), TDescriptor::Vector( 3 ), "In the orient frame, before the rotation" );
    Field( root, descriptors, none, "rotation", FloatText( layer.rotation.x ) + ", " + FloatText( layer.rotation.y ) + ", " + FloatText( layer.rotation.z ), TDescriptor::Vector( 3 ), "Degrees about X, Y and Z of the orient frame, applied as yaw (Y), then pitch (X), then roll (Z)" );
    Field( root, descriptors, none, "worldSpace", BoolText( layer.worldSpace ), TDescriptor::Boolean(), "Particles and trails stay where they were emitted" );
    Field( root, descriptors, none, "startTime", FloatText( layer.startTime ), NumberField().WithUnit( "s" ), "Seconds after the effect starts" );
    Field( root, descriptors, none, "duration", FloatText( layer.duration ), NumberField().WithUnit( "s" ), "Seconds the layer plays; 0 or less: until the effect ends" );
    Field( root, descriptors, none, "material", layer.material, TDescriptor::Text(), "The material of a beam, trail, decal, icon or shell" );
    Field( root, descriptors, none, "colour", CEffectLayerForm::FormatColour( layer.colour ), TDescriptor::Vector( 4 ), "r, g, b, a of 0 to 1; multiplies the material, the tint colour of a tint layer" );
    Field( root, descriptors, none, "size", FloatText( layer.size ), NumberField(), "Beam and trail width, decal radius, icon size, shell and particle scale" );
    Field( root, descriptors, none, "scaleWithTarget", BoolText( layer.scaleWithTarget ), TDescriptor::Boolean(), "The size is in units of the bounding radius of the target" );
    Field( root, descriptors, none, "scaleCurve", CEffectLayerForm::FormatCurve( layer.scaleCurve ), TDescriptor::Text(), "The size factor over the layer time 0 to 1: t:v, t:v (at most 8 points)" );
    Field( root, descriptors, none, "alphaCurve", CEffectLayerForm::FormatCurve( layer.alphaCurve ), TDescriptor::Text(), "The alpha factor over the layer time 0 to 1: t:v, t:v (at most 8 points)" );

    const CORE::CString prefix = LayerKindName( layer.kind );
    CORE::CDataNode* group = root.AddChild( prefix );
    if ( GUCEF_NULL == group )
        return;
    switch ( layer.kind )
    {
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_PARTICLE:
            Field( *group, descriptors, prefix, "particleTemplate", layer.particleTemplate, TDescriptor::Text(), "The particle template of the Ogre particle scripts" );
            Field( *group, descriptors, prefix, "particlePrewarm", FloatText( layer.particlePrewarm ), NumberField().WithUnit( "s" ), "Seconds the system starts as if it had been emitting; 0: none" );
            break;
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_BEAM:
            Field( *group, descriptors, prefix, "beamSegments", CORE::UInt32ToString( layer.beamSegments ), WholeField(), "Segments per hop" );
            Field( *group, descriptors, prefix, "beamJitter", FloatText( layer.beamJitter ), NumberField(), "Sideways amplitude in world units" );
            Field( *group, descriptors, prefix, "beamJitterRate", FloatText( layer.beamJitterRate ), NumberField(), "Noise cells per second" );
            Field( *group, descriptors, prefix, "beamMaxHops", CORE::UInt32ToString( layer.beamMaxHops ), WholeField(), "Chain lightning: the targets it jumps to in order, at most this many" );
            break;
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_TRAIL:
            Field( *group, descriptors, prefix, "trailLength", FloatText( layer.trailLength ), NumberField(), "World units" );
            Field( *group, descriptors, prefix, "trailElements", CORE::UInt32ToString( layer.trailElements ), WholeField(), "At least 2" );
            break;
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_GROUNDDECAL:
            Field( *group, descriptors, prefix, "decalUsePlayRadius", BoolText( layer.decalUsePlayRadius ), TDescriptor::Boolean(), "The radius comes from the play parameters" );
            Field( *group, descriptors, prefix, "fillMaterial", layer.fillMaterial, TDescriptor::Text(), "Telegraph fill: a second, inner quad of this material; empty: none" );
            Field( *group, descriptors, prefix, "fillCurve", CEffectLayerForm::FormatCurve( layer.fillCurve ), TDescriptor::Text(), "The radius of the fill quad over the layer time, 0 to 1: t:v, t:v" );
            break;
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_ICON:
            Field( *group, descriptors, prefix, "iconCell", CORE::UInt32ToString( layer.iconCell ), WholeField(), "The cell in the atlas of the material, row by row" );
            Field( *group, descriptors, prefix, "iconColumns", CORE::UInt32ToString( layer.iconColumns ), WholeField(), "Columns of the atlas, at least 1" );
            Field( *group, descriptors, prefix, "iconRows", CORE::UInt32ToString( layer.iconRows ), WholeField(), "Rows of the atlas, at least 1" );
            Field( *group, descriptors, prefix, "iconShowStacks", BoolText( layer.iconShowStacks ), TDescriptor::Boolean(), "Shows the stack count of the play parameters next to the icon" );
            Field( *group, descriptors, prefix, "iconDigitCell", CORE::UInt32ToString( layer.iconDigitCell ), WholeField(), "The atlas cell of the digit 0; 1 to 9 follow it" );
            break;
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_TINT:
            Field( *group, descriptors, prefix, "tintStrength", FloatText( layer.tintStrength ), TDescriptor::NumberInRange( 0.0, 1.0, -1 ), "How far the colour of the target moves to the tint colour" );
            Field( *group, descriptors, prefix, "tintFlashRate", FloatText( layer.tintFlashRate ), NumberField(), "Pulses per second; 0: steady" );
            Field( *group, descriptors, prefix, "tintPriority", CORE::Int32ToString( layer.tintPriority ), WholeField(), "Of the tints that play on a target the highest wins" );
            Field( *group, descriptors, prefix, "tintDissolveCurve", CEffectLayerForm::FormatCurve( layer.tintDissolveCurve ), TDescriptor::Text(), "Dissolve over the layer time, 0 to 1: t:v, t:v; empty: none" );
            break;
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_MESHSHELL:
            Field( *group, descriptors, prefix, "mesh", layer.mesh, TDescriptor::Text(), "The mesh around the target" );
            break;
        case PLUGINGLUE::OGRE::EFFECTLAYERKIND_LIGHT:
            Field( *group, descriptors, prefix, "lightRange", FloatText( layer.lightRange ), NumberField(), "World units" );
            Field( *group, descriptors, prefix, "lightFlicker", FloatText( layer.lightFlicker ), TDescriptor::NumberInRange( 0.0, 1.0, -1 ), "0 to 1 of the intensity" );
            Field( *group, descriptors, prefix, "lightFlickerRate", FloatText( layer.lightFlickerRate ), NumberField(), "Noise cells per second" );
            break;
        default:
            break;
    }
}

/** The part of a path after the '@'; 'prefix' receives the part before it */
CORE::CString
SplitPath( const CORE::CString& path, CORE::CString& prefix )
{
    const Int32 at = path.HasChar( '@' );
    if ( at < 0 )
    {
        prefix = path;
        return CORE::CString::Empty;
    }
    prefix = path.SubstrFromRange( 0, (UInt32) at );
    return path.SubstrFromRange( (UInt32) at + 1, path.Length() );
}

bool
ApplyEffectValue( TDefinition& definition, const CORE::CString& path, const CORE::CString& value, CORE::CString& problem )
{
    CORE::CString prefix;
    const CORE::CString member = SplitPath( path, prefix );
    if ( !prefix.IsNULLOrEmpty() || member.IsNULLOrEmpty() )
    {
        problem = "\"" + path + "\" is not a field of the effect";
        return false;
    }
    if ( "id" == member )
        definition.id = value.Trim( true ).Trim( false );
    else
    if ( "duration" == member )
        return ReadFloat( value, definition.duration, problem );
    else
    if ( "looping" == member )
        return ReadBool( value, definition.looping, problem );
    else
    if ( "fadeOutTime" == member )
        return ReadFloat( value, definition.fadeOutTime, problem );
    else
    if ( "priority" == member )
        return ReadInt( value, definition.priority, problem );
    else
    if ( "neverEvict" == member )
        return ReadBool( value, definition.neverEvict, problem );
    else
    if ( "category" == member )
        definition.category = value;
    else
    if ( "lodDistance" == member )
        return ReadFloat( value, definition.lodDistance, problem );
    else
    if ( "cullDistance" == member )
        return ReadFloat( value, definition.cullDistance, problem );
    else
    {
        problem = "\"" + path + "\" is not a field of the effect";
        return false;
    }
    return true;
}

bool
ApplyLayerValue( TLayer& layer, const CORE::CString& path, const CORE::CString& value, CORE::CString& problem )
{
    CORE::CString prefix;
    const CORE::CString member = SplitPath( path, prefix );
    if ( member.IsNULLOrEmpty() || ( !prefix.IsNULLOrEmpty() && prefix != LayerKindName( layer.kind ) ) )
    {
        problem = "\"" + path + "\" is not a field of this layer";
        return false;
    }
    const bool ofKind = !prefix.IsNULLOrEmpty();
    if ( !ofKind )
    {
        if ( "name" == member )
        {
            layer.name = value.Trim( true ).Trim( false );
            return true;
        }
        if ( "kind" == member )
        {
            PLUGINGLUE::OGRE::TEffectLayerKind kind = layer.kind;
            if ( !TDefinition::StringToLayerKind( value, kind ) )
            {
                problem = "\"" + value + "\" is not a kind of layer";
                return false;
            }
            layer.kind = kind;
            // the members a kind needs
            if ( PLUGINGLUE::OGRE::EFFECTLAYERKIND_PARTICLE == kind && layer.particleTemplate.IsNULLOrEmpty() )
                layer.particleTemplate = FirstParticleTemplate();
            if ( PLUGINGLUE::OGRE::EFFECTLAYERKIND_MESHSHELL == kind && layer.mesh.IsNULLOrEmpty() )
                layer.mesh = DefaultMesh;
            return true;
        }
        if ( "attach" == member )
        {
            PLUGINGLUE::OGRE::TEffectAttach attach = layer.attach;
            if ( !TDefinition::StringToAttach( value, attach ) )
            {
                problem = "\"" + value + "\" is not an attach";
                return false;
            }
            layer.attach = attach;
            return true;
        }
        if ( "socket" == member ) { layer.socket = value; return true; }
        if ( "orient" == member )
        {
            PLUGINGLUE::OGRE::TEffectOrient orient = layer.orient;
            if ( !TDefinition::StringToOrient( value, orient ) )
            {
                problem = "\"" + value + "\" is not an orient";
                return false;
            }
            layer.orient = orient;
            return true;
        }
        if ( "rotation" == member )
        {
            Float32 v[ 3 ];
            if ( !ReadNumbers( value, v, 3, problem ) )
                return false;
            layer.rotation = MATH::TFloat32Vector3D( v[ 0 ], v[ 1 ], v[ 2 ] );
            return true;
        }
        if ( "offset" == member )
        {
            Float32 v[ 3 ];
            if ( !ReadNumbers( value, v, 3, problem ) )
                return false;
            layer.offset = MATH::TFloat32Vector3D( v[ 0 ], v[ 1 ], v[ 2 ] );
            return true;
        }
        if ( "worldSpace" == member ) return ReadBool( value, layer.worldSpace, problem );
        if ( "startTime" == member ) return ReadFloat( value, layer.startTime, problem );
        if ( "duration" == member ) return ReadFloat( value, layer.duration, problem );
        if ( "material" == member ) { layer.material = value; return true; }
        if ( "colour" == member )
        {
            Float32 c[ 4 ];
            if ( !ReadNumbers( value, c, 4, problem ) )
                return false;
            layer.colour = MATH::TFloat32LinearColour( c[ 0 ], c[ 1 ], c[ 2 ], c[ 3 ] );
            return true;
        }
        if ( "size" == member ) return ReadFloat( value, layer.size, problem );
        if ( "scaleWithTarget" == member ) return ReadBool( value, layer.scaleWithTarget, problem );
        if ( "scaleCurve" == member ) return CEffectLayerForm::ParseCurve( value, layer.scaleCurve, problem );
        if ( "alphaCurve" == member ) return CEffectLayerForm::ParseCurve( value, layer.alphaCurve, problem );
        problem = "\"" + path + "\" is not a field of this layer";
        return false;
    }

    if ( "particleTemplate" == member ) { layer.particleTemplate = value; return true; }
    if ( "particlePrewarm" == member ) return ReadFloat( value, layer.particlePrewarm, problem );
    if ( "beamSegments" == member ) return ReadUInt( value, layer.beamSegments, problem );
    if ( "beamJitter" == member ) return ReadFloat( value, layer.beamJitter, problem );
    if ( "beamJitterRate" == member ) return ReadFloat( value, layer.beamJitterRate, problem );
    if ( "beamMaxHops" == member ) return ReadUInt( value, layer.beamMaxHops, problem );
    if ( "trailLength" == member ) return ReadFloat( value, layer.trailLength, problem );
    if ( "trailElements" == member ) return ReadUInt( value, layer.trailElements, problem );
    if ( "decalUsePlayRadius" == member ) return ReadBool( value, layer.decalUsePlayRadius, problem );
    if ( "fillMaterial" == member ) { layer.fillMaterial = value; return true; }
    if ( "fillCurve" == member ) return CEffectLayerForm::ParseCurve( value, layer.fillCurve, problem );
    if ( "iconCell" == member ) return ReadUInt( value, layer.iconCell, problem );
    if ( "iconColumns" == member ) return ReadUInt( value, layer.iconColumns, problem );
    if ( "iconRows" == member ) return ReadUInt( value, layer.iconRows, problem );
    if ( "iconShowStacks" == member ) return ReadBool( value, layer.iconShowStacks, problem );
    if ( "iconDigitCell" == member ) return ReadUInt( value, layer.iconDigitCell, problem );
    if ( "tintStrength" == member ) return ReadFloat( value, layer.tintStrength, problem );
    if ( "tintFlashRate" == member ) return ReadFloat( value, layer.tintFlashRate, problem );
    if ( "tintPriority" == member ) return ReadInt( value, layer.tintPriority, problem );
    if ( "tintDissolveCurve" == member ) return CEffectLayerForm::ParseCurve( value, layer.tintDissolveCurve, problem );
    if ( "mesh" == member ) { layer.mesh = value; return true; }
    if ( "lightRange" == member ) return ReadFloat( value, layer.lightRange, problem );
    if ( "lightFlicker" == member ) return ReadFloat( value, layer.lightFlicker, problem );
    if ( "lightFlickerRate" == member ) return ReadFloat( value, layer.lightFlickerRate, problem );
    problem = "\"" + path + "\" is not a field of this layer";
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CEffectLayerForm::RegisterEvents( void )
{GUCEF_TRACE;

    EffectListChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CEffectLayerForm::CEffectLayerForm( CWorkbenchShell& shell )
    : GUI::CFormEx()
    , m_shell( shell )
    , m_preview( shell.GetEffectPreview() )
    , m_inspector( GUCEF_NULL )
    , m_edit()
    , m_basis()
    , m_selected( -1 )
    , m_hasEffect( false )
    , m_modified( false )
    , m_updating( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CEffectLayerForm::~CEffectLayerForm()
{GUCEF_TRACE;

    GUCEF_DELETE m_inspector;
    m_inspector = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CEffectLayerForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CEffectLayerForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectLayerForm::FormatCurve( const PLUGINGLUE::OGRE::TEffectCurve& curve )
{GUCEF_TRACE;

    CORE::CString text;
    for ( UInt32 i=0; i<curve.GetPointCount(); ++i )
        text += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + FloatText( curve.GetPointX( i ) ) + ":" + FloatText( curve.GetPointY( i ) );
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::ParseCurve( const CORE::CString& text, PLUGINGLUE::OGRE::TEffectCurve& curve, CORE::CString& problem )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::TEffectCurve parsed;
    const CORE::CString::StringVector points = text.ParseElements( ',', false );
    for ( size_t i=0; i<points.size(); ++i )
    {
        const CORE::CString point = points[ i ].Trim( true ).Trim( false );
        if ( point.IsNULLOrEmpty() )
            continue;
        const CORE::CString::StringVector pair = point.ParseElements( ':', true );
        Float32 t = 0.0f;
        Float32 v = 0.0f;
        CORE::CString reason;
        if ( 2 != pair.size() || !ReadFloat( pair[ 0 ], t, reason ) || !ReadFloat( pair[ 1 ], v, reason ) )
        {
            problem = "the curve point \"" + point + "\" is not t:v";
            return false;
        }
        if ( !parsed.AddPoint( t, v ) )
        {
            problem = "a curve holds at most 8 points";
            return false;
        }
    }
    curve = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectLayerForm::FormatColour( const MATH::TFloat32LinearColour& colour )
{GUCEF_TRACE;

    return FloatText( colour.r ) + ", " + FloatText( colour.g ) + ", " + FloatText( colour.b ) + ", " + FloatText( colour.a );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectLayerForm::FormatVector( const MATH::TFloat32Vector3D& vector )
{GUCEF_TRACE;

    return FloatText( vector.x ) + ", " + FloatText( vector.y ) + ", " + FloatText( vector.z );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "EffectLayers", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,4", "1,-16 0,22" );
    Set( title, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( title, GUI::EWidgetProperty_Tooltip, "The effect that plays: its id, and a * while it has changes that are not saved" );
    CORE::CDataNode* layers = GUI::CFormLayout::AddWidgetNode( *root, "Listbox", "Layers", "0,8 0,28", "1,-16 0,110" );
    Set( layers, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( layers, GUI::EWidgetProperty_Tooltip, "The layers of the effect; the first row is the effect itself. Select one to edit its fields" );
    CORE::CDataNode* kind = GUI::CFormLayout::AddWidgetNode( *root, "Combobox", "Kind", "0,8 0,144", "0.5,-12 0,28" );
    Set( kind, GUI::EWidgetProperty_Tooltip, "The kind of layer that Add makes" );
    AddButton( *root, "Add", "Add", "0.5,4 0,144", "0.5,-12 0,28", "Adds a layer of this kind below the selected layer" );
    AddButton( *root, "Remove", "Remove", "0,8 0,176", "0.25,-8 0,28", "Removes the selected layer" );
    AddButton( *root, "Duplicate", "Copy", "0.25,2 0,176", "0.25,-4 0,28", "Duplicates the selected layer" );
    AddButton( *root, "Up", "Up", "0.5,2 0,176", "0.25,-4 0,28", "Moves the selected layer up" );
    AddButton( *root, "Down", "Down", "0.75,2 0,176", "0.25,-10 0,28", "Moves the selected layer down" );
    GUI::CFormLayout::AddWidgetNode( *root, "Panel", "Properties", "0,0 0,208", "1,0 1,-120" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,8 1,-116", "1,-16 0,34" );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* path = GUI::CFormLayout::AddWidgetNode( *root, "Editbox", "Path", "0,8 1,-78", "1,-16 0,30" );
    Set( path, GUI::EWidgetProperty_Tooltip, "The VFS path of the .gupvfx file Save as writes to" );
    AddButton( *root, "New", "New", "0,8 1,-42", "0.333,-12 0,30", "A new effect with one particle layer" );
    AddButton( *root, "Save", "Save", "0.333,4 1,-42", "0.333,-8 0,30", "Writes the effect to its file (the path below when it has none)" );
    AddButton( *root, "SaveAs", "Save as", "0.667,0 1,-42", "0.333,-8 0,30", "Writes the effect to the path below" );
    if ( !LoadLayout( layout ) )
        return false;
    Sync();
    return GUCEF_NULL != m_inspector;
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CEffectLayerForm::OnButtonActivated );
    for ( UInt32 i=0; i<ButtonCount; ++i )
    {
        GUI::CWidget* widget = GetWidget( ButtonNames[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CListbox* list = GetWidgetAs< GUI::CListbox >( "Layers" );
    if ( GUCEF_NULL != list )
    {
        TEventCallback selectCallback( this, &CEffectLayerForm::OnLayerSelected );
        SubscribeTo( list, GUI::CListbox::SelectionChangedEvent, selectCallback );
    }
    GUI::CWidget* kind = GetWidget( "Kind" );
    if ( GUCEF_NULL != kind )
    {
        CORE::CString items;
        for ( UInt32 k=0; k<(UInt32) PLUGINGLUE::OGRE::EFFECTLAYERKIND_COUNT; ++k )
            items += ( 0 == k ? CORE::CString::Empty : CORE::CString( "\n" ) ) + LayerKindName( (PLUGINGLUE::OGRE::TEffectLayerKind) k );
        kind->SetProperty( GUI::EWidgetProperty_Items, items );
        kind->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, 0 );
    }

    GUI::CWidget* host = GetWidget( "Properties" );
    if ( GUCEF_NULL != host && GUCEF_NULL == m_inspector )
    {
        m_inspector = GUCEF_NEW GUI::CPropertyInspectorForm( GetContext() );
        if ( !m_inspector->Build( host ) )
        {
            GUCEF_DELETE m_inspector;
            m_inspector = GUCEF_NULL;
        }
        else
        {
            const char* const unused[] = { "Apply", "Revert" };
            for ( UInt32 u=0; u<2; ++u )
            {
                GUI::CWidget* widget = m_inspector->GetWidget( unused[ u ] );
                if ( GUCEF_NULL != widget )
                    widget->SetBoolProperty( GUI::EWidgetProperty_Visible, false );
            }
            TEventCallback changed( this, &CEffectLayerForm::OnPropertyChanged );
            SubscribeTo( m_inspector, GUI::CPropertyInspectorForm::PropertyChangedEvent, changed );
        }
    }
}

/*-------------------------------------------------------------------------*/

GUI::CPropertyInspectorForm*
CEffectLayerForm::GetInspector( void ) const
{GUCEF_TRACE;

    return m_inspector;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::Sync( void )
{GUCEF_TRACE;

    const PLUGINGLUE::OGRE::TEffectDefinitionPtr& current = m_preview.GetEffect();
    if ( current.GetPointerAlways() == m_basis.GetPointerAlways() && m_hasEffect == !current.IsNULL() )
        return false;
    TakeSelectedEffect();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::TakeSelectedEffect( void )
{GUCEF_TRACE;

    m_basis = m_preview.GetEffect();
    m_hasEffect = !m_basis.IsNULL();
    m_edit = m_hasEffect ? *m_basis : TDefinition();
    m_selected = -1;
    m_modified = false;
    ShowLayers();
    ShowProperties();
    ShowHeader();
    SuggestPath();
    SetStatus( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::HasEffect( void ) const
{GUCEF_TRACE;

    return m_hasEffect;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::CEffectDefinition&
CEffectLayerForm::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_edit;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::IsModified( void ) const
{GUCEF_TRACE;

    return m_modified;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectLayerForm::GetLayerCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_edit.layers.size();
}

/*-------------------------------------------------------------------------*/

Int32
CEffectLayerForm::GetSelectedLayer( void ) const
{GUCEF_TRACE;

    return m_selected;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::SelectLayer( Int32 index )
{GUCEF_TRACE;

    if ( !m_hasEffect || index < -1 || index >= (Int32) m_edit.layers.size() )
        return false;
    if ( index == m_selected )
        return true;
    m_selected = index;
    ShowLayers();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectLayerForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CEffectLayerForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectLayerForm::GetPath( void ) const
{GUCEF_TRACE;

    GUI::CWidget* path = const_cast< CEffectLayerForm* >( this )->GetWidget( "Path" );
    return GUCEF_NULL != path ? path->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::SetPath( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    GUI::CWidget* path = GetWidget( "Path" );
    if ( GUCEF_NULL != path )
        path->SetProperty( GUI::EWidgetProperty_Text, vfsPath );
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::SuggestPath( void )
{GUCEF_TRACE;

    if ( !m_hasEffect )
    {
        SetPath( CORE::CString::Empty );
        return;
    }
    CORE::CString path = m_preview.GetPathOf( m_edit.id );
    const CAssetMounter& mounter = m_shell.GetMounter();
    for ( UInt32 m=0; path.IsNULLOrEmpty() && m<mounter.GetMountCount(); ++m )
    {
        const CAssetMounter::SMount& mount = mounter.GetMount( m );
        if ( !mount.storeLocation && !mount.remote )
            path = mount.mountPoint + "/" + m_edit.id + "." + TDefinition::FileExtension;
    }
    SetPath( path );
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::ShowHeader( void )
{GUCEF_TRACE;

    GUI::CWidget* title = GetWidget( "Title" );
    if ( GUCEF_NULL == title )
        return;
    title->SetProperty( GUI::EWidgetProperty_Text, m_hasEffect ? "Effect: " + m_edit.id + ( m_modified ? " *" : "" ) : CORE::CString( "No effect selected" ) );
    const char* const enabledButtons[] = { "Add", "Remove", "Duplicate", "Up", "Down", "New", "Save", "SaveAs" };
    for ( UInt32 i=0; i<ButtonCount; ++i )
    {
        GUI::CWidget* button = GetWidget( enabledButtons[ i ] );
        if ( GUCEF_NULL == button )
            continue;
        bool enabled = m_hasEffect || CORE::CString( "New" ) == enabledButtons[ i ];
        const bool layerRow = m_selected >= 0;
        if ( CORE::CString( "Remove" ) == enabledButtons[ i ] || CORE::CString( "Duplicate" ) == enabledButtons[ i ] )
            enabled = enabled && layerRow;
        if ( CORE::CString( "Up" ) == enabledButtons[ i ] )
            enabled = enabled && layerRow && m_selected > 0;
        if ( CORE::CString( "Down" ) == enabledButtons[ i ] )
            enabled = enabled && layerRow && m_selected + 1 < (Int32) m_edit.layers.size();
        button->SetEnabled( enabled );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::ShowLayers( void )
{GUCEF_TRACE;

    GUI::CListbox* list = GetWidgetAs< GUI::CListbox >( "Layers" );
    if ( GUCEF_NULL == list )
        return;
    CORE::CString::StringVector lines;
    if ( m_hasEffect )
    {
        lines.push_back( "(effect) " + m_edit.id );
        for ( size_t i=0; i<m_edit.layers.size(); ++i )
            lines.push_back( CORE::UInt32ToString( (UInt32) i + 1 ) + ". " + m_edit.layers[ i ].name + " (" + LayerKindName( m_edit.layers[ i ].kind ) + ")" );
    }
    m_updating = true;
    list->SetItems( lines );
    list->SetSelectedIndex( m_hasEffect ? m_selected + 1 : -1 );
    m_updating = false;
    ShowHeader();
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::ShowProperties( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_inspector )
        return;
    CORE::CDataNode data;
    TDescriptorMap descriptors;
    if ( m_hasEffect )
    {
        if ( m_selected < 0 )
            WriteEffectFields( m_edit, data, descriptors );
        else
        if ( m_selected < (Int32) m_edit.layers.size() )
            WriteLayerFields( m_edit.layers[ (size_t) m_selected ], data, descriptors );
    }
    m_updating = true;
    m_inspector->ClearDescriptors();
    m_inspector->SetDescriptors( descriptors );
    m_inspector->SetDataCopy( data );
    m_updating = false;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::Commit( const PLUGINGLUE::OGRE::CEffectDefinition& edited, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !edited.Validate( problem ) )
        return false;
    const bool idChanged = edited.id != m_edit.id;
    if ( idChanged && m_preview.GetLibrary().Contains( edited.id ) )
    {
        problem = "an effect with the id \"" + edited.id + "\" exists already";
        return false;
    }
    if ( !m_preview.ApplyDefinition( edited ) )
    {
        problem = "the effect cannot be put in the library";
        return false;
    }
    if ( idChanged )
    {
        m_preview.SetEffect( edited.id );
        // an effect that is not in a file leaves no trace under its old id
        if ( m_preview.GetPathOf( m_edit.id ).IsNULLOrEmpty() )
            m_preview.GetLibrary().Remove( m_edit.id );
    }
    m_edit = edited;
    m_basis = m_preview.GetEffect();
    m_modified = true;
    if ( idChanged )
        NotifyObservers( EffectListChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::ApplyProperty( const CORE::CString& path, const CORE::CString& value, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_hasEffect )
    {
        problem = "no effect is selected";
        return false;
    }
    TDefinition edited = m_edit;
    const bool ok = m_selected < 0 ? ApplyEffectValue( edited, path, value, problem )
                                   : ApplyLayerValue( edited.layers[ (size_t) m_selected ], path, value, problem );
    if ( !ok || !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    SetStatus( CORE::CString::Empty );
    CORE::CString prefix;
    const CORE::CString member = SplitPath( path, prefix );
    if ( m_selected >= 0 && "kind" == member )
    {
        ShowLayers();
        ShowProperties();
    }
    else
    {
        if ( ( m_selected >= 0 && "name" == member ) || ( m_selected < 0 && "id" == member ) )
            ShowLayers();
        // the inspector shows what was typed; the other entry points leave it as it was
        if ( GUCEF_NULL != m_inspector && m_inspector->GetValue( path ) != value )
        {
            m_updating = true;
            m_inspector->SetValue( path, value );
            m_updating = false;
        }
        ShowHeader();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::AddLayer( PLUGINGLUE::OGRE::TEffectLayerKind kind, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_hasEffect )
    {
        problem = "no effect is selected";
        return false;
    }
    TDefinition edited = m_edit;
    TLayer layer;
    layer.kind = kind;
    layer.name = UniqueLayerName( edited, LayerKindName( kind ) );
    if ( PLUGINGLUE::OGRE::EFFECTLAYERKIND_PARTICLE == kind )
        layer.particleTemplate = FirstParticleTemplate();
    if ( PLUGINGLUE::OGRE::EFFECTLAYERKIND_MESHSHELL == kind )
        layer.mesh = DefaultMesh;
    if ( PLUGINGLUE::OGRE::EFFECTLAYERKIND_GROUNDDECAL == kind )
        layer.attach = PLUGINGLUE::OGRE::EFFECTATTACH_GROUND;
    const size_t at = m_selected >= 0 ? (size_t) m_selected + 1 : edited.layers.size();
    edited.layers.insert( edited.layers.begin() + at, layer );
    if ( !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    m_selected = (Int32) at;
    SetStatus( CORE::CString::Empty );
    ShowLayers();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::RemoveLayer( UInt32 index, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_hasEffect || index >= m_edit.layers.size() )
    {
        problem = "there is no such layer";
        return false;
    }
    TDefinition edited = m_edit;
    edited.layers.erase( edited.layers.begin() + index );
    if ( !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    m_selected = m_selected >= (Int32) edited.layers.size() ? (Int32) edited.layers.size() - 1 : m_selected;
    SetStatus( CORE::CString::Empty );
    ShowLayers();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::DuplicateLayer( UInt32 index, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_hasEffect || index >= m_edit.layers.size() )
    {
        problem = "there is no such layer";
        return false;
    }
    TDefinition edited = m_edit;
    TLayer copy = edited.layers[ index ];
    copy.name = UniqueLayerName( edited, copy.name + "_copy" );
    edited.layers.insert( edited.layers.begin() + index + 1, copy );
    if ( !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    m_selected = (Int32) index + 1;
    SetStatus( CORE::CString::Empty );
    ShowLayers();
    ShowProperties();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::MoveLayer( UInt32 index, Int32 delta, CORE::CString& problem )
{GUCEF_TRACE;

    const Int32 target = (Int32) index + delta;
    if ( !m_hasEffect || index >= m_edit.layers.size() || target < 0 || target >= (Int32) m_edit.layers.size() )
    {
        problem = "the layer cannot move there";
        return false;
    }
    TDefinition edited = m_edit;
    const TLayer layer = edited.layers[ index ];
    edited.layers[ index ] = edited.layers[ (size_t) target ];
    edited.layers[ (size_t) target ] = layer;
    if ( !Commit( edited, problem ) )
    {
        SetStatus( problem );
        return false;
    }
    if ( m_selected == (Int32) index )
        m_selected = target;
    ShowLayers();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::NewEffect( CORE::CString& problem )
{GUCEF_TRACE;

    TDefinition definition;
    definition.id = NewEffectId;
    for ( UInt32 n=2; m_preview.GetLibrary().Contains( definition.id ) && n<10000; ++n )
        definition.id = CORE::CString( NewEffectId ) + CORE::UInt32ToString( n );
    definition.duration = 2.0f;
    TLayer layer;
    layer.kind = PLUGINGLUE::OGRE::EFFECTLAYERKIND_PARTICLE;
    layer.name = "particles";
    layer.particleTemplate = FirstParticleTemplate();
    definition.layers.push_back( layer );
    if ( !definition.Validate( problem ) || !m_preview.ApplyDefinition( definition ) || !m_preview.SetEffect( definition.id ) )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "the effect cannot be made";
        SetStatus( problem );
        return false;
    }
    TakeSelectedEffect();
    m_modified = true;
    ShowHeader();
    NotifyObservers( EffectListChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::Save( const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_hasEffect )
    {
        problem = "no effect is selected";
        return false;
    }
    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    if ( path.IsNULLOrEmpty() || path.Lowercase().HasSubstr( CORE::CString( "." ) + TDefinition::FileExtension ) < 0 )
    {
        problem = CORE::CString( "the path of an effect file ends in ." ) + TDefinition::FileExtension;
        SetStatus( problem );
        return false;
    }
    if ( !m_edit.Validate( problem ) )
    {
        SetStatus( problem );
        return false;
    }
    if ( !m_preview.SaveDefinition( m_edit, path ) )
    {
        problem = "the effect cannot be written to " + path;
        SetStatus( problem );
        return false;
    }
    m_basis = m_preview.GetEffect();
    m_modified = false;
    SetPath( path );
    SetStatus( "Saved to " + path );
    ShowHeader();
    NotifyObservers( EffectListChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::SelectKind( PLUGINGLUE::OGRE::TEffectLayerKind kind )
{GUCEF_TRACE;

    GUI::CWidget* combo = GetWidget( "Kind" );
    return GUCEF_NULL != combo && combo->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, (Int32) kind );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLayerForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    CORE::CString problem;
    bool done = false;
    if ( "Add" == button )
    {
        GUI::CWidget* combo = GetWidget( "Kind" );
        const Int32 index = GUCEF_NULL != combo ? combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
        done = AddLayer( (PLUGINGLUE::OGRE::TEffectLayerKind) ( index < 0 ? 0 : index ), problem );
    }
    else
    if ( "Remove" == button )
        done = m_selected >= 0 && RemoveLayer( (UInt32) m_selected, problem );
    else
    if ( "Duplicate" == button )
        done = m_selected >= 0 && DuplicateLayer( (UInt32) m_selected, problem );
    else
    if ( "Up" == button )
        done = m_selected >= 0 && MoveLayer( (UInt32) m_selected, -1, problem );
    else
    if ( "Down" == button )
        done = m_selected >= 0 && MoveLayer( (UInt32) m_selected, 1, problem );
    else
    if ( "New" == button )
        done = NewEffect( problem );
    else
    if ( "Save" == button || "SaveAs" == button )
    {
        CORE::CString path = "Save" == button ? m_preview.GetPathOf( m_edit.id ) : CORE::CString::Empty;
        if ( path.IsNULLOrEmpty() )
            path = GetPath();
        done = Save( path, problem );
    }
    else
        return false;
    if ( !done && !problem.IsNULLOrEmpty() )
        SetStatus( problem );
    if ( done )
        m_shell.GetStage().MarkDirty();
    return done;
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ButtonCount; ++i )
        if ( notifier == GetWidget( ButtonNames[ i ] ) )
        {
            Press( ButtonNames[ i ] );
            return;
        }
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::OnLayerSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updating )
        return;
    GUI::CListbox* list = GetWidgetAs< GUI::CListbox >( "Layers" );
    if ( GUCEF_NULL != list && list->GetSelectedIndex() >= 0 )
        SelectLayer( list->GetSelectedIndex() - 1 );
}

/*-------------------------------------------------------------------------*/

void
CEffectLayerForm::OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updating || GUCEF_NULL == m_inspector )
        return;
    const GUI::CPropertyInspectorForm::TPropertyChangedEventData* change = static_cast< const GUI::CPropertyInspectorForm::TPropertyChangedEventData* >( eventData );
    if ( GUCEF_NULL == change )
        return;
    const GUI::CPropertyInspectorForm::TPropertyChange& data = change->GetData();
    CORE::CString problem;
    if ( ApplyProperty( data.path, data.newValue, problem ) )
    {
        m_shell.GetStage().MarkDirty();
        return;
    }
    // the inspector shows the value the definition has
    m_updating = true;
    m_inspector->SetValue( data.path, data.oldValue );
    m_updating = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */
