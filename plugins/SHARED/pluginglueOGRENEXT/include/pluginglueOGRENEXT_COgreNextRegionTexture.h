/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H
#include "pluginglueOGRENEXT_CIOgreNextUpload.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A texture array whose picture is in memory and that sends only the parts of it that changed, for maps that a program paints: the kinds of ground of
 *  a surface, marks on it, the speed of a liquid.
 *
 *      map.Create( "map", 512, 512, 1, COgreNextRegionTexture::FORMAT_RGBA8, problem );
 *      map.Write( 0, x, y, width, height, pixels, bytesPerRow );       // or paint in GetPixels() and call MarkChanged()
 *      map.Upload( maxBytes );                                         // once per frame, or COgreNextUploadQueue does it
 *
 *  Changes are kept in squares of TileSize texels, so that any number of them takes the same memory. The texture has no mipmaps.
 *
 *  Create() makes the picture 0 everywhere and marks all of it as changed. The functions that paint use nothing of OgreNext; the others belong on the
 *  thread that draws, inside of a COgreNextRenderContextScope. Destroy(), or the destructor, comes before the render system goes, and after the
 *  materials with the texture have let it go.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextRegionTexture : public CIOgreNextUpload
{
    public:

    static const UInt32 TileSize = 16;

    enum EFormat
    {
        FORMAT_R8 = 0,
        FORMAT_RG8,
        FORMAT_RGBA8,
        FORMAT_RGBA8_SRGB,
        FORMAT_RG16_FLOAT,
        FORMAT_RGBA16_FLOAT,

        FORMAT_COUNT
    };

    COgreNextRegionTexture( void );

    virtual ~COgreNextRegionTexture();

    /** Makes the texture and the picture. The name has to be unique among the textures */
    bool Create( const CORE::CString& name, UInt32 width, UInt32 height, UInt32 sliceCount, EFormat format, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    UInt32 GetWidth( void ) const;
    UInt32 GetHeight( void ) const;
    UInt32 GetSliceCount( void ) const;
    UInt32 GetBytesPerPixel( void ) const;
    UInt32 GetBytesPerRow( void ) const;

    /** The picture of a slice, row after row. MarkChanged() tells what was painted */
    UInt8* GetPixels( UInt32 slice );
    const UInt8* GetPixels( UInt32 slice ) const;

    /** Marks a rectangle to be sent. What is beside the picture is left out */
    void MarkChanged( UInt32 slice, Int32 x, Int32 y, UInt32 width, UInt32 height );

    /** Copies a rectangle into the picture and marks it. 'bytesPerRow' is that of the source, 0 for rows without a gap. What is beside the picture is left out */
    void Write( UInt32 slice, Int32 x, Int32 y, UInt32 width, UInt32 height, const void* pixels, UInt32 bytesPerRow = 0 );

    /** Fills all slices with one texel */
    void Fill( const void* pixel );

    /** The bytes of the squares that changed */
    virtual UInt64 GetPendingSize( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 UploadPieces( UInt64 maxBytes, bool atLeastOne ) GUCEF_VIRTUAL_OVERRIDE;

    /** NULL before Create(). It is an array in the shaders, also with one slice */
    Ogre::TextureGpu* GetTexture( void ) const;

    /** The half precision number of a value, for the float formats */
    static UInt16 ToHalf( Float32 value );

    static UInt32 GetBytesPerPixel( EFormat format );

    private:

    typedef GUCEF::vector< UInt8 > TByteVector;

    UInt32 GetTileBytes( UInt32 column, UInt32 row ) const;

    /** The next run of changed squares in one row of them, from 'tile' on */
    bool FindRun( size_t& tile, UInt32& count, UInt32 maxCount ) const;

    COgreNextRegionTexture( const COgreNextRegionTexture& src );              /**< not implemented */
    COgreNextRegionTexture& operator=( const COgreNextRegionTexture& src );   /**< not implemented */

    private:

    CORE::CString m_name;
    Ogre::TextureGpu* m_texture;
    EFormat m_format;
    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_sliceCount;
    UInt32 m_columns;           /**< squares */
    UInt32 m_rows;
    TByteVector m_pixels;
    TByteVector m_changed;      /**< a byte per square */
    UInt64 m_pendingSize;
    size_t m_cursor;            /**< where the next upload goes on, so that a square that changes all the time does not hold up the others */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H ? */
