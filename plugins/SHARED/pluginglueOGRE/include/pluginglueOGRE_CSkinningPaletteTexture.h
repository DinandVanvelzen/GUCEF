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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreTexture.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A float texture (PF_FLOAT32_RGBA) with the bone matrices of all entities that GUCEF_Skinning draws, so one texture serves
 *  every skeleton, entity and submesh (CGucefSkinningSubRenderState reads it in the vertex program).
 *
 *  A matrix is the affine transform 3x4 that takes a vertex from the bind pose of the mesh to the animated pose, in the
 *  space of the entity (what Ogre calls the bone matrix: the derived transform of the bone times the inverse of its bind
 *  pose). It takes 3 texels, one per row (x, y, z, translation); the texels follow each other in rows of TextureWidth, a
 *  matrix may continue in the next row. The matrix of the bone with handle h of an entity whose block starts at 'base'
 *  is at the texels 3 * ( base + h ) + 0..2 (TexelOf()).
 *
 *  The texture is a pool of blocks: Allocate() gives an entity a run of matrices (its skeleton has that many bones),
 *  Release() takes it back. The matrices live in a copy in memory; Upload() sends the rows of texels that changed. The
 *  copy, the blocks and the texel layout work without Ogre; CreateTexture() makes the Ogre texture and needs the
 *  Ogre systems with a render system.
 *
 *  Not thread safe: use it from the thread that renders.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkinningPaletteTexture
{
    public:

    enum
    {
        TexelsPerMatrix = 3,                    /**< the rows of the 3x4 matrix of a bone */
        FloatsPerMatrix = 12,
        TextureWidth = 1024,                    /**< texels per row of the texture; no larger than any OpenGL 3 render system must support */
        DefaultCapacity = 16384                 /**< the matrices of the default palette */
    };

    /** The default name of the texture, and the default of the "palette" parameter of GUCEF_Skinning: "GucefSkinningPalette" */
    static const CORE::CString& GetDefaultName( void );

    /** The texel of row 'row' (0 to 2) of the matrix in slot 'slot' (the slot is the base of the block plus the handle of the bone) */
    static void TexelOf( UInt32 slot, UInt32 row, UInt32& x, UInt32& y );

    /** The rows of the texture that 'capacity' matrices take */
    static UInt32 GetTextureHeight( UInt32 capacity );

    /** 'capacity': the matrices the palette holds (at least 1); 'name' names the texture CreateTexture() makes */
    explicit CSkinningPaletteTexture( UInt32 capacity = (UInt32) DefaultCapacity, const CORE::CString& name = GetDefaultName() );

    ~CSkinningPaletteTexture();

    const CORE::CString& GetName( void ) const;

    UInt32 GetCapacity( void ) const;

    /** The matrices that blocks hold now */
    UInt32 GetAllocated( void ) const;

    /** The largest run of matrices that a block can have now */
    UInt32 GetLargestFreeRun( void ) const;

    /**
     *  Gives a block of 'count' matrices (the first fit) and its slot of the first one in 'base'; new matrices are the
     *  identity. False (with the reason in the log) for a count of 0 or above CSkinningLayout::MaxBones, or when there is no free run of that size.
     */
    bool Allocate( UInt32 count, UInt32& base );

    /** Takes a block back; false when 'base' is not the base of a block */
    bool Release( UInt32 base );

    /** The count of the block that starts at 'base'; 0 when there is none */
    UInt32 GetBlockSize( UInt32 base ) const;

    /** Sets the matrix of bone 'bone' of the block at 'base' from 12 floats, the three rows of 4. False for a block or bone that does not exist */
    bool SetMatrix( UInt32 base, UInt32 bone, const Float32* rows );

    /**
     *  Sets the first 'count' matrices of the block at 'base' from consecutive Ogre::Affine3 values (the bone matrices of an
     *  Entity, Entity::_getBoneMatrices()); a matrix that is the same as before does not mark its row for upload. False
     *  for a block that does not exist or has fewer bones than 'count'.
     */
    bool SetMatrices( UInt32 base, UInt32 count, const Ogre::Affine3* matrices );

    /** The 12 floats of the matrix in a slot (base of its block plus bone); false for a slot outside the capacity */
    bool GetMatrix( UInt32 slot, Float32* rows ) const;

    /** Makes the Ogre texture (once; 'group' is its resource group) with the matrices that are set. False when it cannot be made */
    bool CreateTexture( const CORE::CString& group );

    /** Removes the Ogre texture; the matrices stay */
    void DestroyTexture( void );

    bool HasTexture( void ) const;

    /** Sends the rows of the texture that changed since the last call; true when it has the texture and the upload went well (also when nothing changed) */
    bool Upload( void );

    /** The rows that the next Upload() sends; 0 for none */
    UInt32 GetDirtyRowCount( void ) const;

    private:

    struct SBlock
    {
        UInt32 base;
        UInt32 count;
    };
    typedef GUCEF::vector< SBlock > TBlockVector;

    CSkinningPaletteTexture( const CSkinningPaletteTexture& src );
    CSkinningPaletteTexture& operator=( const CSkinningPaletteTexture& src );

    const SBlock* FindBlock( UInt32 base ) const;
    void MarkDirty( UInt32 slot );

    UInt32 m_capacity;
    CORE::CString m_name;
    GUCEF::vector< Float32 > m_texels;          /**< TextureWidth x height RGBA texels */
    TBlockVector m_blocks;                      /**< sorted by base */
    Ogre::TexturePtr m_texture;
    UInt32 m_dirtyFirst;
    UInt32 m_dirtyLast;                         /**< rows; first > last for none */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H ? */
