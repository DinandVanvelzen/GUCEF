/*
 *  assetcookerOGRECOMMON: a clip of the plan of a skeleton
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANCLIP_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANCLIP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANTRACK_H
#include "assetcookerOGRECOMMON_CSkeletonPlanTrack.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANTRACK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANTRACK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A clip of a CSkeletonPlan */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CSkeletonPlanClip
{
    public:

    typedef GUCEF::vector< CSkeletonPlanTrack > TTrackVector;

    CSkeletonPlanClip( void );

    /** The name of the clip, unique in the skeleton */
    const CORE::CString& GetName( void ) const;

    void SetName( const CORE::CString& name );

    /** The length in seconds */
    Float32 GetLength( void ) const;

    void SetLength( Float32 length );

    /** The tracks of the bones that the clip moves or holds */
    const TTrackVector& GetTracks( void ) const;

    TTrackVector& GetTracks( void );

    private:

    CORE::CString m_name;
    Float32 m_length;
    TTrackVector m_tracks;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANCLIP_H ? */
