/*
 *  assetpluginMAYA: CMayaCameraReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACAMERAREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACAMERAREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#include "assetpluginMAYA_CMayaNode.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCAMERA_H
#include "AssetConverterLib_CAssetCamera.h"
#define ASSETCONVERTERLIB_CASSETCAMERA_H
#endif /* ASSETCONVERTERLIB_CASSETCAMERA_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The lens of a camera node of a Maya scene. The field of view follows from the focal length (millimetres) and the film
 *  aperture (inches); distances are in the unit of the scene.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaCameraReader
{
    public:

    CMayaCameraReader( void );

    ~CMayaCameraReader();

    /** Reads the camera node; false for a camera without a usable lens */
    bool Read( const CMayaNode& node, ASSETCONVERTER::CAssetCamera& camera ) const;

    private:

    CMayaCameraReader( const CMayaCameraReader& src );
    CMayaCameraReader& operator=( const CMayaCameraReader& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACAMERAREADER_H ? */
