/*
 *  assetpluginABC: CAbcCameraReader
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

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#include "assetpluginABC_CAbcArchive.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCARCHIVE_H ? */

#include "assetpluginABC_CAbcCameraReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAbcCameraReader::CAbcCameraReader( void )
    : m_properties()
    , m_geom()
    , m_coreIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcCameraReader::~CAbcCameraReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAbcCameraReader::Open( const CAbcArchive& archive, UInt32 object, CORE::CString& error )
{GUCEF_TRACE;

    m_coreIndex = -1;
    if ( !archive.OpenProperties( object, m_properties, error ) || !m_properties.OpenChild( ".geom", m_geom, error ) )
        return false;
    m_coreIndex = m_geom.Find( ".core" );
    if ( m_coreIndex < 0 || !m_geom.GetHeader( (UInt32) m_coreIndex ).IsScalar() )
    {
        error = "The camera has no core values";
        m_coreIndex = -1;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CAbcCameraReader::GetSampleCount( void ) const
{GUCEF_TRACE;

    return m_coreIndex >= 0 ? m_geom.GetHeader( (UInt32) m_coreIndex ).GetSampleCount() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CAbcCameraReader::HasFilmBackOperations( void ) const
{GUCEF_TRACE;

    return m_geom.Has( ".filmBackOps" );
}

/*-------------------------------------------------------------------------*/

bool
CAbcCameraReader::ReadCamera( UInt64 sample, ASSETCONVERTER::CAssetCamera& camera ) const
{GUCEF_TRACE;

    GUCEF::vector< Float64 > core;
    if ( m_coreIndex < 0 || !m_geom.ReadNumbers( (UInt32) m_coreIndex, sample, core ) || core.size() < 16 )
        return false;

    camera.projection = ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE;
    camera.focalLength = (Float32) core[ 0 ];
    // the film is given in centimetres, the focal length in millimetres
    camera.sensorWidth = (Float32) ( core[ 1 ] * 10.0 );
    camera.sensorHeight = (Float32) ( core[ 3 ] * 10.0 );
    camera.horizontalFov = ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( camera.focalLength, camera.sensorWidth );
    if ( core[ 3 ] > 0.0 )
    {
        camera.aspectRatio = (Float32) ( core[ 1 ] / core[ 3 ] );
        camera.constrainAspectRatio = true;
    }
    camera.aperture = (Float32) core[ 10 ];
    camera.focusDistance = (Float32) core[ 11 ];
    camera.nearClip = (Float32) core[ 14 ];
    camera.farClip = (Float32) core[ 15 ];

    CORE::CDataNode* film = camera.extras.AddChild( "alembic", GUCEF_DATATYPE_OBJECT );
    film->SetAttribute( "horizontalFilmOffsetCm", (Float32) core[ 2 ] );
    film->SetAttribute( "verticalFilmOffsetCm", (Float32) core[ 4 ] );
    film->SetAttribute( "lensSqueezeRatio", (Float32) core[ 5 ] );
    film->SetAttribute( "overscanLeft", (Float32) core[ 6 ] );
    film->SetAttribute( "overscanRight", (Float32) core[ 7 ] );
    film->SetAttribute( "overscanTop", (Float32) core[ 8 ] );
    film->SetAttribute( "overscanBottom", (Float32) core[ 9 ] );
    film->SetAttribute( "shutterOpen", (Float32) core[ 12 ] );
    film->SetAttribute( "shutterClose", (Float32) core[ 13 ] );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
