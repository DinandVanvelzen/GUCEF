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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#include "gucefIMAGE_CContentResampler.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CContentResampler::Resample( const CPixelMap& source  ,
                             UInt32 targetWidth       ,
                             UInt32 targetHeight      ,
                             TContent content         ,
                             TResampleFilter filter   ,
                             TColourSpace colourSpace ,
                             TWrapMode wrapMode       ,
                             bool normalsSigned       ,
                             TPixelMapPtr& result     )
{GUCEF_TRACE;

    const TPixelStorageFormat format = source.GetPixelStorageFormat();
    if ( 0 == targetWidth || 0 == targetHeight || 0 == source.GetPixelCount() || GUCEF_NULL == source.GetDataPtr() || !CPixelMapChannelAccess::IsSupported( source ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ContentResampler: The picture is empty or has a format that is not supported, or a side of the target is 0" );
        return false;
    }

    CMipChainSettings settings;
    settings.filter = filter;
    settings.colourSpace = colourSpace;
    settings.wrapMode = wrapMode;
    settings.normalMapSigned = normalsSigned;
    bool hasChannels = true;
    switch ( content )
    {
        case CONTENT_COLOUR :
        {
            settings.content = IMAGECONTENT_COLOUR;
            break;
        }
        case CONTENT_COLOUR_WITH_OPACITY :
        {
            settings.content = IMAGECONTENT_COLOUR;
            settings.alphaWeighted = true;
            hasChannels = CPixelMapChannelAccess::GetAlphaChannelIndex( format ) >= 0 && CPixelMapChannelAccess::GetColourChannelCount( format ) > 0;
            break;
        }
        case CONTENT_NORMAL :
        {
            settings.content = IMAGECONTENT_NORMALMAP;
            hasChannels = CPixelMapChannelAccess::GetColourChannelCount( format ) >= 3 && !CPixelMapChannelAccess::IsHueBased( format );
            break;
        }
        case CONTENT_ROUGHNESS :
        {
            settings.content = IMAGECONTENT_ROUGHNESS;
            break;
        }
        default :
        {
            settings.content = IMAGECONTENT_DATA;
            settings.filter = CPixelMapResampler::GetFilterWithoutRinging( filter );
            break;
        }
    }
    if ( !hasChannels )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ContentResampler: The picture does not have the channels of its content" );
        return false;
    }

    if ( source.GetWidthInPixels() == targetWidth && source.GetHeightInPixels() == targetHeight )
    {
        result = TPixelMapPtr( GUCEF_NEW CPixelMap( source ) );
        return true;
    }
    return CMipChainGenerator::Resize( source, targetWidth, targetHeight, settings, result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
