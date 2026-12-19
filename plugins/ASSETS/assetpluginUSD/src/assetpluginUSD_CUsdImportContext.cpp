/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "assetpluginUSD_CUsdImportContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "usd";

/*-------------------------------------------------------------------------*/

CUsdImportContext::CUsdImportContext( const CUsdStage& stage, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath )
    : m_stage( &stage )
    , m_scene( &scene )
    , m_report( &report )
    , m_sourcePath( sourcePath )
    , m_uvNames()
    , m_reportedKinds()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUsdStage&
CUsdImportContext::GetStage( void ) const
{GUCEF_TRACE;

    return *m_stage;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CAssetScene&
CUsdImportContext::GetScene( void )
{GUCEF_TRACE;

    return *m_scene;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CConversionReport&
CUsdImportContext::GetReport( void )
{GUCEF_TRACE;

    return *m_report;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdImportContext::GetSourcePath( void ) const
{GUCEF_TRACE;

    return m_sourcePath;
}

/*-------------------------------------------------------------------------*/

Int32
CUsdImportContext::Lookup( ECache cache, const CORE::CString& key ) const
{GUCEF_TRACE;

    TIndexMap::const_iterator found = m_caches[ cache ].find( key );
    return found == m_caches[ cache ].end() ? -1 : (*found).second;
}

/*-------------------------------------------------------------------------*/

void
CUsdImportContext::Remember( ECache cache, const CORE::CString& key, Int32 index )
{GUCEF_TRACE;

    m_caches[ cache ][ key ] = index;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdImportContext::GetUvSetIndex( const CORE::CString& primvarName )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_uvNames.size(); ++i )
        if ( m_uvNames[ i ] == primvarName )
            return (UInt32) i;
    m_uvNames.push_back( primvarName );
    return (UInt32) m_uvNames.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CUsdImportContext::Info( const CORE::CString& subject, const CORE::CString& message )
{GUCEF_TRACE;

    m_report->AddInfo( SourceName, subject, message );
}

/*-------------------------------------------------------------------------*/

void
CUsdImportContext::Approximated( const CORE::CString& subject, const CORE::CString& message )
{GUCEF_TRACE;

    m_report->AddApproximation( SourceName, subject, message );
}

/*-------------------------------------------------------------------------*/

void
CUsdImportContext::Skipped( const CORE::CString& subject, const CORE::CString& message )
{GUCEF_TRACE;

    m_report->AddSkipped( SourceName, subject, message );
}

/*-------------------------------------------------------------------------*/

void
CUsdImportContext::Warning( const CORE::CString& subject, const CORE::CString& message )
{GUCEF_TRACE;

    m_report->AddWarning( SourceName, subject, message );
}

/*-------------------------------------------------------------------------*/

void
CUsdImportContext::ApproximatedOnce( const CORE::CString& kind, const CORE::CString& subject, const CORE::CString& message )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_reportedKinds.size(); ++i )
        if ( m_reportedKinds[ i ] == kind )
            return;
    m_reportedKinds.push_back( kind );
    Approximated( subject, message );
}

/*-------------------------------------------------------------------------*/

void
CUsdImportContext::SkippedOnce( const CORE::CString& kind, const CORE::CString& subject, const CORE::CString& message )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_reportedKinds.size(); ++i )
        if ( m_reportedKinds[ i ] == kind )
            return;
    m_reportedKinds.push_back( kind );
    Skipped( subject, message );
}

/*-------------------------------------------------------------------------*/

Float64
CUsdImportContext::GetMetersPerUnit( void ) const
{GUCEF_TRACE;

    return m_stage->GetMetersPerUnit();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
