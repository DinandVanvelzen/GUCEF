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

#ifndef ASSETWORKBENCHLIB_CINSPECTEDMODEL_H
#define ASSETWORKBENCHLIB_CINSPECTEDMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#include "AssetWorkbenchLib_CSurfacePainter.h"
#define ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#endif /* ASSETWORKBENCHLIB_CSURFACEPAINTER_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#include "AssetWorkbenchLib_CSurfaceTransferReport.h"
#define ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H
#endif /* ASSETWORKBENCHLIB_CSURFACETRANSFERREPORT_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CAssetLoadControl;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A model that the surface inspection shows, as its importer reads it: the scene with its nodes and materials, the size of the textures, and
 *  what the conversion that made it says about its bake. It is read once, on any thread, and does not change after that, so that every
 *  view of it is painted without reading a file.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CInspectedModel
{
    public:

    CInspectedModel( void );
    ~CInspectedModel();

    /**
     *  Reads the model. With 'intermediateVfsFolder' and 'assetPath' it is the result of a conversion, and the sidecar of the asset and
     *  the pictures of the bake in that folder are read too; it is no failure when they are not there
     */
    bool Read( const CORE::CString& vfsPath, const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath, CAssetLoadControl* control, CORE::CString& problem );

    /** Takes a scene as it is, with the textures of its materials */
    void Set( const ASSETCONVERTER::CAssetScene& scene, const CSurfacePainter::TMaterialTextureVector& textures );

    const ASSETCONVERTER::CAssetScene& GetScene( void ) const;
    const CSurfacePainter::TMaterialTextureVector& GetTextures( void ) const;
    const CSurfaceTransferReport& GetReport( void ) const;

    /** Whether the bake left a picture of the texels that missed the source */
    bool HasMissedPicture( void ) const;

    private:

    CInspectedModel( const CInspectedModel& src );              /**< not implemented */
    CInspectedModel& operator=( const CInspectedModel& src );   /**< not implemented */

    ASSETCONVERTER::CAssetScene m_scene;
    CSurfacePainter::TMaterialTextureVector m_textures;
    CSurfaceTransferReport m_report;
    bool m_hasMissedPicture;
};

typedef CORE::CTSharedPtr< CInspectedModel, MT::CMutex > TInspectedModelPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CINSPECTEDMODEL_H ? */
