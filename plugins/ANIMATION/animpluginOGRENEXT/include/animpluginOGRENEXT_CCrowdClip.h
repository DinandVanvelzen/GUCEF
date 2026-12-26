/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIP_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#include "animpluginOGRENEXT_macros.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A clip among the baked frames of a CCrowdClipBaker: where its frames are and how they are played.
 *
 *  The frames are at even times from the start to the end of the clip, both included, so a clip has one frame more than intervals
 *  and the frame of any time within it lies between two frames of its own.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP CCrowdClip
{
    public:

    CCrowdClip( void );

    CCrowdClip( const CORE::CString& name, UInt32 firstFrame, UInt32 intervalCount, Float32 duration, bool isLooped );

    const CORE::CString& GetName( void ) const;

    UInt32 GetFirstFrame( void ) const;

    /** The number of frames less one, at least 1 */
    UInt32 GetIntervalCount( void ) const;

    /** Seconds, more than 0 */
    Float32 GetDuration( void ) const;

    bool IsLooped( void ) const;

    /** The time of the clip that a time from its start shows: looped or held at the ends */
    Float32 GetClipTime( Float32 time ) const;

    /** The frame of a time within the clip among all baked frames, with the part between two frames as its fraction */
    Float32 GetFrame( Float32 clipTime ) const;

    private:

    CORE::CString m_name;
    UInt32 m_firstFrame;
    UInt32 m_intervalCount;
    Float32 m_duration;
    bool m_isLooped;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIP_H ? */
