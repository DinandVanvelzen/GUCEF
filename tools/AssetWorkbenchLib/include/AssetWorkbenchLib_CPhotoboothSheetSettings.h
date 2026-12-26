/*
 *  AssetWorkbenchLib: the sizes and the files of an animated photo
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

/**
 *  What an animated photo is written as: the sizes of its pictures, and per size a gupimg file per direction with the frames and
 *  their durations, and sheets with all frames packed (CSpriteSheetPacker) beside a sidecar that says where each of them is. A
 *  contact sheet shows the first, the middle and the last frame of every direction and what changes where the loop closes.
 *
 *  Every size is made from the one render of the photo, which has the width and the height of its settings: a size is a box that
 *  the picture is fitted into, no larger than the render. Without sizes there is one, that of the render.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothSheetSettings : public CORE::CIConfigurable
{
    public:

    static const UInt32 MaxSizes = 16;
    static const UInt32 MaxGutter = 64;
    static const UInt32 LargestSheetSide = 16384;

    static const CORE::CString ConfigSectionName;       /**< "sheet" */

    class SSize
    {
        public:

        UInt32 width;
        UInt32 height;

        SSize( void ) : width( 0 ), height( 0 ) {}
        SSize( UInt32 w, UInt32 h ) : width( w ), height( h ) {}

        bool operator==( const SSize& other ) const { return width == other.width && height == other.height; }
        bool operator!=( const SSize& other ) const { return !( *this == other ); }
    };
    typedef GUCEF::vector< SSize > TSizeVector;

    TSizeVector sizes;
    bool gupimg;                        /**< "<base>_<size>_d<direction>.gupimg" */
    bool atlas;                         /**< "<base>_<size>_sheet<number>.png" */
    bool contactSheet;                  /**< "<base>_<size>_contact.png" of the first size */
    bool trim;                          /**< the frames of the sheets lose their transparent border; the sidecar says what was cut */
    UInt32 gutter;                      /**< pixels between the frames of a sheet and around them */
    bool powerOfTwo;                    /**< the sides of the sheets are powers of two */
    UInt32 maxSide;                     /**< the largest side of a sheet; what does not fit goes on another one */

    CPhotoboothSheetSettings( void );

    virtual ~CPhotoboothSheetSettings();

    /** Whether the settings suit a render of this size */
    bool IsValid( UInt32 renderWidth, UInt32 renderHeight, CORE::CString& reason ) const;

    /** The sizes that are made: 'sizes', or that of the render */
    void GetSizes( UInt32 renderWidth, UInt32 renderHeight, TSizeVector& result ) const;

    /** "256x128", or "256" for a square */
    static bool TryParseSize( const CORE::CString& text, SSize& size );

    static CORE::CString GetSizeText( const SSize& size );

    /** The sizes of a list "256x256,128,64x32"; false, and nothing changes, when one is not a size. An empty text gives none */
    static bool TryParseSizes( const CORE::CString& text, TSizeVector& sizes );

    CORE::CString GetSizesText( void ) const;

    /** Writes the settings as the child ConfigSectionName of 'tree' */
    virtual bool SaveConfig( CORE::CDataNode& tree ) const GUCEF_VIRTUAL_OVERRIDE;

    /** LoadConfig() that says why it refused */
    bool Load( const CORE::CDataNode& tree, CORE::CString& reason );

    /**
     *  Reads the child ConfigSectionName of 'tree'; what is not there has its default. "sizes" is a list as TryParseSizes() reads
     *  it, or an array of sizes. False, and nothing changes, when a size is none
     */
    virtual bool LoadConfig( const CORE::CDataNode& tree ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSHEETSETTINGS_H ? */
