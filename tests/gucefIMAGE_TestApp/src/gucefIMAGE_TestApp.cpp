/*
 *  gucefIMAGE_TestApp: Test application for the gucefIMAGE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_TESTFW_IMPL

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_IMAGE_H
#include "gucefIMAGE.h"
#define GUCEF_IMAGE_H
#endif /* GUCEF_IMAGE_H ? */

#include "TestImageAnimation.h"
#include "TestPixelMapConversion.h"
#include "TestImageUpscaler.h"
#include "TestImageCodecPlugins.h"
#include "TestPngImageCodec.h"
#include "TestSpriteSheet.h"
#include "TestGupImgImageCodec.h"
#include "TestImageConverter.h"
#include "TestPixelMapResampler.h"
#include "TestMipChainGenerator.h"
#include "TestContentResampler.h"
#include "TestNormalVariance.h"
#include "TestChannelOperations.h"
#include "TestPixelMapCompositor.h"
#include "TestImageCompressorRegistry.h"
#include "TestImageCompressorPlugins.h"
#include "TestDdsImageCodec.h"
#include "TestDdsFile.h"
#include "TestCubemapPrefilter.h"
#include "TestKtx2ImageCodec.h"
#include "TestKtx1ImageCodec.h"
#include "TestBlockCompression.h"
#include "TestTextureFormats.h"
#include "TestMipLevelFileSet.h"

using namespace GUCEF;

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    try
    {
        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefIMAGE_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        // initializes the module, as every application using gucefIMAGE has to do
        IMAGE::CImageGlobal::Instance();

        GUCEF_TESTFW_INIT( "gucefIMAGE_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        PerformImageAnimationTests();
        PerformPixelMapConversionTests();
        PerformImageUpscalerTests();
        PerformPngImageCodecTests();
        PerformGupImgImageCodecTests();
        PerformDdsImageCodecTests();
        PerformDdsFileTests();
        PerformCubemapPrefilterTests();
        PerformKtx2ImageCodecTests();
        PerformKtx1ImageCodecTests();
        PerformBlockCompressionTests();
        PerformTextureFormatTests();
        PerformMipLevelFileSetTests();
        PerformSpriteSheetTests();
        PerformImageConverterTests();
        PerformImageCodecPluginTests();
        PerformPixelMapResamplerTests();
        PerformMipChainGeneratorTests();
        PerformContentResamplerTests();
        PerformNormalVarianceTests();
        PerformChannelOperationsTests();
        PerformPixelMapCompositorTests();
        PerformImageCompressorRegistryTests();
        PerformImageCompressorPluginTests();

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefIMAGE_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );

        CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END
