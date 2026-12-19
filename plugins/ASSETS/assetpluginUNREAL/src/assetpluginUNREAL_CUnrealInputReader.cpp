/*
 *  assetpluginUNREAL: Enhanced Input actions and mapping contexts as input bindings of gucefINPUT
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H
#include "assetpluginUNREAL_CUnrealInputReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H
#include "assetpluginUNREAL_CUnrealInputKeyTable.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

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

/** The most nested packages of actions that name each other through chord and combo triggers */
const UInt32 MaxActionDepth = 8;

/*-------------------------------------------------------------------------*/

/** "EInputActionValueType::Axis2D" gives "Axis2D", "None" gives the empty text */
CORE::CString
StripEnum( const CORE::CString& text )
{GUCEF_TRACE;

    if ( "None" == text )
        return CORE::CString::Empty;
    const Int32 at = text.HasSubstr( "::", false );
    if ( at < 0 )
        return text;
    return text.SubstrFromRange( (UInt32) at + 2, text.Length() );
}

/*-------------------------------------------------------------------------*/

/** The three components of a vector property, the defaults for the ones that are not stored */
void
ReadVector( const CUnrealObjectProperties& props, const char* path, Float32 defaultValue, Float32* out )
{GUCEF_TRACE;

    const CORE::CDataNode* node = props.Find( path );
    out[ 0 ] = out[ 1 ] = out[ 2 ] = defaultValue;
    if ( GUCEF_NULL == node )
        return;
    if ( node->IsAttribute( "x" ) || node->IsAttribute( "y" ) || node->IsAttribute( "z" ) )
    {
        out[ 0 ] = (Float32) props.GetComponent( path, "x", defaultValue );
        out[ 1 ] = (Float32) props.GetComponent( path, "y", defaultValue );
        out[ 2 ] = (Float32) props.GetComponent( path, "z", defaultValue );
        return;
    }
    const CORE::CString base = CORE::CString( path ) + "/";
    out[ 0 ] = (Float32) props.GetDouble( base + "X", defaultValue );
    out[ 1 ] = (Float32) props.GetDouble( base + "Y", defaultValue );
    out[ 2 ] = (Float32) props.GetDouble( base + "Z", defaultValue );
}

/*-------------------------------------------------------------------------*/

/** Whether the text names the swizzle order, "YXZ" (the enumeration value may carry the type in front) */
bool
ReadSwizzle( const CORE::CString& text, INPUT::TInputSwizzleOrder& order )
{GUCEF_TRACE;

    const CORE::CString name = StripEnum( text );
    if ( "YXZ" == name ) { order = INPUT::INPUTSWIZZLE_YXZ; return true; }
    if ( "ZYX" == name ) { order = INPUT::INPUTSWIZZLE_ZYX; return true; }
    if ( "XZY" == name ) { order = INPUT::INPUTSWIZZLE_XZY; return true; }
    if ( "YZX" == name ) { order = INPUT::INPUTSWIZZLE_YZX; return true; }
    if ( "ZXY" == name ) { order = INPUT::INPUTSWIZZLE_ZXY; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

/** The child with the name of a struct node that holds object references, NULL when it has none */
const CORE::CDataNode*
FindReference( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.FindChild( name );
    if ( GUCEF_NULL == child || 0 == child->GetValue().AsInt32( 0 ) )
        return GUCEF_NULL;
    return child;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealInputReader::CUnrealInputReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver )
    : m_package( &package )
    , m_resolver( &resolver )
    , m_error()
    , m_notes()
    , m_references()
    , m_reportedKeys()
    , m_stubs()
    , m_unknownKeys( 0 )
    , m_devicelessKeys( 0 )
    , m_depth( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealInputReader::~CUnrealInputReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealInputReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealInputReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetReference::TReferenceVector&
CUnrealInputReader::GetReferences( void ) const
{GUCEF_TRACE;

    return m_references;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealInputReader::GetUnknownKeyCount( void ) const
{GUCEF_TRACE;

    return m_unknownKeys;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealInputReader::GetDevicelessKeyCount( void ) const
{GUCEF_TRACE;

    return m_devicelessKeys;
}

/*-------------------------------------------------------------------------*/

void
CUnrealInputReader::AddNote( const CORE::CString& note )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_notes.size(); ++i )
        if ( m_notes[ i ] == note )
            return;
    m_notes.push_back( note );
}

/*-------------------------------------------------------------------------*/

void
CUnrealInputReader::AddReference( const CORE::CString& vfsPath, const CORE::CString& original )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_references.size(); ++i )
        if ( m_references[ i ].target == vfsPath )
            return;
    m_references.push_back( ASSETCONVERTER::CAssetReference( ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, original, true ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealInputReader::ReadProperties( UInt32 exportIndex, const CORE::CString& className, CORE::CDataNode& root )
{GUCEF_TRACE;

    if ( exportIndex >= m_package->GetExports().size() )
    {
        m_error = "The export is not in the package";
        return false;
    }
    CUnrealArchiveReader reader;
    CUnrealPropertyReader properties( *m_package );
    if ( !m_package->OpenExportRange( exportIndex, reader ) || !properties.ReadExport( reader, root, className ) )
    {
        m_error = "The properties of " + m_package->GetExports()[ exportIndex ].objectName + " cannot be read: " + reader.GetError();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealInputReader::ReadCurve( const CORE::CDataNode& properties, const char* name, INPUT::CInputModifierDefinition::TCurvePoints& points )
{GUCEF_TRACE;

    points.clear();
    const CUnrealObjectProperties props( properties );
    const CORE::CDataNode* keys = props.Find( CORE::CString( name ) + "/EditorCurveData/Keys" );
    if ( GUCEF_NULL == keys )
    {
        if ( GUCEF_NULL != props.Find( CORE::CString( name ) + "/ExternalCurve" ) && 0 != props.GetInt32( CORE::CString( name ) + "/ExternalCurve", 0 ) )
            AddNote( CORE::CString( "The response curve " ) + name + " is a curve asset: its points are not part of the modifier" );
        return;
    }
    for ( const CORE::CDataNode* key = keys->GetFirstChild(); GUCEF_NULL != key; key = key->GetNext() )
    {
        const CUnrealObjectProperties point( *key );
        points.push_back( INPUT::CInputModifierDefinition::SCurvePoint( (Float32) point.GetDouble( "Time", 0.0 ), (Float32) point.GetDouble( "Value", 0.0 ) ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealInputReader::ReadModifier( const CORE::CString& className, const CORE::CDataNode& properties, INPUT::CInputModifierDefinition& modifier )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( properties );
    Float32 vector[ 3 ];

    if ( "InputModifierDeadZone" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_DEADZONE );
        modifier.lowerThreshold = (Float32) props.GetDouble( "LowerThreshold", 0.2 );
        modifier.upperThreshold = (Float32) props.GetDouble( "UpperThreshold", 1.0 );
        const CORE::CString type = StripEnum( props.GetString( "Type" ) );
        if ( "Axial" == type )
            modifier.deadZoneType = INPUT::INPUTDEADZONE_AXIAL;
        else
        if ( "UnscaledRadial" == type )
            modifier.deadZoneType = INPUT::INPUTDEADZONE_UNSCALED_RADIAL;
        else
            modifier.deadZoneType = INPUT::INPUTDEADZONE_RADIAL;
        return true;
    }
    if ( "InputModifierNegate" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_NEGATE );
        modifier.negateX = props.GetBool( "bX", true );
        modifier.negateY = props.GetBool( "bY", true );
        modifier.negateZ = props.GetBool( "bZ", true );
        return true;
    }
    if ( "InputModifierScalar" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SCALAR );
        ReadVector( props, "Scalar", 1.0f, vector );
        modifier.scalarX = vector[ 0 ];
        modifier.scalarY = vector[ 1 ];
        modifier.scalarZ = vector[ 2 ];
        return true;
    }
    if ( "InputModifierSwizzleAxis" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SWIZZLE_AXIS );
        modifier.swizzleOrder = INPUT::INPUTSWIZZLE_YXZ;
        if ( props.Has( "Order" ) && !ReadSwizzle( props.GetString( "Order" ), modifier.swizzleOrder ) )
            AddNote( "The swizzle order " + props.GetString( "Order" ) + " is not known: YXZ is used" );
        return true;
    }
    if ( "InputModifierSmooth" == className )
    {
        // the engine smooths over frames and stores no time: the time of the definition is the default of gucefINPUT
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SMOOTH );
        return true;
    }
    if ( "InputModifierScaleByDeltaTime" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_SCALE_BY_DELTA_TIME );
        return true;
    }
    if ( "InputModifierResponseCurveExponential" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL );
        ReadVector( props, "CurveExponent", 1.0f, vector );
        modifier.exponentX = vector[ 0 ];
        modifier.exponentY = vector[ 1 ];
        modifier.exponentZ = vector[ 2 ];
        return true;
    }
    if ( "InputModifierResponseCurveUser" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_RESPONSE_CURVE_USER );
        ReadCurve( properties, "ResponseX", modifier.curveX );
        ReadCurve( properties, "ResponseY", modifier.curveY );
        ReadCurve( properties, "ResponseZ", modifier.curveZ );
        return true;
    }
    if ( "InputModifierFOVScaling" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_FOV_SCALING );
        modifier.fovScale = (Float32) props.GetDouble( "FOVScale", 1.0 );
        modifier.fovScalingType = StripEnum( props.GetString( "FOVScalingType" ) ).HasSubstr( "Unscaled" ) >= 0 ? INPUT::INPUTFOVSCALING_UNSCALED : INPUT::INPUTFOVSCALING_STANDARD;
        return true;
    }
    if ( "InputModifierToWorldSpace" == className )
    {
        modifier = INPUT::CInputModifierDefinition( INPUT::INPUTMODIFIER_TO_WORLD_SPACE );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealInputReader::UseAction( const CORE::CDataNode* reference, INPUT::CInputBindingSet& actions )
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference )
        return CORE::CString::Empty;
    const Int32 index = reference->GetValue().AsInt32( 0 );
    if ( 0 == index )
        return CORE::CString::Empty;
    const CORE::CString path = reference->GetAttributeValue( "path" ).AsString();
    CORE::CString name = path.IsNULLOrEmpty() ? m_package->GetObjectName( CUnrealPackageIndex( index ) ) : CUnrealDataExporter::GetObjectName( path );
    if ( name.IsNULLOrEmpty() )
        return name;
    if ( GUCEF_NULL != actions.FindAction( name ) )
        return name;

    // a placeholder first: an action that names itself through a chord is found
    actions.AddAction( INPUT::CInputActionDefinition( name ) );
    m_stubs.insert( name );
    CORE::CString vfsPath;
    if ( path.IsNULLOrEmpty() || m_depth >= MaxActionDepth || !m_resolver->ResolveReference( path, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        AddNote( "The action " + name + " is not in the pack: it is an action without modifiers and triggers" );
        return name;
    }
    AddReference( vfsPath, path );
    CUnrealPackage other;
    if ( !other.Open( vfsPath ) )
    {
        AddNote( "The package of the action " + name + " cannot be read: " + other.GetError() );
        return name;
    }
    for ( size_t e=0; e<other.GetExports().size(); ++e )
    {
        if ( other.GetExports()[ e ].objectName != name || "InputAction" != other.GetClassName( other.GetExports()[ e ] ) )
            continue;
        CUnrealInputReader reader( other, *m_resolver );
        reader.m_depth = m_depth + 1;
        INPUT::CInputActionDefinition action;
        if ( !reader.ReadAction( (UInt32) e, action, actions ) )
        {
            AddNote( "The action " + name + " cannot be read: " + reader.GetError() );
            return name;
        }
        for ( size_t n=0; n<reader.GetNotes().size(); ++n )
            AddNote( reader.GetNotes()[ n ] );
        for ( size_t n=0; n<reader.GetReferences().size(); ++n )
            AddReference( reader.GetReferences()[ n ].target, reader.GetReferences()[ n ].via );
        actions.AddAction( action );
        m_stubs.erase( name );
        return name;
    }
    AddNote( "The package of the action " + name + " holds no action of that name" );
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealInputReader::ReadTrigger( const CORE::CString& className, const CORE::CDataNode& properties, INPUT::CInputTriggerDefinition& trigger, INPUT::CInputBindingSet& actions )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( properties );

    if ( "InputTriggerDown" == className )
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_DOWN );
    else
    if ( "InputTriggerPressed" == className )
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PRESSED );
    else
    if ( "InputTriggerReleased" == className )
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_RELEASED );
    else
    if ( "InputTriggerHold" == className )
    {
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_HOLD );
        trigger.holdTimeThreshold = (Float32) props.GetDouble( "HoldTimeThreshold", 1.0 );
        trigger.isOneShot = props.GetBool( "bIsOneShot", false );
    }
    else
    if ( "InputTriggerHoldAndRelease" == className )
    {
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_HOLD_AND_RELEASE );
        trigger.holdTimeThreshold = (Float32) props.GetDouble( "HoldTimeThreshold", 0.5 );
    }
    else
    if ( "InputTriggerTap" == className )
    {
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_TAP );
        trigger.tapReleaseTimeThreshold = (Float32) props.GetDouble( "TapReleaseTimeThreshold", 0.2 );
    }
    else
    if ( "InputTriggerPulse" == className )
    {
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_PULSE );
        trigger.triggerOnStart = props.GetBool( "bTriggerOnStart", true );
        trigger.interval = (Float32) props.GetDouble( "Interval", 1.0 );
        trigger.triggerLimit = (UInt32) props.GetInt32( "TriggerLimit", 0 );
    }
    else
    if ( "InputTriggerChordAction" == className || "InputTriggerChordBlocker" == className )
    {
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_CHORD_ACTION );
        if ( "InputTriggerChordBlocker" == className )
            trigger.kind = INPUT::INPUTTRIGGERKIND_BLOCKER;
        trigger.chordAction = UseAction( properties.FindChild( "ChordAction" ), actions );
    }
    else
    if ( "InputTriggerCombo" == className )
    {
        trigger = INPUT::CInputTriggerDefinition( INPUT::INPUTTRIGGER_COMBO );
        const CORE::CDataNode* steps = properties.FindChild( "ComboActions" );
        if ( GUCEF_NULL != steps )
            for ( const CORE::CDataNode* step = steps->GetFirstChild(); GUCEF_NULL != step; step = step->GetNext() )
            {
                const CUnrealObjectProperties stepProps( *step );
                const CORE::CString action = UseAction( step->FindChild( "ComboAction" ), actions );
                if ( !action.IsNULLOrEmpty() )
                    trigger.comboSteps.push_back( INPUT::CInputTriggerDefinition::SComboStep( action, (Float32) stepProps.GetDouble( "TimeToPress", 0.5 ) ) );
            }
        const CORE::CDataNode* cancels = properties.FindChild( "CancelActions" );
        if ( GUCEF_NULL != cancels )
            for ( const CORE::CDataNode* cancel = cancels->GetFirstChild(); GUCEF_NULL != cancel; cancel = cancel->GetNext() )
            {
                const CORE::CDataNode* reference = cancel->FindChild( "CancelAction" );
                if ( GUCEF_NULL == reference )
                    reference = cancel->FindChild( "ComboAction" );
                const CORE::CString action = UseAction( reference, actions );
                if ( !action.IsNULLOrEmpty() )
                    trigger.comboCancelActions.push_back( action );
            }
    }
    else
        return false;

    if ( props.Has( "ActuationThreshold" ) )
        trigger.actuationThreshold = (Float32) props.GetDouble( "ActuationThreshold", 0.5 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealInputReader::ReadModifiers( const CORE::CDataNode* list, INPUT::CInputActionDefinition::TModifierVector& modifiers )
{GUCEF_TRACE;

    if ( GUCEF_NULL == list )
        return;
    for ( const CORE::CDataNode* element = list->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
    {
        const Int32 index = element->GetValue().AsInt32( 0 );
        if ( index <= 0 || (UInt32) ( index - 1 ) >= m_package->GetExports().size() )
        {
            if ( 0 != index )
                AddNote( "A modifier is not an object of this package and is left out" );
            continue;
        }
        const CUnrealObjectExport& object = m_package->GetExports()[ index - 1 ];
        const CORE::CString className = m_package->GetClassName( object );
        CORE::CDataNode root( "root" );
        if ( !ReadProperties( (UInt32) ( index - 1 ), className, root ) )
        {
            AddNote( m_error );
            continue;
        }
        INPUT::CInputModifierDefinition modifier;
        if ( !ReadModifier( className, root, modifier ) )
        {
            AddNote( "The modifier class " + className + " is not converted: it is left out" );
            continue;
        }
        modifiers.push_back( modifier );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealInputReader::ReadTriggers( const CORE::CDataNode* list, INPUT::CInputActionDefinition::TTriggerVector& triggers, INPUT::CInputBindingSet& actions )
{GUCEF_TRACE;

    if ( GUCEF_NULL == list )
        return;
    for ( const CORE::CDataNode* element = list->GetFirstChild(); GUCEF_NULL != element; element = element->GetNext() )
    {
        const Int32 index = element->GetValue().AsInt32( 0 );
        if ( index <= 0 || (UInt32) ( index - 1 ) >= m_package->GetExports().size() )
        {
            if ( 0 != index )
                AddNote( "A trigger is not an object of this package and is left out" );
            continue;
        }
        const CUnrealObjectExport& object = m_package->GetExports()[ index - 1 ];
        const CORE::CString className = m_package->GetClassName( object );
        CORE::CDataNode root( "root" );
        if ( !ReadProperties( (UInt32) ( index - 1 ), className, root ) )
        {
            AddNote( m_error );
            continue;
        }
        INPUT::CInputTriggerDefinition trigger;
        if ( !ReadTrigger( className, root, trigger, actions ) )
        {
            AddNote( "The trigger class " + className + " is not converted: it is left out" );
            continue;
        }
        triggers.push_back( trigger );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealInputReader::ReadAction( UInt32 exportIndex, INPUT::CInputActionDefinition& action, INPUT::CInputBindingSet& actions )
{GUCEF_TRACE;

    m_error = CORE::CString::Empty;
    CORE::CDataNode root( "root" );
    if ( !ReadProperties( exportIndex, "InputAction", root ) )
        return false;
    const CUnrealObjectProperties props( root );

    action = INPUT::CInputActionDefinition( m_package->GetExports()[ exportIndex ].objectName );
    const CORE::CString valueType = StripEnum( props.GetString( "ValueType" ) );
    if ( "Axis1D" == valueType )
        action.valueType = INPUT::INPUTVALUETYPE_AXIS1D;
    else
    if ( "Axis2D" == valueType )
        action.valueType = INPUT::INPUTVALUETYPE_AXIS2D;
    else
    if ( "Axis3D" == valueType )
        action.valueType = INPUT::INPUTVALUETYPE_AXIS3D;
    else
        action.valueType = INPUT::INPUTVALUETYPE_BOOL;
    action.consumeInput = props.GetBool( "bConsumeInput", true );
    action.triggerWhenPaused = props.GetBool( "bTriggerWhenPaused", false );
    action.reserveAllMappings = props.GetBool( "bReserveAllMappings", false );
    action.accumulation = "Cumulative" == StripEnum( props.GetString( "AccumulationBehavior" ) ) ? INPUT::INPUTACCUMULATION_CUMULATIVE : INPUT::INPUTACCUMULATION_HIGHEST_ABSOLUTE;
    const CORE::CString description = props.GetString( "ActionDescription" );
    action.description = "None" == description ? CORE::CString::Empty : description;
    ReadModifiers( root.FindChild( "Modifiers" ), action.modifiers );
    ReadTriggers( root.FindChild( "Triggers" ), action.triggers, actions );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealInputReader::ReadMapping( const CORE::CDataNode& mapping, INPUT::CInputMappingContext& context, INPUT::CInputBindingSet& actions )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( mapping );
    const CORE::CString keyName = props.GetString( "Key/KeyName" );
    if ( keyName.IsNULLOrEmpty() || "None" == keyName )
    {
        AddNote( "A mapping without a key is left out" );
        return;
    }
    const CORE::CString actionName = UseAction( mapping.FindChild( "Action" ), actions );
    if ( actionName.IsNULLOrEmpty() )
    {
        AddNote( "A mapping of the key " + keyName + " without an action is left out" );
        return;
    }

    CORE::CString path;
    bool isInVocabulary = false;
    if ( !CUnrealInputKeyTable::GetControlPath( keyName, path, isInVocabulary ) )
    {
        ++m_unknownKeys;
        if ( m_reportedKeys.insert( keyName ).second )
            AddNote( "The key " + keyName + " is not known: it is kept as the control " + path );
    }
    else
    if ( !isInVocabulary )
    {
        ++m_devicelessKeys;
        if ( m_reportedKeys.insert( keyName ).second )
            AddNote( "The key " + keyName + " is the control " + path + ", which no input device of gucefINPUT provides yet" );
    }

    INPUT::CInputMapping result( actionName, INPUT::CInputControlPath( path ) );
    ReadModifiers( mapping.FindChild( "Modifiers" ), result.modifiers );
    ReadTriggers( mapping.FindChild( "Triggers" ), result.triggers, actions );

    // the options of a mapping that a player can rebind: the mapping itself (UE 5.0 to 5.2) or its key settings (UE 5.3 and later)
    CORE::CString mappableName = props.GetString( "PlayerMappableOptions/Name" );
    CORE::CString displayName = props.GetString( "PlayerMappableOptions/DisplayName" );
    const CORE::CDataNode* settings = FindReference( mapping, "PlayerMappableKeySettings" );
    if ( GUCEF_NULL != settings && settings->GetValue().AsInt32( 0 ) > 0 )
    {
        const UInt32 settingsExport = (UInt32) ( settings->GetValue().AsInt32( 0 ) - 1 );
        CORE::CDataNode settingsRoot( "root" );
        if ( settingsExport < m_package->GetExports().size() && ReadProperties( settingsExport, m_package->GetClassName( m_package->GetExports()[ settingsExport ] ), settingsRoot ) )
        {
            const CUnrealObjectProperties settingsProps( settingsRoot );
            mappableName = settingsProps.GetString( "Name" );
            displayName = settingsProps.GetString( "DisplayName" );
        }
    }
    if ( "None" == mappableName )
        mappableName = CORE::CString::Empty;
    if ( "None" == displayName )
        displayName = CORE::CString::Empty;
    if ( props.GetBool( "bIsPlayerMappable", false ) || ( GUCEF_NULL != settings && !mappableName.IsNULLOrEmpty() ) )
    {
        result.mappableName = mappableName;
        result.displayName = displayName;
    }

    // an action that is not in the pack gets the dimension of the control
    if ( m_stubs.find( actionName ) != m_stubs.end() )
    {
        const INPUT::CInputActionDefinition* stub = actions.FindAction( actionName );
        const UInt32 dimension = result.control.GetValueDimension();
        if ( GUCEF_NULL != stub && dimension > 1 )
        {
            INPUT::CInputActionDefinition widened( *stub );
            const INPUT::TInputValueType wanted = dimension >= 3 ? INPUT::INPUTVALUETYPE_AXIS3D : INPUT::INPUTVALUETYPE_AXIS2D;
            if ( widened.valueType < wanted )
            {
                widened.valueType = wanted;
                actions.AddAction( widened );
            }
        }
    }
    context.AddMapping( result );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealInputReader::ReadContext( UInt32 exportIndex, INPUT::CInputMappingContext& context, INPUT::CInputBindingSet& actions )
{GUCEF_TRACE;

    m_error = CORE::CString::Empty;
    CORE::CDataNode root( "root" );
    if ( !ReadProperties( exportIndex, "InputMappingContext", root ) )
        return false;

    context = INPUT::CInputMappingContext( m_package->GetExports()[ exportIndex ].objectName );
    const CORE::CDataNode* mappings = root.FindChild( "Mappings" );
    const CORE::CDataNode* defaults = root.FindChild( "DefaultKeyMappings" );
    if ( GUCEF_NULL != defaults && GUCEF_NULL != defaults->FindChild( "Mappings" ) )
        mappings = defaults->FindChild( "Mappings" );
    if ( GUCEF_NULL != mappings )
        for ( const CORE::CDataNode* mapping = mappings->GetFirstChild(); GUCEF_NULL != mapping; mapping = mapping->GetNext() )
            ReadMapping( *mapping, context, actions );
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
