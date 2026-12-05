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

#ifndef GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H
#define GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CNOLOCK_H
#include "gucefMT_CNoLock.h"
#define GUCEF_MT_CNOLOCK_H
#endif /* GUCEF_MT_CNOLOCK_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWING_H
#include "gucefVECTORGFX_CDrawing.h"
#define GUCEF_VECTORGFX_CDRAWING_H
#endif /* GUCEF_VECTORGFX_CDRAWING_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGRENDERER_H
#include "gucefVECTORGFX_CDrawingRenderer.h"
#define GUCEF_VECTORGFX_CDRAWINGRENDERER_H
#endif /* GUCEF_VECTORGFX_CDRAWINGRENDERER_H ? */

#ifndef GUCEF_VECTORGFX_CMESHTESSELLATOR_H
#include "gucefVECTORGFX_CMeshTessellator.h"
#define GUCEF_VECTORGFX_CMESHTESSELLATOR_H
#endif /* GUCEF_VECTORGFX_CMESHTESSELLATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CTessellatedMesh, MT::CNoLock >  TTessellatedMeshNoLockPtr;

/**
 *  Keeps the meshes of drawings that were tessellated for a size in device pixels, so a widget that is drawn every frame in the
 *  same size and state costs a lookup. An entry is identified by the name and revision the caller gives the drawing, the size in
 *  device pixels, the fit and the parameters. The caller bumps the revision when it changes the drawing under the same name.
 *
 *  Meshes are handed out as shared pointers: an evicted mesh stays valid for whoever still holds it. Entries are dropped least
 *  recently used first when the meshes together take more than the budget. Not thread safe: one cache per drawing thread.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingMeshCache
{
    public:

    /** 'maxBytes' is the budget for the meshes that the cache holds on to */
    explicit CDrawingMeshCache( UInt32 maxBytes = 4 * 1024 * 1024 );

    ~CDrawingMeshCache();

    /**
     *  The mesh of the drawing placed in a target of 'targetWidth' x 'targetHeight' device pixels. Tessellates on a miss.
     *  Gives an empty pointer when the drawing cannot be drawn; a failed drawing is not kept.
     */
    TTessellatedMeshNoLockPtr Get( const CORE::CString& drawingName, UInt32 revision, const CDrawing& drawing, const CDrawingParameters& parameters,
                             Float64 targetWidth, Float64 targetHeight, TDrawingFit fit, const STessellationOptions& options = STessellationOptions() );

    /** As Get() with the transform from the units of the drawing to the units of the mesh given (a drawing that takes its size from parameters is placed with a scale only) */
    TTessellatedMeshNoLockPtr GetPlaced( const CORE::CString& drawingName, UInt32 revision, const CDrawing& drawing, const CDrawingParameters& parameters,
                                   const CAffine2D& placement, const STessellationOptions& options = STessellationOptions() );

    /** The mesh of an earlier Get() when it is still held; an empty pointer when not */
    TTessellatedMeshNoLockPtr Find( const CORE::CString& drawingName, UInt32 revision, const CDrawingParameters& parameters,
                              const CAffine2D& placement, const STessellationOptions& options = STessellationOptions() );

    /** Drops every entry of the drawing name, for every revision */
    void Remove( const CORE::CString& drawingName );

    void Clear( void );

    void SetMaxBytes( UInt32 maxBytes );

    UInt32 GetMaxBytes( void ) const;

    /** What the held meshes take together, in bytes */
    UInt32 GetByteSize( void ) const;

    UInt32 GetEntryCount( void ) const;

    UInt32 GetHitCount( void ) const;

    UInt32 GetMissCount( void ) const;

    private:

    CDrawingMeshCache( const CDrawingMeshCache& src );
    CDrawingMeshCache& operator=( const CDrawingMeshCache& src );

    struct SEntry
    {
        CORE::CString drawingName;
        TTessellatedMeshNoLockPtr mesh;
        UInt32 bytes;
        UInt64 lastUse;

        SEntry( void ) : drawingName(), mesh(), bytes( 0 ), lastUse( 0 ) {}
    };

    typedef GUCEF::map< CORE::CString, SEntry > TEntryMap;

    void MakeKey( const CORE::CString& drawingName, UInt32 revision, const CDrawingParameters& parameters, const CAffine2D& placement, const STessellationOptions& options );

    void Trim( const CORE::CString& keep );

    TEntryMap m_entries;
    CMeshTessellator m_tessellator;
    CORE::CString m_key;
    UInt32 m_maxBytes;
    UInt32 m_bytes;
    UInt64 m_clock;
    UInt32 m_hits;
    UInt32 m_misses;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGMESHCACHE_H ? */
