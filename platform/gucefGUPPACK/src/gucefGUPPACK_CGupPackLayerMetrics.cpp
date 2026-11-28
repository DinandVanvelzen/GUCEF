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

#include "gucefGUPPACK_CGupPackLayerMetrics.h"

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

CGupPackLayerMetrics::CGupPackLayerMetrics( void )
    : m_layerCount( 0 )
    , m_baseBytes( 0 )
    , m_deltaBytes( 0 )
    , m_replacedBytes( 0 )
    , m_fileCount( 0 )
    , m_changedFileCount( 0 )
    , m_changedBlockCount( 0 )
    , m_blocksOutsideBase( 0 )
    , m_layersTouchedTotal( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackLayerMetrics::~CGupPackLayerMetrics()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerMetrics::GetLayerCount( void ) const
{GUCEF_TRACE;

    return m_layerCount;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetLayerCount( UInt32 value )
{GUCEF_TRACE;

    m_layerCount = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerMetrics::GetBaseBytes( void ) const
{GUCEF_TRACE;

    return m_baseBytes;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetBaseBytes( UInt64 value )
{GUCEF_TRACE;

    m_baseBytes = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerMetrics::GetDeltaBytes( void ) const
{GUCEF_TRACE;

    return m_deltaBytes;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetDeltaBytes( UInt64 value )
{GUCEF_TRACE;

    m_deltaBytes = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerMetrics::GetReplacedBytes( void ) const
{GUCEF_TRACE;

    return m_replacedBytes;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetReplacedBytes( UInt64 value )
{GUCEF_TRACE;

    m_replacedBytes = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerMetrics::GetFileCount( void ) const
{GUCEF_TRACE;

    return m_fileCount;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetFileCount( UInt32 value )
{GUCEF_TRACE;

    m_fileCount = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerMetrics::GetChangedFileCount( void ) const
{GUCEF_TRACE;

    return m_changedFileCount;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetChangedFileCount( UInt32 value )
{GUCEF_TRACE;

    m_changedFileCount = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerMetrics::GetChangedBlockCount( void ) const
{GUCEF_TRACE;

    return m_changedBlockCount;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetChangedBlockCount( UInt64 value )
{GUCEF_TRACE;

    m_changedBlockCount = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerMetrics::GetBlocksOutsideBase( void ) const
{GUCEF_TRACE;

    return m_blocksOutsideBase;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetBlocksOutsideBase( UInt64 value )
{GUCEF_TRACE;

    m_blocksOutsideBase = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerMetrics::GetLayersTouchedTotal( void ) const
{GUCEF_TRACE;

    return m_layersTouchedTotal;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerMetrics::SetLayersTouchedTotal( UInt64 value )
{GUCEF_TRACE;

    m_layersTouchedTotal = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackLayerMetrics::GetInstalledBytes( void ) const
{GUCEF_TRACE;

    return m_baseBytes + m_deltaBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerMetrics::GetDeltaPercentOfBase( void ) const
{GUCEF_TRACE;

    if ( m_baseBytes == 0 )
        return m_deltaBytes == 0 ? 0 : 0xFFFFFFFFu;
    const UInt64 percent = ( m_deltaBytes * 100 ) / m_baseBytes;
    return percent > 0xFFFFFFFFull ? 0xFFFFFFFFu : (UInt32) percent;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerMetrics::GetReplacedPercentOfBase( void ) const
{GUCEF_TRACE;

    if ( m_baseBytes == 0 )
        return 0;
    const UInt64 percent = ( m_replacedBytes * 100 ) / m_baseBytes;
    return percent > 100 ? 100 : (UInt32) percent;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerMetrics::GetOutsideBasePercent( void ) const
{GUCEF_TRACE;

    if ( m_changedBlockCount == 0 )
        return 0;
    return (UInt32) ( ( m_blocksOutsideBase * 100 ) / m_changedBlockCount );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerMetrics::GetReadAmplificationHundredths( void ) const
{GUCEF_TRACE;

    if ( m_changedFileCount == 0 )
        return 100;
    return (UInt32) ( ( m_layersTouchedTotal * 100 ) / m_changedFileCount );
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
