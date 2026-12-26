/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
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

#include <stdlib.h>
#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefMULTIPLAY_CLobbySettingsSchema.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CLobbySettingDef::HiddenUiHint = "hidden";
const char* const CLobbySettingsSchema::MapSettingKey = "map";
const char* const CLobbySettingsSchema::ModeSettingKey = "mode";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* TypeNames[] = { "bool", "int", "float", "enum", "string", "duration" };
const char* PolicyNames[] = { "boss", "vote", "any", "owner" };

/** Reads a number, false when there is anything else in the text */
bool
ParseNumber( const CORE::CString& text, bool integer, Float64& number )
{GUCEF_TRACE;

    const char* str = text.C_String();
    if ( text.IsNULLOrEmpty() )
        return false;
    if ( !integer )
        return CORE::TryParseFloat64Invariant( text, number );      // a decimal point whatever the locale of the C library is
    char* end = GUCEF_NULL;
    number = (Float64) strtol( str, &end, 10 );
    return GUCEF_NULL != end && '\0' == *end && end != str;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLobbySettingDef::CLobbySettingDef( void )
    : m_key()
    , m_label()
    , m_type( TYPE_STRING )
    , m_defaultValue()
    , m_minValue( 0 )
    , m_maxValue( 0 )
    , m_step( 0 )
    , m_hasRange( false )
    , m_options()
    , m_changePolicy( CHANGEPOLICY_BOSS )
    , m_uiHint()
    , m_group()
    , m_unit()
    , m_enabledByKey()
    , m_enabledByValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CLobbySettingDef::TypeToString( TType type )
{GUCEF_TRACE;

    return TypeNames[ type ];
}

/*-------------------------------------------------------------------------*/

const char*
CLobbySettingDef::ChangePolicyToString( TChangePolicy policy )
{GUCEF_TRACE;

    return PolicyNames[ policy ];
}

CLobbySettingDef::TType
CLobbySettingDef::StringToType( const CORE::CString& type )
{GUCEF_TRACE;

    CORE::CString lower = type.Lowercase();
    for ( int i=0; i<6; ++i )
        if ( lower == TypeNames[ i ] )
            return (TType) i;
    return TYPE_STRING;
}

CLobbySettingDef::TChangePolicy
CLobbySettingDef::StringToChangePolicy( const CORE::CString& policy )
{GUCEF_TRACE;

    CORE::CString lower = policy.Lowercase();
    for ( int i=0; i<4; ++i )
        if ( lower == PolicyNames[ i ] )
            return (TChangePolicy) i;
    return CHANGEPOLICY_BOSS;
}

/*-------------------------------------------------------------------------*/

bool
CLobbySettingDef::IsValidValue( const CORE::CString& value, CORE::CString& reason ) const
{GUCEF_TRACE;

    switch ( m_type )
    {
        case TYPE_BOOL:
        {
            CORE::CString lower = value.Lowercase();
            if ( "true" == lower || "false" == lower || "1" == lower || "0" == lower )
                return true;
            reason = "\"" + value + "\" is not a yes or no for " + m_key;
            return false;
        }
        case TYPE_INT:
        case TYPE_DURATION:
        case TYPE_FLOAT:
        {
            Float64 number = 0;
            if ( !ParseNumber( value, TYPE_FLOAT != m_type, number ) )
            {
                reason = "\"" + value + "\" is not a number for " + m_key;
                return false;
            }
            if ( m_hasRange && ( number < m_minValue || number > m_maxValue ) )
            {
                reason = value + " is outside the range of " + m_key;
                return false;
            }
            if ( m_step > 0 )
            {
                Float64 steps = ( number - m_minValue ) / m_step;
                if ( fabs( steps - floor( steps + 0.5 ) ) > 1e-6 )
                {
                    reason = value + " is not a step of " + m_key;
                    return false;
                }
            }
            return true;
        }
        case TYPE_ENUM:
        {
            for ( size_t i=0; i<m_options.size(); ++i )
                if ( m_options[ i ] == value )
                    return true;
            reason = "\"" + value + "\" is not one of the options of " + m_key;
            return false;
        }
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLobbySettingDef::IsSameValue( const CORE::CString& a, const CORE::CString& b ) const
{GUCEF_TRACE;

    switch ( m_type )
    {
        case TYPE_BOOL:
            return CORE::StringToBool( a, false ) == CORE::StringToBool( b, false );
        case TYPE_INT:
        case TYPE_DURATION:
        case TYPE_FLOAT:
            return fabs( CORE::StringToDouble( a, 0.0 ) - CORE::StringToDouble( b, 0.0 ) ) < 1e-9;
        default:
            return a == b;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLobbySettingDef::IsHidden( void ) const
{GUCEF_TRACE;

    return HiddenUiHint == m_uiHint;
}

/*-------------------------------------------------------------------------*/

bool
CLobbySettingDef::HasEnabledBy( void ) const
{GUCEF_TRACE;

    return !m_enabledByKey.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CLobbySettingDef::IsEnabledByValue( const CLobbySettingDef& controller, const CORE::CString& controllerValue ) const
{GUCEF_TRACE;

    if ( !HasEnabledBy() )
        return true;
    return controller.IsSameValue( controllerValue, m_enabledByValue );
}

/*-------------------------------------------------------------------------*/

void
CLobbySettingDef::Save( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "key", m_key );
    node.SetAttribute( "label", m_label );
    node.SetAttribute( "type", CORE::CString( TypeToString( m_type ) ) );
    node.SetAttribute( "default", m_defaultValue );
    if ( m_hasRange )
    {
        node.SetAttribute( "min", CORE::DoubleToString( m_minValue ) );
        node.SetAttribute( "max", CORE::DoubleToString( m_maxValue ) );
    }
    if ( m_step > 0 )
        node.SetAttribute( "step", CORE::DoubleToString( m_step ) );
    node.SetAttribute( "changePolicy", CORE::CString( ChangePolicyToString( m_changePolicy ) ) );
    node.SetAttribute( "uiHint", m_uiHint );
    node.SetAttribute( "group", m_group );
    node.SetAttribute( "unit", m_unit );
    node.SetAttribute( "enabledByKey", m_enabledByKey );
    node.SetAttribute( "enabledByValue", m_enabledByValue );
    node.SetValuesOfChildByName( "options", m_options );
}

/*-------------------------------------------------------------------------*/

void
CLobbySettingDef::Load( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_key = node.GetAttributeValueOrChildValueByName( "key" ).AsString( CORE::CString::Empty, true );
    m_label = node.GetAttributeValueOrChildValueByName( "label" ).AsString( CORE::CString::Empty, true );
    m_type = StringToType( node.GetAttributeValueOrChildValueByName( "type" ).AsString( CORE::CString::Empty, true ) );
    m_defaultValue = node.GetAttributeValueOrChildValueByName( "default" ).AsString( CORE::CString::Empty, true );
    CORE::CString minStr = node.GetAttributeValueOrChildValueByName( "min" ).AsString( CORE::CString::Empty, true );
    CORE::CString maxStr = node.GetAttributeValueOrChildValueByName( "max" ).AsString( CORE::CString::Empty, true );
    m_hasRange = !minStr.IsNULLOrEmpty() && !maxStr.IsNULLOrEmpty();
    m_minValue = CORE::StringToDouble( minStr, 0 );
    m_maxValue = CORE::StringToDouble( maxStr, 0 );
    m_step = CORE::StringToDouble( node.GetAttributeValueOrChildValueByName( "step" ).AsString( CORE::CString::Empty, true ), 0 );
    m_changePolicy = StringToChangePolicy( node.GetAttributeValueOrChildValueByName( "changePolicy" ).AsString( CORE::CString::Empty, true ) );
    m_uiHint = node.GetAttributeValueOrChildValueByName( "uiHint" ).AsString( CORE::CString::Empty, true );
    m_group = node.GetAttributeValueOrChildValueByName( "group" ).AsString( CORE::CString::Empty, true );
    m_unit = node.GetAttributeValueOrChildValueByName( "unit" ).AsString( CORE::CString::Empty, true );
    m_enabledByKey = node.GetAttributeValueOrChildValueByName( "enabledByKey" ).AsString( CORE::CString::Empty, true );
    m_enabledByValue = node.GetAttributeValueOrChildValueByName( "enabledByValue" ).AsString( CORE::CString::Empty, true );
    node.GetValuesOfChildByName( "options", m_options );
}

/*-------------------------------------------------------------------------*/

CLobbySettingsSchema::CLobbySettingsSchema( void )
    : CORE::CIConfigurable()
    , m_settings()
    , m_factions()
    , m_colours()
    , m_uniqueColours( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbySettingsSchema::CLobbySettingsSchema( const CLobbySettingsSchema& src )
    : CORE::CIConfigurable( src )
    , m_settings( src.m_settings )
    , m_factions( src.m_factions )
    , m_colours( src.m_colours )
    , m_uniqueColours( src.m_uniqueColours )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbySettingsSchema::~CLobbySettingsSchema()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbySettingsSchema&
CLobbySettingsSchema::operator=( const CLobbySettingsSchema& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_settings = src.m_settings;
        m_factions = src.m_factions;
        m_colours = src.m_colours;
        m_uniqueColours = src.m_uniqueColours;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CLobbySettingDef*
CLobbySettingsSchema::FindSetting( const CORE::CString& key ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_settings.size(); ++i )
        if ( m_settings[ i ].m_key == key )
            return &m_settings[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CLobbySettingsSchema::AddSetting( const CLobbySettingDef& def )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_settings.size(); ++i )
    {
        if ( m_settings[ i ].m_key == def.m_key )
        {
            m_settings[ i ] = def;
            return;
        }
    }
    m_settings.push_back( def );
}

/*-------------------------------------------------------------------------*/

bool
CLobbySettingsSchema::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CORE::CDataNode* settingsNode = config.AddChild( "settings", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_settings.size(); ++i )
        m_settings[ i ].Save( *settingsNode->AddChild( "setting", GUCEF_DATATYPE_OBJECT ) );
    config.SetValuesOfChildByName( "factions", m_factions );
    config.SetValuesOfChildByName( "colours", m_colours );
    config.SetAttribute( "uniqueColours", m_uniqueColours );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbySettingsSchema::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_settings.clear();
    const CORE::CDataNode* settingsNode = config.FindChild( "settings" );
    if ( GUCEF_NULL != settingsNode )
    {
        CORE::CDataNode::const_iterator i = settingsNode->ConstBegin();
        while ( i != settingsNode->ConstEnd() )
        {
            CLobbySettingDef def;
            def.Load( *(*i) );
            if ( !def.m_key.IsNULLOrEmpty() )
                m_settings.push_back( def );
            ++i;
        }
    }
    config.GetValuesOfChildByName( "factions", m_factions );
    config.GetValuesOfChildByName( "colours", m_colours );
    m_uniqueColours = config.GetAttributeValueOrChildValueByName( "uniqueColours" ).AsBool( false, true );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLobbySettingsSchema::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CLobbySettingsSchema";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
