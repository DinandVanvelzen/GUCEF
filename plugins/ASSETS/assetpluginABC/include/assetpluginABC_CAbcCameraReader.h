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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCAMERAREADER_H
#define GUCEF_ASSETPLUGIN_ABC_CABCCAMERAREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#include "assetpluginABC_CAbcCompound.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCOMPOUND_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCAMERA_H
#include "AssetConverterLib_CAssetCamera.h"
#define ASSETCONVERTERLIB_CASSETCAMERA_H
#endif /* ASSETCONVERTERLIB_CASSETCAMERA_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The camera of a Camera object. The core values are one record of 16 numbers per sample: focal length (millimetres), film
 *  aperture and film offset (centimetres, horizontal then vertical), lens squeeze, the four overscans, f-stop, focus
 *  distance, shutter open and close, and the near and far clipping planes. The horizontal field of view follows from the
 *  focal length and the horizontal aperture. Film back operations are not applied.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcCameraReader
{
    public:

    CAbcCameraReader( void );

    ~CAbcCameraReader();

    bool Open( const CAbcArchive& archive, UInt32 object, CORE::CString& error );

    UInt64 GetSampleCount( void ) const;

    /** Whether the object has film back operations, which are not applied */
    bool HasFilmBackOperations( void ) const;

    /** The camera of a sample; the name is set by the caller */
    bool ReadCamera( UInt64 sample, ASSETCONVERTER::CAssetCamera& camera ) const;

    private:

    CAbcCameraReader( const CAbcCameraReader& src );
    CAbcCameraReader& operator=( const CAbcCameraReader& src );

    CAbcCompound m_properties;
    CAbcCompound m_geom;
    Int32 m_coreIndex;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCCAMERAREADER_H ? */
