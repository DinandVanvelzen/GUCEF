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

#ifndef GUCEF_IMAGE_CSPRITESHEET_H
#define GUCEF_IMAGE_CSPRITESHEET_H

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

#ifndef GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#include "gucefIMAGE_CISpriteSheetSource.h"
#define GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#endif /* GUCEF_IMAGE_CISPRITESHEETSOURCE_H ? */

#ifndef GUCEF_IMAGE_CSPRITEANIMATION_H
#include "gucefIMAGE_CSpriteAnimation.h"
#define GUCEF_IMAGE_CSPRITEANIMATION_H
#endif /* GUCEF_IMAGE_CSPRITEANIMATION_H ? */

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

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
 *  An animated sprite in one size, as the photobooth writes it: pages with the trimmed frames of all directions, and a JSON file
 *  beside them (the sidecar) that says where every frame is, how long it is shown and where its pivot is. This class reads the
 *  sidecar; the pages are read by CSpriteSheetCache when they are needed.
 *
 *  Of the sidecar it takes:
 *
 *      { "photobooth": 1,
 *        "image": { "width": 32, "height": 32, "alphaMode": "straight" },              the whole frame, before it was trimmed
 *        "pivot": { "x": 16.0, "y": 24.0 },                                            in the whole frame; it can be missing
 *        "animation": { "name": "turntable", "frames": 4, "directions": 2, "loop": true, "durationMs": 333 },
 *        "sheets": [ { "file": "x_32x32_sheet0.png", "width": 60, "height": 40 } ],
 *        "frames": [ { "file": "x_32x32_sheet0.png", "sheet": 0, "x": 2, "y": 2, "width": 12, "height": 16,
 *                      "direction": 0, "frame": 0, "durationMs": 83, "trimX": 4, "trimY": 6,
 *                      "sourceWidth": 32, "sourceHeight": 32, "pivot": { "x": 12.0, "y": 18.0 } } ] }
 *
 *  A file is data from outside: every number is checked against its limits and against the others, a page is a name without a path,
 *  and every frame of every direction has to be there once. Anything else is refused with the reason.
 *  Frames with the same pixels can share a rectangle.
 */
class GUCEF_IMAGE_EXPORT_CPP CSpriteSheet
{
    public:

    enum ELimits
    {
        SIDECAR_VERSION = 1     ,   /**< the newest version of the sidecar that is understood */
        MAX_SIDE        = 16384     /**< of a page and of a whole frame, in pixels */
    };

    class SPage
    {
        public:

        CORE::CString path;         /**< with the folder of the sidecar */
        UInt32 width;
        UInt32 height;

        SPage( void ) : path(), width( 0 ), height( 0 ) {}
    };
    typedef GUCEF::vector< SPage > TPageVector;

    /** Where a frame is on its page, and where that rectangle was in the whole frame */
    class SFrame
    {
        public:

        UInt32 page;
        UInt32 x;
        UInt32 y;
        UInt32 width;
        UInt32 height;
        UInt32 trimX;               /**< columns that were cut at the left of the whole frame */
        UInt32 trimY;               /**< rows that were cut at the top of the whole frame */
        Float32 pivotX;             /**< from the left of the rectangle; it can lie outside of it. 0 for a sheet without a pivot */
        Float32 pivotY;

        SFrame( void ) : page( 0 ), x( 0 ), y( 0 ), width( 0 ), height( 0 ), trimX( 0 ), trimY( 0 ), pivotX( 0.0f ), pivotY( 0.0f ) {}
    };
    typedef GUCEF::vector< SFrame > TFrameVector;

    CSpriteSheet( void );

    CSpriteSheet( const CSpriteSheet& src );

    ~CSpriteSheet();

    CSpriteSheet& operator=( const CSpriteSheet& src );

    /** Reads the sidecar at a path; it takes the JSON codec. False with the reason, and nothing changes, when it is refused */
    bool Load( const CORE::CString& path, CISpriteSheetSource& source, CORE::CString& reason );

    /** As the other, from a sidecar that is in memory; 'path' is where it came from: the pages are in its folder */
    bool Load( const CORE::CDataNode& sidecar, const CORE::CString& path, CISpriteSheetSource& source, CORE::CString& reason );

    /** The path of the sidecar */
    const CORE::CString& GetPath( void ) const;

    const CSpriteAnimation& GetAnimation( void ) const;

    /** The size of a whole frame, before it was trimmed */
    UInt32 GetWidth( void ) const;
    UInt32 GetHeight( void ) const;

    /** The pivot in a whole frame; false for a sheet without one */
    bool GetPivot( Float32& x, Float32& y ) const;

    UInt32 GetPageCount( void ) const;

    /** NULL for a page that is not there */
    const SPage* GetPage( UInt32 page ) const;

    /** The bytes a page takes as RGBA with 8 bits per channel, 0 for a page that is not there */
    UInt64 GetPageSizeInBytes( UInt32 page ) const;

    /** The bytes of all pages */
    UInt64 GetSizeInBytes( void ) const;

    /** NULL for a frame or a direction that is not there */
    const SFrame* GetFrame( UInt32 direction, UInt32 frame ) const;

    /** The part of a path before the name of the file, with its '/' */
    static CORE::CString GetFolderOfPath( const CORE::CString& path );

    /** The part of a path behind its last '/' */
    static CORE::CString GetFileNameOfPath( const CORE::CString& path );

    private:

    bool ReadPages( const CORE::CDataNode& sidecar, CISpriteSheetSource& source, CORE::CString& reason );
    bool ReadFrames( const CORE::CDataNode& sidecar, CORE::CString& reason );

    private:

    CORE::CString m_path;
    CSpriteAnimation m_animation;
    UInt32 m_width;
    UInt32 m_height;
    bool m_hasPivot;
    Float32 m_pivotX;
    Float32 m_pivotY;
    TPageVector m_pages;
    TFrameVector m_frames;          /**< all frames of direction 0, then those of direction 1, ... */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CSPRITESHEET_H ? */
