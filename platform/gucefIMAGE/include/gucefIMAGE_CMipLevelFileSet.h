/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_IMAGE_CMIPLEVELFILESET_H
#define GUCEF_IMAGE_CMIPLEVELFILESET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMIPLEVELFILEPROVIDER_H
#include "gucefIMAGE_CIMipLevelFileProvider.h"
#define GUCEF_IMAGE_CIMIPLEVELFILEPROVIDER_H
#endif /* GUCEF_IMAGE_CIMIPLEVELFILEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A picture with its mipmap levels as one PNG file per level and an index that names them, for consumers that
 *  cannot read a texture container. The class works on buffers and a data tree, it knows no file system.
 *
 *  For the base name "x" the files are "x.png" (level 0, the main picture) and "x_mip1.png", "x_mip2.png", ...
 *  The index, usually stored as JSON in "x.mips.json", holds:
 *
 *      { "mipLevels": 1, "colourSpace": "srgb", "alphaMode": "straight",
 *        "levels": [ { "level": 0, "file": "x.png", "width": 2048, "height": 2048 },
 *                    { "level": 1, "file": "x_mip1.png", "width": 1024, "height": 1024 } ] }
 *
 *  "mipLevels" is the number of levels below level 0. "colourSpace" and "alphaMode" come from the image meta-data
 *  with these keys, else they are "srgb" and "straight"; a picture without alpha is "opaque".
 *
 *  The PNG files are written by CPngImageCodec. Reading them back takes a PNG decoder, for example that of an image
 *  codec plugin: the built-in codec only writes.
 */
class GUCEF_IMAGE_EXPORT_CPP CMipLevelFileSet
{
    public:

    /** One file of the set */
    struct SNamedBuffer
    {
        CString name;                   /**< the file name, without a path */
        CORE::CDynamicBuffer data;      /**< the content of the file */
    };
    typedef GUCEF::vector< SNamedBuffer > TNamedBufferVector;

    static const CString IndexFileNameSuffix;   /**< ".mips.json" */

    /** "<base>.png" for level 0, "<base>_mip<level>.png" for the others */
    static CString GetLevelFileName( const CString& baseName, UInt32 level );

    /** "<base>.mips.json" */
    static CString GetIndexFileName( const CString& baseName );

    /**
     *  The files of the levels 1 and up of the first frame of the image, and the index of all its levels. Level 0 is
     *  the main picture, which the caller writes under the name GetLevelFileName( baseName, 0 ). 'baseName' is a name
     *  without a path. 'files' and 'index' are replaced; they are empty when false is returned, the log says why
     */
    static bool Encode( const CImage& image           ,
                        const CString& baseName       ,
                        TNamedBufferVector& files     ,
                        CORE::CDataNode& index        );

    /**
     *  The image of an index: one frame with all levels in the formats the PNG decoder gives, with the meta-data
     *  "colourSpace" and "alphaMode". 'provider' is asked for every file, level 0 included. False when the index is
     *  not valid, a file cannot be given or read, or there is no PNG decoder; the image is not changed then
     */
    static bool Decode( const CORE::CDataNode& index        ,
                        CIMipLevelFileProvider& provider    ,
                        CImage& image                       );

    private:

    CMipLevelFileSet( void );
    ~CMipLevelFileSet();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CMIPLEVELFILESET_H ? */
