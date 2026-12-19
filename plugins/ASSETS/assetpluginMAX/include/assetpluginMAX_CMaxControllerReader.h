/*
 *  assetpluginMAX: the transform controllers of a node of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCONTROLLERREADER_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXCONTROLLERREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#include "assetpluginMAX_CMaxScene.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the transform of a node: the Position/Rotation/Scale controller of the node (reference slot 0) with its Position XYZ,
 *  Euler XYZ and Bezier Scale controllers, as far as they hold a fixed value, and the object offset of the node (the
 *  transform of the object relative to the node, chunks 0x096A to 0x096C).
 *
 *  A controller that has animation keys, and a controller of a class that is not read, is reported; the fixed value is used
 *  for the first and the identity for the second.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxControllerReader
{
    public:

    CMaxControllerReader( const CMaxScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** The transform of the node relative to its parent; the identity for a node without a readable controller */
    void ReadNodeTransform( UInt32 nodeObject, const CORE::CString& nodeName, MATH::TFloat32Transform3D& transform ) const;

    /** The object offset of the node; false when the node has none or it is the identity */
    bool ReadObjectOffset( UInt32 nodeObject, const CORE::CString& nodeName, MATH::TFloat32Transform3D& offset ) const;

    private:

    CMaxControllerReader( const CMaxControllerReader& src );              /**< not implemented */
    CMaxControllerReader& operator=( const CMaxControllerReader& src );   /**< not implemented */

    bool ReadFloatController( Int32 object, const CORE::CString& subject, Float32& value ) const;

    void ReadPosition( Int32 object, const CORE::CString& subject, MATH::TFloat32Transform3D& transform ) const;

    void ReadRotation( Int32 object, const CORE::CString& subject, MATH::TFloat32Transform3D& transform ) const;

    void ReadScale( Int32 object, const CORE::CString& subject, MATH::TFloat32Transform3D& transform ) const;

    void ReportUnread( Int32 object, const CORE::CString& subject, const char* what ) const;

    private:

    const CMaxScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCONTROLLERREADER_H ? */
