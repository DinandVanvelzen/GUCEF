/*
 *  gucefMcpImage_TestApp: tests of gucefMcpImage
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#include "gucefMcpImage_CSdServerImageGenerator.h"
#include "gucefMcpImage_Tools.h"
#include "TestAgenticSupport.h"
#include "TestMcpImage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFMcpImage;
using AGENTICTEST::Contains;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bytes the fake server sends as its picture: the start of a PNG */
const char* PictureBase64 = "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNk+M9QDwADhgGAWjR9awAAAABJRU5ErkJggg==";

/** sd-server as far as the generator uses it: one job, which is working for a number of polls and then ends as told */
class CFakeSdServer : public AGENTICTEST::IFakeHttpHandler
{
    public:

    CFakeSdServer( void )
        : submitStatus( 202 ), workingPolls( 2 ), outcome( "completed" ), polls( 0 ), cancels( 0 ), m_lock(), m_job() {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CString body;
        response.statusCode = 200;
        response.contentType = "application/json";
        if ( "POST" == request.requestType && "/sdcpp/v1/img_gen" == request.requestUri )
        {
            {
                MT::CScopeMutex lock( m_lock );
                m_job = CORE::CString( std::string( (const char*) request.content.GetConstBufferPtr(), request.content.GetDataSize() ) );
            }
            response.statusCode = submitStatus;
            body = 202 == submitStatus ? "{\"id\":\"job_7\",\"kind\":\"img_gen\",\"status\":\"queued\",\"created\":1,\"poll_url\":\"/sdcpp/v1/jobs/job_7\"}"
                                       : "{\"error\":{\"code\":\"queue_full\",\"message\":\"the queue is full\"}}";
        }
        else
        if ( "GET" == request.requestType && "/sdcpp/v1/jobs/job_7" == request.requestUri )
        {
            ++polls;
            if ( polls <= workingPolls )
                body = "{\"id\":\"job_7\",\"status\":\"generating\",\"result\":null,\"error\":null}";
            else
            if ( "completed" == outcome )
                body = "{\"id\":\"job_7\",\"status\":\"completed\",\"started\":1000,\"completed\":4500,\"result\":{\"output_format\":\"png\",\"images\":[{\"index\":0,\"b64_json\":\"" +
                       CORE::CString( PictureBase64 ) + "\"}]},\"error\":null}";
            else
                body = "{\"id\":\"job_7\",\"status\":\"" + outcome + "\",\"result\":null,\"error\":{\"code\":\"generation_failed\",\"message\":\"out of memory\"}}";
        }
        else
        if ( "POST" == request.requestType && "/sdcpp/v1/jobs/job_7/cancel" == request.requestUri )
        {
            ++cancels;
            body = "{\"id\":\"job_7\",\"status\":\"generating\",\"cancel_requested\":true}";
        }
        else
        {
            response.statusCode = 404;
            body = "{\"error\":{\"code\":\"not_found\",\"message\":\"no such path\"}}";
        }
        response.content.Clear( true );
        response.content.CopyFrom( (UInt32) body.STL_String().size(), body.STL_String().data() );
    }

    CORE::CString Job( void )
    {
        MT::CScopeMutex lock( m_lock );
        return m_job;
    }

    int submitStatus;
    UInt32 workingPolls;
    CORE::CString outcome;
    volatile UInt32 polls;
    volatile UInt32 cancels;

    private:

    MT::CMutex m_lock;
    CORE::CString m_job;
};

/*-------------------------------------------------------------------------*/

/** Asks to stop after a number of questions */
class CCancelAfter : public WEB::CIHttpClientCancelQuery
{
    public:

    explicit CCancelAfter( UInt32 questions ) : m_left( questions ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( m_left > 0 )
            --m_left;
        return 0 == m_left;
    }

    private:

    mutable UInt32 m_left;
};

/*-------------------------------------------------------------------------*/

SSdServerSettings
FastSettings( const CORE::CString& url )
{
    SSdServerSettings settings;
    settings.baseUrl = url + "/";
    settings.steps = 12;
    settings.cfgScale = 1.0f;
    settings.sampleMethod = "euler";
    settings.pollIntervalInMs = 20;
    settings.timeoutInMs = 20000;
    return settings;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMcpImageGeneratorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "McpImageGenerator" );

    GUCEF_TESTFW_TESTCASE( "Test: the shapes are about a megapixel in multiples of 64, and the job carries the settings and the request" )
        try
        {
            UInt32 width = 0;
            UInt32 height = 0;
            const char* shapes[] = { "square", "portrait", "landscape", "tall", "wide" };
            for ( size_t i=0; i<5; ++i )
            {
                ASSERT_TRUE( SizeOfShape( shapes[ i ], width, height ) );
                ASSERT_TRUE( 0 == width % 64 && 0 == height % 64 );
                ASSERT_TRUE( width * height >= 1000000 && width * height <= 1100000 );
            }
            ASSERT_TRUE( SizeOfShape( "portrait", width, height ) && width < height );
            ASSERT_FALSE( SizeOfShape( "round", width, height ) );

            CSdServerImageGenerator generator( FastSettings( "http://127.0.0.1:1" ) );
            SImageRequest request;
            request.prompt = "a sign that says \"OPEN\"\nin neon";
            request.width = 896;
            request.height = 1152;
            request.seed = 42;
            const CORE::CString job = generator.JobJson( request );
            ASSERT_TRUE( Contains( job, "\"prompt\":\"a sign that says \\\"OPEN\\\"\\nin neon\"" ) );
            ASSERT_TRUE( Contains( job, "\"width\":896" ) && Contains( job, "\"height\":1152" ) && Contains( job, "\"seed\":42" ) );
            ASSERT_TRUE( Contains( job, "\"sample_steps\":12" ) && Contains( job, "\"sample_method\":\"euler\"" ) );
            ASSERT_TRUE( Contains( job, "\"txt_cfg\":1" ) );
            ASSERT_TRUE( Contains( job, "\"output_format\":\"png\"" ) );
            // what was asked does not end up in the file
            ASSERT_TRUE( Contains( job, "\"embed_image_metadata\":false" ) );
            ASSERT_FALSE( Contains( job, "scheduler" ) || Contains( job, "flow_shift" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a job is submitted, waited for, and its picture decoded" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            WEB::CWebGlobal::Instance();
            CFakeSdServer sd;
            AGENTICTEST::CFakeHttpServer http( &sd );
            ASSERT_TRUE( http.Start() );
            CSdServerImageGenerator generator( FastSettings( http.GetUrl() ) );

            SImageRequest request;
            request.prompt = "a red fox in the snow, photograph";
            SImageResult result;
            CORE::CString error;
            ASSERT_TRUE( generator.Generate( request, GUCEF_NULL, result, error ) );
            ASSERT_TRUE( 3 == sd.polls && 0 == sd.cancels );
            ASSERT_TRUE( "image/png" == result.mimeType );
            ASSERT_TRUE( 70 == result.bytes.GetDataSize() );
            ASSERT_TRUE( 0 == memcmp( result.bytes.GetConstBufferPtr(), "\x89PNG", 4 ) );
            ASSERT_TRUE( 3500 == result.millisecondsTaken );
            // without a seed it picks one, and says which
            ASSERT_TRUE( result.seed >= 0 );
            ASSERT_TRUE( Contains( sd.Job(), "\"seed\":" + CORE::Int64ToString( result.seed ) ) );
            ASSERT_TRUE( Contains( sd.Job(), "a red fox in the snow" ) );
            http.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a failed job, a full queue and a caller that stops waiting are reported" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            WEB::CWebGlobal::Instance();
            CFakeSdServer sd;
            AGENTICTEST::CFakeHttpServer http( &sd );
            ASSERT_TRUE( http.Start() );
            CSdServerImageGenerator generator( FastSettings( http.GetUrl() ) );
            SImageRequest request;
            request.prompt = "anything";
            SImageResult result;
            CORE::CString error;

            sd.outcome = "failed";
            ASSERT_FALSE( generator.Generate( request, GUCEF_NULL, result, error ) );
            ASSERT_TRUE( Contains( error, "failed" ) && Contains( error, "out of memory" ) );

            sd.submitStatus = 429;
            ASSERT_FALSE( generator.Generate( request, GUCEF_NULL, result, error ) );
            ASSERT_TRUE( Contains( error, "busy" ) );

            sd.submitStatus = 202;
            sd.outcome = "completed";
            sd.polls = 0;
            sd.workingPolls = 1000;
            CCancelAfter cancel( 3 );
            ASSERT_FALSE( generator.Generate( request, &cancel, result, error ) );
            ASSERT_TRUE( Contains( error, "cancelled" ) && 1 == sd.cancels );
            ASSERT_TRUE( 0 == result.bytes.GetDataSize() );

            // nobody there
            CSdServerImageGenerator nowhere( FastSettings( "http://127.0.0.1:1" ) );
            ASSERT_FALSE( nowhere.Generate( request, GUCEF_NULL, result, error ) );
            ASSERT_TRUE( Contains( error, "cannot be reached" ) );
            http.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
