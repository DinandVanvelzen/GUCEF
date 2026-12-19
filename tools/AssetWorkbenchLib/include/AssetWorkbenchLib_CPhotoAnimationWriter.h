/*
 *  AssetWorkbenchLib: the files of an animated photo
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

#ifndef ASSETWORKBENCHLIB_CPHOTOANIMATIONWRITER_H
#define ASSETWORKBENCHLIB_CPHOTOANIMATIONWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#include "AssetWorkbenchLib_CPhotoboothAnimation.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#include "AssetWorkbenchLib_CPhotoboothResult.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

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

class CPhotoOutputWriter;
class CSpriteSheetPacker;

/**
 *  Makes the files of an animated photo and stores them through a CPhotoOutputWriter, for every size: a gupimg clip per direction
 *  with the durations of its frames, the sheets with the trimmed frames, the contact sheet (of the first size) and the sidecar.
 *
 *  The sidecar of a size is that of a still with more in it: "animation" (name, kind, clip, frames, directions, loop, durationMs,
 *  framesPerSecond), "clips" and "sheets" with the files, and an entry of "frames" for every frame of every direction. Such an entry has
 *  the file and the rectangle ("x", "y", "width", "height") the frame is at, with the pivot from the corner of that rectangle, as the one
 *  of a still has; and "clip", "direction", "frame", "durationMs", "loop", "sheet", the columns and rows that were cut from
 *  the left and the top ("trimX", "trimY") and the size of the frame before that ("sourceWidth", "sourceHeight"). "image" is the
 *  whole frame, and the "pivot" next to it the one in a whole frame.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoAnimationWriter
{
    public:

    /** All of them have to outlive this */
    CPhotoAnimationWriter( CPhotoOutputWriter& writer, const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothAnimation& animation );

    ~CPhotoAnimationWriter();

    /** Writes the files; the result has their names, or the reason. For CPhotoOutputWriter::Write(), which takes back what was written of a shot that failed */
    bool Write( CPhotoboothResult& result );

    /** The number of files that are written, before the number of sheets is known */
    static UInt32 GetExpectedFileCount( const CPhotoboothSettings& settings );

    /** A clip of one direction of a size as gupimg: whole frames with their durations; false with the reason */
    static bool EncodeClip( const CPhotoboothAnimation& animation, UInt32 sizeIndex, UInt32 direction, bool dilate, CORE::CDynamicBuffer& data, CORE::CString& problem );

    private:

    CPhotoAnimationWriter( const CPhotoAnimationWriter& src );
    CPhotoAnimationWriter& operator=( const CPhotoAnimationWriter& src );

    CORE::CString GetSizeSuffix( UInt32 sizeIndex ) const;

    /** Stores a file of a size; the first one of the shot is its main file */
    bool Store( UInt32 sizeIndex, const CORE::CString& suffix, const CORE::CDynamicBuffer& data, CPhotoboothResult& result );

    bool WriteClips( UInt32 sizeIndex, CPhotoboothResult& result );
    bool WriteSheets( UInt32 sizeIndex, CSpriteSheetPacker& packer, CPhotoboothResult& result );
    bool WriteContactSheet( CPhotoboothResult& result );

    void MakeSidecar( UInt32 sizeIndex, const CSpriteSheetPacker& packer, const CPhotoboothResult& result, CORE::CDataNode& sidecar ) const;
    void AddFrameEntries( UInt32 sizeIndex, const CSpriteSheetPacker& packer, const CORE::CString& base, CORE::CDataNode& frames ) const;

    private:

    CPhotoOutputWriter& m_writer;
    const CPhotoboothSettings& m_settings;
    const CORE::CString m_modelPath;
    const CPhotoboothAnimation& m_animation;
    CORE::CString m_prefix;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOANIMATIONWRITER_H ? */
