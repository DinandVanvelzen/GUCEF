/*
 *  AssetWorkbenchLib: a model as the surface inspection keeps it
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

#ifndef ASSETWORKBENCHLIB_CINSPECTEDMODEL_H
#include "AssetWorkbenchLib_CInspectedModel.h"
#define ASSETWORKBENCHLIB_CINSPECTEDMODEL_H
#endif /* ASSETWORKBENCHLIB_CINSPECTEDMODEL_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#define ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADCONTROL_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#include "AssetWorkbenchLib_CSourceModelReader.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInspectedModel::CInspectedModel( void )
    : m_scene()
    , m_textures()
    , m_report()
    , m_hasMissedPicture( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInspectedModel::~CInspectedModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CInspectedModel::Read( const CORE::CString& vfsPath, const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath, CAssetLoadControl* control, CORE::CString& problem )
{GUCEF_TRACE;

    m_scene = ASSETCONVERTER::CAssetScene();
    m_textures.clear();
    m_report.Clear();
    m_hasMissedPicture = false;
    CORE::CString importerName;
    if ( !CSourceModelReader::Import( vfsPath, "inspection", control, m_scene, importerName, problem ) )
        return false;
    CSurfacePainter::ReadTextures( m_scene, m_textures );
    if ( intermediateVfsFolder.IsNULLOrEmpty() || !m_report.Load( intermediateVfsFolder, assetPath ) )
        return true;
    for ( size_t m=0; m<m_textures.size(); ++m )
    {
        const CSurfaceTransferReport::CTextureSet* set = m_report.FindTextureSet( m_scene.m_materials[ m ].m_name );
        if ( GUCEF_NULL == set )
            continue;
        if ( set->GetMissedPicture().IsNULLOrEmpty() )
        {
            // every ray found the source: a picture that says so everywhere
            const UInt8 none = 0;
            if ( set->GetMissedPart() <= 0.0f && "keep" != set->GetMethod() )
                m_textures[ m ].SetMissed( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &none, 1, 1, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 ) ) );
            m_hasMissedPicture = m_hasMissedPicture || m_textures[ m ].GetMissed();
            continue;
        }
        IMAGE::TPixelMapPtr picture;
        CORE::CString reason;
        if ( ASSETCONVERTER::CTextureBaker::LoadPicture( set->GetMissedPicture(), picture, reason ) && picture && 0 != picture->GetNumberOfChannelsPerPixel() &&
             picture->GetTotalSizeInBytes() == picture->GetPixelCount() * picture->GetNumberOfChannelsPerPixel() )
        {
            m_textures[ m ].SetMissed( picture );
            m_hasMissedPicture = true;
        }
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CInspectedModel: The picture of the missed texels " << set->GetMissedPicture() << " cannot be read: " << reason );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInspectedModel::Set( const ASSETCONVERTER::CAssetScene& scene, const CSurfacePainter::TMaterialTextureVector& textures )
{GUCEF_TRACE;

    m_scene = scene;
    m_textures = textures;
    m_report.Clear();
    m_hasMissedPicture = false;
    for ( size_t m=0; m<m_textures.size(); ++m )
        m_hasMissedPicture = m_hasMissedPicture || m_textures[ m ].GetMissed();
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetScene&
CInspectedModel::GetScene( void ) const
{GUCEF_TRACE;

    return m_scene;
}

/*-------------------------------------------------------------------------*/

const CSurfacePainter::TMaterialTextureVector&
CInspectedModel::GetTextures( void ) const
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

const CSurfaceTransferReport&
CInspectedModel::GetReport( void ) const
{GUCEF_TRACE;

    return m_report;
}

/*-------------------------------------------------------------------------*/

bool
CInspectedModel::HasMissedPicture( void ) const
{GUCEF_TRACE;

    return m_hasMissedPicture;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
