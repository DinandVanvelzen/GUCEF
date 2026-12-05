/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CSYNCMARKERTRACK_H
#define GUCEF_ANIMATION_CSYNCMARKERTRACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Named points on the timeline of a clip ("LeftFootDown", "RightFootDown") that align the phases of clips of
 *  different lengths, ordered by time. Names are kept as ids of the module's CAnimationNameTable.
 *
 *  Adding allocates; every query is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSyncMarkerTrack
{
    public:

    struct SMarker
    {
        Float32 time;
        UInt32 id;              /**< of the name in the module's name table */

        SMarker( void ) : time( 0.0f ), id( 0 ) {}
    };

    CSyncMarkerTrack( void );

    /** False, adding nothing, for an empty name or a negative or non-finite time */
    bool AddMarker( Float32 time, const CORE::CString& name );

    void Clear( void );

    UInt32 GetMarkerCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** 'index' must be below GetMarkerCount() */
    const SMarker& GetMarker( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The times of the markers, contiguous and ascending; NULL without markers */
    const Float32* GetTimes( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CORE::CString& GetMarkerName( UInt32 index ) const;

    private:

    typedef GUCEF::vector< SMarker > TMarkerVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    TMarkerVector m_markers;
    TFloat32Vector m_times;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSYNCMARKERTRACK_H ? */
