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

#ifndef GUCEF_MCPIMAGE_CSDSERVERIMAGEGENERATOR_H
#define GUCEF_MCPIMAGE_CSDSERVERIMAGEGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefMcpImage_CIImageGenerator.h"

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

/** How the pictures are made: the sampling settings that suit the model the server has loaded */
struct SSdServerSettings
{
    GUCEF::CORE::CString baseUrl;           /**< "http://127.0.0.1:1234", without the last slash */
    GUCEF::UInt32 steps;                    /**< sampling steps */
    GUCEF::Float32 cfgScale;                /**< 1.0 for the distilled models, which take no negative prompt */
    GUCEF::CORE::CString sampleMethod;      /**< "euler", ...; empty: the default of the server */
    GUCEF::CORE::CString scheduler;         /**< "discrete", ...; empty: the default of the server */
    GUCEF::Float32 flowShift;               /**< 0: the default of the model */
    GUCEF::CORE::CString outputFormat;      /**< "png" (default), "jpeg" or "webp" */
    GUCEF::UInt32 outputQuality;            /**< 0 to 100, for jpeg and webp */
    GUCEF::UInt32 timeoutInMs;              /**< the longest a picture may take, waiting in the queue of the server included */
    GUCEF::UInt32 pollIntervalInMs;

    SSdServerSettings( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes pictures with the server of stable-diffusion.cpp (sd-server), over its native API: a job is submitted
 *  (POST /sdcpp/v1/img_gen), asked after until it is done (GET /sdcpp/v1/jobs/{id}) and cancelled when the caller stops
 *  waiting (POST /sdcpp/v1/jobs/{id}/cancel). The server makes one picture at a time and queues the others.
 */
class CSdServerImageGenerator : public CIImageGenerator
{
    public:

    explicit CSdServerImageGenerator( const SSdServerSettings& settings );

    virtual bool Generate( const SImageRequest& request                     ,
                           const GUCEF::WEB::CIHttpClientCancelQuery* cancel ,
                           SImageResult& result                              ,
                           GUCEF::CORE::CString& error                       ) GUCEF_VIRTUAL_OVERRIDE;

    /** The JSON body of the job of a request. Public for the tests */
    GUCEF::CORE::CString JobJson( const SImageRequest& request ) const;

    private:

    bool Exchange( const GUCEF::CORE::CString& method       ,
                   const GUCEF::CORE::CString& path         ,
                   const GUCEF::CORE::CString& body         ,
                   GUCEF::Int32& status                     ,
                   GUCEF::CORE::CDataNode& root             ,
                   GUCEF::CORE::CString& error              ) const;

    void Cancel( const GUCEF::CORE::CString& jobId ) const;

    SSdServerSettings m_settings;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpImage */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPIMAGE_CSDSERVERIMAGEGENERATOR_H ? */
