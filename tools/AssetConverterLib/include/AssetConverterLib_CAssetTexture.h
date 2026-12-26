/*
 *  AssetConverterLib: a texture of the intermediate model: its sources and the operations that make it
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

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#define ASSETCONVERTERLIB_CASSETTEXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_IMAGE_ETYPES_H
#include "gucefIMAGE_ETypes.h"
#define GUCEF_IMAGE_ETYPES_H
#endif /* GUCEF_IMAGE_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREOPERATION_H
#include "AssetConverterLib_CTextureOperation.h"
#define ASSETCONVERTERLIB_CTEXTUREOPERATION_H
#endif /* ASSETCONVERTERLIB_CTEXTUREOPERATION_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A texture of an asset: the VFS paths of its sources and the operation chain that turns them into the texture the
 *  intermediate uses (channel extract, invert, repack, green flip, alpha premultiplication, colour space tag). The
 *  importers fill the sources and the operations; the baker (CTextureBaker) writes the result once per unique chain
 *  and fills the members of the baked result.
 *
 *  Without a PACK step the chain works on the picture of the first source. A value type.
 *
 *  A cube texture (shape TEXTURESHAPE_CUBE) has no sources and no operation chain: the importer writes its six faces as image files
 *  and lists them in faceFiles, and the baker leaves it as it is. The faces are named by the axes of the scene's coordinate
 *  system, not by its numbers, so the normaliser has nothing to permute: the conversion between two coordinate systems maps
 *  every physical direction to itself (right stays right, up stays up, forward stays forward), which is the same cube.
 *  The order of faceFiles, with the direction a face looks along from the centre of the cube, and the orientation of its image:
 *
 *   - 0 right, 1 left, 2 up, 3 down, 4 forward, 5 backward
 *   - a face is a square of faceSize x faceSize pixels, rows from the top, columns from the left
 *   - the side faces (right, left, forward, backward) have the up axis at the top of the image and the columns run towards the
 *     right hand of a viewer at the centre who looks at the face: the face 'forward' runs from left to right, 'right' from
 *     forward to backward, 'left' from backward to forward, 'backward' from right to left
 *   - the face 'up' has forward at the top of the image and right at its right, the face 'down' has backward at the top and
 *     right at its right
 *
 *  This is the layout of Direct3D cube maps with its +X, -X, +Y, -Y, +Z, -Z read as right, left, up, down, forward, backward.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetTexture
{
    public:

    typedef GUCEF::vector< CTextureOperation > TOperationVector;

    CORE::CString m_name;
    CORE::CString::StringVector m_sources;    /**< VFS paths; the first is the main source */
    TOperationVector m_operations;
    TTextureShape m_shape;                    /**< a picture, or the six faces of a cube map */
    CORE::CString::StringVector m_faceFiles;  /**< VFS paths of the six faces of a cube, in the order of the class description; empty for a 2D texture */
    UInt32 m_faceSize;                        /**< width and height of the faces of a cube, 0 for a 2D texture */
    TTextureUsage m_usage;
    IMAGE::TWrapMode m_wrapS;
    IMAGE::TWrapMode m_wrapT;
    UInt32 m_maxSize;                         /**< the largest side in pixels that the texture needs, 0 when nothing is known: a cook does not have to give it more */

    // the baked result, filled by the baker
    CORE::CString m_bakedPath;                /**< VFS path of the baked file */
    UInt32 m_width;
    UInt32 m_height;
    bool m_missing;                           /**< a source could not be read or the chain failed */

    CAssetTexture( void );

    /** The number of faces of a cube texture */
    static const UInt32 CubeFaceCount = 6;

    /** The names of the faces in the order of faceFiles: "right", "left", "up", "down", "forward", "backward" */
    static const char* GetFaceName( UInt32 face );

    /** Whether the shape is a cube and faceFiles holds its six files */
    bool IsCube( void ) const;

    /** The colour space of the result: the last tag of the chain, else linear for normal maps and masks, sRGB for colour */
    IMAGE::TColourSpace GetColourSpace( void ) const;

    /** Whether a step of the chain changes texels */
    bool HasTexelOperations( void ) const;

    /** The canonical text of the steps that change texels, in order */
    CORE::CString GetChainKeyText( void ) const;

    /** Adds a green flip at the end of the chain: the normalisation of DirectX normal maps */
    void AddGreenFlip( void );

    /** Name, sources, operations, usage, wrap modes, the largest size it needs and the baked file (without the sizes, which the summary has); the shape and faces of a cube */
    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */
