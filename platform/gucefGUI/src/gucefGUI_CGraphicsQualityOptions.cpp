/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefGUI_CGraphicsQualityOptions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGraphicsQualityOptions::CGraphicsQualityOptions( void )
    : m_options()
    , m_defaultPreset( GetPlatformDefaultPreset() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TGraphicsQualityPreset
CGraphicsQualityOptions::GetPlatformDefaultPreset( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    return GRAPHICSQUALITYPRESET_MEDIUM;
    #else
    return GRAPHICSQUALITYPRESET_HIGH;
    #endif
}

/*-------------------------------------------------------------------------*/

CString
CGraphicsQualityOptions::GetPresetLabel( TGraphicsQualityPreset preset )
{GUCEF_TRACE;

    switch ( preset )
    {
        case GRAPHICSQUALITYPRESET_LOW: return "Low";
        case GRAPHICSQUALITYPRESET_MEDIUM: return "Medium";
        case GRAPHICSQUALITYPRESET_HIGH: return "High";
        case GRAPHICSQUALITYPRESET_ULTRA: return "Ultra";
        case GRAPHICSQUALITYPRESET_CUSTOM:
        default: return "Custom";
    }
}

/*-------------------------------------------------------------------------*/

void
CGraphicsQualityOptions::SetDefaultPreset( TGraphicsQualityPreset preset )
{GUCEF_TRACE;

    // a default that is no preset has no values: the cheapest is what is meant
    m_defaultPreset = GRAPHICSQUALITYPRESET_CUSTOM == preset ? GRAPHICSQUALITYPRESET_LOW : preset;
}

/*-------------------------------------------------------------------------*/

TGraphicsQualityPreset
CGraphicsQualityOptions::GetDefaultPreset( void ) const
{GUCEF_TRACE;

    return m_defaultPreset;
}

/*-------------------------------------------------------------------------*/

CGraphicsQualityOptions::TStringVector::size_type
CGraphicsQualityOptions::FindChoice( const CGraphicsQualityOption& option, const CString& value ) const
{GUCEF_TRACE;

    for ( TStringVector::size_type i=0; i<option.GetChoices().size(); ++i )
        if ( option.GetChoices()[ i ] == value )
            return i;
    return option.GetChoices().size();
}

/*-------------------------------------------------------------------------*/

bool
CGraphicsQualityOptions::Add( const CGraphicsQualityOption& option )
{GUCEF_TRACE;

    if ( option.GetName().IsNULLOrEmpty() || option.GetChoices().empty() || option.GetPresetValues().size() != GUCEF_GUI_GRAPHICSQUALITYPRESET_COUNT )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GraphicsQualityOptions: The option \"" << option.GetName() << "\" needs a name, choices and a value for each of the " << GUCEF_GUI_GRAPHICSQUALITYPRESET_COUNT << " presets" );
        return false;
    }
    for ( UInt32 p=0; p<GUCEF_GUI_GRAPHICSQUALITYPRESET_COUNT; ++p )
        if ( FindChoice( option, option.GetPresetValues()[ p ] ) >= option.GetChoices().size() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GraphicsQualityOptions: The value \"" << option.GetPresetValues()[ p ] << "\" of the preset " << CVideoSettings::GraphicsQualityPresetToString( (TGraphicsQualityPreset) p ) << " of the option \"" << option.GetName() << "\" is not one of its choices" );
            return false;
        }
    if ( GUCEF_NULL != Find( option.GetName() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GraphicsQualityOptions: There is an option \"" << option.GetName() << "\" already" );
        return false;
    }
    m_options.push_back( option );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGraphicsQualityOptions::Add( const CString& name, const CString& label, const CString& choices,
                              const CString& low, const CString& medium, const CString& high, const CString& ultra )
{GUCEF_TRACE;

    CGraphicsQualityOption::TStringVector presetValues;
    presetValues.push_back( low );
    presetValues.push_back( medium );
    presetValues.push_back( high );
    presetValues.push_back( ultra );
    CGraphicsQualityOption option;
    option.SetName( name );
    option.SetLabel( label );
    option.SetChoices( choices.ParseElements( '\n', false ) );
    option.SetPresetValues( presetValues );
    return Add( option );
}

/*-------------------------------------------------------------------------*/

UInt32
CGraphicsQualityOptions::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_options.size();
}

/*-------------------------------------------------------------------------*/

const CGraphicsQualityOption&
CGraphicsQualityOptions::Get( UInt32 index ) const
{GUCEF_TRACE;

    return m_options[ index ];
}

/*-------------------------------------------------------------------------*/

const CGraphicsQualityOption*
CGraphicsQualityOptions::Find( const CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_options.size(); ++i )
        if ( m_options[ i ].GetName() == name )
            return &m_options[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

TGraphicsQualityPreset
CGraphicsQualityOptions::GetPreset( const CVideoSettings& settings ) const
{GUCEF_TRACE;

    return settings.GetGraphicsQualityPreset( m_defaultPreset );
}

/*-------------------------------------------------------------------------*/

const CString&
CGraphicsQualityOptions::GetPresetValue( const CGraphicsQualityOption& option, TGraphicsQualityPreset preset ) const
{GUCEF_TRACE;

    return option.GetPresetValues()[ GRAPHICSQUALITYPRESET_CUSTOM == preset ? m_defaultPreset : preset ];
}

/*-------------------------------------------------------------------------*/

CString
CGraphicsQualityOptions::GetValue( const CVideoSettings& settings, const CString& name ) const
{GUCEF_TRACE;

    const CGraphicsQualityOption* option = Find( name );
    if ( GUCEF_NULL == option )
        return CString::Empty;
    const TGraphicsQualityPreset preset = GetPreset( settings );
    if ( GRAPHICSQUALITYPRESET_CUSTOM != preset )
        return GetPresetValue( *option, preset );

    // custom: what was picked, as long as it is still something that can be picked
    const CVideoSettings::TParameterMap& values = settings.GetGraphicsQualityOptions();
    CVideoSettings::TParameterMap::const_iterator i = values.find( name );
    if ( i != values.end() && FindChoice( *option, (*i).second ) < option->GetChoices().size() )
        return (*i).second;
    return GetPresetValue( *option, m_defaultPreset );
}

/*-------------------------------------------------------------------------*/

UInt32
CGraphicsQualityOptions::GetNumberValue( const CVideoSettings& settings, const CString& name, UInt32 defaultValue ) const
{GUCEF_TRACE;

    const CString value = GetValue( settings, name );
    return value.IsNULLOrEmpty() ? defaultValue : CORE::StringToUInt32( value, defaultValue );
}

/*-------------------------------------------------------------------------*/

bool
CGraphicsQualityOptions::GetToggleValue( const CVideoSettings& settings, const CString& name ) const
{GUCEF_TRACE;

    return GetValue( settings, name ).Lowercase() == "on";
}

/*-------------------------------------------------------------------------*/

void
CGraphicsQualityOptions::ApplyPreset( TGraphicsQualityPreset preset, CVideoSettings& settings ) const
{GUCEF_TRACE;

    // the values the settings are at now (for Custom they are kept), then the preset
    TValueMap values;
    for ( size_t i=0; i<m_options.size(); ++i )
        values[ m_options[ i ].GetName() ] = GRAPHICSQUALITYPRESET_CUSTOM == preset ? GetValue( settings, m_options[ i ].GetName() ) : GetPresetValue( m_options[ i ], preset );
    settings.ClearGraphicsQualityOptions();
    for ( TValueMap::const_iterator i = values.begin(); i != values.end(); ++i )
        settings.SetGraphicsQualityOption( (*i).first, (*i).second );
    settings.SetGraphicsQualityPreset( preset );
}

/*-------------------------------------------------------------------------*/

TGraphicsQualityPreset
CGraphicsQualityOptions::DetectPreset( const TValueMap& values, TGraphicsQualityPreset preferred ) const
{GUCEF_TRACE;

    if ( m_options.empty() )
        return m_defaultPreset;
    TGraphicsQualityPreset order[ GUCEF_GUI_GRAPHICSQUALITYPRESET_COUNT + 1 ];
    UInt32 count = 0;
    if ( preferred < GUCEF_GUI_GRAPHICSQUALITYPRESET_COUNT )
        order[ count++ ] = preferred;
    for ( UInt32 p=0; p<GUCEF_GUI_GRAPHICSQUALITYPRESET_COUNT; ++p )
        order[ count++ ] = (TGraphicsQualityPreset) p;
    for ( UInt32 o=0; o<count; ++o )
    {
        bool all = true;
        for ( size_t i=0; i<m_options.size() && all; ++i )
        {
            TValueMap::const_iterator v = values.find( m_options[ i ].GetName() );
            all = v != values.end() && (*v).second == GetPresetValue( m_options[ i ], order[ o ] );
        }
        if ( all )
            return order[ o ];
    }
    return GRAPHICSQUALITYPRESET_CUSTOM;
}

/*-------------------------------------------------------------------------*/

void
CGraphicsQualityOptions::SetValues( const TValueMap& values, CVideoSettings& settings, TGraphicsQualityPreset preferred ) const
{GUCEF_TRACE;

    const TGraphicsQualityPreset preset = DetectPreset( values, preferred );
    settings.ClearGraphicsQualityOptions();
    for ( size_t i=0; i<m_options.size(); ++i )
    {
        TValueMap::const_iterator v = values.find( m_options[ i ].GetName() );
        const bool known = v != values.end() && FindChoice( m_options[ i ], (*v).second ) < m_options[ i ].GetChoices().size();
        settings.SetGraphicsQualityOption( m_options[ i ].GetName(), known ? (*v).second : GetPresetValue( m_options[ i ], m_defaultPreset ) );
    }
    settings.SetGraphicsQualityPreset( preset );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
