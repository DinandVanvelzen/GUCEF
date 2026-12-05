/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include <string.h>

#include "gucefGUPPACK_CGupPackBuilderSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackBuilderSettings::CGupPackBuilderSettings( void )
    : m_volumeSink( GUCEF_NULL )
    , m_maxVolumeSize( 0 )
    , m_useWorkers( true )
    , m_overlay( false )
    , m_packName()
    , m_generation( 1 )
    , m_blockSizeLog2( CGupPackFormat::DefaultBlockSizeLog2 )
    , m_alignmentLog2( CGupPackFormat::DefaultAlignmentLog2 )
    , m_viewGranularityLog2( CGupPackFormat::DefaultViewGranularityLog2 )
    , m_useSolidBlocks( false )
    , m_solidMaxEntrySize( 0 )
    , m_chunkingMode( GUPPACK_CHUNKING_FIXED )
    , m_cdcMinSize( 0 )
    , m_cdcMaxSize( 0 )
    , m_creatorTool( "guppack builder" )
    , m_blockObserver( GUCEF_NULL )
    , m_security()
{GUCEF_TRACE;

    memset( m_basePackId, 0, sizeof( m_basePackId ) );
    memset( m_baseRootDigest, 0, sizeof( m_baseRootDigest ) );
    memset( m_packId, 0, sizeof( m_packId ) );
    memset( m_titleId, 0, sizeof( m_titleId ) );
}

/*-------------------------------------------------------------------------*/

CGupPackBuilderSettings::CGupPackBuilderSettings( const CGupPackBuilderSettings& src )
    : m_volumeSink( src.m_volumeSink )
    , m_maxVolumeSize( src.m_maxVolumeSize )
    , m_useWorkers( src.m_useWorkers )
    , m_overlay( src.m_overlay )
    , m_packName( src.m_packName )
    , m_generation( src.m_generation )
    , m_blockSizeLog2( src.m_blockSizeLog2 )
    , m_alignmentLog2( src.m_alignmentLog2 )
    , m_viewGranularityLog2( src.m_viewGranularityLog2 )
    , m_useSolidBlocks( src.m_useSolidBlocks )
    , m_solidMaxEntrySize( src.m_solidMaxEntrySize )
    , m_chunkingMode( src.m_chunkingMode )
    , m_cdcMinSize( src.m_cdcMinSize )
    , m_cdcMaxSize( src.m_cdcMaxSize )
    , m_creatorTool( src.m_creatorTool )
    , m_blockObserver( src.m_blockObserver )
    , m_security( src.m_security )
{GUCEF_TRACE;

    memcpy( m_basePackId, src.m_basePackId, sizeof( m_basePackId ) );
    memcpy( m_baseRootDigest, src.m_baseRootDigest, sizeof( m_baseRootDigest ) );
    memcpy( m_packId, src.m_packId, sizeof( m_packId ) );
    memcpy( m_titleId, src.m_titleId, sizeof( m_titleId ) );
}

/*-------------------------------------------------------------------------*/

CGupPackBuilderSettings&
CGupPackBuilderSettings::operator=( const CGupPackBuilderSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_volumeSink = src.m_volumeSink;
        m_maxVolumeSize = src.m_maxVolumeSize;
        m_useWorkers = src.m_useWorkers;
        m_overlay = src.m_overlay;
        memcpy( m_basePackId, src.m_basePackId, sizeof( m_basePackId ) );
        memcpy( m_baseRootDigest, src.m_baseRootDigest, sizeof( m_baseRootDigest ) );
        m_packName = src.m_packName;
        memcpy( m_packId, src.m_packId, sizeof( m_packId ) );
        memcpy( m_titleId, src.m_titleId, sizeof( m_titleId ) );
        m_generation = src.m_generation;
        m_blockSizeLog2 = src.m_blockSizeLog2;
        m_alignmentLog2 = src.m_alignmentLog2;
        m_viewGranularityLog2 = src.m_viewGranularityLog2;
        m_useSolidBlocks = src.m_useSolidBlocks;
        m_solidMaxEntrySize = src.m_solidMaxEntrySize;
        m_chunkingMode = src.m_chunkingMode;
        m_cdcMinSize = src.m_cdcMinSize;
        m_cdcMaxSize = src.m_cdcMaxSize;
        m_creatorTool = src.m_creatorTool;
        m_blockObserver = src.m_blockObserver;
        m_security = src.m_security;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackBuilderSettings::~CGupPackBuilderSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IGupPackVolumeSink*
CGupPackBuilderSettings::GetVolumeSink( void ) const
{GUCEF_TRACE;

    return m_volumeSink;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetVolumeSink( IGupPackVolumeSink* value )
{GUCEF_TRACE;

    m_volumeSink = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackBuilderSettings::GetMaxVolumeSize( void ) const
{GUCEF_TRACE;

    return m_maxVolumeSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetMaxVolumeSize( UInt64 value )
{GUCEF_TRACE;

    m_maxVolumeSize = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilderSettings::GetUseWorkers( void ) const
{GUCEF_TRACE;

    return m_useWorkers;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetUseWorkers( bool value )
{GUCEF_TRACE;

    m_useWorkers = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilderSettings::GetOverlay( void ) const
{GUCEF_TRACE;

    return m_overlay;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetOverlay( bool value )
{GUCEF_TRACE;

    m_overlay = value;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackBuilderSettings::GetBasePackId( void ) const
{GUCEF_TRACE;

    return m_basePackId;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetBasePackId( const UInt8* value16 )
{GUCEF_TRACE;

    if ( value16 != m_basePackId )
        memcpy( m_basePackId, value16, sizeof( m_basePackId ) );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackBuilderSettings::GetBaseRootDigest( void ) const
{GUCEF_TRACE;

    return m_baseRootDigest;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetBaseRootDigest( const UInt8* value32 )
{GUCEF_TRACE;

    if ( value32 != m_baseRootDigest )
        memcpy( m_baseRootDigest, value32, sizeof( m_baseRootDigest ) );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackBuilderSettings::GetPackName( void ) const
{GUCEF_TRACE;

    return m_packName;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetPackName( const CORE::CString& value )
{GUCEF_TRACE;

    m_packName = value;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackBuilderSettings::GetPackId( void ) const
{GUCEF_TRACE;

    return m_packId;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetPackId( const UInt8* value16 )
{GUCEF_TRACE;

    if ( value16 != m_packId )
        memcpy( m_packId, value16, sizeof( m_packId ) );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackBuilderSettings::GetTitleId( void ) const
{GUCEF_TRACE;

    return m_titleId;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetTitleId( const UInt8* value16 )
{GUCEF_TRACE;

    if ( value16 != m_titleId )
        memcpy( m_titleId, value16, sizeof( m_titleId ) );
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackBuilderSettings::GetGeneration( void ) const
{GUCEF_TRACE;

    return m_generation;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetGeneration( UInt64 value )
{GUCEF_TRACE;

    m_generation = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilderSettings::GetBlockSizeLog2( void ) const
{GUCEF_TRACE;

    return m_blockSizeLog2;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetBlockSizeLog2( UInt32 value )
{GUCEF_TRACE;

    m_blockSizeLog2 = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilderSettings::GetAlignmentLog2( void ) const
{GUCEF_TRACE;

    return m_alignmentLog2;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetAlignmentLog2( UInt32 value )
{GUCEF_TRACE;

    m_alignmentLog2 = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilderSettings::GetViewGranularityLog2( void ) const
{GUCEF_TRACE;

    return m_viewGranularityLog2;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetViewGranularityLog2( UInt32 value )
{GUCEF_TRACE;

    m_viewGranularityLog2 = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackBuilderSettings::GetUseSolidBlocks( void ) const
{GUCEF_TRACE;

    return m_useSolidBlocks;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetUseSolidBlocks( bool value )
{GUCEF_TRACE;

    m_useSolidBlocks = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilderSettings::GetSolidMaxEntrySize( void ) const
{GUCEF_TRACE;

    return m_solidMaxEntrySize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetSolidMaxEntrySize( UInt32 value )
{GUCEF_TRACE;

    m_solidMaxEntrySize = value;
}

/*-------------------------------------------------------------------------*/

EGupPackChunkingMode
CGupPackBuilderSettings::GetChunkingMode( void ) const
{GUCEF_TRACE;

    return m_chunkingMode;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetChunkingMode( EGupPackChunkingMode value )
{GUCEF_TRACE;

    m_chunkingMode = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilderSettings::GetCdcMinSize( void ) const
{GUCEF_TRACE;

    return m_cdcMinSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetCdcMinSize( UInt32 value )
{GUCEF_TRACE;

    m_cdcMinSize = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackBuilderSettings::GetCdcMaxSize( void ) const
{GUCEF_TRACE;

    return m_cdcMaxSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetCdcMaxSize( UInt32 value )
{GUCEF_TRACE;

    m_cdcMaxSize = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackBuilderSettings::GetCreatorTool( void ) const
{GUCEF_TRACE;

    return m_creatorTool;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetCreatorTool( const CORE::CString& value )
{GUCEF_TRACE;

    m_creatorTool = value;
}

/*-------------------------------------------------------------------------*/

IGupPackBlockObserver*
CGupPackBuilderSettings::GetBlockObserver( void ) const
{GUCEF_TRACE;

    return m_blockObserver;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetBlockObserver( IGupPackBlockObserver* value )
{GUCEF_TRACE;

    m_blockObserver = value;
}

/*-------------------------------------------------------------------------*/

const CGupPackSecuritySettings&
CGupPackBuilderSettings::GetSecurity( void ) const
{GUCEF_TRACE;

    return m_security;
}

/*-------------------------------------------------------------------------*/

CGupPackSecuritySettings&
CGupPackBuilderSettings::GetSecurity( void )
{GUCEF_TRACE;

    return m_security;
}

/*-------------------------------------------------------------------------*/

void
CGupPackBuilderSettings::SetSecurity( const CGupPackSecuritySettings& value )
{GUCEF_TRACE;

    m_security = value;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
