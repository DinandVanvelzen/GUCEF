/*
 *  gucefMcpImage: MCP server with a tool that makes pictures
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

#ifndef GUCEF_MCPIMAGE_CIIMAGEGENERATOR_H
#define GUCEF_MCPIMAGE_CIIMAGEGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#include "gucefWEB_CHttpClientRequestOptions.h"
#define GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H
#endif /* GUCEF_WEB_CHTTPCLIENTREQUESTOPTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpImage {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What picture to make */
struct SImageRequest
{
    GUCEF::CORE::CString prompt;        /**< what it shows, as the model of the generator understands it best (English) */
    GUCEF::UInt32 width;                /**< pixels, a multiple of 16 */
    GUCEF::UInt32 height;
    GUCEF::Int64 seed;                  /**< the same seed and prompt give the same picture; negative: a random one */

    SImageRequest( void ) : prompt(), width( 1024 ), height( 1024 ), seed( -1 ) {}
};

/*-------------------------------------------------------------------------*/

/** The picture that was made */
struct SImageResult
{
    GUCEF::CORE::CString mimeType;      /**< "image/png", "image/jpeg" or "image/webp" */
    GUCEF::CORE::CDynamicBuffer bytes;  /**< the encoded picture */
    GUCEF::Int64 seed;                  /**< the seed that was used; negative when the generator does not say */
    GUCEF::UInt32 millisecondsTaken;    /**< from the start of the generation to the picture, without waiting in a queue */

    SImageResult( void ) : mimeType(), bytes(), seed( -1 ), millisecondsTaken( 0 ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Something that makes a picture from a description: a model behind a server, or a fake in the tests */
class CIImageGenerator
{
    public:

    virtual ~CIImageGenerator() {}

    /**
     *  Makes one picture. Blocks until it is there, failed, or 'cancel' asks to stop: call it from a worker thread.
     *  Several calls may run at once; the generator decides whether they wait for each other.
     *  @param cancel  GUCEF_NULL: none
     *  @param error   why there is no picture, for the person who asked
     */
    virtual bool Generate( const SImageRequest& request                     ,
                           const GUCEF::WEB::CIHttpClientCancelQuery* cancel ,
                           SImageResult& result                              ,
                           GUCEF::CORE::CString& error                       ) = 0;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpImage */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPIMAGE_CIIMAGEGENERATOR_H ? */
