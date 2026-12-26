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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Shares a number of bytes per frame between all that has data to send to the render system, in the order in which it was added:
 *
 *      queue.Add( mesh );
 *      // every frame, before it is drawn, inside of a COgreNextRenderContextScope
 *      queue.Update();
 *
 *  An entry stays in the queue until it is taken out, also when it has nothing to send.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextUploadQueue
{
    public:

    static const UInt32 DefaultBudget = 1048576;    /**< bytes per frame */

    COgreNextUploadQueue( void );

    ~COgreNextUploadQueue();

    /** The bytes that a frame sends at most. An entry whose smallest piece is larger still gets on */
    void SetBudget( UInt64 bytesPerFrame );

    UInt64 GetBudget( void ) const;

    /** Adds an entry, which has to be taken out before it goes. No effect when it is there already */
    void Add( CIOgreNextUpload& upload );

    void Remove( CIOgreNextUpload& upload );

    /** Sends what the budget allows and returns the bytes */
    UInt64 Update( void );

    /** Sends everything, as a loading screen wants it. Returns the bytes */
    UInt64 Finish( void );

    /** The bytes that are left of all entries */
    UInt64 GetPendingSize( void ) const;

    private:

    typedef GUCEF::vector< CIOgreNextUpload* > TUploadVector;

    COgreNextUploadQueue( const COgreNextUploadQueue& src );              /**< not implemented */
    COgreNextUploadQueue& operator=( const COgreNextUploadQueue& src );   /**< not implemented */

    TUploadVector m_uploads;
    UInt64 m_budget;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTUPLOADQUEUE_H ? */
