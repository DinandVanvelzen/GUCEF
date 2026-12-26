/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CDrawingMeshCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
Quantize( Float64 value, Float64 steps )
{GUCEF_TRACE;

    if ( value <= 0.0 )
        return 0;
    return (UInt32) ( value * steps + 0.5 );
}

/*-------------------------------------------------------------------------*/

CDrawingMeshCache::CDrawingMeshCache( UInt32 maxBytes )
    : m_entries() ,
      m_tessellator() ,
      m_key() ,
      m_maxBytes( maxBytes ) ,
      m_bytes( 0 ) ,
      m_clock( 0 ) ,
      m_hits( 0 ) ,
      m_misses( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingMeshCache::~CDrawingMeshCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDrawingMeshCache::MakeKey( const CORE::CString& drawingName, UInt32 revision, const CDrawingParameters& parameters, const CAffine2D& placement, const STessellationOptions& options )
{GUCEF_TRACE;

    // the unit separator keeps names and values from running into each other
    m_key = drawingName;
    m_key += '\x1f';
    m_key += CORE::UInt32ToString( revision );
    m_key += '\x1f';
    // the placement to 1/256 of a unit: scale and offset decide what the mesh looks like
    const Float64 parts[ 6 ] = { placement.a, placement.b, placement.c, placement.d, placement.e, placement.f };
    for ( UInt32 i=0; i<6; ++i )
    {
        m_key += CORE::Int32ToString( (Int32) ( parts[ i ] * 256.0 + ( parts[ i ] < 0.0 ? -0.5 : 0.5 ) ) );
        m_key += ',';
    }
    m_key += '\x1f';
    m_key += CORE::UInt32ToString( Quantize( options.fringe, 64.0 ) );
    m_key += '/';
    m_key += CORE::UInt32ToString( Quantize( options.flattenTolerance, 1000.0 ) );

    const CDrawingParameters::TParameterMap& values = parameters.GetMap();
    for ( CDrawingParameters::TParameterMap::const_iterator i = values.begin(); i != values.end(); ++i )
    {
        m_key += '\x1f';
        m_key += (*i).first;
        m_key += '=';
        m_key += (*i).second;
    }
}

/*-------------------------------------------------------------------------*/

TTessellatedMeshNoLockPtr
CDrawingMeshCache::Find( const CORE::CString& drawingName, UInt32 revision, const CDrawingParameters& parameters,
                         const CAffine2D& placement, const STessellationOptions& options )
{GUCEF_TRACE;

    MakeKey( drawingName, revision, parameters, placement, options );
    TEntryMap::iterator i = m_entries.find( m_key );
    if ( i == m_entries.end() )
        return TTessellatedMeshNoLockPtr();

    (*i).second.lastUse = ++m_clock;
    return (*i).second.mesh;
}

/*-------------------------------------------------------------------------*/

TTessellatedMeshNoLockPtr
CDrawingMeshCache::Get( const CORE::CString& drawingName, UInt32 revision, const CDrawing& drawing, const CDrawingParameters& parameters,
                        Float64 targetWidth, Float64 targetHeight, TDrawingFit fit, const STessellationOptions& options )
{GUCEF_TRACE;

    return GetPlaced( drawingName, revision, drawing, parameters, CDrawingRenderer::FitTransform( drawing.GetWidth(), drawing.GetHeight(), targetWidth, targetHeight, fit ), options );
}

/*-------------------------------------------------------------------------*/

TTessellatedMeshNoLockPtr
CDrawingMeshCache::GetPlaced( const CORE::CString& drawingName, UInt32 revision, const CDrawing& drawing, const CDrawingParameters& parameters,
                              const CAffine2D& placement, const STessellationOptions& options )
{GUCEF_TRACE;

    MakeKey( drawingName, revision, parameters, placement, options );
    TEntryMap::iterator i = m_entries.find( m_key );
    if ( i != m_entries.end() )
    {
        ++m_hits;
        (*i).second.lastUse = ++m_clock;
        return (*i).second.mesh;
    }

    ++m_misses;
    TTessellatedMeshNoLockPtr mesh( GUCEF_NEW CTessellatedMesh() );
    if ( !m_tessellator.Tessellate( drawing, parameters, placement, options, *mesh ) )
        return TTessellatedMeshNoLockPtr();

    SEntry& entry = m_entries[ m_key ];
    entry.drawingName = drawingName;
    entry.mesh = mesh;
    entry.bytes = mesh->GetByteSize();
    entry.lastUse = ++m_clock;
    m_bytes += entry.bytes;

    const CORE::CString keep = m_key;
    Trim( keep );
    return mesh;
}

/*-------------------------------------------------------------------------*/

void
CDrawingMeshCache::Trim( const CORE::CString& keep )
{GUCEF_TRACE;

    // the entry that was just made is kept even when it alone is over the budget
    while ( m_bytes > m_maxBytes && m_entries.size() > 1 )
    {
        TEntryMap::iterator oldest = m_entries.end();
        for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        {
            if ( (*i).first == keep )
                continue;
            if ( oldest == m_entries.end() || (*i).second.lastUse < (*oldest).second.lastUse )
                oldest = i;
        }
        if ( oldest == m_entries.end() )
            return;
        m_bytes -= (*oldest).second.bytes;
        m_entries.erase( oldest );
    }
}

/*-------------------------------------------------------------------------*/

void
CDrawingMeshCache::Remove( const CORE::CString& drawingName )
{GUCEF_TRACE;

    // the keys of a drawing start with its name and the unit separator, so its entries stand together
    TEntryMap::iterator i = m_entries.lower_bound( drawingName + "\x1f" );
    while ( i != m_entries.end() && (*i).second.drawingName == drawingName )
    {
        m_bytes -= (*i).second.bytes;
        m_entries.erase( i++ );
    }
}

/*-------------------------------------------------------------------------*/

void
CDrawingMeshCache::Clear( void )
{GUCEF_TRACE;

    m_entries.clear();
    m_bytes = 0;
}

/*-------------------------------------------------------------------------*/

void
CDrawingMeshCache::SetMaxBytes( UInt32 maxBytes )
{GUCEF_TRACE;

    m_maxBytes = maxBytes;
    Trim( CORE::CString() );
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawingMeshCache::GetMaxBytes( void ) const
{GUCEF_TRACE;

    return m_maxBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawingMeshCache::GetByteSize( void ) const
{GUCEF_TRACE;

    return m_bytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawingMeshCache::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawingMeshCache::GetHitCount( void ) const
{GUCEF_TRACE;

    return m_hits;
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawingMeshCache::GetMissCount( void ) const
{GUCEF_TRACE;

    return m_misses;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
