/*
 *  pluginglueOGRE: The texture that holds the bone matrices of the skinned entities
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

#include <string.h>

#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgrePixelFormat.h"
#include "OgreMatrix4.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#include "pluginglueOGRE_CSkinningLayout.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H ? */

#include "pluginglueOGRE_CSkinningPaletteTexture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString&
CSkinningPaletteTexture::GetDefaultName( void )
{GUCEF_TRACE;

    static const CORE::CString name( "GucefSkinningPalette" );
    return name;
}

/*-------------------------------------------------------------------------*/

void
CSkinningPaletteTexture::TexelOf( UInt32 slot, UInt32 row, UInt32& x, UInt32& y )
{GUCEF_TRACE;

    const UInt32 texel = slot * (UInt32) TexelsPerMatrix + row;
    x = texel % (UInt32) TextureWidth;
    y = texel / (UInt32) TextureWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningPaletteTexture::GetTextureHeight( UInt32 capacity )
{GUCEF_TRACE;

    const UInt32 texels = capacity * (UInt32) TexelsPerMatrix;
    const UInt32 rows = ( texels + (UInt32) TextureWidth - 1 ) / (UInt32) TextureWidth;
    return rows < 1 ? 1 : rows;
}

/*-------------------------------------------------------------------------*/

CSkinningPaletteTexture::CSkinningPaletteTexture( UInt32 capacity, const CORE::CString& name )
    : m_capacity( capacity < 1 ? 1 : capacity )
    , m_name( name )
    , m_texels()
    , m_blocks()
    , m_texture()
    , m_dirtyFirst( 1 )
    , m_dirtyLast( 0 )
{GUCEF_TRACE;

    const UInt32 height = GetTextureHeight( m_capacity );
    m_texels.resize( (size_t) height * (UInt32) TextureWidth * 4, 0.0f );
    // every matrix is the identity
    static const Float32 identity[ FloatsPerMatrix ] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };
    for ( UInt32 slot=0; slot<m_capacity; ++slot )
        for ( UInt32 row=0; row<(UInt32) TexelsPerMatrix; ++row )
        {
            UInt32 x, y;
            TexelOf( slot, row, x, y );
            ::memcpy( &m_texels[ ( (size_t) y * (UInt32) TextureWidth + x ) * 4 ], identity + 4 * row, 4 * sizeof( Float32 ) );
        }
}

/*-------------------------------------------------------------------------*/

CSkinningPaletteTexture::~CSkinningPaletteTexture()
{GUCEF_TRACE;

    DestroyTexture();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkinningPaletteTexture::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningPaletteTexture::GetCapacity( void ) const
{GUCEF_TRACE;

    return m_capacity;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningPaletteTexture::GetAllocated( void ) const
{GUCEF_TRACE;

    UInt32 total = 0;
    for ( size_t i=0; i<m_blocks.size(); ++i )
        total += m_blocks[ i ].count;
    return total;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningPaletteTexture::GetLargestFreeRun( void ) const
{GUCEF_TRACE;

    UInt32 largest = 0;
    UInt32 at = 0;
    for ( size_t i=0; i<=m_blocks.size(); ++i )
    {
        const UInt32 end = i < m_blocks.size() ? m_blocks[ i ].base : m_capacity;
        if ( end - at > largest )
            largest = end - at;
        if ( i < m_blocks.size() )
            at = m_blocks[ i ].base + m_blocks[ i ].count;
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::Allocate( UInt32 count, UInt32& base )
{GUCEF_TRACE;

    base = 0;
    if ( 0 == count || count > (UInt32) CSkinningLayout::MaxBones )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSkinningPaletteTexture: A block of " << count << " matrices is refused: a skeleton has 1 to "
                         << (UInt32) CSkinningLayout::MaxBones << " bones" );
        return false;
    }
    UInt32 at = 0;
    size_t insertAt = 0;
    bool found = false;
    for ( size_t i=0; i<=m_blocks.size() && !found; ++i )
    {
        const UInt32 end = i < m_blocks.size() ? m_blocks[ i ].base : m_capacity;
        if ( end >= at && end - at >= count )
        {
            found = true;
            insertAt = i;
            base = at;
        }
        else
        if ( i < m_blocks.size() )
        {
            at = m_blocks[ i ].base + m_blocks[ i ].count;
        }
    }
    if ( !found )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSkinningPaletteTexture: A block of " << count << " matrices is refused: the palette " << m_name
                         << " holds " << m_capacity << ", " << GetAllocated() << " are in use and the largest free run is " << GetLargestFreeRun() );
        return false;
    }
    SBlock block;
    block.base = base;
    block.count = count;
    m_blocks.insert( m_blocks.begin() + insertAt, block );
    static const Float32 identity[ FloatsPerMatrix ] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };
    for ( UInt32 bone=0; bone<count; ++bone )
        SetMatrix( base, bone, identity );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::Release( UInt32 base )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_blocks.size(); ++i )
    {
        if ( m_blocks[ i ].base == base )
        {
            m_blocks.erase( m_blocks.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CSkinningPaletteTexture::SBlock*
CSkinningPaletteTexture::FindBlock( UInt32 base ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_blocks.size(); ++i )
        if ( m_blocks[ i ].base == base )
            return &m_blocks[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningPaletteTexture::GetBlockSize( UInt32 base ) const
{GUCEF_TRACE;

    const SBlock* block = FindBlock( base );
    return GUCEF_NULL == block ? 0 : block->count;
}

/*-------------------------------------------------------------------------*/

void
CSkinningPaletteTexture::MarkDirty( UInt32 slot )
{GUCEF_TRACE;

    UInt32 x, firstRow, lastRow;
    TexelOf( slot, 0, x, firstRow );
    TexelOf( slot, (UInt32) TexelsPerMatrix - 1, x, lastRow );
    if ( m_dirtyFirst > m_dirtyLast )
    {
        m_dirtyFirst = firstRow;
        m_dirtyLast = lastRow;
        return;
    }
    if ( firstRow < m_dirtyFirst )
        m_dirtyFirst = firstRow;
    if ( lastRow > m_dirtyLast )
        m_dirtyLast = lastRow;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::SetMatrix( UInt32 base, UInt32 bone, const Float32* rows )
{GUCEF_TRACE;

    const SBlock* block = FindBlock( base );
    if ( GUCEF_NULL == block || bone >= block->count || GUCEF_NULL == rows )
        return false;
    const UInt32 slot = base + bone;
    bool changed = false;
    for ( UInt32 row=0; row<(UInt32) TexelsPerMatrix; ++row )
    {
        UInt32 x, y;
        TexelOf( slot, row, x, y );
        Float32* texel = &m_texels[ ( (size_t) y * (UInt32) TextureWidth + x ) * 4 ];
        if ( 0 != ::memcmp( texel, rows + 4 * row, 4 * sizeof( Float32 ) ) )
        {
            ::memcpy( texel, rows + 4 * row, 4 * sizeof( Float32 ) );
            changed = true;
        }
    }
    if ( changed )
        MarkDirty( slot );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::SetMatrices( UInt32 base, UInt32 count, const Ogre::Affine3* matrices )
{GUCEF_TRACE;

    const SBlock* block = FindBlock( base );
    if ( GUCEF_NULL == block || count > block->count || ( count > 0 && GUCEF_NULL == matrices ) )
        return false;
    for ( UInt32 bone=0; bone<count; ++bone )
    {
        Float32 rows[ FloatsPerMatrix ];
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 c=0; c<4; ++c )
                rows[ 4 * r + c ] = (Float32) matrices[ bone ][ r ][ c ];
        SetMatrix( base, bone, rows );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::GetMatrix( UInt32 slot, Float32* rows ) const
{GUCEF_TRACE;

    if ( slot >= m_capacity || GUCEF_NULL == rows )
        return false;
    for ( UInt32 row=0; row<(UInt32) TexelsPerMatrix; ++row )
    {
        UInt32 x, y;
        TexelOf( slot, row, x, y );
        ::memcpy( rows + 4 * row, &m_texels[ ( (size_t) y * (UInt32) TextureWidth + x ) * 4 ], 4 * sizeof( Float32 ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::CreateTexture( const CORE::CString& group )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() )
        return false;
    DestroyTexture();
    try
    {
        const UInt32 height = GetTextureHeight( m_capacity );
        m_texture = Ogre::TextureManager::getSingleton().createManual( m_name.STL_String(), group.STL_String(), Ogre::TEX_TYPE_2D,
                                                                       (Ogre::uint) TextureWidth, height, 0, Ogre::PF_FLOAT32_RGBA, Ogre::TU_STATIC_WRITE_ONLY );
        m_dirtyFirst = 0;
        m_dirtyLast = height - 1;
        return Upload();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSkinningPaletteTexture: The texture " << m_name << " cannot be made: " << e.getDescription() );
        m_texture.reset();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CSkinningPaletteTexture::DestroyTexture( void )
{GUCEF_TRACE;

    if ( m_texture && GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
        Ogre::TextureManager::getSingleton().remove( m_texture );
    m_texture.reset();
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::HasTexture( void ) const
{GUCEF_TRACE;

    return m_texture ? true : false;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningPaletteTexture::GetDirtyRowCount( void ) const
{GUCEF_TRACE;

    return m_dirtyFirst > m_dirtyLast ? 0 : m_dirtyLast - m_dirtyFirst + 1;
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPaletteTexture::Upload( void )
{GUCEF_TRACE;

    if ( !m_texture )
        return false;
    if ( m_dirtyFirst > m_dirtyLast )
        return true;
    try
    {
        const UInt32 rows = m_dirtyLast - m_dirtyFirst + 1;
        const Ogre::PixelBox source( (size_t) TextureWidth, rows, 1, Ogre::PF_FLOAT32_RGBA, &m_texels[ (size_t) m_dirtyFirst * (UInt32) TextureWidth * 4 ] );
        m_texture->getBuffer()->blitFromMemory( source, Ogre::Box( 0, m_dirtyFirst, (size_t) TextureWidth, m_dirtyLast + 1 ) );
        m_dirtyFirst = 1;
        m_dirtyLast = 0;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSkinningPaletteTexture: The texture " << m_name << " cannot be updated: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
