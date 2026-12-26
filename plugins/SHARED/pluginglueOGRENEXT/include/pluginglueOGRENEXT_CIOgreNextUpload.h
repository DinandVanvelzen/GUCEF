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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Something that has data to send to the render system and can do it in pieces, so that a frame does not wait for all of it
 *  (COgreNextUploadQueue)
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CIOgreNextUpload
{
    public:

    CIOgreNextUpload( void );

    virtual ~CIOgreNextUpload();

    /** The bytes that are left to send, 0 when there is nothing to do */
    virtual UInt64 GetPendingSize( void ) const = 0;

    /** Sends at most 'maxBytes', or the smallest piece that there is when that is larger. Returns the bytes that were sent. Not between the start and the end of a render pass */
    UInt64 Upload( UInt64 maxBytes );

    /** The same, but sends nothing when the smallest piece is larger, unless 'atLeastOne' is true */
    virtual UInt64 UploadPieces( UInt64 maxBytes, bool atLeastOne ) = 0;

    private:

    CIOgreNextUpload( const CIOgreNextUpload& src );              /**< not implemented */
    CIOgreNextUpload& operator=( const CIOgreNextUpload& src );   /**< not implemented */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTUPLOAD_H ? */
