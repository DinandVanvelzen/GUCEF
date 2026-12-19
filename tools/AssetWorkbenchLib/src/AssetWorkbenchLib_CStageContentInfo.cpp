/*
 *  AssetWorkbenchLib: what a contact sheet lists about the content of a stage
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

#include "AssetWorkbenchLib_CStageContentInfo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageContentInfo::CStageContentInfo( void )
    : m_kind( ASSETCONVERTER::ASSETKIND_OTHER )
    , m_hasBounds( false )
    , m_bounds()
    , m_meshCount( 0 )
    , m_statistics()
    , m_pictureWidth( 0 )
    , m_pictureHeight( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::EAssetKind
CStageContentInfo::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CStageContentInfo::SetKind( ASSETCONVERTER::EAssetKind value )
{GUCEF_TRACE;

    m_kind = value;
}

/*-------------------------------------------------------------------------*/

const GEOMETRY::CTAxisAlignedBox3D< Float32 >&
CStageContentInfo::GetBounds( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

void
CStageContentInfo::SetBounds( const GEOMETRY::CTAxisAlignedBox3D< Float32 >& value )
{GUCEF_TRACE;

    m_bounds = value;
}

/*-------------------------------------------------------------------------*/

const SMeshStatistics&
CStageContentInfo::GetStatistics( void ) const
{GUCEF_TRACE;

    return m_statistics;
}

/*-------------------------------------------------------------------------*/

void
CStageContentInfo::SetStatistics( const SMeshStatistics& value )
{GUCEF_TRACE;

    m_statistics = value;
}

/*-------------------------------------------------------------------------*/

bool
CStageContentInfo::HasBounds( void ) const
{GUCEF_TRACE;

    return m_hasBounds;
}

/*-------------------------------------------------------------------------*/

void
CStageContentInfo::SetHasBounds( bool hasBounds )
{GUCEF_TRACE;

    m_hasBounds = hasBounds;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageContentInfo::GetMeshCount( void ) const
{GUCEF_TRACE;

    return m_meshCount;
}

/*-------------------------------------------------------------------------*/

void
CStageContentInfo::SetMeshCount( UInt32 count )
{GUCEF_TRACE;

    m_meshCount = count;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageContentInfo::GetPictureWidth( void ) const
{GUCEF_TRACE;

    return m_pictureWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageContentInfo::GetPictureHeight( void ) const
{GUCEF_TRACE;

    return m_pictureHeight;
}

/*-------------------------------------------------------------------------*/

void
CStageContentInfo::SetPictureSize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_pictureWidth = width;
    m_pictureHeight = height;
}

/*-------------------------------------------------------------------------*/

bool
CStageContentInfo::AreEqual( const SMeshStatistics& a, const SMeshStatistics& b )
{GUCEF_TRACE;

    if ( a.subMeshCount != b.subMeshCount || a.vertexCount != b.vertexCount || a.triangleCount != b.triangleCount ||
         a.boneCount != b.boneCount || a.animationCount != b.animationCount || a.lodLevelCount != b.lodLevelCount ||
         a.materialCount != b.materialCount || a.textureCount != b.textureCount || a.uvSetCount != b.uvSetCount ||
         a.textureMemory != b.textureMemory || a.hasNormals != b.hasNormals || a.hasTangents != b.hasTangents ||
         a.hasVertexColours != b.hasVertexColours || a.hasSkeleton != b.hasSkeleton || a.boundingRadius != b.boundingRadius )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        if ( a.boundsMin[ i ] != b.boundsMin[ i ] || a.boundsMax[ i ] != b.boundsMax[ i ] )
            return false;
    return a.materialNames == b.materialNames && a.textureNames == b.textureNames;
}

/*-------------------------------------------------------------------------*/

bool
CStageContentInfo::operator==( const CStageContentInfo& other ) const
{GUCEF_TRACE;

    return m_kind == other.m_kind &&
           m_hasBounds == other.m_hasBounds &&
           m_bounds == other.m_bounds &&
           m_meshCount == other.m_meshCount &&
           AreEqual( m_statistics, other.m_statistics ) &&
           m_pictureWidth == other.m_pictureWidth &&
           m_pictureHeight == other.m_pictureHeight;
}

/*-------------------------------------------------------------------------*/

bool
CStageContentInfo::operator!=( const CStageContentInfo& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
