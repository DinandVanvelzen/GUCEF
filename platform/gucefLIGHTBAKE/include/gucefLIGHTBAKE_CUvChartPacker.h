/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_LIGHTBAKE_CUVCHARTPACKER_H
#define GUCEF_LIGHTBAKE_CUVCHARTPACKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_LIGHTBAKE_CUVATLASMESH_H
#include "gucefLIGHTBAKE_CUvAtlasMesh.h"
#define GUCEF_LIGHTBAKE_CUVATLASMESH_H
#endif /* GUCEF_LIGHTBAKE_CUVATLASMESH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives triangle meshes a layout in the texture with xatlas, without a scene to bake: meshes go in with AddMesh(), Generate() makes
 *  the layout and GetMesh() gives the result of each mesh.
 *
 *  What is laid out (SetLayout):
 *  - LAYOUT_NEW: islands are grown from the triangles. Texture coordinates of the meshes, when there are any, are a hint for where the
 *    seams go.
 *  - LAYOUT_PACK_ISLANDS: the islands of the texture coordinates of the meshes stay and are only moved, turned and scaled. The texture
 *    coordinates are in texels of the texture that the mesh had, so that the islands of all meshes keep their density relative to
 *    each other. A mesh is one source texture: islands of different meshes never become one.
 *
 *  How dense it is:
 *  - With SetTexelsPerUnit( 0 ), the default, everything goes on one page of exactly the page size, as large as it fits. Generate()
 *    fails when the islands do not fit at any density that leaves the largest island a texel.
 *  - With a density above 0 the islands get that many texels per unit of length and as many pages as they need, none of which is larger
 *    than the page size; the pages have the size that xatlas finds. LAYOUT_PACK_ISLANDS does not know lengths: there the value is texels
 *    of the page per texel of the source.
 *
 *  Islands are stretched to whole texels, or to whole blocks when they are block aligned, so a small island gets some more texels than
 *  its weight asks for. LAYOUT_NEW can mirror an island; LAYOUT_PACK_ISLANDS does not, and islands that share the same texels of their
 *  texture through a common corner stay on each other.
 *
 *  Triangles that cannot be laid out, because they have no area or coordinates that are not finite, stay in the result and cover no
 *  texel: their corners are on one island, or all at the place of a neighbour when there is one.
 *
 *  The result is the same for the same input. An object is used by one thread at a time; different objects can be used by different threads.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CUvChartPacker
{
    public:

    typedef GUCEF::vector< TVector3 > TVector3Vector;
    typedef GUCEF::vector< TVector2 > TVector2Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    enum ELayout
    {
        LAYOUT_NEW = 0,
        LAYOUT_PACK_ISLANDS
    };
    typedef enum ELayout TLayout;

    CUvChartPacker( void );

    ~CUvChartPacker();

    /** Default LAYOUT_NEW */
    void SetLayout( TLayout layout )                                        { m_layout = layout; }
    TLayout GetLayout( void ) const                                         { return m_layout; }

    /** The side of a page in texels, default 1024 */
    void SetPageSize( UInt32 texels )                                       { m_pageSize = texels; }
    UInt32 GetPageSize( void ) const                                        { return m_pageSize; }

    /** Default 0: one page that is filled */
    void SetTexelsPerUnit( Float32 texelsPerUnit )                          { m_texelsPerUnit = texelsPerUnit; }
    Float32 GetTexelsPerUnit( void ) const                                  { return m_texelsPerUnit; }

    /** The least number of texels between two islands that neither of them uses, also not for bilinear filtering, default 2 */
    void SetPadding( UInt32 texels )                                        { m_padding = texels; }
    UInt32 GetPadding( void ) const                                         { return m_padding; }

    /** Whether islands start at the blocks of 4 x 4 texels of the block compressed formats, default false */
    void SetIsBlockAligned( bool isBlockAligned )                           { m_isBlockAligned = isBlockAligned; }
    bool IsBlockAligned( void ) const                                       { return m_isBlockAligned; }

    /**
     *  With LAYOUT_NEW: an edge is always a border of islands when the normals that its two triangles have at it are more than this many
     *  degrees apart. Default 180: no edge is. It needs meshes with normals.
     */
    void SetHardEdgeAngle( Float32 degrees )                                { m_hardEdgeAngle = degrees; }
    Float32 GetHardEdgeAngle( void ) const                                  { return m_hardEdgeAngle; }

    /**
     *  Adds a mesh; its index is the number of meshes before it. The data is copied. The result of an earlier Generate() is removed.
     *
     *  @param normals per vertex, or empty
     *  @param uvs per vertex, or empty; see the class description. LAYOUT_PACK_ISLANDS needs them
     *  @param indices three per triangle
     *  @param weights per triangle, or empty for 1 everywhere: the texels per unit of length in proportion to those of a triangle of the
     *         weight 1. An island has one weight, the mean of its triangles by their area
     *  @return false, with nothing added, when the sizes do not fit each other, an index is outside the vertices or a weight is not above 0
     */
    bool AddMesh( const TVector3Vector& positions ,
                  const TVector3Vector& normals   ,
                  const TVector2Vector& uvs       ,
                  const TUInt32Vector& indices    ,
                  const TFloatVector& weights     );

    /** Removes the meshes and the result; the settings stay */
    void Clear( void );

    /**
     *  Makes the layout of the meshes. No meshes give a layout without pages. False, with the reason in 'problem' and without a result,
     *  when the meshes do not fit on the page, xatlas fails or the flag (GUCEF_NULL for none) was set
     */
    bool Generate( const MT::CTAtomic< bool >* cancelFlag, CORE::CString& problem );

    UInt32 GetPageCount( void ) const                                       { return m_pageCount; }
    UInt32 GetPageWidth( void ) const                                       { return m_pageWidth; }
    UInt32 GetPageHeight( void ) const                                      { return m_pageHeight; }

    /** The number of islands over all meshes */
    UInt32 GetChartCount( void ) const                                      { return m_chartCount; }

    /** The part of the texels of all pages with their centre inside an island, 0 to 1, without the padding */
    Float32 GetCover( void ) const                                          { return m_cover; }

    /** The number of meshes with a layout: 0 before Generate(), then all that were added */
    UInt32 GetMeshCount( void ) const                                       { return (UInt32) m_meshes.size(); }

    /** The layout of the mesh 'meshIndex': vertices with their source vertex and coordinates, and the triangles in the order of the mesh */
    const CUvAtlasMesh& GetMesh( UInt32 meshIndex ) const                   { return m_meshes[ meshIndex ]; }

    private:

    CUvChartPacker( const CUvChartPacker& src );                /**< not implemented */
    CUvChartPacker& operator=( const CUvChartPacker& src );     /**< not implemented */

    void ClearResult( void );

    TLayout m_layout;
    UInt32 m_pageSize;
    Float32 m_texelsPerUnit;
    UInt32 m_padding;
    bool m_isBlockAligned;
    Float32 m_hardEdgeAngle;
    GUCEF::vector< TVector3Vector > m_sourcePositions;
    GUCEF::vector< TVector3Vector > m_sourceNormals;
    GUCEF::vector< TVector2Vector > m_sourceUvs;
    GUCEF::vector< TUInt32Vector > m_sourceIndices;
    GUCEF::vector< TFloatVector > m_sourceWeights;
    GUCEF::vector< CUvAtlasMesh > m_meshes;
    UInt32 m_pageCount;
    UInt32 m_pageWidth;
    UInt32 m_pageHeight;
    UInt32 m_chartCount;
    Float32 m_cover;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CUVCHARTPACKER_H ? */
