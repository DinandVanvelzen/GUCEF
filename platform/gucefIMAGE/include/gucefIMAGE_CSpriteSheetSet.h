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

#ifndef GUCEF_IMAGE_CSPRITESHEETSET_H
#define GUCEF_IMAGE_CSPRITESHEETSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#include "gucefIMAGE_CISpriteSheetSource.h"
#define GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#endif /* GUCEF_IMAGE_CISPRITESHEETSOURCE_H ? */

#ifndef GUCEF_IMAGE_CSPRITEANIMATION_H
#include "gucefIMAGE_CSpriteAnimation.h"
#define GUCEF_IMAGE_CSPRITEANIMATION_H
#endif /* GUCEF_IMAGE_CSPRITEANIMATION_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEET_H
#include "gucefIMAGE_CSpriteSheet.h"
#define GUCEF_IMAGE_CSPRITESHEET_H
#endif /* GUCEF_IMAGE_CSPRITESHEET_H ? */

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
 *  One animated sprite in all the sizes there are of it (its tiers), the smallest first. The tiers have the same course and the same
 *  proportions, so that going from one to another changes the sharpness and nothing else.
 */
class GUCEF_IMAGE_EXPORT_CPP CSpriteSheetSet
{
    public:

    CSpriteSheetSet( void );

    ~CSpriteSheetSet();

    /**
     *  Reads the sidecar at a path and those of the other sizes beside it: "x_64x64.json" finds "x_32x32.json" and "x_128x128.json" too. The one that was
     *  asked for has to be good, false with the reason otherwise. Another one that is refused is left out with a line in the log.
     *  The set is replaced
     */
    bool Load( const CORE::CString& path, CISpriteSheetSource& source, CORE::CString& reason );

    /** False with the reason for a sheet of another animation, with other proportions, or of a size that is there. It is copied */
    bool AddTier( const CSpriteSheet& sheet, CORE::CString& reason );

    UInt32 GetTierCount( void ) const;

    /** NULL for a tier that is not there. Good until the set changes */
    const CSpriteSheet* GetTier( UInt32 tier ) const;

    /** The smallest tier that is at least that large in pixels, the largest one when none is. 0 for an empty set */
    UInt32 GetTierForSize( UInt32 width, UInt32 height ) const;

    /** The course of all tiers. A program adds its events here, before it plays the animation */
    CSpriteAnimation& GetAnimation( void );
    const CSpriteAnimation& GetAnimation( void ) const;

    private:

    CSpriteSheetSet( const CSpriteSheetSet& src );
    CSpriteSheetSet& operator=( const CSpriteSheetSet& src );

    typedef GUCEF::vector< CSpriteSheet > TSheetVector;

    TSheetVector m_tiers;
    CSpriteAnimation m_animation;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CSpriteSheetSet, MT::CMutex >    TSpriteSheetSetPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CSPRITESHEETSET_H ? */
