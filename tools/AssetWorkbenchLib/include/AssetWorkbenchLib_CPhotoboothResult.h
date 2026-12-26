/*
 *  AssetWorkbenchLib: the outcome of a photo of the photobooth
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#include "AssetWorkbenchLib_CStageLightRig.h"
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a photo gave: the picture, or the reason it was not made, the statistics of the sidecar and the files that were written */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothResult
{
    public:

    /** A file of a shot that was written */
    class SFile
    {
        public:

        CORE::CString name;             /**< the file name in the output folder */
        UInt32 size;                    /**< bytes */

        SFile( void ) : name(), size( 0 ) {}
    };
    typedef GUCEF::vector< SFile > TFileVector;

    bool success;
    CORE::CString problem;              /**< why the photo was not made; empty on success */
    IMAGE::TPixelMapPtr picture;        /**< UInt8 RGBA (straight alpha, sRGB) when the photo has alpha, UInt8 RGB otherwise; the first row at the top */
    UInt32 tiles;                       /**< the render tiles */
    UInt32 renderTileSize;              /**< the render tile size that was used */
    bool matted;                        /**< two renders per tile (difference matte) instead of one over the background colour */
    UInt32 glowPixels;                  /**< pixels of light without coverage: dropped, or kept as alpha with keepGlow */
    UInt32 renderMs;                    /**< time spent rendering and reading back */
    UInt32 processMs;                   /**< time spent matting, filtering and converting */

    IMAGE::TPixelMapPtr coverage;
    IMAGE::TPixelMapPtr thumbnail;      /**< a small copy of the picture (straight alpha) when the job was asked for one (CPhotoboothJob::SetThumbnailSize()); it outlives the picture */
    UInt32 width;                       /**< the size of the picture in pixels, once it was made */
    UInt32 height;       /**< the coverage of the model (single channel UInt8), of matted photos; NULL otherwise */
    UInt32 boundsX;                     /**< the box of the pixels the model covers; the whole picture when the photo was not matted */
    UInt32 boundsY;
    UInt32 boundsWidth;
    UInt32 boundsHeight;
    bool hasPivot;                      /**< whether the origin of the model projects into a place of the picture plane */
    Float32 pivotX;                     /**< the origin of the model (the content node) in pixels of the picture, from its top left */
    Float32 pivotY;
    CStageLightRig lightRig;            /**< the rig the photo was lit with */
    CORE::CString cookTarget;           /**< the cook target of the backend that drew the photo ("ogre", "ogrenext"); empty when no photo was started */
    CORE::CString renderer;             /**< the name of the render system that the backend drew with */

    CORE::CString outputFolder;         /**< the folder of the disk the files were written into (CPhotoOutputWriter) */
    CORE::CString baseName;             /**< the base name of the shot */
    CORE::CString mainFile;             /**< the picture file of the shot: "<base>.png" when a PNG was asked for */
    CORE::CString sidecarFile;          /**< empty without a sidecar */
    TFileVector files;                  /**< the files of the shot in the order they were written */

    CPhotoboothResult( void );

    void Clear( void );

    /** Forgets the files that were written, the photo stays */
    void ClearFiles( void );

    void AddFile( const CORE::CString& name, UInt32 size );

    /**
     *  The outcome without the pixels, as the result file of the command line has it: "success", "reason", and for a photo that
     *  was taken "outputFolder", "baseName", "mainFile", "sidecar", "files" (name and size), "width", "height", "pivot",
     *  "bounds" and "statistics"
     */
    void Save( CORE::CDataNode& tree ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */
