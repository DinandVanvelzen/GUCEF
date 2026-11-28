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

#ifndef GUCEF_CORE_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_ESSENTIALS_H
#endif /* GUCEF_CORE_ESSENTIALS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefGUI_CInstallSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CInstallSettings::ConfigSectionName = "InstallSettings";

namespace {

const char* const SourceOrderNodeName = "SourceOrder";
const char* const SourceNodeName = "Source";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstallSettings::CInstallSettings( void )
    : CIConfigurable()
    , m_installLocation()
    , m_downloadLimitKiBPerSecond( 0 )
    , m_uploadLimitKiBPerSecond( 0 )
    , m_parallelDownloads( DEFAULT_PARALLEL_DOWNLOADS )
    , m_autoUpdateMode( AUTOUPDATEMODE_DOWNLOAD_ONLY )
    , m_allowSeeding( false )
    , m_sourceOrder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallSettings::CInstallSettings( const CInstallSettings& src )
    : CIConfigurable()
    , m_installLocation( src.m_installLocation )
    , m_downloadLimitKiBPerSecond( src.m_downloadLimitKiBPerSecond )
    , m_uploadLimitKiBPerSecond( src.m_uploadLimitKiBPerSecond )
    , m_parallelDownloads( src.m_parallelDownloads )
    , m_autoUpdateMode( src.m_autoUpdateMode )
    , m_allowSeeding( src.m_allowSeeding )
    , m_sourceOrder( src.m_sourceOrder )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallSettings::~CInstallSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallSettings&
CInstallSettings::operator=( const CInstallSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_installLocation = src.m_installLocation;
        m_downloadLimitKiBPerSecond = src.m_downloadLimitKiBPerSecond;
        m_uploadLimitKiBPerSecond = src.m_uploadLimitKiBPerSecond;
        m_parallelDownloads = src.m_parallelDownloads;
        m_autoUpdateMode = src.m_autoUpdateMode;
        m_allowSeeding = src.m_allowSeeding;
        m_sourceOrder = src.m_sourceOrder;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettings::operator==( const CInstallSettings& other ) const
{GUCEF_TRACE;

    return m_installLocation == other.m_installLocation                         &&
           m_downloadLimitKiBPerSecond == other.m_downloadLimitKiBPerSecond     &&
           m_uploadLimitKiBPerSecond == other.m_uploadLimitKiBPerSecond         &&
           m_parallelDownloads == other.m_parallelDownloads                     &&
           m_autoUpdateMode == other.m_autoUpdateMode                           &&
           m_allowSeeding == other.m_allowSeeding                               &&
           m_sourceOrder == other.m_sourceOrder                                 ;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettings::operator!=( const CInstallSettings& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CInstallSettings::SetInstallLocation( const CString& location )
{GUCEF_TRACE;

    m_installLocation = location;
}

/*-------------------------------------------------------------------------*/

const CString&
CInstallSettings::GetInstallLocation( void ) const
{GUCEF_TRACE;

    return m_installLocation;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettings::SetDownloadLimitKiBPerSecond( UInt32 limit )
{GUCEF_TRACE;

    m_downloadLimitKiBPerSecond = limit;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstallSettings::GetDownloadLimitKiBPerSecond( void ) const
{GUCEF_TRACE;

    return m_downloadLimitKiBPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettings::SetUploadLimitKiBPerSecond( UInt32 limit )
{GUCEF_TRACE;

    m_uploadLimitKiBPerSecond = limit;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstallSettings::GetUploadLimitKiBPerSecond( void ) const
{GUCEF_TRACE;

    return m_uploadLimitKiBPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettings::SetParallelDownloads( UInt32 count )
{GUCEF_TRACE;

    m_parallelDownloads = count < (UInt32) MIN_PARALLEL_DOWNLOADS ? (UInt32) MIN_PARALLEL_DOWNLOADS : count;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstallSettings::GetParallelDownloads( void ) const
{GUCEF_TRACE;

    return m_parallelDownloads;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettings::SetAutoUpdateMode( EAutoUpdateMode mode )
{GUCEF_TRACE;

    if ( (UInt32) mode < (UInt32) AUTOUPDATEMODE_COUNT )
        m_autoUpdateMode = mode;
}

/*-------------------------------------------------------------------------*/

EAutoUpdateMode
CInstallSettings::GetAutoUpdateMode( void ) const
{GUCEF_TRACE;

    return m_autoUpdateMode;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettings::SetAllowSeeding( bool allowSeeding )
{GUCEF_TRACE;

    m_allowSeeding = allowSeeding;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettings::GetAllowSeeding( void ) const
{GUCEF_TRACE;

    return m_allowSeeding;
}

/*-------------------------------------------------------------------------*/

void
CInstallSettings::SetSourceOrder( const TStringVector& sourceNames )
{GUCEF_TRACE;

    m_sourceOrder.clear();
    for ( UInt32 i=0; i<(UInt32) sourceNames.size(); ++i )
    {
        const CString& name = sourceNames[ i ];
        if ( name.IsNULLOrEmpty() )
            continue;
        bool known = false;
        for ( UInt32 n=0; n<(UInt32) m_sourceOrder.size() && !known; ++n )
            known = m_sourceOrder[ n ] == name;
        if ( !known )
            m_sourceOrder.push_back( name );
    }
}

/*-------------------------------------------------------------------------*/

const CInstallSettings::TStringVector&
CInstallSettings::GetSourceOrder( void ) const
{GUCEF_TRACE;

    return m_sourceOrder;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettings::SaveConfig( GUCEF::CORE::CDataNode& tree ) const
{GUCEF_TRACE;

    CORE::CDataNode* section = tree.Structure( ConfigSectionName, '/' );
    if ( GUCEF_NULL == section )
        return false;

    section->SetAttribute( "installLocation", m_installLocation );
    section->SetAttribute( "downloadLimitKiBPerSecond", m_downloadLimitKiBPerSecond );
    section->SetAttribute( "uploadLimitKiBPerSecond", m_uploadLimitKiBPerSecond );
    section->SetAttribute( "parallelDownloads", m_parallelDownloads );
    section->SetAttribute( "autoUpdate", AutoUpdateModeToString( m_autoUpdateMode ) );
    section->SetAttribute( "allowSeeding", m_allowSeeding );

    section->DelChild( SourceOrderNodeName );
    if ( !m_sourceOrder.empty() )
    {
        CORE::CDataNode* sources = section->AddChild( SourceOrderNodeName );
        for ( UInt32 i=0; i<(UInt32) m_sourceOrder.size(); ++i )
        {
            CORE::CDataNode* source = sources->AddChild( SourceNodeName );
            source->SetAttribute( "name", m_sourceOrder[ i ] );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstallSettings::LoadConfig( const GUCEF::CORE::CDataNode& treeroot )
{GUCEF_TRACE;

    const CORE::CDataNode* section = &treeroot;
    if ( treeroot.GetName() != ConfigSectionName )
        section = treeroot.FindChild( ConfigSectionName );
    if ( GUCEF_NULL == section )
        return false;

    m_installLocation = section->GetAttributeValueOrChildValueByName( "installLocation" ).AsString( m_installLocation, true );
    m_downloadLimitKiBPerSecond = section->GetAttributeValueOrChildValueByName( "downloadLimitKiBPerSecond" ).AsUInt32( m_downloadLimitKiBPerSecond, true );
    m_uploadLimitKiBPerSecond = section->GetAttributeValueOrChildValueByName( "uploadLimitKiBPerSecond" ).AsUInt32( m_uploadLimitKiBPerSecond, true );
    SetParallelDownloads( section->GetAttributeValueOrChildValueByName( "parallelDownloads" ).AsUInt32( m_parallelDownloads, true ) );
    m_autoUpdateMode = StringToAutoUpdateMode( section->GetAttributeValueOrChildValueByName( "autoUpdate" ).AsString( CString::Empty, true ), m_autoUpdateMode );
    m_allowSeeding = section->GetAttributeValueOrChildValueByName( "allowSeeding" ).AsBool( m_allowSeeding, true );

    const CORE::CDataNode* sources = section->FindChild( SourceOrderNodeName );
    if ( GUCEF_NULL != sources )
    {
        TStringVector names;
        for ( CORE::CDataNode::const_iterator i = sources->ConstBegin(); i != sources->ConstEnd(); ++i )
        {
            const CORE::CDataNode* source = (*i);
            if ( GUCEF_NULL != source && source->GetName() == SourceNodeName )
                names.push_back( source->GetAttributeValueOrChildValueByName( "name" ).AsString( CString::Empty, true ) );
        }
        SetSourceOrder( names );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstallSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUI::CInstallSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
