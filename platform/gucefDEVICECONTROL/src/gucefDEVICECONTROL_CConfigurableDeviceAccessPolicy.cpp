/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDEVICECONTROL_CConfigurableDeviceAccessPolicy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CConfigurableDeviceAccessPolicy::ClassTypeName = "GUCEF::DEVICECONTROL::CConfigurableDeviceAccessPolicy";
const CORE::CString CConfigurableDeviceAccessPolicy::NodeName = "DeviceAccessPolicy";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString::StringSet
ParseList( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;
    CORE::CString::StringSet result;
    CORE::CString text = node.GetAttributeValue( name ).AsString( CORE::CString::Empty, true );
    CORE::CString::StringVector items = text.ParseElements( ',', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CORE::CString item = items[ i ].Trim( true ).Trim( false );
        if ( !item.IsNULLOrEmpty() )
            result.insert( item );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
JoinList( const CORE::CString::StringSet& items )
{GUCEF_TRACE;
    CORE::CString text;
    CORE::CString::StringSet::const_iterator i = items.begin();
    while ( i != items.end() )
    {
        if ( !text.IsNULLOrEmpty() )
            text += ",";
        text += (*i);
        ++i;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/** Empty or containing "*" matches everything */
bool
MatchesAny( const CORE::CString::StringSet& condition, const CORE::CString& value )
{GUCEF_TRACE;
    return condition.empty() || condition.find( "*" ) != condition.end() || condition.find( value ) != condition.end();
}

/*-------------------------------------------------------------------------*/

bool
IsWildcard( const CORE::CString::StringSet& condition )
{GUCEF_TRACE;
    return condition.empty() || condition.find( "*" ) != condition.end();
}

/*-------------------------------------------------------------------------*/

EDeviceAccessDecision
ToDecision( const CORE::CString& text )
{GUCEF_TRACE;
    if ( text.Equals( "allow", false ) )
        return DEVICE_ACCESS_ALLOW;
    if ( text.Equals( "hide", false ) )
        return DEVICE_ACCESS_HIDE;
    return DEVICE_ACCESS_DENY;
}

/*-------------------------------------------------------------------------*/

/** Whether the rule applies to the caller and the device, apart from the capability type and command */
bool
AppliesTo( const CConfigurableDeviceAccessPolicy::CRule& rule, const CDeviceCaller& caller, const CDeviceInfo& info )
{GUCEF_TRACE;
    if ( !caller.isAuthenticated && !rule.allowUnauthenticated )
        return false;
    if ( !MatchesAny( rule.subjects, caller.subject ) )
        return false;
    if ( !IsWildcard( rule.roles ) )
    {
        bool hasRole = false;
        CORE::CString::StringSet::const_iterator r = rule.roles.begin();
        while ( r != rule.roles.end() && !hasRole )
        {
            hasRole = caller.HasRole( (*r) );
            ++r;
        }
        if ( !hasRole )
            return false;
    }
    if ( "true" == rule.sharedDevice && !caller.isSharedDevice )
        return false;
    if ( "false" == rule.sharedDevice && caller.isSharedDevice )
        return false;
    if ( !MatchesAny( rule.devices, info.deviceId ) )
        return false;
    if ( !IsWildcard( rule.locations ) )
    {
        bool inLocation = false;
        CORE::CString::StringSet::const_iterator l = rule.locations.begin();
        while ( l != rule.locations.end() && !inLocation )
        {
            inLocation = info.location.Contains( (*l) );
            ++l;
        }
        if ( !inLocation )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CConfigurableDeviceAccessPolicy::CRule::CRule( void )
    : subjects()
    , roles()
    , devices()
    , locations()
    , capabilityTypes()
    , commands()
    , sharedDevice()
    , allowUnauthenticated( false )
    , query()
    , command()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CConfigurableDeviceAccessPolicy::CRule::LoadConfig( const CORE::CDataNode& node )
{GUCEF_TRACE;
    subjects = ParseList( node, "subjects" );
    roles = ParseList( node, "roles" );
    devices = ParseList( node, "devices" );
    locations = ParseList( node, "locations" );
    capabilityTypes = ParseList( node, "capabilityTypes" );
    commands = ParseList( node, "commands" );
    sharedDevice = node.GetAttributeValue( "sharedDevice" ).AsString().Lowercase();
    allowUnauthenticated = node.GetAttributeValue( "allowUnauthenticated" ).AsBool( false, true );
    query = node.GetAttributeValue( "query" ).AsString().Lowercase();
    command = node.GetAttributeValue( "command" ).AsString().Lowercase();
    return ( query.IsNULLOrEmpty() || "allow" == query || "deny" == query || "hide" == query ) &&
           ( command.IsNULLOrEmpty() || "allow" == command || "deny" == command || "hide" == command ) &&
           ( sharedDevice.IsNULLOrEmpty() || "true" == sharedDevice || "false" == sharedDevice );
}

/*-------------------------------------------------------------------------*/

void
CConfigurableDeviceAccessPolicy::CRule::SaveConfig( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    node.SetName( "Rule" );
    if ( !subjects.empty() ) node.SetAttribute( "subjects", JoinList( subjects ) );
    if ( !roles.empty() ) node.SetAttribute( "roles", JoinList( roles ) );
    if ( !devices.empty() ) node.SetAttribute( "devices", JoinList( devices ) );
    if ( !locations.empty() ) node.SetAttribute( "locations", JoinList( locations ) );
    if ( !capabilityTypes.empty() ) node.SetAttribute( "capabilityTypes", JoinList( capabilityTypes ) );
    if ( !commands.empty() ) node.SetAttribute( "commands", JoinList( commands ) );
    if ( !sharedDevice.IsNULLOrEmpty() ) node.SetAttribute( "sharedDevice", sharedDevice );
    if ( allowUnauthenticated ) node.SetAttribute( "allowUnauthenticated", allowUnauthenticated );
    if ( !query.IsNULLOrEmpty() ) node.SetAttribute( "query", query );
    if ( !command.IsNULLOrEmpty() ) node.SetAttribute( "command", command );
}

/*-------------------------------------------------------------------------*/

CConfigurableDeviceAccessPolicy::CConfigurableDeviceAccessPolicy( void )
    : CIDeviceAccessPolicy()
    , CORE::CIConfigurable()
    , m_rules()
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CConfigurableDeviceAccessPolicy::~CConfigurableDeviceAccessPolicy()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CConfigurableDeviceAccessPolicy::SetRules( const TRuleVector& rules )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_rules = rules;
}

/*-------------------------------------------------------------------------*/

CConfigurableDeviceAccessPolicy::TRuleVector
CConfigurableDeviceAccessPolicy::GetRules( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_rules;
}

/*-------------------------------------------------------------------------*/

EDeviceAccessDecision
CConfigurableDeviceAccessPolicy::AuthorizeQuery( const CDeviceCaller& caller ,
                                                 const CIDevice& device      ,
                                                 CORE::CString& reason       ) const
{GUCEF_TRACE;
    TRuleVector rules = GetRules();
    CDeviceInfo info = device.GetInfo();
    TCapabilityVector capabilities;
    device.GetCapabilities( capabilities );

    for ( size_t i=0; i<rules.size(); ++i )
    {
        const CRule& rule = rules[ i ];
        if ( rule.query.IsNULLOrEmpty() || !AppliesTo( rule, caller, info ) )
            continue;
        if ( !IsWildcard( rule.capabilityTypes ) )
        {
            bool hasType = false;
            for ( size_t c=0; c<capabilities.size() && !hasType; ++c )
                hasType = rule.capabilityTypes.find( capabilities[ c ]->GetType() ) != rule.capabilityTypes.end();
            if ( !hasType )
                continue;
        }
        EDeviceAccessDecision decision = ToDecision( rule.query );
        if ( DEVICE_ACCESS_DENY == decision )
            reason = "you may not see this device";
        return decision;
    }
    return DEVICE_ACCESS_HIDE;
}

/*-------------------------------------------------------------------------*/

EDeviceAccessDecision
CConfigurableDeviceAccessPolicy::AuthorizeCommand( const CDeviceCaller& caller          ,
                                                   const CIDevice& device               ,
                                                   const CICapability& capability       ,
                                                   const CORE::CString& command         ,
                                                   CORE::CString& reason                ) const
{GUCEF_TRACE;
    TRuleVector rules = GetRules();
    CDeviceInfo info = device.GetInfo();

    for ( size_t i=0; i<rules.size(); ++i )
    {
        const CRule& rule = rules[ i ];
        if ( rule.command.IsNULLOrEmpty() || !AppliesTo( rule, caller, info ) )
            continue;
        if ( !MatchesAny( rule.capabilityTypes, capability.GetType() ) || !MatchesAny( rule.commands, command ) )
            continue;
        EDeviceAccessDecision decision = ToDecision( rule.command );
        if ( DEVICE_ACCESS_ALLOW != decision )
            reason = "you may not give \"" + command + "\" to " + info.name;
        return decision;
    }
    reason = "you may not give \"" + command + "\" to " + info.name;
    return DEVICE_ACCESS_DENY;
}

/*-------------------------------------------------------------------------*/

bool
CConfigurableDeviceAccessPolicy::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;
    config.SetName( NodeName );
    config.SetNodeType( GUCEF_DATATYPE_OBJECT );
    TRuleVector rules = GetRules();
    for ( size_t i=0; i<rules.size(); ++i )
    {
        CORE::CDataNode* ruleNode = config.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
        rules[ i ].SaveConfig( *ruleNode );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CConfigurableDeviceAccessPolicy::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;
    TRuleVector rules;
    bool allValid = true;
    UInt32 ruleNumber = 0;
    // in order: the first rule that applies decides
    const CORE::CDataNode* ruleNode = config.GetFirstChild();
    while ( GUCEF_NULL != ruleNode )
    {
        if ( "Rule" == ruleNode->GetName() )
        {
            ++ruleNumber;
            CRule rule;
            if ( rule.LoadConfig( *ruleNode ) )
                rules.push_back( rule );
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DeviceAccessPolicy: Rule " + CORE::ToString( ruleNumber ) +
                    " is not valid: query and command have to be \"allow\", \"deny\" or \"hide\" and sharedDevice \"true\" or \"false\"" );
                allValid = false;
            }
        }
        ruleNode = ruleNode->GetNext();
    }

    // Leaving out one rule changes what the rules after it decide, a deny that is left out can turn into an allow.
    // A policy with an invalid rule therefore has no rules: every device is hidden and every command denied
    if ( !allValid )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DeviceAccessPolicy: The policy has invalid rules, none of its rules are used: "
            "every device is hidden and every command is denied until the policy is corrected" );
        rules.clear();
    }
    SetRules( rules );
    return allValid;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CConfigurableDeviceAccessPolicy::GetClassTypeName( void ) const
{GUCEF_TRACE;
    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
